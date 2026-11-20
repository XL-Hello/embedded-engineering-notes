# Zephyr bus (zbus)：概念、消息分发与使用说明

> **文档定位**：基于同目录保存的 Zephyr 官方 zbus 网页，整理软件总线的组成、消息传递语义、调度过程和使用方法，帮助理解模块如何通过通道解耦，以及如何选择合适的观察者。
>
> **版本边界**：本文以本地 HTML 快照为准。该页面标注的生成日期为 2026-11-10，源内容更新日期为 2026-07-09；不将其等同于某个已确认的 Zephyr 稳定版本。API、配置项及默认值应与项目实际使用版本对应。
>
> **图示来源**：全文使用本地网页中的 10 张官方 SVG 原图，保留原图英文标注，在正文中补充中文解释。代码为从原文提炼的用法片段，不是完整工程。

---

## 第一章、先看全局：zbus 解决什么问题

### 1.1、一句话理解 zbus

**zbus 是 Zephyr 中轻量、灵活的软件总线，让线程和回调通过通道进行一对一、一对多或多对多通信。**它结合消息传递与发布/订阅机制，在共享内存上支持同步或异步交互。

模块只需约定通道及消息格式，就能交换数据，无需直接知道另一端的线程、硬件实现或处理函数。发布者向通道写入消息后，由总线通知该通道的观察者。

![zbus 典型应用架构](<./Zephyr bus (zbus)/zbus_images/zbus_overview.svg>)

*图 1-1：业务逻辑通过 zbus 与硬件相关模块交互。模块之间的联系由通道表达。*

例如，业务模块发布“发送数据”，通信模块负责接收并发送。只要通道接口保持一致，通信模块可以从 LoRa 实现换成 Bluetooth 实现，业务模块不必随之修改。

### 1.2、阅读主线与章节地图

| 要解决的问题 | 对应章节 | 需要掌握的内容 |
| --- | --- | --- |
| 总线有哪些组成部分？ | 第二章 | 通道、消息、观察者、观察关系 |
| 发布消息时究竟执行了什么？ | 第三章 | VDED、通道锁、执行顺序与优先级提升 |
| 如何定义和使用通道？ | 第四章 | 定义、发布、读取、通知和跨文件声明 |
| 如何扩展和控制通道？ | 第五章 | 直接访问、元数据、运行时注册和遍历 |
| 如何跨执行域传递消息？ | 第六章 | 实验性代理通信与影子通道 |
| 如何选型并配置资源？ | 第七章 | 交付语义、内存、超时与配置项 |

### 1.3、贯穿案例：采样、聚合与无线发送

![基于传感器的 zbus 应用](<./Zephyr bus (zbus)/zbus_images/zbus_operations.svg>)

*图 1-2：定时触发、传感器采样、数据聚合、无线发送和状态指示通过不同通道连接。*

原文案例的工作链路如下：

1. 定时器向 `Trigger` 通道发布触发事件，传感器线程收到通知；同一通道上的 `Blink` 监听器执行指示动作。
2. 传感器线程完成采集，向 `Sensor data` 通道发布采样结果。
3. 核心线程作为消息订阅者接收采样副本，将数据存入内部采样缓冲区。
4. 缓冲区满后，核心线程聚合数据、生成报文，并向 `Payload` 通道发布。
5. LoRa 线程作为消息订阅者接收报文并发送到云端。
6. 发送完成后，LoRa 线程向 `Transmission done` 通道发布状态，`Blink` 监听器再次执行。

将定时触发改成按键触发，只需替换触发模块；替换无线接口，则调整通信模块。**解耦成立的前提是各模块继续遵守相同的通道接口和消息约定。**

---

## 第二章、基本组成：围绕通道建立通信关系

> **本章要点**：通道保存消息，观察者决定接收和处理方式，观察关系决定谁接收哪个通道的更新。

### 2.1、通道、消息与分发器

![zbus 组成结构](<./Zephyr bus (zbus)/zbus_images/zbus_anatomy.svg>)

*图 2-1：通道包含消息及控制元数据，VDED 负责在发布或通知时向观察者分发。*

| 组成 | 含义 | 使用时需要明确的内容 |
| --- | --- | --- |
| 通道（Channel） | 消息和控制元数据的载体 | 消息类型、初始值、校验器、用户数据和观察者 |
| 消息（Message） | 通道交换的数据，通常为 C 结构体 | 消息大小、字段含义及数据生命周期 |
| 观察者（Observer） | 对通道更新作出响应的对象 | 同步回调、异步回调或独立线程 |
| 观察关系（Observation） | 一个通道与一个观察者之间的关联 | 静态关联、运行时关联，以及是否屏蔽 |
| VDED | Virtual Distributed Event Dispatcher，虚拟分布式事件分发器 | 在发布者上下文中执行的分发逻辑 |

