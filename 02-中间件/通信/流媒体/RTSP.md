# RTSP：实时流传输协议核心原理、报文实战与工程避坑

> 目标：吃透 RTSP 的核心机制、报文交互、SDP 描述与 RTP 承载方式；能够看懂 Wireshark 抓包、用 FFmpeg/GStreamer/MediaMTX 快速搭通拉流与推流链路，并避开嵌入式与监控项目中最常见的工程坑。
>
> 核心结论：**RTSP（Real-Time Streaming Protocol）是运行在应用层的“有状态”多媒体会话控制协议（默认 TCP 554 端口），相当于流媒体服务器的网络遥控器。它本身不负责传输音视频数据，只负责建立会话、协商传输参数以及控制播放/暂停/停止；真正的音视频帧由 RTP 搬运、由 RTCP 反馈传输质量，底层可走独立 UDP 端口，也可交织复用在 RTSP 的同一条 TCP 连接上。**
>
> 关联阅读：流媒体协议全局对比与选型见 [流媒体传输协议总览](./流媒体传输协议.md)；音视频编码基础（H.264/H.265、I/P/B 帧、SPS/PPS）见 [音视频编码基础](../音视频编解码/音视频编码基础.md)。

---

## 第一章、RTSP 的定位、边界与版本现状

### 1.1、一张图看清 RTSP 的控制面与数据面

[![RTSP 控制面与两种媒体承载方式](./RTSP-配图/配图/1.1.png)](./RTSP-配图/原始数据/rtsp-control-media.html)

媒体承载方式在 SETUP 时二选一。RTCP 报告可用于同步以及反馈丢包和抖动。

### 1.2、为什么嵌入式和安防领域离不开 RTSP

- **生态事实标准**：ONVIF 规范强制支持 RTSP，市面上几乎所有 IP 摄像头（海康、大华、宇视等）、NVR、门禁对讲、嵌入式 Linux 视觉板卡均原生输出 RTSP 流。
- **低延迟且实现轻量**：局域网内端到端延迟轻松做到 200ms~500ms；控制面是类似 HTTP 的明文文本协议，在嵌入式 C/C++ 中极易实现和抓包排错。
- **边界也很清晰**：
  - 浏览器**不能原生播放** RTSP（网页预览必须经 MediaMTX / ZLMediaKit / SRS 等网关转成 WebRTC / LL-HLS / HTTP-FLV）。
  - **不适合直接跨公网做大规模并发分发**（摄像头端通常只能扛 2~8 路直连，且默认 UDP 易被 NAT/防火墙拦截）。

### 1.3、RTSP 1.0（RFC 2326）vs RTSP 2.0（RFC 7826）

| 维度 | RTSP 1.0（RFC 2326，1998） | RTSP 2.0（RFC 7826，2016） |
| --- | --- | --- |
| 现网普及度 | **绝对主流（99%+ 设备与软件）** | 极少落地，主流摄像头与播放器基本不支持 |
| 兼容性 | 行业事实标准 | **不向后兼容 1.0**（报文头与部分方法有调整） |
| 核心改进 | 基础完备，但 NAT 穿透和部分边界语义偏模糊 | 精简了往返轮次、规范了状态机与 NAT 穿透、删减了 `ANNOUNCE`/`RECORD` 等旧方法 |

> **工程结论**：当前实际开发与对接几乎全部围绕 **RTSP 1.0（RFC 2326）** 展开；提到 RTSP 2.0 只需知道它是 RFC 7826、不兼容 1.0、业界因存量设备过于庞大而未能普及即可。

---

## 第二章、RTSP 协议核心内容

### 2.1、核心方法（Methods）

RTSP 语法酷似 HTTP/1.1，请求行格式为 `<方法> <RTSP URL> RTSP/1.0`。核心方法如下：

