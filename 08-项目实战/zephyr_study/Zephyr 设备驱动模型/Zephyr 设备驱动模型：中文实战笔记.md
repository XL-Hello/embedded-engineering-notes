# Zephyr 设备驱动模型：中文实战笔记

> 适用人群：熟悉 C、嵌入式 Linux、物联网设备接入，希望理解 Zephyr 驱动架构与复用设计的开发者。  
> 依据：Zephyr 官方 `latest` 的 Device Driver Model、Devicetree HOWTO、Binding Syntax、Device API 和 4.5 迁移说明。  

> **文档主线**：先建立设备模型与构建链路的整体认识，再理解初始化和硬件接入，随后通过 TMP112 温度传感器接入落地，最后讨论项目复用与排错。

---

## 第 1 章 设备模型全景与核心结构

本章先明确设备模型的职责，再拆解设备实例、固定配置、运行状态与接口表之间的关系。

### 1.1 模型全景与职责边界

Zephyr 设备驱动模型：把**设备实例**、**固定配置**、**可变状态**和**统一操作接口**分离。设备通过 Devicetree 描述、由 Kconfig/CMake 选择编译，在启动时按顺序初始化，应用通过 `const struct device *` 调用统一 API。

```text
应用层（采集、控制、业务）
       │ sensor_sample_fetch / gpio_pin_set / uart_tx / ...
       ▼
Zephyr 设备模型：struct device → api 函数表
       │
       ▼
具体驱动（I2C、GPIO、SPI、UART、传感器）
       │
       ▼
硬件控制器与外设

构建期：Board DTS/Overlay + Binding YAML → 宏与节点信息
        Kconfig + CMake → 选择要编译的驱动源码
启动期：驱动初始化 → 就绪检查 → API 调用
```

要记住的六句话：

1. **DTS 描述硬件，Binding 校验解释属性，Kconfig 控制功能，CMake 决定源文件，Driver 实现行为。**
2. `struct device` 表示某个设备实例，不等同于一个动态发现的网络节点。
3. `config` 保存不可变实例参数，`data` 保存实例运行状态，`api` 保存可调用能力。
4. 一份驱动实现可以生成多个设备实例，每个实例各有自己的配置与状态。
5. `DEVICE_DT_GET` 获得设备引用不代表初始化成功，使用前要 `device_is_ready`。
6. Zephyr 的静态设备模型与 Linux 上运行时扫描 TCP/Modbus 设备的设备管理，不是同一层次。

### 1.2 设备实例与核心数据结构

官方文档为了教学，把设备简化为：

```c
struct device {
    const char *name;
    const void *config;
    const void *api;
    void *data;
};
```

**注意：不是当前版本完整源码定义。** 真实结构还含 `state`、`ops`、标志位、可选电源管理/设备依赖等，不应自行重新声明。

以 I2C 温度传感器为例，配置与状态可以抽象为以下结构（仅用于说明职责，不是 TMP112 官方结构的完整定义）：

```c
struct temp_config {
    struct i2c_dt_spec bus;  // 构建时确定的总线与从地址
};

struct temp_data {
    int16_t sample;          // 每个实例独立的最近一次采样缓存
};
```

标准 Sensor 子系统提供 `struct sensor_driver_api`，其中的 `sample_fetch` 与 `channel_get` 分别对应采样和读取缓存后的温度转换。应用使用标准 API，无需自定义温度读取函数表。

| 组成 | 含义 | 典型数据 | 存储倾向 |
| --- | --- | --- | --- |
| `config` | 固定配置 | 寄存器地址、GPIO/I2C 描述、通道数 | ROM/Flash |
| `data` | 运行时状态 | 缓存、互斥锁、计数器 | RAM |
| `api` | 函数指针表 | `read/write/start/stop` | ROM/Flash |
| `init` | 初始化过程 | 配置硬件、初始化锁、检查依赖 | 启动时执行 |

把接口表看作 C 语言的手写多态：不同设备的 `dev->api` 可以指向不同实现，而业务代码保持一致。对于 Zephyr **标准驱动类别**，最新文档要求使用 `DEVICE_API()` 声明 API 实例，并通过对应子系统 API/`DEVICE_API_GET` 完成正确的类别验证。第 4 章直接使用标准 Sensor API，并结合 TMP112 内置驱动说明这一分发过程。

