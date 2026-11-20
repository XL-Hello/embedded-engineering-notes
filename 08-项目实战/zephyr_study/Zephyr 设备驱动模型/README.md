# Zephyr 设备驱动模型

这个专题用于理解 Zephyr 如何从硬件描述建立设备实例，以及应用如何通过统一接口读取传感器。以 I2C 温度传感器 TMP112 为例，沿设备节点、绑定、驱动实例、初始化和采样逐步阅读。

## 综合说明

[Zephyr 设备驱动模型：中文实战笔记](<Zephyr 设备驱动模型：中文实战笔记.md>) 共六章，从设备对象和构建链路展开，随后介绍初始化、TMP112 接入、分层设计与故障定位。

## 配图与参考资料

- [设备模型全景图](配图/1-章节总览.png)与 [按故障阶段定位问题](配图/9-按故障阶段定位问题.png)
- [全部配图与章节映射](配图/交付报告.md)
- [设备驱动模型文档](../../zephyr_simple/doc/kernel/drivers/index.rst)与 [Devicetree 文档](../../zephyr_simple/doc/build/dts/index.rst)
- [TMP112 绑定](<../../zephyr_simple/dts/bindings/sensor/ti,tmp112.yaml>)与 [TMP112 驱动实现](../../zephyr_simple/drivers/sensor/ti/tmp112/tmp112.c)