通道持有共享消息存储。普通发布、读取操作围绕“加锁—内存复制—解锁”展开；发布还会在解锁前执行观察者分发。**通道本身不会自动保存所有历史消息。**

### 2.2、四种观察者：决定拿到什么、在哪里处理

![zbus 观察者类型](<./Zephyr bus (zbus)/zbus_images/zbus_type_of_observers.svg>)

*图 2-2：不同观察者通过直接访问、工作队列、通知队列或消息副本接收更新。*

| 类型 | 接收到的内容 | 执行上下文 | 典型用途 |
| --- | --- | --- | --- |
| Listener，同步监听器 | 通道引用，可在回调中直接只读访问消息 | 发布者上下文；发布者也可能是 ISR | 简短、快速、同步处理 |
| Async Listener，异步监听器 | 通道引用与发布消息的副本引用 | 工作队列，默认系统工作队列 | 将处理延后到工作队列执行 |
| Subscriber，普通订阅者 | 通道引用，内部通过消息队列接收通知 | 订阅者自己的线程 | 只关心当前状态，允许中间数据丢失或重复读取 |
| Message Subscriber，消息订阅者 | 消息副本，内部通过 FIFO 接收 | 订阅者自己的线程 | 需要保留发布时的数据，并由线程独立处理 |

普通订阅者接到“某通道发生更新”后，还要调用读取接口获取通道当前值。消息订阅者取得的是此次分发保存的副本，两者语义不同。

例如，发布者先后发布 A、B，普通订阅者在 B 发布后才处理通知：队列中可能有两条通道通知，但两次读取都得到 B。结果既丢失 A，也可能重复处理 B。

**选择观察者时，首先判断业务需要“当前值”还是“每次发布的数据”。**

### 2.3、观察关系与屏蔽

观察关系可以通过 `ZBUS_CHAN_DEFINE()`、`ZBUS_CHAN_ADD_OBS()` 静态建立，也可以在运行时添加。

![观察者与观察关系的屏蔽](<./Zephyr bus (zbus)/zbus_images/zbus_observation_mask.svg>)

*图 2-3：关闭整个观察者与屏蔽某个通道上的观察关系，作用范围不同；橙色关系表示运行时创建的观察关系。*

原图的四种状态分别表示：

- **(a)** 观察者及所有观察关系均启用，可以接收各通道更新。
- **(b)** 整个观察者被禁用，分发器忽略它。
- **(c)** 观察者启用，但通道 C3 的静态观察关系被屏蔽，只停止 C3 的通知。
- **(d)** C3 与 C5 的观察关系被屏蔽，其他已启用关系仍然有效。

VDED 会跳过被禁用的观察者和被屏蔽的观察关系。屏蔽关系适合暂时停用某一类输入，而整体禁用适合暂停该观察者的全部输入。

---

## 第三章、消息分发：一次发布如何完成

> **本章要点**：VDED 在发布者上下文执行；分发顺序、通道锁和线程调度共同决定处理时序。

### 3.1、VDED 的基本执行过程

一次常规发布可以按以下顺序理解：

1. 获取通道锁。
2. 通过 `memcpy()` 将待发布消息复制到通道存储区。
3. 按观察者顺序执行分发：调用同步监听器、安排异步监听器处理、向消息订阅者传递副本、向普通订阅者压入通道引用。
4. 分发结束，释放通道锁。

同步监听器被调用时，通道仍然加锁，可通过 `zbus_chan_const_msg()` 快速取得消息的只读引用，无需再次复制。

VDED 没有独立的固定分发线程。线程发布时，它在线程上下文执行；ISR 发布时，它在 ISR 上下文执行。ISR 中发布尤其需要控制耗时，因为线程调度器不会抢占正在中断上下文中运行的 VDED。

### 3.2、观察者的分发顺序

| 顺序 | 观察者来源 | 内部排列规则 |
| --- | --- | --- |
| 1 | `ZBUS_CHAN_DEFINE()` 中列出的观察者 | 按定义时的排列顺序 |
| 2 | `ZBUS_CHAN_ADD_OBS()` 添加的静态观察者 | 按宏的序列优先级参数排列 |
| 3 | `zbus_chan_add_obs()` 添加的运行时观察者 | 按添加顺序 |

`ZBUS_CHAN_ADD_OBS()` 的序列优先级仅影响后定义静态观察者，不能据此插到通道定义中既有的观察者之前。分发顺序也不能直接等同于各消费线程完成工作的顺序，后者还受调度影响。

### 3.3、发布者优先级较高时

