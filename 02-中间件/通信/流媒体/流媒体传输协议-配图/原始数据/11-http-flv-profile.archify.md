# HTTP-FLV {#http-flv}

在一条 HTTP 长连接中持续发送 FLV 数据，用于低延迟单向直播。

@answer span=12 scope="流媒体传输协议"
@meta locale=zh-CN style=clean

## 定位 {#role span=6}

- 把原本跑在 RTMP 里的 FLV 流数据，直接放进一条**永不结束的 HTTP 长连接（Chunked Transfer）**里下发给播放器。

## 典型场景 {#use-cases span=6}

- 国内游戏直播、电商带货、秀场直播等要求 **1~3 秒延迟** 且只需单向观看的场景。

## 优势 {#advantages span=6}

- 延迟远低于传统 HLS（无需等完整切片落盘，来一帧发一帧）。
- 走 HTTP 80/443 端口，比 RTMP 更容易过防火墙，也能复用大部分支持流式回源的 CDN。
- Web 端通过 MSE（Media Source Extensions）+ `flv.js` / `mpegts.js` 即可无插件播放。

## 劣势与边界 {#limitations span=6}

- **iOS Safari 长期不支持 MSE 播放 FLV**（移动端浏览器往往要降级回 HLS）。
- 底层仍是 TCP，弱网下可能出现延迟越积越大的问题（需播放器主动追帧或丢帧）。
- 传统 FLV 规范对 H.265 并非原生标准（国内多采用自定义扩展 CodecID，跨生态通用性不如 fMP4/TS）。
