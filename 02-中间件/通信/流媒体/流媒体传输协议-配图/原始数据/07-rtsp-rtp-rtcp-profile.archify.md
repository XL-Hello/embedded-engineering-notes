# RTSP / RTP / RTCP {#rtsp-rtp-rtcp}

通过 RTSP 控制会话，通过 RTP 传输实时媒体，通过 RTCP 反馈传输质量。

@answer span=12 scope="流媒体传输协议"
@meta locale=zh-CN style=clean

## 定位 {#role span=6}

- RTSP（RFC 2326 / RFC 7826）是应用层**会话控制协议**，负责 `DESCRIBE / SETUP / PLAY / PAUSE / TEARDOWN`；**SDP** 负责描述音视频编码与端口参数；**RTP**（RFC 3550）负责把音视频帧分包并打上序号和时间戳；**RTCP** 负责上报丢包、抖动和时钟同步信息。

## 典型场景 {#use-cases span=6}

- IP 摄像头（IPC）、NVR 录像机、可视对讲、工业视觉、无人机/机器人局域网图传。

## 优势 {#advantages span=6}

- 嵌入式与安防生态极其成熟（ONVIF 强制兼容 RTSP，几乎所有摄像头、VLC、FFmpeg、GStreamer 开箱即用）。
- 协议轻量，局域网内端到端延迟轻松做到 200ms~500ms。
- 支持单播、组播（局域网一对多省带宽），支持按时间拖动（点播回放）。

## 劣势与边界 {#limitations span=6}

- **浏览器无法原生播放**，Web 端必须经流媒体网关转为 WebRTC、LL-HLS 或 HTTP-FLV。
- 默认 UDP 传输涉及多端口协商，在公网 NAT 和企业防火墙下极易不通（虽有 TCP Interleaved 交织模式兜底，但弱网下会遭遇 TCP 队头阻塞）。
- 缺乏现代拥塞控制与原生多码率自适应（ABR），不适合直接面向公网海量观众分发。
