# Zephyr 学习路线

从 RTOS 选型入手，依次理解设备接入、模块间消息分发和应用状态管理。已有项目问题时，可以直接进入对应专题。

| 学习目标 | 专题入口 | 学完后可以检查什么 |
| --- | --- | --- |
| 判断 Zephyr 是否适合项目 | [RTOS 基础与选型](<RTOS 基础与选型/README.md>) | 能按资源约束、软件复杂度和维护成本解释选型 |
| 把传感器接入应用 | [Zephyr 设备驱动模型](<Zephyr 设备驱动模型/README.md>) | 能沿 Devicetree、驱动实例和初始化顺序定位故障 |
| 在模块间分发测量值和事件 | [Zephyr bus（zbus）](<Zephyr bus (zbus)/README.md>) | 能为通道选择观察者类型并评估发布路径的开销 |
| 组织设备工作流程和故障恢复 | [状态机框架（SMF）](<State Machine Framework/README.md>) | 能画出状态与迁移，说明事件如何触发动作 |

每个专题的 `README.md` 提供学习目标、主文档和对照资料。配图、补充说明和离线参考放在各自专题下。本地源码和官方文档源码位于 [zephyr_simple](../zephyr_simple/)。
