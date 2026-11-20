# Zephyr 状态机框架 SMF：从状态动作到层次状态机

设备等待命令时收到按键，可以开始工作；设备运行时收到同一个按键，可能需要停止；设备故障时，则应先处理恢复。同一个输入要结合当前状态解释，状态机就是把这些规则集中表达出来的方法。

Zephyr 的 **SMF**（State Machine Framework，状态机框架）用状态表和动作函数组织这些行为，既支持平铺状态机，也支持层次状态机。本文从三个状态的循环开始，逐步说明父子状态、事件驱动和工程接入方法。相关接口见:https://docs.zephyrproject.org/latest/services/smf/index.html


## 第一章、整体认识：SMF 管理什么

### 1.1、从条件分支到状态与动作

普通程序可以通过 `switch` 和状态变量实现状态机。随着状态增多，进入某个状态时做什么、离开时清理什么、哪些状态共享行为，会逐渐散落到不同分支。

SMF 把每个状态组织为三类动作：

| 动作 | 何时执行 | 适合放什么 |
| --- | --- | --- |
| Entry，进入动作 | 进入该状态时 | 初始化该阶段的数据、打开资源、输出状态提示 |
| Run，运行阶段动作 | 应用调用 `smf_run_state()` 时按规则执行 | 检查输入、处理业务、决定是否迁移 |
| Exit，退出动作 | 离开该状态时 | 释放资源、停止该阶段工作、清理临时数据 |

**Entry 不等于每轮初始化，Run 也不是框架自动创建的循环线程**。应用决定什么时候调用状态机，SMF 负责根据状态关系安排动作。

### 1.2、状态机与应用如何分工

| 关注点 | SMF 提供的部分 | 应用需要决定的部分 |
| --- | --- | --- |
| 状态表示 | `struct smf_state`、状态表和动作调用规则 | 业务有哪些状态、迁移条件是什么 |
| 实例数据 | `struct smf_ctx` 上下文 | 输入、计数器、设备数据等私有字段 |
| 运行时机 | `smf_run_state()` 入口 | 周期调用、事件唤醒或其他驱动方式 |
| 层次关系 | 父状态、初始子状态、向父状态传播的机制 | 怎样划分公共行为与具体行为 |
| 输入传递 | 动作函数能够访问用户对象 | 事件位、消息队列、数据采集和线程协调 |

事件并不是 SMF 内置的消息系统。应用准备输入并决定运行时机，SMF 根据状态表执行动作。两者的分工如下。

```mermaid
flowchart TD
    I["按键 / 消息 / 周期触发"] --> A["应用收集输入"]
    A --> R["应用调用 smf_run_state"]
    T["状态表：动作与层次关系"] --> F["SMF 选择并执行动作"]
    R --> F
    F --> B["应用动作：处理数据与决定迁移"]
    B --> C["SMF 上下文：维护当前状态"]
```

图1-1 应用与框架分工：应用负责输入和驱动，SMF 负责按状态关系安排动作。

### 1.3、按需要启用配置

最基本的配置为：

```conf
CONFIG_SMF=y
```

其他能力按需求启用：

| 配置项 | 作用 |
| --- | --- |
| `CONFIG_SMF_ANCESTOR_SUPPORT` | 支持父状态，构建层次状态机 |
| `CONFIG_SMF_INITIAL_TRANSITION` | 进入父状态时支持沿初始迁移进入子状态 |
| `CONFIG_SMF_INSTRUMENTATION` | 启用动作、迁移和错误的观测钩子 |

平铺状态机不需要为形式完整而增加父状态；需要多个状态共用行为时，再引入层次关系。

## 第二章、基本用法：建立并驱动一台状态机

### 2.1、用户对象：上下文必须放在第一个成员

每台状态机都需要一个上下文，应用可以把它与业务数据放在同一个结构体里：

```c
struct app_object {
    struct smf_ctx ctx;  /* 必须是第一个成员 */
    uint32_t count;
};
```

`SMF_CTX(&app)` 用于取得框架上下文。框架还会把用户对象传给动作函数，让动作通过 `void *` 参数访问业务字段。

**`ctx` 必须位于首成员位置，这是框架进行类型转换的前提**。不能为了调整结构体布局，把它移到其他字段后面。

Entry 和 Exit 的返回类型是 `void`；Run 返回 `enum smf_state_result`：