| 方法 | 方向 | 作用 | 是否必选 |
| --- | --- | --- | --- |
| `OPTIONS` | C → S | 查询服务端支持哪些方法（响应头 `Public:` 列出） | 常用（也常用于保活） |
| `DESCRIBE` | C → S | 获取媒体流描述信息，服务端通常返回 **SDP** 文档 | 拉流必选 |
| `SETUP` | C → S | 为某一条轨道（视频轨或音频轨）协商传输方式、端口和创建 `Session` | 必选 |
| `PLAY` | C → S | 命令服务端开始发送 RTP 媒体流（可带 `Range` 指定起止时间做回放拖动） | 拉流必选 |
| `PAUSE` | C → S | 暂停媒体流发送，但不销毁 `Session`（直播流通常不支持或忽略） | 点播/回放常用 |
| `TEARDOWN` | C → S | 结束会话，释放服务端端口与会话资源 | 必选 |
| `GET_PARAMETER` | C → S / S → C | 读取参数；工程中**最常被用作空包心跳保活** | 保活常用 |
| `SET_PARAMETER` | C → S / S → C | 设置参数（如通知码率/配置，实际支持度因厂商而异） | 可选 |
| `ANNOUNCE` | C → S | 推流端向服务端提交 SDP 描述（RTSP 推流模式） | 推流必选 |
| `RECORD` | C → S | 推流端通知服务端准备接收 RTP 媒体数据（RTSP 推流模式） | 推流必选 |

### 2.2、有状态协议与会话状态机

与 HTTP 的“无状态”不同，**RTSP 是严格的有状态协议**。从第一次 `SETUP` 成功返回 `Session: <SessionID>` 开始，客户端与服务端都必须维护该会话的当前状态：

[![RTSP 1.0 会话状态机](./RTSP-配图/配图/2.1.png)](./RTSP-配图/原始数据/rtsp-session-state.html)

几个必须记住的规则：
- **`CSeq`（必带）**：每个请求必须带单调递增的序列号 `CSeq: 1`，响应会原样带回，用于匹配请求与响应。
- **`Session`（建连后必带）**：服务端在首次 `SETUP` 响应中分配 `Session: 12345678;timeout=60`。之后的所有 `SETUP`（第二条轨）、`PLAY`、`PAUSE`、`GET_PARAMETER`、`TEARDOWN` 都必须携带这个 `Session` ID，否则服务端返回 `454 Session Not Found`。
- **聚合控制（Aggregate Control）**：如果流同时包含视频轨（`trackID=0`）和音频轨（`trackID=1`），需要分别对每条轨发一次 `SETUP`（复用同一个 `Session ID`），最后只需对根 URL 发**一次** `PLAY` 即可同时启动音视频。

### 2.3、常见关键头域与状态码

**高频头域**：
- `Transport`：`SETUP` 中最核心的头，协商走 UDP 还是 TCP、单播还是组播、双方端口或交织通道号。
- `Range`：`PLAY` 中指定播放范围，直播通常为 `Range: npt=0.000-`，回放支持拖动如 `Range: npt=120.5-`。
- `RTP-Info`：`PLAY` 响应中返回各轨道首个 RTP 包的 `seq`（起始序号）与 `rtptime`（起始时间戳），帮助播放器对齐同步。
- `WWW-Authenticate` / `Authorization`：401 鉴权质询与认证凭证（主流为 Digest 摘要认证）。

**高频状态码**：

| 状态码 | 含义 | 常见原因 |
| --- | --- | --- |
| `200 OK` | 成功 | 正常响应 |
| `302 Moved Temporarily` | 临时重定向 | 负载均衡集群将客户端重定向到具体媒体节点（看 `Location` 头） |
| `401 Unauthorized` | 未授权 | 需要 Basic 或 Digest 用户名密码认证 |
| `404 Not Found` | 流不存在 | URL 路径拼错，或推流端尚未推流 |
| `454 Session Not Found` | 会话不存在 | `Session ID` 传错，或**长时间没发保活导致会话超时销毁** |
| `461 Unsupported Transport` | 不支持的传输方式 | 客户端请求 UDP（或 TCP/组播），但服务端禁用了该传输模式 |
| `503 Service Unavailable` | 服务不可用 | 摄像头连接数达到上限（常见于低端 IPC 限制 2~4 路并发） |

### 2.4、SDP（会话描述协议）精读

`DESCRIBE` 响应体里的 SDP 决定了客户端能否正确初始化解码器。下面是一份典型的 H.264 + AAC 摄像头的 SDP：

