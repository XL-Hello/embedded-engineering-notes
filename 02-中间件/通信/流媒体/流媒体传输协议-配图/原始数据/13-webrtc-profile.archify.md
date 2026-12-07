# WebRTC / WHIP / WHEP {#webrtc}

利用 ICE 建立连接并以 SRTP 承载媒体，支持浏览器双向实时音视频。

@answer span=12 scope="流媒体传输协议"
@meta locale=zh-CN style=clean

## 定位 {#role span=6}

- W3C 与 IETF 联合制定的浏览器原生实时音视频通信框架。它不是单一协议，而是一整套协议栈：
- **信令与媒体描述**：SDP（WebRTC 本身不强制信令通道，常用 WebSocket；如今已衍生出标准化 HTTP 推流/拉流信令协议 **WHIP / WHEP**）。
- **NAT 穿透**：ICE + STUN（打洞直连）+ TURN（中继兜底）。
- **安全与传输**：DTLS 协商密钥 + **SRTP/SRTCP** 加密承载媒体（跑在 UDP 上）。
- **弱网对抗**：GCC（拥塞控制）、NACK（选择性重传）、FEC（前向纠错）、PLI/FIR（关键帧请求）、Jitter Buffer。

## 典型场景 {#use-cases span=6}

- 视频会议、语音/视频通话、直播连麦、远程手术/无人车远程接管、嵌入式摄像头网页端零插件实时预览。

## 优势 {#advantages span=6}

- **极低延迟（200ms ~ 800ms）**，真正满足双向对话和实时操控。
- **所有现代浏览器原生支持**，免插件，且 NAT 穿透和弱网自适应能力在所有主流协议中最强。
- **WHIP（推流）/ WHEP（拉流）** 正在补齐 WebRTC 过去“信令碎片化”的短板，让 OBS、FFmpeg、媒体服务器之间可以像 RTMP 一样标准化互通。

## 劣势与边界 {#limitations span=6}

- **大规模分发成本高**：无法直接用传统 HTTP 缓存 CDN，高并发需要部署 **SFU（选择性转发单元）** 集群，带宽和算力成本显著高于 HLS。
- 架构复杂度高：涉及信令服务、STUN/TURN 服务器、证书与带宽评估；为了保实时性，弱网下会主动降分辨率/降帧率，画质稳定性不如点播级 HTTP 分片。