---

## 第 2 章 从硬件描述到驱动实例的构建链路

本章沿 DTS、Binding、Kconfig 与 CMake 梳理构建期职责，并汇总生成和获取设备实例的常用宏。

### 2.1 DTS 节点

```dts
&i2c0 {
    status = "okay";

    temp0: temperature-sensor@48 {
        compatible = "ti,tmp112";
        reg = <0x48>;
        status = "okay";
    };
};
```

`i2c0` 是示意控制器标签，需要换成实际板卡使用的 I2C 控制器并配置对应引脚。`compatible` 匹配 Binding 和驱动；`reg` 是 I2C 的 7 位从地址；`status = "okay"` 表示节点启用。**DTS 声明设备，不会去探测设备是否实际在线。**

### 2.2 Binding YAML

TMP112 已有官方 Binding，应用不需要重复创建。下面仅摘出匹配关系；完整属性以所用 Zephyr 版本的文件为准：

```yaml
compatible: "ti,tmp112"
include: [sensor-device.yaml, i2c-device.yaml]
```

Binding 描述属性约束及设备类别，构建系统据此解释节点。I2C Binding 中的 `reg` 表示地址，驱动可通过 `I2C_DT_SPEC_INST_GET(inst)` 取得包含控制器引用和从地址的实例配置。

### 2.3 Kconfig 与 CMake

Kconfig 决定功能是否启用，CMake 决定对应 C 文件是否编译。如果设备节点已启用，但没有将驱动编进固件，应用里的 `DEVICE_DT_GET` 可能在**链接阶段**出现 `undefined reference to __device_dts_ord_N`。这不是“设备没连上”，而通常是构建配置问题。

### 2.4 典型宏

| 宏 | 职责 |
| --- | --- |
| `DT_DRV_COMPAT` | 驱动对应的 compatible（`ti,tmp112` → `ti_tmp112`） |
| `DT_INST_PROP(inst, ...)` | 获取某个实例的 DTS 配置 |
| `DT_INST_FOREACH_STATUS_OKAY(fn)` | 为所有启用的匹配节点调用实例生成宏 |
| `DEVICE_DT_INST_DEFINE(...)` | 为 compatible 的一个实例定义 device |
| `DEVICE_DT_DEFINE(...)` | 为指定节点定义 device |
| `DEVICE_DEFINE(...)` | 定义不依赖 DTS 节点的 device |
| `DEVICE_DT_GET(node_id)` | 根据节点编译期获取 device 指针 |
| `device_is_ready(dev)` | 判断设备是否初始化就绪 |
| `device_get_binding(name)` | 按名称运行时查找已就绪设备 |

---

## 第 3 章 初始化机制与真实硬件接入

设备实例生成后，还需要完成初始化、依赖检查与硬件访问。本章先说明设备状态，再将配置与接口映射到真实总线。

### 3.1 初始化阶段、优先级与就绪状态

`DEVICE_DT_INST_DEFINE()` 中的初始化阶段与优先级决定何时调用 init：

| 阶段 | 作用 | 能否使用普通内核服务 |
| --- | --- | --- |
| `PRE_KERNEL_1` | 最底层硬件初始化 | 通常不能 |
| `PRE_KERNEL_2` | 后续底层硬件初始化 | 通常不能 |
| `POST_KERNEL` | 常规驱动初始化 | 可以 |

Zephyr 系统初始化框架还包含 `EARLY`、`APPLICATION`、`SMP` 等阶段；不要把系统所有初始化阶段和官方设备模型章节中的三类常用设备阶段混淆。相同阶段内，优先级值**越小越早**。对于 I2C 传感器等有依赖的设备，应确保控制器就绪，在 `init` 中使用 `i2c_is_ready_dt` / `device_is_ready` 检查。**不要把 DTS 书写顺序理解为完整的初始化调度保证。**

三种状态要分清：

- **编译期存在**：DTS 节点和设备实例符号存在。
- **初始化就绪**：`device_is_ready()` 为真。
- **业务在线**：外部设备确实能响应请求，可能需要周期探测与重连管理。

### 3.2 延迟初始化与系统初始化

若不希望设备开机自动初始化，可在节点中使用 `zephyr,deferred-init;` 并由应用在合适时候调用 `device_init(dev)`。但不是所有驱动都支持推迟初始化，当前文档特别提醒网络驱动不支持此方式。