```text
v=0
o=- 1700000001 1 IN IP4 192.168.1.100
s=IPC Main Stream
c=IN IP4 0.0.0.0
t=0 0
a=control:*
m=video 0 RTP/AVP 96
a=rtpmap:96 H264/90000
a=fmtp:96 packetization-mode=1; profile-level-id=42001F; sprop-parameter-sets=Z0IAH5WoFAFuQA==,aM4xsg==
a=control:trackID=0
m=audio 0 RTP/AVP 97
a=rtpmap:97 MPEG4-GENERIC/16000/1
a=fmtp:97 streamtype=5; profile-level-id=1; mode=AAC-hbr; config=1408; sizelength=13; indexlength=3; indexdeltalength=3
a=control:trackID=1
```

[![SDP 会话级描述、视频轨、音频轨及各自的 SETUP 地址](./RTSP-配图/配图/2.2.png)](./RTSP-配图/原始数据/rtsp-sdp-tracks.html)

逐行抓住 4 个最关键的工程字段：
1. **`m=video 0 RTP/AVP 96`**：表示视频轨，使用动态负载类型（Payload Type）`96`（96~127 为动态类型，必须配合 `a=rtpmap` 解释）。
2. **`a=rtpmap:96 H264/90000`**：告诉客户端 PT=96 是 `H.264`，RTP 时间戳时钟频率为 **90000 Hz**（视频标准固定为 90kHz；音频通常等于采样率，如 16000Hz 或 48000Hz）。
3. **`a=fmtp:96 ... sprop-parameter-sets=...`**：
   - `packetization-mode=1`：允许非交错模式（支持单 NALU、STAP-A 聚合和 **FU-A 分片**，最常用）。
   - `sprop-parameter-sets`：逗号分隔的 Base64 编码的 **SPS** 和 **PPS**，解码器拿到后可以直接初始化，无需苦等流里的带内参数集。
4. **`a=control:trackID=0`**：指定本轨道的 `SETUP` 控制地址。如果是相对路径，则拼接在 `DESCRIBE` 响应的 `Content-Base`（或请求 URL）后面，形成 `rtsp://192.168.1.100:554/stream1/trackID=0`。

### 2.5、两种传输模式：RTP over UDP vs RTP over TCP (Interleaved)

这是 RTSP 工程落地最核心的分叉点，在 `SETUP` 请求的 `Transport` 头中决定：

#### 方式 A：RTP over UDP（默认，适合局域网）

- 客户端本地绑定一对连续端口（按惯例**偶数为 RTP、奇数为 RTCP**，如 `50000-50001`），发给服务端：
  ```text
  Transport: RTP/AVP;unicast;client_port=50000-50001
  ```
- 服务端回应自己使用的端口对：
  ```text
  Transport: RTP/AVP;unicast;client_port=50000-50001;server_port=60000-60001;ssrc=1A2B3C4D
  ```
- **特点**：延迟最低、无 TCP 队头阻塞；但需要额外放行动态 UDP 端口，穿过 NAT 或企业防火墙时经常出现“RTSP 信令全 200 OK，但收不到任何视频包”。

#### 方式 B：RTP over TCP（TCP Interleaved，交织模式，适合跨网/防火墙）

- 客户端要求把 RTP 和 RTCP 二进制包直接塞进当前这条 RTSP TCP 554 连接里：
  ```text
  Transport: RTP/AVP/TCP;unicast;interleaved=0-1
  ```
  其中 `0` 代表视频 RTP 通道，`1` 代表视频 RTCP 通道（下一条音频轨通常分配 `2-3`）。
- **二进制帧头结构（RFC 2326 §10.12）**：为了在一条 TCP 字节流里把文本 RTSP 报文和二进制 RTP 包区分开，每个交织 RTP/RTCP 包前面都固定加 **4 字节帧头**：

[![TCP 交织帧字节偏移、4 字节帧头与 RTP 或 RTCP 负载](./RTSP-配图/配图/2.3.png)](./RTSP-配图/原始数据/rtsp-interleaved-frame.html)

- **特点**：只占用一条 TCP 554 连接，**穿墙能力极强**，内网抓包和跨网拉流最稳；代价是公网丢包严重时会触发 TCP 重传和队头阻塞，画面卡顿后延迟累加。

#### 两种模式怎么选？