```c
static void state_entry(void *obj);
static enum smf_state_result state_run(void *obj);
static void state_exit(void *obj);
```

Run 返回值描述事件是否继续向父状态传播，与 `smf_run_state()` 返回的终止码不是同一件事。

### 2.2、用状态表连接动作函数

状态通常通过枚举索引，在表中用 `SMF_CREATE_STATE()` 定义：

```c
SMF_CREATE_STATE(entry, run, exit, parent, initial)
```

| 参数 | 含义 |
| --- | --- |
| `entry` | 进入动作，没有时填 `NULL` |
| `run` | Run 动作，没有时填 `NULL` |
| `exit` | 退出动作，没有时填 `NULL` |
| `parent` | 父状态的指针，平铺状态填 `NULL` |
| `initial` | 初始子状态的指针，不使用时填 `NULL` |

`parent` 和 `initial` 指向状态表中的状态对象，写成 `&states[STATE_ID]`。父状态描述“我属于谁”，初始子状态描述“进入我以后，默认继续进入谁”。

### 2.3、平铺状态机：每次运行向前走一步

下面三个状态没有父子关系，初始状态为 S0，每次调用状态机时迁移到下一个状态。

```mermaid
stateDiagram-v2
    direction TB
    [*] --> S0
    S0 --> S1: 运行 S0
    S1 --> S2: 运行 S1
    S2 --> S0: 运行 S2
```

图2-1 平铺状态机：从 S0 开始，每次调用时由当前状态的 Run 发起下一次迁移。

下面代码展示完整的状态表与调用循环；实际工程仍需 Zephyr 应用构建配置，并启用 `CONFIG_SMF`。

```c
#include <zephyr/kernel.h>
#include <zephyr/smf.h>

enum app_state { S0, S1, S2 };
static const struct smf_state states[];

struct app_object {
    struct smf_ctx ctx;
    uint32_t count;
};

static struct app_object app;

static void s0_entry(void *obj)
{
    struct app_object *self = obj;
    self->count++;
}

static enum smf_state_result s0_run(void *obj)
{
    smf_set_state(SMF_CTX(obj), &states[S1]);
    return SMF_EVENT_HANDLED;
}

static enum smf_state_result s1_run(void *obj)
{
    smf_set_state(SMF_CTX(obj), &states[S2]);
    return SMF_EVENT_HANDLED;
}

static enum smf_state_result s2_run(void *obj)
{
    smf_set_state(SMF_CTX(obj), &states[S0]);
    return SMF_EVENT_HANDLED;
}

static const struct smf_state states[] = {
    [S0] = SMF_CREATE_STATE(s0_entry, s0_run, NULL, NULL, NULL),
    [S1] = SMF_CREATE_STATE(NULL, s1_run, NULL, NULL, NULL),
    [S2] = SMF_CREATE_STATE(NULL, s2_run, NULL, NULL, NULL),
};

int main(void)
{
    smf_set_initial(SMF_CTX(&app), &states[S0]);

    while (1) {
        int32_t ret = smf_run_state(SMF_CTX(&app));
        if (ret != 0) {
            /* 根据应用约定处理终止码。 */
            break;
        }
        k_msleep(1000);
    }
    return 0;
}
```

`smf_set_initial()` 建立初始状态并执行相应进入动作。之后，第一次 `smf_run_state()` 执行 S0 的 Run，迁移到 S1；第二次执行 S1 的 Run，再迁移到 S2。

这里的 1 秒间隔来自应用循环中的 `k_msleep()`，不是状态表自带的定时能力。真正业务中应根据输入决定是否迁移，而不是无条件轮转。

### 2.4、终止运行与切换状态是两套控制

`smf_set_state()` 用于状态迁移。运行过程中只应在 Entry 或 Run 中调用；在 Exit 中调用会产生日志警告，并且不会完成该迁移。

需要结束状态机时，调用：

```c
smf_set_terminate(SMF_CTX(obj), 1);
```

终止码由应用定义，必须是非零值。该函数可以从 Entry、Run 或 Exit 调用；当 `smf_run_state()` 返回非零值后，应用应停止继续调用它，并处理返回码。

**`SMF_EVENT_HANDLED` 表示本轮输入已处理，不表示状态机已经终止**。调用循环只根据 `smf_run_state()` 的返回码决定是否停止；必要的设备资源清理仍需应用安排。