![VDED 示例场景](<./Zephyr bus (zbus)/zbus_images/zbus_publishing_process_example_scenario.svg>)

*图 3-1：T1 发布通道 A；L1、L2 为监听器，MS1、MS2 为消息订阅者，S1 为普通订阅者。*

示例的观察者次序为：

```c
ZBUS_CHAN_DEFINE(a_chan,
                 struct a_msg,
                 NULL,
                 NULL,
                 ZBUS_OBSERVERS(L1, L2, MS1, MS2, S1),
                 ZBUS_MSG_INIT(0));
```

`struct a_msg` 为原文中的示意类型。下图使用 `T1 > MS1 > MS2 > S1` 表示调度优先级由高到低，而不是 Zephyr 优先级数值的大小关系。

![发布者优先级较高时的分发时序](<./Zephyr bus (zbus)/zbus_images/zbus_publishing_process_example.svg>)

*图 3-2：T1 的优先级高于消费线程，VDED 先完成分发，消费线程随后按调度条件运行。*

| 图中阶段 | 中文说明 |
| --- | --- |
| a～c | T1 开始发布，获取通道锁并复制消息 |
| d、e | 顺序调用 L1、L2；监听器可直接只读访问通道消息 |
| f、g | 向 MS1、MS2 分发副本，使其具备运行条件；因优先级低于 T1，暂不抢占 |
| h | 将通道引用加入 S1 的通知队列；读取通道仍受锁约束 |
| i 及之后 | VDED 释放通道锁；消费线程依调度条件继续运行 |
| l～o | S1 读取通道当前消息并完成自己的处理 |

### 3.4、发布者优先级较低时

![发布者优先级较低时的分发时序](<./Zephyr bus (zbus)/zbus_images/zbus_publishing_process_example2.svg>)

*图 3-3：T1 < MS1 < MS2 < S1，消息订阅者可能在 VDED 尚未完成时抢占发布者。*

未进行相应优先级提升时，MS1 收到消息副本后可以抢占 T1，完成处理后 T1 再继续向 MS2 分发；MS2 也可能发生同样行为。

S1 收到的只是通道引用，即使获得 CPU，读取通道仍需等通道锁可用。这说明两点：

- 消息订阅者使用副本，后续处理不必依赖通道锁。
- 普通订阅者的“通知已到达”与“通道已可读”是两个不同条件。

因此，普通订阅者在 `zbus_sub_wait()` 成功后立即使用 `K_NO_WAIT` 读取，可能因 VDED 尚未释放通道锁而失败。

### 3.5、HLP 优先级提升

zbus 使用 Highest Locker Protocol（HLP，最高锁定者协议），根据通道的 Highest Observer Priority（HOP，最高观察者优先级）确定发布者的临时优先级，以减少发布过程中被抢占的次数，降低并稳定总线延迟。

![启用 HLP 后的分发时序](<./Zephyr bus (zbus)/zbus_images/zbus_publishing_process_example_HLP.svg>)

*图 3-4：提升发布者优先级，使 VDED 更集中地完成消息分发。*

本地原文说明该功能默认启用，可通过关闭 `CONFIG_ZBUS_PRIORITY_BOOST` 停用。使用时需要把订阅者与实际消费线程关联：

```c
ZBUS_SUBSCRIBER_DEFINE(s1, 4);

/* 在消费线程中执行。 */
zbus_obs_attach_to_thread(&s1);
```

关联后，观察者采用该线程的优先级；可通过 `zbus_obs_detach_from_thread()` 解除关联。

需要保留以下边界：

- 只有已启用的观察者和观察关系参与 HOP 计算。
- 即使观察者当前没有等待该通道的消息，其优先级仍可参与计算。
- 屏蔽观察关系会影响对应通道的 HOP。
- **运行时观察者不参与 HOP 计算。**
- HLP 的优先级可以在运行中变化；它的收益是减少发布者与观察者之间及中间优先级线程带来的干扰，并不意味着任意业务处理都具有固定完成时间。

---

## 第四章、基本用法：定义、发布、读取与通知

> **本章要点**：先约定消息和观察者，再建立通道。代码片段沿用原文接口，增加必要的返回值处理提示。

### 4.1、定义消息、观察者与通道

启用 `CONFIG_ZBUS=y`，并包含头文件：