| 对比项 | RTP over UDP | RTP over TCP (Interleaved) |
| --- | --- | --- |
| 占用连接/端口 | 1 条 TCP + 每轨 2 个 UDP 端口 | 仅 1 条 TCP（默认 554） |
| 局域网延迟 | 极低（首选） | 极低（局域网不丢包时与 UDP 几乎无感） |
| 防火墙 / NAT 穿透 | 差（极易黑屏） | 好（只需通 554 端口） |
| 弱网表现 | 可能短暂花屏，但延迟不累积 | 不会丢包花屏，但会卡顿、延迟滚雪球 |
| 工程默认建议 | 纯局域网、专线、组播 | **跨网段、云边互联、不确定网络环境时优先强制 TCP** |

### 2.6、补充：大视频帧怎么塞进 RTP（FU-A 分片）

一个 1080p 的 H.264 关键帧（I 帧）动辄几十 KB，而以太网 MTU 只有 1500 字节。如果交给 IP 层自动分片，丢任意一个 IP 分片整个包都作废。因此 **RFC 6184** 规定在 RTP 层做应用级分片：
- 小于 MTU 的 NALU（如 SPS、PPS、小 P 帧）：采用 **Single NAL Unit** 模式，一个 RTP 包放一个 NALU。
- 大于 MTU 的 NALU（如大 I 帧）：采用 **FU-A（Fragmentation Unit Type A）** 模式，按约 1400 字节切成多个 RTP 包，通过 `S`（Start）和 `E`（End）标志位标识首包和尾包，最后一个包同时置位 RTP 头的 `M`（Marker）位表示一帧结束。

[![H.264 NALU 的单包和 FU-A 分片方式](./RTSP-配图/配图/2.4.png)](./RTSP-配图/原始数据/rtsp-fua-fragments.html)

> **排障意义**：这就是为什么 UDP 丢包率即使只有 1%~2%，视频也可能大面积花屏——一个 I 帧被拆成 30 个 FU-A 包，只要丢了其中任意 1 个，整个 I 帧就无法完整解码，直到下一个 I 帧到达才恢复。

---

## 第三章、完整交互报文实战

### 3.1、标准拉流全流程（含 Digest 鉴权 + TCP Interleaved）

[![RTSP 拉流时序，含 Digest 鉴权、两轨 SETUP、播放、保活和关闭](./RTSP-配图/配图/3.1.png)](./RTSP-配图/原始数据/rtsp-pull-sequence.html)

以下是一次真实的 RTSP 客户端拉流过程（省略了部分非关键头）：

```text
=== 1. OPTIONS：探测支持的方法 ===
C -> S:
OPTIONS rtsp://192.168.1.100:554/stream1 RTSP/1.0
CSeq: 1
User-Agent: Lavf60.16.100

S -> C:
RTSP/1.0 200 OK
CSeq: 1
Public: OPTIONS, DESCRIBE, SETUP, TEARDOWN, PLAY, PAUSE, GET_PARAMETER

=== 2. DESCRIBE：请求 SDP（首次触发 401 Digest 鉴权） ===
C -> S:
DESCRIBE rtsp://192.168.1.100:554/stream1 RTSP/1.0
CSeq: 2
Accept: application/sdp

S -> C:
RTSP/1.0 401 Unauthorized
CSeq: 2
WWW-Authenticate: Digest realm="IPC", nonce="7a9f1c2e8b4d", algorithm="MD5"

=== 3. 带 Digest 凭证重新 DESCRIBE ===
C -> S:
DESCRIBE rtsp://192.168.1.100:554/stream1 RTSP/1.0
CSeq: 3
Accept: application/sdp
Authorization: Digest username="admin", realm="IPC", nonce="7a9f1c2e8b4d",
               uri="rtsp://192.168.1.100:554/stream1", response="e3b0c44298fc..."

S -> C:
RTSP/1.0 200 OK
CSeq: 3
Content-Base: rtsp://192.168.1.100:554/stream1/
Content-Type: application/sdp
Content-Length: 312

v=0
...
m=video 0 RTP/AVP 96
a=rtpmap:96 H264/90000
a=control:trackID=0
m=audio 0 RTP/AVP 97
a=rtpmap:97 MPEG4-GENERIC/16000/1
a=control:trackID=1

=== 4. SETUP：协商视频轨与音频轨（以 TCP Interleaved 为例） ===
C -> S:
SETUP rtsp://192.168.1.100:554/stream1/trackID=0 RTSP/1.0
CSeq: 4
Transport: RTP/AVP/TCP;unicast;interleaved=0-1
Authorization: Digest ...

S -> C:
RTSP/1.0 200 OK
CSeq: 4
Session: 98765432;timeout=60
Transport: RTP/AVP/TCP;unicast;interleaved=0-1;ssrc=11223344

C -> S:
SETUP rtsp://192.168.1.100:554/stream1/trackID=1 RTSP/1.0
CSeq: 5
Session: 98765432
Transport: RTP/AVP/TCP;unicast;interleaved=2-3
Authorization: Digest ...

S -> C:
RTSP/1.0 200 OK
CSeq: 5
Session: 98765432;timeout=60
Transport: RTP/AVP/TCP;unicast;interleaved=2-3;ssrc=55667788

=== 5. PLAY：启动播放 ===
C -> S:
PLAY rtsp://192.168.1.100:554/stream1/ RTSP/1.0
CSeq: 6
Session: 98765432
Range: npt=0.000-
Authorization: Digest ...

S -> C:
RTSP/1.0 200 OK
CSeq: 6
Session: 98765432
RTP-Info: url=rtsp://192.168.1.100:554/stream1/trackID=0;seq=1001;rtptime=90000

--- [此时 TCP 连接上开始持续传输 '$' 帧头封装的 RTP/RTCP 音视频包] ---

=== 6. 保活（每隔 < timeout 秒发送一次，如每 30 秒） ===
C -> S:
GET_PARAMETER rtsp://192.168.1.100:554/stream1/ RTSP/1.0
CSeq: 7
Session: 98765432

S -> C:
RTSP/1.0 200 OK
CSeq: 7
Session: 98765432

=== 7. TEARDOWN：关闭会话 ===
C -> S:
TEARDOWN rtsp://192.168.1.100:554/stream1/ RTSP/1.0
CSeq: 8
Session: 98765432

S -> C:
RTSP/1.0 200 OK
CSeq: 8
```