```mermaid
flowchart TD
    I["smf_set_initial：设置初始状态并执行进入动作"] --> W["应用等待输入或周期到达"]
    W --> R["调用 smf_run_state"]
    R --> A["执行当前状态的 Run；按需传播或迁移"]
    A --> Q{"smf_run_state 返回非零？"}
    Q -->|否| W
    Q -->|是| E["处理终止码，停止调用"]
    T["动作中调用 smf_set_terminate，设置非零终止码"] -.-> Q
```

图2-2 驱动与终止：Run 的事件处理结果控制传播，框架运行函数的非零返回码控制调用循环退出。

## 第三章、层次状态机：复用公共行为

### 3.1、把共享行为放到父状态

假设 S0 和 S1 都属于“设备已开启”的阶段，进入这一阶段时需要初始化资源，退出时需要释放资源。把它们归入 PARENT，就不必在每个子状态重复编写相同逻辑。

```mermaid
stateDiagram-v2
    direction TB
    [*] --> S0: 初始化到 S0
    state PARENT {
        S0 --> S1: 切换
    }
    S1 --> S2: 离开父状态
    S2 --> S0: 返回父状态
```

图3-1 层次状态机：S0 与 S1 共享 PARENT，S2 位于 PARENT 之外；初始化目标是叶子状态 S0。

启用 `CONFIG_SMF_ANCESTOR_SUPPORT=y` 后，可以将第二章示例的枚举和状态表改为以下关系。这里是替换片段，`parent_entry()`、`parent_exit()` 等动作函数需由应用实现。

```c
enum app_state { PARENT, S0, S1, S2 };
static const struct smf_state states[];

static const struct smf_state states[] = {
    [PARENT] = SMF_CREATE_STATE(parent_entry, NULL, parent_exit,
                                NULL, NULL),
    [S0] = SMF_CREATE_STATE(NULL, s0_run, NULL,
                            &states[PARENT], NULL),
    [S1] = SMF_CREATE_STATE(NULL, s1_run, NULL,
                            &states[PARENT], NULL),
    [S2] = SMF_CREATE_STATE(NULL, s2_run, NULL, NULL, NULL),
};
```

初始状态仍显式指定为叶子状态 S0，而不是直接指定 PARENT。

### 3.2、进入从外到内，退出从内到外

父状态的生命周期覆盖其子状态。在图3-1的结构下，动作顺序可以按下面理解；没有定义的动作会被跳过。

| 操作 | 动作顺序 |
| --- | --- |
| 初始化到 S0 | PARENT Entry → S0 Entry |
| S0 迁移到 S1 | S0 Exit → S1 Entry |
| S1 迁移到 S2 | S1 Exit → PARENT Exit → S2 Entry |
| S2 迁移到 S0 | S2 Exit → PARENT Entry → S0 Entry |

S0 到 S1 时仍然位于 PARENT 内部，因此不会重新进入或退出 PARENT。跨出父状态时先退出子状态，再退出父状态；重新进入时顺序相反。

```mermaid
sequenceDiagram
    participant App as 应用
    participant P as PARENT
    participant A as S0
    participant B as S1
    participant C as S2
    App->>P: 初始化：PARENT Entry
    App->>A: S0 Entry
    Note over P,B: S0 → S1：保留父状态
    App->>A: S0 Exit
    App->>B: S1 Entry
    Note over P,C: S1 → S2：离开父状态
    App->>B: S1 Exit
    App->>P: PARENT Exit
    App->>C: S2 Entry
    Note over P,C: S2 → S0：重新进入父状态
    App->>C: S2 Exit
    App->>P: PARENT Entry
    App->>A: S0 Entry
```

图3-2 父子状态动作顺序：图示为动作均已定义时的调用顺序，未定义的动作会被跳过。

普通迁移不会执行最小公共祖先的 Entry 和 Exit；迁移到自身需要按自迁移规则处理。

### 3.3、子状态怎样把输入交给父状态

层次状态机可以先让具体状态处理输入，再由父状态处理公共输入。Run 返回值决定是否继续传播：