```c
#include <zephyr/kernel.h>
#include <zephyr/zbus/zbus.h>

struct acc_msg {
    int x;
    int y;
    int z;
};

static void acc_listener_cb(const struct zbus_channel *chan);

ZBUS_LISTENER_DEFINE(acc_listener, acc_listener_cb);
ZBUS_SUBSCRIBER_DEFINE(acc_subscriber, 4);
ZBUS_MSG_SUBSCRIBER_DEFINE(acc_msg_subscriber);

ZBUS_CHAN_DEFINE(acc_chan,
                 struct acc_msg,
                 NULL,           /* 不使用校验器 */
                 NULL,           /* 不使用用户数据 */
                 ZBUS_OBSERVERS(acc_listener,
                                acc_subscriber,
                                acc_msg_subscriber),
                 ZBUS_MSG_INIT(.x = 0, .y = 0, .z = 0));
```

这里的普通订阅者通知队列深度为 4；消息订阅者的消息缓冲由相应配置决定。使用消息订阅者还需启用 `CONFIG_ZBUS_MSG_SUBSCRIBER` 并配置缓冲资源。

同步监听器访问消息的方式如下：

```c
static void acc_listener_cb(const struct zbus_channel *chan)
{
    const struct acc_msg *acc = zbus_chan_const_msg(chan);

    /* 只读、快速处理 acc->x / acc->y / acc->z。 */
}
```

监听器执行时通道已经加锁，应使用只读消息访问接口，避免对同一通道再次加锁或进行阻塞式读取。

### 4.2、发布消息

```c
struct acc_msg acc = {.x = 1, .y = 1, .z = 1};
int ret = zbus_chan_pub(&acc_chan, &acc, K_SECONDS(1));

if (ret != 0) {
    /* 根据业务要求记录或处理发布失败。 */
}
```

发布时 VDED 会复制消息，所以待发布的结构体可以分配在调用者栈上。这里的复制是结构体的内存复制；若结构体中包含指针，并不因此自动复制指针所指向的数据，相关对象生命周期仍需由应用设计管理。

`K_SECONDS(1)` 为接口指定等待时间。不能把它理解成观察者业务处理完成的确认，也不能据此认为监听器执行时间会被强制截断。

### 4.3、普通订阅者：等待通知后再读取

```c
const struct zbus_channel *chan;
struct acc_msg acc;

int ret = zbus_sub_wait(&acc_subscriber, &chan, K_FOREVER);
if (ret == 0 && chan == &acc_chan) {
    ret = zbus_chan_read(chan, &acc, K_MSEC(500));
    if (ret == 0) {
        /* 处理读取时通道中的当前数据。 */
    }
}
```

线程通常将该逻辑放入循环。直接读取而不等待通知也可以：

```c
struct acc_msg acc;
int ret = zbus_chan_read(&acc_chan, &acc, K_MSEC(500));
```

**读取不是从通道取走一条历史消息，而是复制通道当前保存的值。**等待通知与读取之间可能发生新的发布，因此通知次数不等于不同数据的数量。

### 4.4、消息订阅者：等待并取得消息副本

```c
const struct zbus_channel *chan;
struct acc_msg acc;

int ret = zbus_sub_wait_msg(&acc_msg_subscriber,
                           &chan, &acc, K_FOREVER);
if (ret == 0 && chan == &acc_chan) {
    /* 处理分发时保存的消息副本。 */
}
```

消息订阅者不需要收到通知后再读取通道当前值。若同一个观察者接收多个通道，应确保接收缓冲能容纳所有可能的消息，并按通道正确解释消息类型。

### 4.5、仅通知，不写入新消息

```c
int ret = zbus_chan_notify(&acc_chan, K_NO_WAIT);
```

`zbus_chan_notify()` 强制通知观察者，使用通道中已有的消息，不执行一次新的消息写入。它可用于无需交换新数据的事件通知，也可在直接修改通道消息后触发分发。

### 4.6、消息校验与用户数据

通道可指定校验器，拒绝不符合约定的消息。原文将这种带校验约束的通道称为 hard channel。

```c
struct control_msg {
    int move;
};

static bool control_validator(const void *msg, size_t msg_size)
{
    const struct control_msg *control = msg;

    return msg_size == sizeof(*control) &&
           (control->move == -1 || control->move == 0 ||
            control->move == 1);
}

static int message_count;

ZBUS_CHAN_DEFINE(control_chan,
                 struct control_msg,
                 control_validator,
                 &message_count,
                 ZBUS_OBSERVERS_EMPTY,
                 ZBUS_MSG_INIT(.move = 0));
```

本例只接受 `move` 为 -1、0、1 的消息；校验失败的发布立即返回错误。`user_data` 可承载通道相关元数据，但通过它访问自定义对象本身不自动获得线程安全。

### 4.7、跨文件声明与追加静态观察者

```c
/* 在其他源文件使用这些全局对象前声明。 */
ZBUS_CHAN_DECLARE(acc_chan, control_chan);
ZBUS_OBS_DECLARE(acc_listener, acc_subscriber);

/* 向已有通道追加静态观察关系。 */
ZBUS_CHAN_ADD_OBS(acc_chan, another_listener, 3);
```