### 3.2、RTSP 推流流程（客户端推给 MediaMTX / ZLMediaKit）

除了常见的“客户端拉摄像头”，RTSP 1.0 也支持客户端主动**推流**给流媒体服务器（如嵌入式设备在 NAT 后面主动向云端推流），流程只需把 `DESCRIBE + PLAY` 换成 `ANNOUNCE + RECORD`：

[![RTSP 推流时序，从提交 SDP 到发送 RTP 和关闭会话](./RTSP-配图/配图/3.2.png)](./RTSP-配图/原始数据/rtsp-publish-sequence.html)

---

## 第四章、常见应用示例与工程工具链

### 4.1、RTSP URL 格式规范

```text
rtsp://[username:password@]host[:port]/path[?query]
```

常见厂商摄像头 URL 示例（不同型号以厂商文档为准）：
- 海康威视主码流：`rtsp://admin:Pass1234@192.168.1.64:554/Streaming/Channels/101`（子码流 `102`）
- 大华主码流：`rtsp://admin:Pass1234@192.168.1.108:554/cam/realmonitor?channel=1&subtype=0`（子码流 `subtype=1`）
- 通用本地测试（MediaMTX）：`rtsp://127.0.0.1:8554/mystream`

> **小坑**：如果密码里包含 `@`、`#`、`&`、`%`、`/` 等 URL 保留字符，必须做 **URL 百分号编码**（例如 `@` 写成 `%40`），否则解析器会把密码里的 `@` 误判为 host 分隔符。

### 4.2、FFmpeg / FFprobe 常用实战命令

```bash
# 1. 探测 RTSP 流编码、分辨率、帧率与音视频轨信息（强制 TCP，避免 UDP 卡死）
ffprobe -v error -rtsp_transport tcp -show_streams \
  "rtsp://admin:Pass1234@192.168.1.64:554/Streaming/Channels/101"

# 2. 低延迟播放调试（ffplay）
ffplay -rtsp_transport tcp -fflags nobuffer -flags low_delay -framedrop \
  "rtsp://admin:Pass1234@192.168.1.64:554/Streaming/Channels/101"

# 3. 零转码拉流录制为 MP4（几乎不吃 CPU；-movflags +frag_keyframe 防止异常断电文件损坏）
ffmpeg -rtsp_transport tcp -i "rtsp://192.168.1.64:554/Streaming/Channels/101" \
  -c copy -movflags +frag_keyframe+empty_moov output.mp4

# 4. 本地视频/摄像头以 RTSP 推流到流媒体服务器（如 MediaMTX）
ffmpeg -re -stream_loop -1 -i test.mp4 -c copy -f rtsp -rtsp_transport tcp \
  rtsp://127.0.0.1:8554/live/test
```