| 子状态 Run 的行为 | 是否继续调用父状态 Run |
| --- | --- |
| 返回 `SMF_EVENT_HANDLED` | 不继续 |
| 返回 `SMF_EVENT_PROPAGATE`，且没有调用 `smf_set_state()` | 可以沿父状态链继续处理 |
| 调用了 `smf_set_state()` | 不继续，即使返回了 `SMF_EVENT_PROPAGATE` |

例如，S0 自己处理“开始”命令，PARENT 统一处理“断开连接”。S0 遇到自己不负责的输入时返回 `SMF_EVENT_PROPAGATE`，使父状态获得处理机会。

```mermaid
flowchart TD
    C["执行子状态 Run"] --> T{"调用了 smf_set_state？"}
    T -->|是| X["不再执行父状态 Run"]
    T -->|否| H{"返回 SMF_EVENT_HANDLED？"}
    H -->|是| X
    H -->|否：继续传播| P{"还有父状态？"}
    P -->|是| R["沿祖先链继续处理"]
    P -->|否| E["结束本轮传播"]
```

图3-3 传播判断：先检查是否已经迁移，再检查事件处理结果；只有满足传播条件才继续向父级处理。

父状态 Run 不是每轮都额外执行一次的公共任务。平铺状态机没有父状态，通常返回 `SMF_EVENT_HANDLED`。

## 第四章、事件驱动：有输入时再运行

### 4.1、按键事件如何进入状态机

周期调用适合定期检查条件；如果状态机主要等待外部输入，可以让线程先阻塞等待事件，再调用 SMF。

```mermaid
stateDiagram-v2
    direction LR
    [*] --> S0
    S0 --> S1: 按键事件
    S1 --> S0: 按键事件
```

图4-1 事件驱动状态机：本轮输入包含按键事件时切换状态，没有该输入时不发起迁移。

```mermaid
sequenceDiagram
    participant IRQ as 按键中断
    participant EV as Zephyr 事件对象
    participant TH as 状态机线程
    participant SM as SMF 动作
    TH->>EV: k_event_wait：等待输入
    IRQ->>EV: k_event_post：设置按键事件位
    EV-->>TH: 等待返回，取得事件位
    TH->>TH: 保存到 button_app.events
    TH->>SM: smf_run_state
    SM->>SM: 检查输入并决定是否迁移
    SM-->>TH: 返回运行结果
```

图4-2 输入处理时序：中断发布事件，线程保存输入并驱动状态机，业务动作在线程上下文执行。

### 4.2、事件对象与动作函数如何配合

下面是事件接入的关键片段，省略 GPIO 的设备树声明、引脚配置和中断注册。实际应用应检查设备就绪状态及配置接口返回值。

```c
#define EVENT_BTN_PRESS BIT(0)

struct button_object {
    struct smf_ctx ctx;
    struct k_event input;
    uint32_t events;
};

static struct button_object button_app;

/* 由已注册的按键回调调用。 */
static void post_button_event(void)
{
    k_event_post(&button_app.input, EVENT_BTN_PRESS);
}

static enum smf_state_result button_s0_run(void *obj)
{
    struct button_object *self = obj;

    if (self->events & EVENT_BTN_PRESS) {
        smf_set_state(SMF_CTX(obj), &button_states[S1]);
    }
    return SMF_EVENT_HANDLED;
}
```

`button_states` 是应用另外定义并提前声明的状态表；S1 的 Run 采用同样方式检查事件，并迁移回 S0。状态表中的 Run 应绑定到对应的按键处理函数。

初始化与循环的组织方式如下：

```c
/* 先初始化事件和状态机，再允许中断生产输入。 */
k_event_init(&button_app.input);
smf_set_initial(SMF_CTX(&button_app), &button_states[S0]);

/* 此后完成 GPIO 回调注册并启用按键中断。 */

while (1) {
    button_app.events = k_event_wait(&button_app.input,
                                     EVENT_BTN_PRESS,
                                     true, K_FOREVER);

    int32_t ret = smf_run_state(SMF_CTX(&button_app));
    if (ret != 0) {
        break;
    }
}
```

事件等待方式沿用按键示例：第三个参数为 `true`，表示等待前重置事件。该方式适合演示“等待下一次输入”，但需要结合业务考虑重置期间的待处理事件。

### 4.3、事件位表达条件，不保存每次按键

事件位适合表示“某种输入已经发生”。同一位被多次设置，不会自然形成多条消息，因此不能据此保证每次快速按键都独立处理。