`another_listener` 需另行定义。定义与声明应区分：同名声明引用同一全局对象，重复定义同名通道则会引起链接冲突。

---

## 第五章、高级控制：直接访问与运行时扩展

### 5.1、claim / finish：在锁保护下直接操作

`zbus_chan_claim()` 获取通道控制权；持有期间，其他需要该通道锁的操作必须等待或失败。处理完成后应调用 `zbus_chan_finish()` 释放。

```c
int ret = zbus_chan_claim(&acc_chan, K_MSEC(200));
if (ret == 0) {
    struct acc_msg *acc = zbus_chan_msg(&acc_chan);

    acc->x = 1;
    acc->y = 1;
    acc->z = 1;

    zbus_chan_finish(&acc_chan);
    ret = zbus_chan_notify(&acc_chan, K_SECONDS(1));
}
```

这段代码展示“直接修改后再通知”的方法。`finish()` 本身只释放通道，并不通知观察者。

**工程理解**：上述两次操作之间存在解锁间隔，其他发布者可能介入；直接修改也不能据此假定经过了 `zbus_chan_pub()` 的校验路径。因此，应根据并发和校验要求决定是否使用，不能把它当成任意条件下与一次 `pub()` 完全等价的原子操作。

只读访问同样可以使用 `claim()` 配合 `zbus_chan_const_msg()`，但读取应在持锁期间完成，不应在释放后继续依赖内容稳定。

对前节定义的元数据可作如下访问：

```c
if (zbus_chan_claim(&control_chan, K_MSEC(200)) == 0) {
    int *count = zbus_chan_user_data(&control_chan);

    ++(*count);
    zbus_chan_finish(&control_chan);
}
```

所有访问方应遵循相同的同步约定。不要直接修改通道结构体的内部字段；原文明确警告，这会造成总线行为和调度不一致。同步监听器已经处在通道锁保护中，不应照搬此代码再次获取同一通道的锁。

### 5.2、异步监听器：通过工作队列处理副本

异步监听器复用消息订阅者基础设施，在工作队列上下文中处理消息。回调签名与同步监听器不同：

```c
static void async_listener_cb(const struct zbus_channel *chan,
                              const void *message)
{
    if (chan != &acc_chan) {
        return;
    }

    const struct acc_msg *acc = message;
    /* 使用此次发布的副本；需要保留数据时自行复制。 */
}
```

回调中的 `message` 指向消息副本，回调结束后即被释放，不能将该引用留给后续任务使用。

原文说明，默认系统工作队列通常是优先级为 -1 的协作线程，因此在常见配置中，异步监听器可能先于应用的可抢占线程运行。实际顺序仍取决于工作队列及线程配置。把工作移入队列并不意味着可以无限延长处理时间，仍需考虑同队列其他工作。

### 5.3、唯一通道 ID

当外部实体需要按数字标识定位通道时，可以使用 `ZBUS_CHAN_DEFINE_WITH_ID()`：

```c
ZBUS_CHAN_DEFINE_WITH_ID(id_control_chan,
                         0x12345678,
                         struct control_msg,
                         control_validator,
                         &message_count,
                         ZBUS_OBSERVERS_EMPTY,
                         ZBUS_MSG_INIT(.move = 0));

const struct zbus_channel *chan = zbus_chan_from_id(0x12345678);
```

它允许在运行时根据 ID 获取通道引用，而不必在调用处通过名称取得编译期引用。应用应维护 ID 的唯一性。

### 5.4、运行时创建通道

启用 `CONFIG_ZBUS_RUNTIME_CHANNEL_REGISTRATION` 后，可以在运行时创建通道，适合通道数量或配置无法在编译期确定的场景。

基本过程为：

```text
准备 runtime channel、通道数据和消息存储
 ↓
zbus_runtime_channel_init(...)
 ↓
zbus_runtime_channel_register(...)
 ↓
通过 runtime_chan.channel 使用常规通道接口
 ↓
zbus_runtime_channel_unregister(...)
```

**`zbus_runtime_channel`、`zbus_channel_data` 和消息存储必须一直有效，直到注销完成。**若它们是函数局部变量，应在函数返回前完成注销；需要长期使用时，应采用满足生命周期要求的存储方式。

### 5.5、运行时添加与移除观察者

启用 `CONFIG_ZBUS_RUNTIME_OBSERVERS` 后，可以动态建立观察关系：

```c
int ret = zbus_chan_add_obs(&acc_chan, &another_listener, K_NO_WAIT);
/* 按需使用，并检查 ret。 */
ret = zbus_chan_rm_obs(&acc_chan, &another_listener, K_NO_WAIT);
```

