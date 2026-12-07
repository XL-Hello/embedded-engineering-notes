# MPEG-DASH {#mpeg-dash}

使用 MPD 描述不同码率的 HTTP 媒体分片，由播放器按网络状况选择。

@answer span=12 scope="流媒体传输协议"
@meta locale=zh-CN style=clean

## 定位 {#role span=6}

- ISO/IEC 国际标准（ISO/IEC 23009-1），思路与 HLS 高度一致：HTTP 分片传输 + 索引清单（MPD，XML 格式）+ 原生 ABR，也有低延迟版本 **LL-DASH**（基于 CMAF 分块传输）。

## 典型场景 {#use-cases span=6}

- Netflix、YouTube 等海外大型流媒体平台、Android/智能电视/机顶盒点播、需要多套商业 DRM（Widevine、PlayReady）保护的版权内容。

## 优势 {#advantages span=6}

- 真正开放的国际标准，编码格式完全中立（H.264、H.265、VP9、AV1 通吃）。
- 与 CMAF（通用媒体应用格式，fMP4）结合后，可以做到“一份分片文件同时生成 HLS 的 `.m3u8` 和 DASH 的 `.mpd`”，省掉一半存储和 CDN 缓存成本。

## 劣势与边界 {#limitations span=6}

- **Apple 生态（iOS/Safari）不原生支持 DASH**，因此在实际业务中往往仍需保留 HLS 或采用 CMAF 双清单方案。