如果业务需要保留每次输入的次数、顺序或负载，应选择能表达这些要求的队列或其他机制，再由消费线程驱动 SMF。按键消抖也属于应用输入处理，状态图本身不会自动解决机械抖动。

无论采用什么输入机制，都应明确同一状态机实例由谁驱动。将输入收集和状态修改集中到一个执行流程中，可以避免不同上下文同时操作同一个实例。

## 第五章、初始迁移与自迁移：明确层次关系的细节

### 5.1、进入父状态后，默认进入哪个子状态

如果只声明父子关系，父状态并不知道应选择哪个子状态。需要通过父状态作为迁移目标时，应启用初始迁移：

```conf
CONFIG_SMF_ANCESTOR_SUPPORT=y
CONFIG_SMF_INITIAL_TRANSITION=y
```

以下状态表展示 PARENT 默认进入 S0 的关系，动作函数由应用补充：

```c
enum app_state { PARENT, S0, S1 };
static const struct smf_state states[];

static const struct smf_state states[] = {
    [PARENT] = SMF_CREATE_STATE(parent_entry, NULL, parent_exit,
                                NULL, &states[S0]),
    [S0] = SMF_CREATE_STATE(NULL, s0_run, NULL,
                            &states[PARENT], NULL),
    [S1] = SMF_CREATE_STATE(NULL, s1_run, NULL,
                            &states[PARENT], NULL),
};
```

此时通过 `smf_set_initial()` 或 `smf_set_state()` 进入 PARENT，框架可以按配置继续进入 S0。

**没有启用初始迁移，或父状态没有定义初始子状态时，应显式指定叶子状态**。规范的层次状态机应为父状态配置完整的初始迁移，避免执行停留在不完整的父状态层级。

### 5.2、初始迁移与自迁移怎样配合

沿用本章的 PARENT、S0、S1 结构，可以把默认进入路径和父状态自迁移放在同一张示意图中。

```mermaid
stateDiagram-v2
    direction LR
    [*] --> PARENT: 初始化到父状态
    state PARENT {
        [*] --> S0: 默认初始子状态
        S0 --> S1: 业务迁移
    }
    PARENT --> PARENT: 父状态 Run 发起自迁移
```

图5-1 初始迁移与父状态自迁移：进入 PARENT 时默认到达 S0；父状态自迁移退出并重新进入后，按初始迁移选择子状态。

迁移到自身与“保持当前状态、什么都不做”不同。SMF 支持外部自迁移，会按规则退出并重新进入相应状态。如果当前叶子状态是 S1，输入传播到 PARENT，且父状态 Run 发起到 PARENT 自身的迁移，则先退出 S1 和 PARENT，再重新进入 PARENT，并沿初始迁移到 S0。

这张图用于解释本章状态表的执行关系。更复杂的多层父状态行为，可结合官方测试 `tests/lib/smf/src/test_lib_self_transition_smf.c` 分析，重点检查迁移发起状态、目标状态和初始子状态。

### 5.3、SMF 与 UML 规则有哪些差异

SMF 的层次迁移遵循 UML 中最小公共祖先的基本规则，但不能把所有 UML 状态机能力都直接套用到 SMF：

| 规则或能力 | SMF 的处理方式 |
| --- | --- |
| 与迁移关联的动作 | 在源状态的上下文中执行，而不是统一放到退出动作之后执行 |
| 迁移到自身 | 支持外部自迁移 |
| 父状态迁移到其子状态 | 按局部迁移处理，不支持把它表达为外部迁移 |
| Exit 中调用 `smf_set_state()` | 禁止，迁移不会发生 |
| 伪状态 | 仅提供初始伪状态，不直接提供其他伪状态 |
| 终止伪状态 | 可用某状态的 Entry 调用 `smf_set_terminate()` 建模 |
| 正交区域 | 通过分别调用各区域的 `smf_run_state()` 建模 |