观察节点有三种来源：

| 分配方式 | 配置 | 特点 |
| --- | --- | --- |
| 动态分配 | `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_ALLOC_DYNAMIC` | 从堆分配；原文所述默认方式 |
| 静态分配 | `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_ALLOC_STATIC` | 从 memory slab 分配，由节点池大小限定容量 |
| 用户提供 | `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_ALLOC_NONE` | 由应用提供节点 |

静态方式使用 `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_POOL_SIZE` 配置节点数量。使用 `zbus_chan_add_obs_with_node()` 时，一个节点必须先通过 `zbus_chan_rm_obs()` 移除原有关系，才能再次用于其他关系。

### 5.6、遍历通道和观察者

zbus 使用 Iterable Sections 支持遍历已声明的通道与观察者，原文说明遍历按名称字母顺序执行。

| API | 用途 |
| --- | --- |
| `zbus_iterate_over_channels()` | 遍历通道 |
| `zbus_iterate_over_channels_with_user_data()` | 遍历通道，并向回调传入用户数据 |
| `zbus_iterate_over_observers()` | 遍历观察者 |
| `zbus_iterate_over_observers_with_user_data()` | 遍历观察者，并向回调传入用户数据 |

该能力可用于输出通道名称、消息大小、观察者等调试信息。名称信息是否可用，还取决于通道名、观察者名相关配置。不要将这里的遍历顺序与第三章的消息分发顺序混淆。

---

## 第六章、代理通信：跨 CPU 核或设备扩展

> **功能状态**：本地原文将 Proxy Agent Communication 标为实验性，接口可能在没有弃用过渡的情况下变化。

### 6.1、代理、后端与影子通道

![zbus 代理通信](<./Zephyr bus (zbus)/zbus_images/zbus_proxy_agent.svg>)

*图 6-1：代理通过传输后端同步不同执行域的通道数据，在远端形成可观察的镜像。*

| 概念 | 作用 |
| --- | --- |
| Proxy Agent，代理 | 在后台同步不同执行域之间的通道数据 |
| Transport Backend，传输后端 | 提供实际跨域传输能力 |
| Shadow Channel，影子通道 | 远端通道的只读镜像，可在本地读取和观察 |

原文介绍了 IPC 后端，用于同一系统不同 CPU 核之间通信，例如应用核与网络核之间的协作。跨设备是代理机制描述的使用方向，具体可用能力取决于实际后端；不能仅凭启用 zbus 就认为任意设备间通信已经具备。

### 6.2、建立代理并转发本地通道

先启用 `CONFIG_ZBUS_PROXY_AGENT` 和目标后端配置，并在设备树提供对应设备节点。原文 IPC 代理定义如下：

```c
#include <zephyr/zbus/proxy_agent/zbus_proxy_agent.h>
#include <zephyr/zbus/proxy_agent/zbus_proxy_agent_ipc.h>

#define IPC_DEV_NODE DT_NODELABEL(ipc0)

ZBUS_PROXY_AGENT_DEFINE(proxy_agent,
                        ZBUS_PROXY_AGENT_BACKEND_IPC,
                        IPC_DEV_NODE);
```

将本地通道加入代理：

```c
/* struct my_msg 与待发布 msg 由应用定义。 */
ZBUS_CHAN_DEFINE(my_channel, struct my_msg, NULL, NULL,
                 ZBUS_OBSERVERS_EMPTY, ZBUS_MSG_INIT(0));
ZBUS_PROXY_ADD_CHAN(proxy_agent, my_channel);

/* 在应用函数内发布。 */
zbus_chan_pub(&my_channel, &msg, K_MSEC(100));
```

此后，该通道发布的消息由代理转发至远端执行域。

### 6.3、在接收端建立影子通道

```c
ZBUS_SHADOW_CHAN_DEFINE(my_channel_shadow, struct my_msg,
                        proxy_agent, NULL, ZBUS_OBSERVERS_EMPTY,
                        ZBUS_MSG_INIT(0));
```

影子通道可像普通通道一样被读取或添加监听器，但作为镜像是只读的。完整的跨核配置、设备树和两端工程应结合原文的 `zbus Proxy agent - IPC` 示例使用。

---

## 第七章、适用边界与资源配置

> **本章要点**：能收到通知、能保留消息副本、业务处理已完成，是不同层次的保证。资源和调度必须与业务负载相匹配。

### 7.1、消息交付的保证与限制

原文指出，监听器、消息订阅者和异步监听器具有消息交付能力，而普通订阅者只收到通道通知，其消息读取由应用实现，无法保证每次发布的数据都被读取。

