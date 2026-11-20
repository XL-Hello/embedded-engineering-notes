# Zephyr 状态机框架（SMF）

这个专题用于组织设备的待机、运行、故障和恢复流程。先理解一次状态切换的 Entry、Run、Exit 动作，再加入父子状态和事件输入，最后用迁移顺序检查实际行为。

## 综合说明

[Zephyr 状态机框架 SMF：从状态动作到层次状态机](<State Machine Framework.md>) 介绍状态表、运行循环、层次状态机、事件驱动、初始迁移和运行观测。

## 补充说明与参考资料

- [微信版](<补充说明/State Machine Framework-微信版.md>)
- [平铺状态机](配图/02-平铺状态机.png)、[层次状态机](配图/04-层次状态机.png)与 [按键驱动状态切换](配图/07-按键驱动状态切换.png)。[配图目录](配图/)同时保存 PNG 与 Mermaid 源文件。
- [离线官方网页](<参考资料/State Machine Framework — Zephyr Project Documentation.htm>)
- [SMF 文档源码](../../zephyr_simple/doc/services/smf/index.rst)、[API 头文件](../../zephyr_simple/include/zephyr/smf.h)、[实现源码](../../zephyr_simple/lib/smf/smf.c)及 [示例目录](../../zephyr_simple/samples/subsys/smf/)
