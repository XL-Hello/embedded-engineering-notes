# RTMP {#rtmp}

用一条 TCP 长连接传输媒体与控制消息，主要承担直播上行推流。

@answer span=12 scope="流媒体传输协议"
@meta locale=zh-CN style=clean

## 定位 {#role span=6}

- 最初由 Macromedia/Adobe 为 Flash 设计的基于 TCP 的长连接流媒体协议（默认端口 1935），把音视频拆成小块（Chunk）在单一 TCP 连接上多路复用传输。

## 典型场景 {#use-cases span=6}

- 主播用 OBS、手机 App 或硬件编码器向直播平台/云端媒体服务器**推流（Ingest）**。

## 优势 {#advantages span=6}

- 推流端生态无敌：几乎所有推流软件、硬件编码盒和云直播平台都默认支持。
- 协议状态简单、延迟适中（1~3 秒级别），单条 TCP 连接便于穿透常规网络。
- 社区推出了 **Enhanced RTMP（E-RTMP）** 扩展，补齐了对 H.265/HEVC、AV1、VP9 等现代编码的支持。

## 劣势与边界 {#limitations span=6}

- 播放端 Flash 已彻底淘汰，**不再用于浏览器直连播放**，现阶段几乎只承担“上行推流”角色。
- 基于 TCP，在公网丢包严重时会因重传和拥塞窗口骤降导致画面卡顿、延迟累积。
- 标准规格老旧，原生不支持 ABR，且默认 1935 端口在严格企业网中容易被防火墙拦截。