只想执行一次系统初始化、且不需要设备对象时，用 `SYS_INIT` 更合适：

```c
#include <zephyr/init.h>

static int subsystem_setup(void)
{
    // 初始化全局子系统
    return 0;
}

SYS_INIT(subsystem_setup, APPLICATION, 80);
```

不能把 `SYS_INIT()` 和注册可被 `DEVICE_DT_GET()` 获取的设备对象当成同一回事。

### 3.3 I2C、GPIO 与 SPI 接入

以 I2C 传感器为例，驱动实例的固定配置可以包含 `struct i2c_dt_spec`：

```c
#include <zephyr/drivers/i2c.h>

struct temp_config {
    struct i2c_dt_spec bus;
};

#define TEMP_DEFINE(inst)                                    \
    static const struct temp_config cfg_##inst = {          \
        .bus = I2C_DT_SPEC_INST_GET(inst),                  \
    };                                                      \
    /* 定义独立 data，再调用 DEVICE_DT_INST_DEFINE ... */
```

初始化时检查：

```c
static int temp_init(const struct device *dev)
{
    const struct temp_config *cfg = dev->config;
    if (!i2c_is_ready_dt(&cfg->bus)) {
        return -ENODEV;
    }
    return 0;
}
```

读取假设设备的 `0x00` 寄存器两个字节（**只是接口示例，真实寄存器协议按手册实现**）：

```c
uint8_t raw[2];
int rc = i2c_burst_read_dt(&cfg->bus, 0x00, raw, sizeof(raw));
if (rc != 0) {
    return rc;
}
```

同理：GPIO 常用 `gpio_dt_spec`、`GPIO_DT_SPEC_GET`、`gpio_pin_configure_dt`；SPI 可用 `spi_dt_spec`、`SPI_DT_SPEC_GET`、`spi_transceive_dt`。优先使用这些封装后的设备描述，而不是在业务层到处传引脚号和总线编号。真实驱动还要解决 IRQ、线程安全、超时与电源管理。

### 3.4 同步 API 与中断驱动的关系

Zephyr 建议硬件支持中断时尽可能采用中断驱动的内部实现，但 I2C/SPI 等高层 API 通常以**同步、阻塞调用**的形式呈现。完全可以由中断/DMA 推动硬件传输，线程等待完成信号后统一返回。

因此不要得出“Zephyr 驱动全部应该异步”或者“同步 API 就代表死循环轮询”的结论。

---

## 第 4 章 I2C 温度传感器 TMP112 接入实战

本章通过“板级描述 → 内置驱动实例 → Sensor API → 温度输出”完成一次典型设备接入。应用负责采样节奏与错误处理，TMP112 驱动负责寄存器访问和数据转换。先接入一颗传感器，再理解同一驱动如何生成多个实例。

### 4.1 硬件准备与工程目录

准备一块 Zephyr 支持的开发板和 TMP112 模块，确认模块电源范围、逻辑电平及地址接法与开发板匹配。

| TMP112 信号 | 开发板连接 | 检查重点 |
| --- | --- | --- |
| V+、GND | 匹配的电源、公共地 | 以芯片和模块手册为准 |
| SCL、SDA | 所选 I2C 控制器引脚 | 确认引脚复用及上拉电阻，上拉电压与逻辑电平匹配 |
| ADD0 | 按模块手册设置 | 本例假设实际 7 位地址为 `0x48`，不能直接照抄到其他地址配置 |
| ALERT | 本例不接入 | 本例只做周期读取，不演示阈值告警 |

最小应用目录如下。Binding、Kconfig 和驱动源码由 Zephyr 提供，无需复制进应用：

```text
zephyr_tmp112_demo/
├── CMakeLists.txt
├── prj.conf
├── app.overlay
└── src/
    └── main.c
```

### 4.2 板级描述与编译配置

#### 4.2.1 `app.overlay`

```dts
&i2c0 {
    status = "okay";
    clock-frequency = <100000>;

    temp0: temperature-sensor@48 {
        compatible = "ti,tmp112";
        reg = <0x48>;
        status = "okay";
    };
};
```