同时，原文专门强调消息订阅者和异步监听器使用 `net_buf` 交换数据，缓冲池与堆大小是正常分发及交付保证的前提。因此，应将这一能力理解为满足资源与调用条件时的分发语义，不能推广为“内存不足也永不失败”或“下游业务一定已完成”。

| 需求 | 更合适的选择 | 需要注意 |
| --- | --- | --- |
| 快速同步处理每次更新 | Listener | 占用发布者时间，应尽量短 |
| 每次更新交由工作队列处理 | Async Listener | 副本生命周期、缓冲容量和工作队列负载 |
| 获取当前状态，容许遗漏中间变化 | Subscriber | 可能丢失中间值，也可能重复读取最新值 |
| 独立线程处理发布时的数据 | Message Subscriber | 为消息积压配置足够缓冲，并检查接口返回值 |
| 高频、连续字节流传输 | 优先评估 Pipe 或消息队列 | 用 zbus 传流可能增加通信延迟 |

若需要“所有订阅者均确认消费”的机制，可参考原文列出的 `Confirmed channel` 示例；普通发布成功本身不代表建立了业务确认协议。

### 7.2、超时、ISR 与回调约束

- ISR 中使用发布、读取、通知及获取通道锁等带超时操作时，只能使用 `K_NO_WAIT`。
- `K_NO_WAIT` 表示不等待，并不意味着操作必然成功；通道忙或资源不足仍需处理返回值。
- 普通订阅者接到通知后，VDED 可能仍持有通道锁；读取超时应结合调度和锁占用时间选择。
- 同步监听器应按类似 ISR 的要求控制耗时，耗时任务可考虑移到异步监听器或独立线程。
- 为消费端保留足够 CPU 时间，并合理设置消费者优先级，避免持续积压。

### 7.3、核心配置项

以下配置来自本地网页，按用途重新归组，不代替具体版本的 Kconfig 依赖说明。

| 配置项 | 作用 |
| --- | --- |
| `CONFIG_ZBUS` | 启用 zbus |
| `CONFIG_ZBUS_PRIORITY_BOOST` | 启用 HLP 优先级提升 |
| `CONFIG_ZBUS_CHANNELS_SYS_INIT_PRIORITY` | 设置组织通道观察关系的系统初始化优先级 |
| `CONFIG_ZBUS_CHANNEL_NAME` | 在元数据中保留通道名称 |
| `CONFIG_ZBUS_OBSERVER_NAME` | 在元数据中保留观察者名称 |
| `CONFIG_ZBUS_PREFER_DYNAMIC_ALLOCATION` | 优先使用动态内部分配策略 |
| `CONFIG_ZBUS_MSG_SUBSCRIBER` | 启用消息订阅者 |
| `CONFIG_ZBUS_ASYNC_LISTENER` | 启用异步监听器 |
| `CONFIG_ZBUS_RUNTIME_CHANNEL_REGISTRATION` | 启用运行时通道注册 |
| `CONFIG_ZBUS_RUNTIME_OBSERVERS` | 启用运行时观察者注册 |

### 7.4、消息缓冲与运行时节点配置

| 配置项 | 作用 |
| --- | --- |
| `CONFIG_ZBUS_MSG_SUBSCRIBER_BUF_ALLOC_DYNAMIC` | 使用堆动态分配消息缓冲 |
| `CONFIG_ZBUS_MSG_SUBSCRIBER_BUF_ALLOC_STATIC` | 使用静态消息缓冲分配方式 |
| `CONFIG_ZBUS_MSG_SUBSCRIBER_NET_BUF_POOL_SIZE` | 可同时使用的消息缓冲数量 |
| `CONFIG_ZBUS_MSG_SUBSCRIBER_NET_BUF_STATIC_DATA_SIZE` | 静态消息缓冲可承载的最大消息大小 |
| `CONFIG_HEAP_MEM_POOL_ADD_SIZE_ZBUS` | 为 zbus 整体使用增加的堆空间，包括消息缓冲分配 |
| `CONFIG_ZBUS_MSG_SUBSCRIBER_NET_BUF_POOL_ISOLATION` | 启用专用消息缓冲池隔离能力 |
| `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_ALLOC_DYNAMIC` | 从堆分配运行时观察节点 |
| `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_ALLOC_STATIC` | 从 memory slab 分配运行时观察节点 |
| `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_ALLOC_NONE` | 使用应用提供的运行时观察节点 |
| `CONFIG_ZBUS_RUNTIME_OBSERVERS_NODE_POOL_SIZE` | 静态运行时观察节点池容量 |

启用缓冲池隔离后，还需调用 `zbus_chan_set_msg_sub_pool()`，通道才会切换至指定专用池。