### 4.3、嵌入式与服务端常用开源实现选型

| 组件 | 语言 | 定位 | 适用场景与特点 |
| --- | --- | --- | --- |
| **Live555** | C++ | 嵌入式 RTSP Server / Client 库 | 老牌经典、零重依赖、极省资源，大量 IPC 摄像头与 VLC 底层都在用；单线程事件循环架构，集成需注意线程安全 |
| **GStreamer (`gst-rtsp-server`)** | C | 嵌入式 Linux 媒体管线 + RTSP 服务 | 与 V4L2、硬件编解码插件（Rockchip MPP / NVIDIA NVENC / Jetson）无缝串联，几行 pipeline 就能把摄像头变 RTSP 服务 |
| **MediaMTX**（原 rtsp-simple-server） | Go | 轻量级流媒体网关 | 单二进制零依赖，开箱即支持 RTSP/RTMP/SRT/WebRTC/HLS 互转，最适合边缘盒子和快速原型验证 |
| **ZLMediaKit** | C++ | 高性能流媒体服务器 | 国内安防/物联网项目高频使用，支持 RTSP/RTMP/GB28181/WebRTC/HTTP-FLV/HLS，高并发性能强 |

### 4.4、Wireshark 抓包排障速查

1. **只看控制信令**：过滤器输入 `rtsp`，右键任意一条报文 → `Follow -> TCP Stream`，即可看到完整的 `OPTIONS -> DESCRIBE -> SETUP -> PLAY` 明文交互。
2. **定位丢包与抖动**：
   - 如果是 UDP，选中媒体包 → 右键 `Decode As...` → 选择 `RTP`；
   - 菜单栏 `Telephony -> RTP -> RTP Streams` → `Analyze`，可直接看到**丢包率、最大抖动（Max Jitter）、序号断层和时间戳跳变**。
3. **检查 TCP 交织流**：过滤器输入 `rtsp || rtp`，观察是否持续出现 `$` 开头的 `Interleaved Channel` 数据包，以及是否存在大量 `TCP Retransmission` / `TCP ZeroWindow`。

---

## 第五章、工程落地注意事项与高频避坑指南

### 5.1、信令全通（200 OK），但黑屏无画面

- **根因**：默认走 UDP，客户端打开的本地 UDP 端口被 NAT 路由器或本机防火墙拦截。
- **对策**：客户端显式指定 **TCP Interleaved**（如 FFmpeg 加 `-rtsp_transport tcp`，VLC 勾选“通过 TCP 传输 RTP over RTSP”）。

### 5.2、播放刚好 60 秒就莫名断流（454 Session Not Found）

- **根因**：`SETUP` 响应里通常带 `Session: xxxxx;timeout=60`。若服务端在 60 秒内既没收到 RTSP 控制指令、也没收到 RTCP Receiver Report（RR），就会判定客户端已死并主动踢掉会话。
- **对策**：客户端在 `timeout` 的一半时间（如每 30 秒）发送一次保活包。
  - 首选带 `Session` 头的 `GET_PARAMETER`；
  - **注意兼容性**：少数老旧摄像头不支持 `GET_PARAMETER`（返回 `501 Not Implemented`），此时自动回退为带 `Session` 头的 `OPTIONS`。

### 5.3、首帧黑屏很久、或切流后先花屏几秒才清晰

- **根因**：解码器必须先拿到 **SPS / PPS + 关键帧（IDR）** 才能出图。部分摄像头 SDP 中没有 `sprop-parameter-sets`，或者 GOP 设得太长（如 5~10 秒一个 I 帧）。
- **对策**：
  - 编码端在**每一个 IDR 帧之前都重复插入带内 SPS/PPS**（H.265 则是 VPS/SPS/PPS）；
  - 合理设置 GOP 为 1~2 秒（如 25fps 设 GOP=25 或 50）；
  - 若走流媒体网关，开启 **GOP 缓存**，让新客户端连上瞬间立刻拿到最近一个完整 I 帧实现秒开。

### 5.4、多路客户端直连摄像头，把设备 CPU/带宽打满