这里的 `i2c0` 是示意标签。根据板卡原理图和 DTS，替换为实际控制器；若板级尚未配置对应引脚，还需按该 SoC 的 Binding 添加 pinctrl 等配置。节点地址、实际接线和引脚复用必须一致。若板级已经声明同一颗传感器，应修改或引用已有节点，避免重复定义。

`reg = <0x48>` 使用 7 位地址，不是左移后带读写位的 `0x90`。本例保留驱动默认转换设置；不同版本的可选属性应以当前工作区的 `ti,tmp112.yaml` 为准。

#### 4.2.2 `prj.conf`

```conf
CONFIG_I2C=y
CONFIG_SENSOR=y
CONFIG_TMP112=y
```

`CONFIG_SENSOR` 启用 Sensor 子系统，`CONFIG_TMP112` 选择具体驱动。仅开启 I2C 控制器或仅添加 DTS 节点，都不足以完成整条驱动链路。

#### 4.2.3 `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(tmp112_demo)

target_sources(app PRIVATE src/main.c)
```

应用只编译 `main.c`；TMP112 源文件由 Zephyr 自身的 Kconfig/CMake 链路纳入构建。

### 4.3 应用采样与温度输出

`src/main.c` 使用标准 Sensor API。先检查设备就绪，再采样，采样成功后读取环境温度通道；任一步失败都不输出旧缓存作为新温度。

```c
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>

#define TEMP_NODE DT_NODELABEL(temp0)

int main(void)
{
    const struct device *const temp = DEVICE_DT_GET(TEMP_NODE);

    if (!device_is_ready(temp)) {
        printk("TMP112 not ready: %s\n", temp->name);
        return 0;
    }

    /* 等待连续转换模式下的首次测量；具体时序按所用驱动配置确认。 */
    k_sleep(K_SECONDS(1));

    while (1) {
        struct sensor_value value;
        int rc = sensor_sample_fetch(temp);

        if (rc == 0) {
            rc = sensor_channel_get(temp, SENSOR_CHAN_AMBIENT_TEMP, &value);
        }

        if (rc != 0) {
            printk("temperature read failed: %d\n", rc);
        } else {
            /* val1 + val2 / 1000000，单位为摄氏度；同时处理负温度。 */
            int64_t micro_c = (int64_t)value.val1 * 1000000 + value.val2;
            const char *sign = micro_c < 0 ? "-" : "";
            int64_t magnitude = micro_c < 0 ? -micro_c : micro_c;

            printk("temperature: %s%d.%06d C\n", sign,
                   (int)(magnitude / 1000000),
                   (int)(magnitude % 1000000));
        }

        k_sleep(K_SECONDS(1));
    }

    return 0;
}
```

输出格式示例（数值仅为说明，实际随环境变化）：

```text
temperature: 24.500000 C
temperature: 24.562500 C
```

`sample_fetch` 通过驱动读取测量值并更新实例缓存；`channel_get` 将缓存转换成 `sensor_value`，不应把它理解为再次发起总线采样。打印六位小数只表示格式，不代表传感器具有六位小数的测量精度。当前示例由一个线程独占采样；多个线程访问同一设备时，应对整个 fetch/get 序列加锁。

### 4.4 从应用调用追到设备模型

对照当前版本的官方源码阅读，避免把下面的职责说明当成可独立编译的驱动替代品：

| 设备模型组成 | TMP112 中的落点 | 本例中的作用 |
| --- | --- | --- |
| `config` | `tmp112_config` | 保存 I2C 描述及转换配置等固定参数 |
| `data` | `tmp112_data` | 保存该设备最近采样值及驱动运行状态 |
| `api` | `DEVICE_API(sensor, tmp112_driver_api)` | 提供 `sample_fetch`、`channel_get` 等标准回调 |
| `init` | `tmp112_init` 及相关初始化流程 | 检查总线并完成设备初始化 |
| 实例生成 | `DT_INST_FOREACH_STATUS_OKAY(TMP112_INST)` | 遍历启用的匹配节点，分配各自配置与状态 |
| 设备注册 | `SENSOR_DEVICE_DT_INST_DEFINE(...)` | 注册 Sensor 设备并关联初始化、数据和 API 表 |

调用链可概括为：

```text
DEVICE_DT_GET(temp0) → device_is_ready()
       ↓