原网页在配置列表中将 `BUF_ALLOC_STATIC` 描述为使用“stack”，本文按该选项的静态缓冲分配含义概括，避免将其误解为可以借用某次函数调用的局部栈存储。具体内存组织以项目版本实现为准。

### 7.5、代理通信配置

| 配置项 | 作用 |
| --- | --- |
| `CONFIG_ZBUS_PROXY_AGENT` | 启用代理通信 |
| `CONFIG_ZBUS_PROXY_AGENT_IPC` | 启用 IPC 传输后端 |
| `CONFIG_ZBUS_PROXY_AGENT_LOG_LEVEL` | 代理日志级别 |
| `CONFIG_ZBUS_PROXY_AGENT_IPC_LOG_LEVEL` | IPC 后端日志级别 |
| `CONFIG_ZBUS_PROXY_AGENT_MAX_MESSAGE_SIZE` | 代理通道最大消息大小 |
| `CONFIG_ZBUS_PROXY_AGENT_MAX_CHANNEL_NAME_SIZE` | 代理通信最大通道名称长度 |
| `CONFIG_ZBUS_PROXY_AGENT_INIT_PRIORITY` | 代理初始化优先级 |
| `CONFIG_ZBUS_PROXY_AGENT_WORK_QUEUE_STACK_SIZE` | 接收工作队列线程栈大小 |
| `CONFIG_ZBUS_PROXY_AGENT_WORK_QUEUE_PRIORITY` | 接收工作队列线程优先级 |
| `CONFIG_ZBUS_PROXY_AGENT_RX_QUEUE_DEPTH` | 接收远端消息的队列深度 |

### 7.6、按问题查找官方示例

| 示例 | 主要用途 |
| --- | --- |
| zbus Hello World | 入门，理解线程通过 zbus 交互 |
| Work queue | 不同观察者与工作队列处理方式 |
| Message subscriber | 消息副本接收与缓冲池使用 |
| zbus Async Listeners | 异步监听器及缓冲池隔离 |
| Dynamic channel | 使用动态分配的数据进行通道交换 |
| UART bridge | 将通道事件转发至串口主机 |
| Remote mock sample | 在主机端模拟总线的远程收发 |
| zbus Priority Boost | 优先级反转场景与优先级提升 |
| Runtime observer registration | 运行时建立和移除观察关系 |
| Confirmed channel | 使用订阅者构建确认式通道 |
| Benchmarking | 不同参数组合下的性能测量 |
| zbus Proxy agent - IPC | IPC 代理的跨执行域通信 |

其中 `Dynamic channel` 示例讨论动态分配数据的使用，不应仅凭名称就与“运行时通道注册”视为同一功能。

---

## 第八章、来源与图示索引

### 8.1、内容依据

本文以 本地保存的 Zephyr zbus 官方网页快照（该快照文件未随笔记保存） 为整理依据，对原文概念、使用方法、限制和配置进行了中文归纳，未展开翻译独立链接中的完整 API 参考和示例工程。

原网页在线地址：[Zephyr bus (zbus) — Zephyr Project Documentation](https://docs.zephyrproject.org/latest/services/zbus/index.html)。该链接的 `latest` 内容会随项目更新，仓库内可参照 [Zephyr zbus 文档源码](../zephyr_simple/doc/services/zbus/index.rst)。本文标为“工程理解”的说明用于明确使用边界，不表示原文给出了额外的原子性、业务确认或跨域可靠性保证。

### 8.2、原图保存位置

所有技术原图从网页配套资源目录复制到同级 `zbus_images/` 目录，文件内容保持不变，Markdown 使用相对路径引用，离线阅读不依赖在线图片服务。

| 图号 | 原图文件 | 说明 |
| --- | --- | --- |
| 图 1-1 | `zbus_overview.svg` | 应用架构 |
| 图 1-2 | `zbus_operations.svg` | 传感器应用流程 |
| 图 2-1 | `zbus_anatomy.svg` | 总线组成 |
| 图 2-2 | `zbus_type_of_observers.svg` | 观察者类型 |
| 图 2-3 | `zbus_observation_mask.svg` | 观察关系屏蔽 |
| 图 3-1 | `zbus_publishing_process_example_scenario.svg` | 发布示例场景 |
| 图 3-2 | `zbus_publishing_process_example.svg` | 发布者优先级较高的时序 |
| 图 3-3 | `zbus_publishing_process_example2.svg` | 发布者优先级较低的时序 |
| 图 3-4 | `zbus_publishing_process_example_HLP.svg` | HLP 时序 |
| 图 6-1 | `zbus_proxy_agent.svg` | 代理通信 |
