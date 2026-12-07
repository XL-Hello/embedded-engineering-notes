# 小狼毫 + 雾凇拼音：为什么值得换一个属于自己的中文输入法？

每天打开电脑，输入法可能是使用频率最高、却最容易被忽略的软件。聊天、搜索、写文档、写代码，几乎都绕不开它。

如果你希望输入法不依赖云端联想、没有商业广告，又能自己决定词库、快捷键和候选窗口的样式，那么 **小狼毫（Weasel）+ 雾凇拼音（rime-ice）** 是一套值得尝试的 Windows 方案。

![雾凇拼音演示图，展示拼音纠错、中英混输、日期和 Emoji 候选](./rime-ice-demo.png)

*雾凇拼音输入效果。图中可以看到拼音纠错、中英混输、日期和 Emoji 候选。[来源：雾凇拼音作者 Dvel 的项目介绍](https://dvel.me/posts/rime-ice/)*

这篇文章会告诉你：
- Rime、小狼毫和雾凇拼音究竟是什么
- 为什么值得从传统输入法切换过来
- 如何从零安装并完成基本配置
- 怎么优化候选词、专业词库和程序员的输入体验
- 遇到部署失败、找不到输入方案时怎么处理

> 如果 Rime 是发动机，小狼毫就是 Windows 上的驾驶舱，雾凇拼音则决定了这辆车怎么开、走哪条路。

## 1. 一个生活类比：买整车和自己选配置的区别

**传统输入法的方式：**
- 安装一个软件，就获得完整的输入体验。
- 词库、候选排序、界面和更新方式主要由厂商决定。
- 不需要学习配置，但可以调整的范围取决于厂商提供的功能。

**Rime 的方式：**
- 输入引擎和操作系统前端分离。
- 拼音规则、词库、快捷键可以独立配置。
- 可以保留个人词库，在不同 Rime 前端之间迁移部分配置。

**简单说：传统输入法是一个成品，Rime 是一个可以自己组装的输入法平台。** 雾凇拼音帮你完成了大部分组装工作，不必从零编写输入方案。

## 2. 三个组件分别做什么？

```text
Windows 应用程序
    ↑↓
小狼毫 Weasel（Windows 前端）
    ↑↓
Rime / librime（输入引擎）
    ↑↓
雾凇拼音 rime-ice（输入方案、词库、扩展规则）
```

| 组件 | 负责什么 | 是否需要单独安装 |
|---|---|---|
| **Rime** | 解析输入编码、查词、组句、候选排序 | 不需要，小狼毫已经集成引擎 |
| **小狼毫 Weasel** | Windows 输入法集成、候选窗口、界面 | 需要 |
| **雾凇拼音 rime-ice** | 全拼、双拼、中文词库、混合输入及扩展功能 | 需要导入配置 |

雾凇拼音不是一个独立的 EXE 程序，而是一套运行在 Rime 引擎上的输入方案。

## 3. 为什么推荐这套组合？

| 特点 | 实际价值 |
|---|---|
| **开源** | 核心引擎、前端和方案均可查看源码 |
| **本地输入** | 基础查词和组句无需依赖云端服务 |
| **简体中文词库** | 雾凇拼音提供持续维护的中文词汇 |
| **个人词频** | 可以逐渐适应用户的输入习惯 |
| **高度可定制** | 候选数量、快捷键、字体、配色均可调整 |
| **中英混合输入** | 支持方案内的英文候选及中英混合词汇 |

![小狼毫界面风格设定窗口，左侧为配色列表，右侧为候选窗口预览](./weasel-color-settings.png)

*小狼毫的配色设置，选中一种风格后即可预览候选窗口。[来源：小狼毫官方 Wiki《定制小狼毫配色》](https://github.com/rime/weasel/wiki/%E5%AE%9A%E5%88%B6%E5%B0%8F%E7%8B%BC%E6%AF%AB%E9%85%8D%E8%89%B2#%E9%A2%84%E8%A7%88%E9%85%8D%E8%89%B2)*

当然，它并不是所有方面都更强。

| 对比项 | 微软拼音 | 搜狗拼音等商业输入法 | 小狼毫 + 雾凇拼音 |
|---|---|---|---|
| 安装成本 | 系统自带 | 较低 | 需要导入方案 |
| 云端联想 | 视设置而定 | 通常较丰富 | 基础方案以本地输入为主 |
| 自定义能力 | 有限 | 以产品功能为准 | 较强 |
| 初期输入习惯 | 比较容易适应 | 比较容易适应 | 需要积累词频 |
| 配置维护 | 较少 | 较少 | 需要了解少量 YAML |

**建议：** 如果你喜欢简洁、本地化、可控的软件，这套组合很合适；如果你高度依赖云端预测、语音输入或厂商的生态功能，则不一定需要换掉现有输入法。

## 4. 安装教程：从零开始只需要五步

### 📍 第一步：安装小狼毫

下载地址：https://github.com/rime/weasel/releases

1. 选择适合自己系统的稳定版安装程序，不建议新手使用 Nightly 构建。
2. 双击安装，按提示完成设置。
3. 使用 `Win + Space` 切换到小狼毫。

暂时保留微软拼音作为备用，等新输入法使用稳定后再决定是否移除。

### 📍 第二步：下载雾凇拼音

- 雾凇拼音项目主页：https://github.com/iDvel/rime-ice
- 雾凇拼音 Releases：https://github.com/iDvel/rime-ice/releases

从发布页选择完整配置包（通常为 `full.zip`），不要误选只有部分词库的更新包。解压到临时目录。

### 📍 第三步：导入配置

右键小狼毫托盘图标，打开「用户文件夹」。默认目录是：

```text
%APPDATA%\Rime
```

先备份现有目录，再将完整配置包中的内容复制进去。同名官方配置可以更新，但不要盲目覆盖个人 `.custom.yaml` 文件、短语和用户词库。

正确结构如下：

```text
Rime/
├── default.yaml
├── rime_ice.schema.yaml
├── rime_ice.dict.yaml
├── weasel.yaml
├── custom_phrase.txt
├── cn_dicts/
├── en_dicts/
├── lua/
└── opencc/
```

注意：不要把整个 `full` 文件夹直接套在 Rime 目录里面。`rime_ice.schema.yaml` 应当直接位于用户目录根目录。

### 📍 第四步：重新部署

```text
右键小狼毫托盘图标
  ↓
重新部署
  ↓
编译输入方案及词库
  ↓
生成 build/ 目录
```

首次部署可能较慢，出现「维护中」属于正常的部署状态，但长期无法恢复则需要排查日志。

### 📍 第五步：选择雾凇拼音

在小狼毫输入状态下按 `F4`，选择「雾凇拼音」，并确认使用简体模式。

输入 `zhongguo`，检查是否正常出现中文候选词。

## 5. 为什么 F4 里找不到雾凇拼音？

一种常见原因是旧的全局自定义配置仍然指定原来的方案列表。

打开 PowerShell：

```powershell
cd "$env:APPDATA\Rime"
Test-Path .\rime_ice.schema.yaml
notepad .\default.custom.yaml
```

如果只打算使用雾凇全拼，将以下设置合并到原有文件的 `patch` 下：

```yaml
patch:
  schema_list:
    - schema: rime_ice
```

如果文件已存在其他设置，请保留它们，不要重复定义 `patch:`。保存为 UTF-8 后重新部署。

```text
默认配置 default.yaml
  ↓ 合并补丁
自定义配置 default.custom.yaml
  ↓ 重新部署
build/default.yaml
  ↓
F4 方案列表
```

**核心知识：** `.custom.yaml` 就像配置补丁，只修改自己关心的项目，不必复制或维护整份官方配置。

## 6. 日常使用：中英文怎么切换？

| 快捷键 | 功能 |
|---|---|
| `Shift_L`（左 Shift） | 中英文切换（雾凇默认设置） |
| `Win + Space` | 切换 Windows 输入法 |
| `F4` | 输入方案及模式选单 |
| `Space` | 选择当前高亮候选词 |
| `1` ~ `9` | 选择对应编号候选词（取决于候选数量） |
| `Esc` | 取消未提交的输入 |
| `Enter` | 提交原始输入编码（通常为拼音字母） |

使用雾凇拼音时，不必每次输入英文都切换到微软拼音。直接按左 Shift 即可。

## 7. 候选词太少？先分清楚两个问题

![小狼毫横排候选窗口，五个候选词从左至右编号排列](./weasel-horizontal-candidates.png)

*小狼毫的横排候选窗口示例，第一项高亮显示。[来源：小狼毫官方 Wiki《Weasel 定制化》](https://github.com/rime/weasel/wiki/Weasel-%E5%AE%9A%E5%88%B6%E5%8C%96/5ab7fe693e5673f6a17791487a554c9424ddb0e6#%E7%AA%97%E5%8F%A3)*

**问题 A：每页显示的候选词太少。** 这是显示数量的问题。

**问题 B：输入完整拼音后找不到想要的词。** 这是词库覆盖或排序的问题。

增加每页数量并不会让词库凭空变大。

### 🎯 优化1：每页显示 9 个候选词

在 `default.custom.yaml` 中合并以下配置：

```yaml
patch:
  schema_list:
    - schema: rime_ice
  menu/page_size: 9
```

保存后重新部署。

### 🎯 优化2：词频学习和自动组句

新建 `rime_ice.custom.yaml`（默认没有这个文件是正常的）。

```powershell
cd "$env:APPDATA\Rime"
notepad .\rime_ice.custom.yaml
```

可显式配置：

```yaml
patch:
  translator/enable_user_dict: true
  translator/enable_completion: true
  translator/enable_sentence: true
  translator/enable_word_completion: true
```

这些开关中有些原本就已启用；设置为 true 不意味着会立即增加词汇覆盖。建议先保留官方默认行为，只有确实需要改变时才添加补丁。不同版本的引擎及方案可能存在行为差异。

## 8. 专业词汇不够？给输入法增加自己的词库

雾凇拼音已经提供基础及扩展词库，位于 `cn_dicts/`。普通用户先使用默认词库即可。

### 方式1：添加个人快捷短语（最简单）

打开 `custom_phrase.txt`，保留原有内容，在末尾追加：

```text
嵌入式软件开发	qrs	100
设备网关	sbwg	100
边缘计算	byjs	100
物联网平台	wlwpt	100
应用层架构	yycjg	100
```

每行使用 Tab 分隔：短语、编码、权重。保存为 UTF-8 后重新部署。

例如输入 `sbwg`，便可将「设备网关」作为快捷候选词。这里的编码是自定义缩写，不是标准全拼编码。

### 方式2：导入专业领域词库

- 深蓝词库转换工具（转换其他输入法的词库格式）：https://github.com/studyzy/imewlconverter
- 搜狗细胞词库（查找计算机、电子信息等领域词汇）：https://pinyin.sogou.com/dict/

转换成 Rime 字典后，检查编码和权重，按 `rime_ice.dict.yaml` 的 `import_tables` 结构引入自己的词库。升级时注意保留自建词库并恢复引用关系。

**建议：** 词库不是越大越好。低质量词条可能挤占正常候选的位置。优先导入自己确实使用的专业术语。

## 9. 程序员最实用的配置：打开 IDE 默认英文

想象你刚切换到 VSCode，输入 `printf`，结果出现了一排中文候选词。

小狼毫支持根据应用设置初始输入模式。在 `weasel.custom.yaml` 的 `patch` 中合并：

```yaml
patch:
  app_options/Code.exe/ascii_mode: true
  app_options/WindowsTerminal.exe/ascii_mode: true
  app_options/powershell.exe/ascii_mode: true
  app_options/pwsh.exe/ascii_mode: true
  app_options/cmd.exe/ascii_mode: true
```

重新部署后，这些应用可以在初始化输入会话时默认使用英文。需要写中文注释时仍可以用左 Shift 切换。实际焦点切换行为还会受到小狼毫的状态记忆及应用进程名影响。

## 10. 不只是打字：雾凇拼音还有哪些功能？

| 功能 | 示例 |
|---|---|
| 快速日期 | 输入 `rq` |
| 当前时间 | 输入 `sj` |
| 星期 | 输入 `xq` |
| 时间戳 | 输入 `ts` |
| 英文候选 | 中文模式下输入部分英文单词 |
| 简繁切换 | 通过 F4 方案选单调整 |
| Emoji | 通过方案选单开启或关闭 |

这些是官方全拼方案提供的功能或默认触发示例，自定义方案及旧版本可能不同。

## 11. 一张表读懂配置文件

| 文件 | 作用 | 维护建议 |
|---|---|---|
| `default.yaml` | 官方全局默认配置 | 不直接修改 |
| `default.custom.yaml` | 全局快捷键、方案列表、候选数量 | 自定义 |
| `rime_ice.schema.yaml` | 官方全拼方案 | 不直接修改 |
| `rime_ice.custom.yaml` | 全拼专属配置补丁 | 按需创建 |
| `weasel.yaml` | 官方 Windows 前端配置 | 不直接修改 |
| `weasel.custom.yaml` | 界面、主题、应用选项 | 自定义 |
| `custom_phrase.txt` | 快捷短语 | 按需追加 |
| `rime_ice.dict.yaml` | 中文词库入口 | 扩展词库时调整 |
| `rime_ice.userdb/` | 用户词频及词库数据 | 定期备份，不手动修改 |
| `build/` | 部署生成的编译产物 | 不直接修改 |

```text
官方配置              个人配置
default.yaml         default.custom.yaml
rime_ice.schema.yaml rime_ice.custom.yaml
weasel.yaml          weasel.custom.yaml
          \           /
             重新部署
                 ↓
               build/
```

**核心原则：原始配置和个人配置分离。**

## 12. 常见问题及排查方法

| 现象 | 优先排查 |
|---|---|
| 一直显示「维护中」 | 查看部署进程及日志，确认是否仍在编译 |
| F4 没有雾凇拼音 | 检查源文件、方案列表和部署结果 |
| 输出繁体中文 | F4 中选择简体模式 |
| 候选数量没有变化 | 检查 YAML 缩进、重复 patch 和方案级覆盖 |
| 找不到 `.custom.yaml` | 手动创建，文件名不能带隐藏的 `.txt` 后缀 |
| 专业词汇排序不理想 | 学习词频、添加短语或导入专项词库 |

### 使用 PowerShell 验证部署结果

```powershell
cd "$env:APPDATA\Rime"
Test-Path .\rime_ice.schema.yaml
Test-Path .\build\rime_ice.schema.yaml
Select-String -Path .\build\default.yaml `
  -Pattern "schema_list:" -Context 0,8
Select-String -Path .\build\rime_ice.schema.yaml `
  -Pattern "page_size|enable_user_dict|enable_word_completion"
```

如果源文件存在，但编译文件不存在，先检查部署日志；如果编译后的方案列表没有 `rime_ice`，重点排查 `default.custom.yaml`。

**友情提示：** 如果确认部署失败且部署进程已经退出，可以在备份后清理 `build/` 并重新部署。不要删除 `rime_ice.userdb/`，否则可能丢失个人词频数据。

## 13. 后续如何升级和迁移？

```text
备份 Rime 用户目录
  ↓
下载新版官方配置
  ↓
更新官方文件（留意版本变更说明）
  ↓
保留个人补丁、短语、自建词库和用户数据
  ↓
重新部署并验证
```

迁移到另一台 Windows 电脑时，可在安装兼容版本的小狼毫后恢复配置。复制用户数据库前应退出输入法服务，避免数据库正在写入；也可以使用 Rime 的用户资料同步机制迁移个人数据。

---

## 💡 最后的重要结论

小狼毫 + 雾凇拼音的价值，不在于它一定比所有商业输入法打字更快，而在于你可以把输入法变成一个可维护、可迁移、可定制的工具。

**推荐的入门路线：**

```text
安装并使用默认方案
  ↓
调整候选数量、中英文切换
  ↓
积累个人词频
  ↓
添加专业词库及常用短语
  ↓
按需定制界面和快捷键
```

不必第一天就修改几十个参数。先把基础体验跑通，再针对实际问题优化。

---

## 🎯 快速检查清单

- [ ] 安装小狼毫稳定版
- [ ] 下载并解压雾凇拼音完整配置
- [ ] 备份原有 Rime 用户目录
- [ ] 将配置放到正确的用户目录
- [ ] 重新部署，F4 选择雾凇拼音
- [ ] 确认简体输出、左 Shift 中英文切换正常
- [ ] 将候选词数量调整到 9 个（按个人喜好）
- [ ] 按需添加个人短语和专业词库
- [ ] 备份个人配置与用户词频

---

**参考资料：**
- Rime 官方网站：https://rime.im/
- 小狼毫 Weasel 官方仓库及发布页：https://github.com/rime/weasel/releases
- 雾凇拼音官方仓库：https://github.com/iDvel/rime-ice
- 雾凇拼音全局配置：https://github.com/iDvel/rime-ice/blob/main/default.yaml
- 雾凇拼音全拼方案：https://github.com/iDvel/rime-ice/blob/main/rime_ice.schema.yaml

**关于本文：** 面向 Windows 11 全拼用户，以官方配置和实际安装排查流程为基础。示例为推荐配置而非强制设置；未绑定具体版本号，升级时请参考对应版本的官方说明。