sensor_sample_fetch() → TMP112 采样回调 → I2C 访问 → dev->data
       ↓
sensor_channel_get() → TMP112 转换回调 → sensor_value → 应用输出
```

如果要接入第二颗同型号传感器，在硬件地址可区分的前提下增加另一节点，例如 `temp1: temperature-sensor@49`、`reg = <0x49>`，应用再获取 `temp1`。两颗设备共享驱动代码与 API 表，各自持有配置和采样缓存；同一总线上不能让两颗设备使用相同地址。

### 4.5 构建、烧录与检查

在已安装对应 Zephyr 工具链的应用目录运行。下面的 `<实际板卡目标>` 必须替换成开发板的完整 target，串口终端参数按板卡 console 配置设置：

```bash
west build -b <实际板卡目标> -p always .
west flash
```

本例需要真实 I2C 外设，不沿用虚拟采集器的 QEMU 运行命令。构建后检查：

```bash
# 确认最终总线、节点地址与引脚配置
cat build/zephyr/zephyr.dts

# 确认 I2C、Sensor、TMP112 及对应控制器驱动已启用
cat build/zephyr/.config

# 检查设备初始化顺序
west build -t initlevels
```

若节点未生成，先检查 overlay 是否被构建采用；若链接出现 `__device_dts_ord_N`，检查驱动是否参与构建；若设备未就绪，检查初始化日志、控制器与供电；若读取返回错误，检查 7 位地址、SDA/SCL、上拉与波形。就绪检查只反映初始化状态，运行中断线仍会导致后续采样失败。

本章依据 [TMP112 官方 Binding](https://github.com/zephyrproject-rtos/zephyr/blob/main/dts/bindings/sensor/ti,tmp112.yaml)、[内置驱动源码](https://github.com/zephyrproject-rtos/zephyr/blob/main/drivers/sensor/ti/tmp112/tmp112.c)及 [Sensor Fetch and Get 文档](https://docs.zephyrproject.org/latest/hardware/peripherals/sensor/fetch_and_get.html)整理；实际项目请固定 Zephyr 版本并对照该版本文件。本次未做编译和实物测试。

---

## 第 5 章 设备模型的项目借鉴与分层设计

本章将前面的机制映射到 NuttX、多通道 RFID 读写器与 Linux 设备网关，明确可以复用的设计方法及其适用边界。

### 5.1 与 NuttX 的关系

| 维度 | Zephyr | NuttX 中常见设计 |
| --- | --- | --- |
| 设备入口 | `struct device *` + 类型化子系统 API | 常见 VFS `/dev/...` + `file_operations`，也有各类专用驱动接口 |
| 板级配置 | 大量使用 Devicetree | 视架构和 BSP，常用 Kconfig、板级初始化等方式 |
| 功能开关 | Kconfig | Kconfig |
| 实例数据 | `config` + `data` | 设备私有上下文、`priv` 等 |
| 调用方式 | 例如 `i2c_transfer`、`sensor_channel_get` | 例如 `open/read/write/ioctl` 或专用接口 |
| Flat Build | 设备模型与构建模式是不同层面的概念 | Flat 是地址空间/构建模式，不代表驱动没有抽象层 |

二者不是谁“更先进”这么简单，而是接口风格、资源约束和设计重点不同。Zephyr 值得你重点学习的是：**把编译期配置、只读配置、可变上下文、接口表、初始化依赖分开。**

### 5.2 与 RFID 四通道读写器的关系

假设一个读写器含四个通道，且通道共用一条通信链路和启停生命周期：

```text
reader（一个逻辑设备 / 一个驱动上下文）
  ├─ channel A
  ├─ channel B
  ├─ channel C
  └─ channel D
```

没有必要因为四个通道，就机械拆成四个 Zephyr `struct device`。更自然的方式是：**一个设备实例，四份通道状态**。只有当通道在接口、资源、生命周期上需要成为真正独立的设备时，再考虑拆分。

### 5.3 与 Linux `devGateway` 的关系

Linux 上通过 TCP 扫描设备、发现读写器、建立连接、重试、热插拔、查询云端与业务上报，这是**应用层设备管理**，不必照搬 Zephyr 静态设备对象注册方式。可直接借鉴的是数据与接口拆分：

```c
struct reader_ops {
    int (*connect)(void *ctx);
    int (*read_channel)(void *ctx, int ch, void *out);
    int (*disconnect)(void *ctx);
};