需要严格映射 UML 图时，应逐条核对这些差异。UML 状态机规范见 [OMG UML 规范](https://www.omg.org/spec/UML/) 第 14 章；不要因为图形相似就假定执行语义完全相同。

## 第六章、观测与验证：确认状态机按预期运行

### 6.1、当前叶子状态与当前执行状态

层次状态机的当前状态需要区分两种视角：

| 视角 | 含义 | 查询接口 |
| --- | --- | --- |
| 当前叶子状态 | 当前活动层级中最具体的状态 | `smf_get_current_leaf_state()` |
| 当前执行状态 | 此刻正在执行 Entry、Run 或 Exit 的状态 | `smf_get_current_executing_state()` |

例如，活动叶子状态是 S0，但输入传播后正在执行 PARENT 的 Run，此时两种查询表达的对象不同。

```c
const struct smf_state *leaf =
    smf_get_current_leaf_state(SMF_CTX(&app));

const struct smf_state *executing =
    smf_get_current_executing_state(SMF_CTX(&app));
```

如果父状态的初始迁移没有正确配置，却直接把该父状态作为目标，叶子状态查询也可能返回父状态。查询接口不能替应用修复不完整的层次设计。

### 6.2、通过钩子记录动作与迁移

启用 `CONFIG_SMF_INSTRUMENTATION=y` 后，可以通过 `smf_set_hooks()` 注册观测回调：

| 钩子 | 调用时机 | 适合验证的内容 |
| --- | --- | --- |
| `on_action` | 每个 Entry、Run、Exit 动作执行前 | 动作顺序、哪些父子状态参与处理 |
| `on_transition` | 当前状态指针更新后、新状态进入动作执行前 | 迁移源状态与目标状态 |
| `on_error` | 检测到非法操作时 | 空迁移目标、Exit 中请求迁移等错误 |

以下片段展示注册顺序，复用前面的用户对象和状态表：

```c
static void on_action(struct smf_ctx *ctx,
                      const struct smf_state *state,
                      smf_action_type action_type)
{
    /* 记录动作类型与状态。 */
}

static void on_transition(struct smf_ctx *ctx,
                          const struct smf_state *source,
                          const struct smf_state *dest)
{
    /* 记录迁移的源状态和目标状态。 */
}

static const struct smf_hooks hooks = {
    .on_action = on_action,
    .on_transition = on_transition,
};

/* 先设置初始状态，再注册钩子。 */
smf_set_initial(SMF_CTX(&app), &states[S0]);
smf_set_hooks(SMF_CTX(&app), &hooks);
```

未使用的钩子可以为 `NULL`。钩子对象在被框架使用期间应保持有效，示例使用静态对象保存它。

`smf_set_initial()` 会将钩子指针重置为 `NULL`，因此必须在初始化之后注册。初始化期间的 Entry 与注册后的动作观测分为两个阶段。

```mermaid
flowchart TD
    I["smf_set_initial"] --> Z["钩子指针重置为 NULL"]
    Z --> E["执行初始状态及祖先的 Entry"]
    E --> H["smf_set_hooks：安装钩子"]
    H --> R["后续调用 smf_run_state"]
    R --> A["on_action：在已定义动作执行前通知"]
    R --> T["on_transition：状态指针更新后、进入动作前通知"]
    R --> X["on_error：检测到非法操作时通知"]
    E -.-> N["初始化期间的 Entry 不会被这些钩子捕获"]
```

图6-1 钩子观测边界：先初始化、后安装钩子；注册前已执行的初始进入动作不在捕获范围内。

未启用观测配置时，相关观测代码会被编译移除，没有这部分运行时开销。

### 6.3、把验证落到具体行为

接入业务时，优先验证能够观察到的状态行为：

1. 初始化是否到达预期叶子状态，进入动作是否按从外到内的顺序执行。
2. 同一父状态内切换子状态时，是否避免重复执行父状态的 Entry 与 Exit。
3. 输入是否按预期由子状态处理或传播到父状态，迁移后是否停止本轮父级处理。
4. 自迁移是否执行了需要的退出和重新进入流程，初始子状态是否配置完整。
5. 终止码是否被调用循环处理，停止后是否还存在继续调用状态机的路径。
6. 外部输入是否可能被合并、清除或并发修改，事件对象是否在输入生产者启动前完成初始化。

更完整的应用可以继续参考 [SMF 层次状态机示例](https://docs.zephyrproject.org/latest/samples/subsys/smf/hsm_psicc2/README.html) 和 [SMF 计算器示例](https://docs.zephyrproject.org/latest/samples/subsys/smf/smf_calculator/README.html)，结合实际输入、状态和资源生命周期建立自己的状态模型。