- **根因**：嵌入式 IPC 硬件算力和网卡缓存非常有限，通常只支持 2~6 路并发拉流；一旦多个业务端/AI 推理服务/网页端同时直连摄像头，极易导致设备丢帧、返回 `503` 甚至看门狗重启。
- **对策**：**禁止业务端直连摄像头**。统一由边缘网关或流媒体服务器（MediaMTX / ZLMediaKit）对每台摄像头只拉**唯一 1 路流**，再由服务器对外分发给 AI、录像、Web 预览等所有消费者。

### 5.5、多轨道 `a=control` 路径拼接踩坑

- **根因**：不同厂商在 SDP 中写 `a=control` 风格五花八门：
  - 相对路径：`a=control:trackID=0`
  - 绝对路径：`a=control:rtsp://192.168.1.100:554/stream1/trackID=0`
  - 带查询参数：`rtsp://ip:554/cam?channel=1` 后面直接拼 `/trackID=0` 会把查询参数拼坏。
- **对策**：严格遵循 RFC 2326 的基准路径规则——优先以 `DESCRIBE` 响应头里的 `Content-Base` 为基准拼接相对路径；若 `a=control` 本身以 `rtsp://` 开头则直接使用，不要重复拼接。

### 5.6、安全风险：明文 RTSP 与默认弱口令

- 标准 RTSP（554 端口）控制报文与 RTP 媒体流均是**明文传输**；如果使用 Basic 认证，用户名密码仅做 Base64 编码，抓包一眼还原。
- **对策**：
  - 至少强制启用 **Digest 摘要认证**，禁用 Basic 认证；
  - 严禁将摄像头 554 端口直接映射暴露到公网；
  - 若必须跨不可信网络使用 RTSP，应启用 **RTSPS（RTSP over TLS，默认 322 端口）** 配合 SRTP，或走 VPN / SRT / WebRTC 加密隧道。

---

## 第六章、面试常见问法与最简记忆版

### 6.1、面试高频三问

1. **RTSP 和 HTTP 长得很像，本质区别是什么？**
   > 两者都是文本请求-响应协议，但 **HTTP 是无状态的**（靠 Cookie/Token 模拟状态），且直接传输业务数据；**RTSP 是有状态的**（服务端维护 `Session ID` 和 `Init/Ready/Playing` 状态机），支持服务端反向发请求，且**本身不传输音视频数据**，只控制 RTP 流的启停。

2. **RTSP 的 TCP 模式和 UDP 模式有什么区别？抓包怎么看？**
   > UDP 模式下，RTSP 只管控制（TCP 554），音视频通过 `SETUP` 协商的独立 UDP 端口对（偶数 RTP、奇数 RTCP）传输，延迟低但难穿防火墙；TCP 模式（Interleaved）把 RTP/RTCP 包加上 4 字节头（`$` + Channel + Length）直接复用在 RTSP 的同一条 TCP 连接上传输，穿墙稳但弱网下会有 TCP 队头阻塞。抓包看 `SETUP` 的 `Transport` 头是否包含 `RTP/AVP/TCP;unicast;interleaved=0-1` 即可分辨。

3. **为什么 RTSP 播放一分钟后会自动断开？怎么解决？**
   > 因为服务端在 `SETUP` 响应中带了会话超时时间（如 `Session: xxx;timeout=60`）。如果超时窗口内没收到客户端的保活信令或 RTCP 反馈，服务端会主动回收会话。解决方法是在小于 `timeout` 的周期内（如 30 秒）定时发送带 `Session` 头的 `GET_PARAMETER`（不兼容时回退 `OPTIONS`）或 RTCP RR 保活。

### 6.2、最简记忆版

- **职责分离**：RTSP 管会话控制（遥控器），SDP 描述编码与轨道，RTP 传媒体包，RTCP 反馈质量。
- **标准六步**：`OPTIONS` → `DESCRIBE`（拿 SDP / 过 401 Digest）→ `SETUP`（逐轨协商 UDP 或 TCP 交织 + 拿 `Session ID`）→ `PLAY` → `GET_PARAMETER` 保活 → `TEARDOWN`。
- **穿墙口诀**：局域网首选 UDP，跨网/防火墙直接上 **TCP Interleaved**（`$` + Channel + Length）。
- **生产三原则**：密码特殊字符要转义、每个 IDR 前带 SPS/PPS、多路并发必须经媒体网关中转而不是直连摄像头。