struct reader_config {
    char ip[64];
    uint16_t port;
    uint8_t channel_count;
};

struct reader_data {
    int socket_fd;
    bool online;
    uint32_t error_count;
};
```

`reader_config`、`reader_data` 和 `reader_ops` 承担不同职责。设备重连和在线状态属于动态生命周期，不能把 `device_is_ready` 简单等同于“当前 Modbus TCP 连接成功”。

### 5.4 不要把驱动层与业务层揉在一起

驱动层：硬件通信、寄存器解析、读写、设备级状态与并发控制。  
设备管理层：设备发现、地址管理、连接重试、设备列表。  
业务层：耳标 EPC 处理、采食异常规则、云平台上报与 ACK 重试。

拆层后，替换一款读写器通常只需替换对应协议实现，而不需要修改采食分析与云端业务。

---

## 第 6 章 工程排错与进阶实践

本章汇总排错入口与实践顺序，便于完成示例后继续接入真实硬件和标准驱动子系统。

### 6.1 按故障阶段排错

| 现象 | 优先排查 |
| --- | --- |
| 编译阶段 DT 宏报错 | compatible、Binding 路径、属性名称、DTS 语法 |
| `__device_dts_ord_N` 链接失败 | 节点是否 `okay`、Kconfig 是否启用、驱动 C 文件是否参与构建、实例是否被定义 |
| `device_is_ready` 为假 | 驱动 init 返回码、依赖总线是否就绪、初始化阶段/优先级 |
| API 调用失败 | API 类别/函数实现、硬件协议、寄存器、地址、超时 |
| 两个实例状态串扰 | 是否错误共享全局变量或静态可变状态，而不是使用各自 `dev->data` |
| 并发读取状态异常 | 锁、中断上下文、同步/异步接口约定 |
| 程序体积增大 | 未用功能 Kconfig 是否关闭，函数表引用是否妨碍链接器移除代码 |
| 设备上线/下线不及时 | 区分 Zephyr 初始化状态和业务在线检测，检查业务扫描与重试策略 |

建议排错时先看：

```bash
cat build/zephyr/zephyr.dts
cat build/zephyr/.config
west build -t initlevels
```

`DEVICE_API()` 是 Zephyr v4.5 开发迁移文档特别强调的一项兼容性变化。做上游或标准类别的 out-of-tree 驱动时，优先复制**同版本官方源码**里的 GPIO、Sensor、I2C 等模板，不要只靠旧博客代码。

### 6.2 建议的实践顺序

1. 完成本文 TMP112 接入，确认 DTS、编译配置与实际接线一致，能够周期输出温度。
2. 断开传感器后观察采样错误，理解初始化就绪与运行时通信状态的区别。
3. 阅读同版本 TMP112 源码，追踪 `config`、`data`、初始化与标准 Sensor API 的对应关系。
4. 增加第二颗地址不同的传感器，验证多实例配置与缓存独立；多个线程访问同一实例时保护 fetch/get 序列。
5. 再研究支持触发器或异步读取的其他 Sensor 驱动，按设备能力与功耗要求扩展采样方案。

### 6.3 核心结论

Zephyr 设备驱动模型的价值不在宏，而在于用固定的设备对象生命周期、可复用的接口、静态配置与独立运行状态，减少硬件差异泄漏到业务层。真正能迁移回你现有 C 项目的，是这套边界划分方法。

### 6.4 官方参考资料

- [Device Driver Model](https://docs.zephyrproject.org/latest/kernel/drivers/index.html)
- [Device Model API](https://docs.zephyrproject.org/latest/doxygen/html/group__device__model.html)
- [Devicetree HOWTO](https://docs.zephyrproject.org/latest/build/dts/howtos.html)
- [Devicetree Binding Syntax](https://docs.zephyrproject.org/latest/build/dts/bindings-syntax.html)
- [Application Development](https://docs.zephyrproject.org/latest/develop/application/index.html)
- [Sensor Fetch and Get](https://docs.zephyrproject.org/latest/hardware/peripherals/sensor/fetch_and_get.html)
- [Zephyr 4.5 Migration Guide](https://docs.zephyrproject.org/latest/releases/migration-guide-4.5.html)
