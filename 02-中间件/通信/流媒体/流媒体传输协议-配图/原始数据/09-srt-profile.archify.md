# SRT {#srt}

通过 UDP 与选择性重传，在公网弱网环境回传直播媒体。

@answer span=12 scope="流媒体传输协议"
@meta locale=zh-CN style=clean

## 定位 {#role span=6}

- 由 Haivision 开源、SRT 联盟推动的**基于 UDP 的可靠低延迟传输协议**，专门解决“在不可靠公网上稳定传高质量直播流”的痛点（替代昂贵的卫星专线和抗弱网能力差的 RTMP）。

## 典型场景 {#use-cases span=6}

- 跨国直播、户外移动推流、体育赛事现场回传导播台、安防视频跨公网汇聚到云端。

## 优势 {#advantages span=6}

- **极强的抗弱网能力**：基于 UDP + 固定延迟窗口内的选择性重传（ARQ），既避免了 TCP 队头阻塞，又能显著修复丢包。
- **原生安全与防火墙友好**：内置 AES-128/256 加密；支持 Caller / Listener / Rendezvous 三种握手模式，单端口即可穿透 NAT。
- 编码无关（常用 MPEG-TS 封装，天然支持 H.264/H.265/AV1 及多音轨/字幕）。

## 劣势与边界 {#limitations span=6}

- 定位是**点对点推流与骨干回传（Contribution）**，不是终端分发协议；浏览器无法原生播放，接入云端后仍需转成 HLS/DASH/WebRTC 分发。
- 需要为重传预留固定的 Latency 缓冲窗口（通常设为 RTT 的 3~4 倍），无法像 WebRTC 那样做到 200ms 级超低延迟互动。
