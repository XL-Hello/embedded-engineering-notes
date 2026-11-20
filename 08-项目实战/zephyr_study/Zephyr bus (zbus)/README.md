# Zephyr bus（zbus）

这个专题用于设计模块间的消息分发。可以从一个温度采样模块向显示和告警模块发布数据的场景入手，先确定通道和观察者，再沿一次发布检查分发时序、执行上下文和资源开销。

## 综合说明

[Zephyr bus (zbus)：概念、消息分发与使用说明](<Zephyr bus (zbus).md>) 涵盖通道、观察者类型、发布和读取、高级控制、代理通信及配置边界。

## 配图与参考资料

- [zbus 架构图](配图/zbus_overview.svg)与 [观察者类型图](配图/zbus_type_of_observers.svg)
- [发布分发时序图](配图/zbus_publishing_process_example_scenario.svg)与 [封面素材](<配图/00 封面图/>)
- [zbus 文档源码](../../zephyr_simple/doc/services/zbus/index.rst)、[API 头文件](../../zephyr_simple/include/zephyr/zbus/zbus.h)、[实现源码](../../zephyr_simple/subsys/zbus/zbus.c)及 [示例目录](../../zephyr_simple/samples/subsys/zbus/)
