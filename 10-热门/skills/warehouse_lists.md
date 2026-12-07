# 技能总览

收录 `anthropics/skills`、`openai/skills` 和 `obra/superpowers` 的 24 条技能记录，按主要用途分类。表中的「安装」沿用原列表标记，「—」表示原列表没有标记。

## 第 1 章 技能开发与管理

| 技能名称 | 来源仓库 | 中文简介 | 原列表标记 |
| --- | --- | --- | --- |
| `skill-creator` | `anthropics/skills` | 创建、修改和优化技能，运行评测并衡量表现，开展含方差分析的基准测试，或优化技能描述以提高触发准确率。 | 安装 |
| `skill-creator` | `openai/skills` | 指导创建或更新 Codex 技能，通过专门知识、工作流程或工具集成扩展 Codex 的能力。 | 安装 |
| `skill-installer` | `openai/skills` | 查看可安装的技能列表，或将精选技能及指定 GitHub 仓库中的技能安装到 `$CODEX_HOME/skills`，支持私有仓库。 | 安装 |
| `template-skill` | `anthropics/skills` | 技能说明模板。填写技能的用途和 Claude 应使用它的场景。 | 安装 |
| `using-superpowers` | `obra/superpowers` | 在每次会话开始时查找并使用相关技能。所有回复发出前都须先调用适用技能，澄清问题也适用。 | 安装 |
| `writing-skills` | `obra/superpowers` | 创建或编辑技能，并在部署前验证技能是否按预期工作。 | 安装 |

## 第 2 章 开发流程与质量验证

| 技能名称 | 来源仓库 | 中文简介 | 原列表标记 |
| --- | --- | --- | --- |
| `writing-plans` | `obra/superpowers` | 已有规格或需求且任务需要多个步骤时，在修改代码前编写实施计划。 | 安装 |
| `using-git-worktrees` | `obra/superpowers` | 在需要与当前工作区隔离的功能开发开始时，或在执行实施计划前，使用原生工具建立隔离工作区，必要时使用 `git worktree`。 | 安装 |
| `subagent-driven-development` | `obra/superpowers` | 在当前会话中借助子代理执行包含独立任务的实施计划。 | 安装 |
| `test-driven-development` | `obra/superpowers` | 实现新功能或修复缺陷时，在编写实现代码前先编写测试。 | 安装 |
| `systematic-debugging` | `obra/superpowers` | 遇到缺陷、测试失败或意外行为时，先系统排查，再提出修复方案。 | 安装 |
| `verification-before-completion` | `obra/superpowers` | 在宣布工作完成、缺陷已修复或检查已通过前，以及提交代码或创建拉取请求前，运行验证命令并核对输出。 | 安装 |

## 第 3 章 应用开发与界面测试

| 技能名称 | 来源仓库 | 中文简介 | 原列表标记 |
| --- | --- | --- | --- |
| `winui-app` | `openai/skills` | 使用 C# 和 Windows App SDK 搭建、开发及设计 WinUI 3 桌面应用，参考微软官方指南、WinUI Gallery、Windows App SDK 示例和 CommunityToolkit。覆盖环境准备、审查、重构和排障，以及 XAML、控件、导航、窗口管理、主题、可访问性、响应式布局、性能和部署。 | 安装 |
| `web-artifacts-builder` | `anthropics/skills` | 使用 React、Tailwind CSS 和 shadcn/ui 构建复杂的多组件 Claude.ai HTML 交付物。适用于需要状态管理、路由或 shadcn/ui 组件的场景，简单的单文件 HTML 或 JSX 场景超出适用范围。 | 安装 |
| `webapp-testing` | `anthropics/skills` | 使用 Playwright 操作和测试本地 Web 应用，验证前端功能、调试界面行为、截取浏览器画面并查看浏览器日志。 | 安装 |

## 第 4 章 安全、生产监控与发布

| 技能名称 | 来源仓库 | 中文简介 | 原列表标记 |
| --- | --- | --- | --- |
| `security-threat-model` | `openai/skills` | 依据代码仓库识别信任边界、资产、攻击者能力、滥用路径与缓解措施，并生成简明的 Markdown 威胁模型。仅在明确要求对代码库或指定路径建模、枚举威胁或滥用路径，或开展应用安全威胁建模时使用。 | 安装 |
| `sentry` | `openai/skills` | 使用 `sentry` 命令执行只读查询，查看 Sentry 问题和事件、汇总近期生产错误或获取基本运行状况。 | 安装 |
| `vercel-deploy` | `openai/skills` | 按请求将应用或网站部署到 Vercel，支持上线、创建预览部署和提供部署链接。 | 安装 |
| `yeet` | `openai/skills` | 仅在明确要求通过 GitHub CLI（`gh`）一次完成暂存、提交、推送和创建 GitHub 拉取请求时使用。 | — |

## 第 5 章 主题设计与表格处理

| 技能名称 | 来源仓库 | 中文简介 | 原列表标记 |
| --- | --- | --- | --- |
| `theme-factory` | `anthropics/skills` | 为演示文稿、文档、报告、HTML 落地页等应用主题。提供 10 套预设配色与字体，可为已有交付物套用主题，也可按需生成新主题。 | 安装 |
| `xlsx` | `anthropics/skills` | 适用于以电子表格文件为主要输入或输出、且最终交付为表格文件的任务。支持读取、修改、修复或新建 `.xlsx`、`.xlsm`、`.xltx`、`.csv`、`.tsv` 文件，涵盖公式、格式、图表、杂乱数据清理和格式转换。主要交付为 Word 文档、HTML 报告、独立 Python 脚本、数据库流水线或 Google Sheets API 集成的场景超出适用范围。 | 安装 |

## 第 6 章 语音与动图

| 技能名称 | 来源仓库 | 中文简介 | 原列表标记 |
| --- | --- | --- | --- |
| `speech` | `openai/skills` | 通过 OpenAI Audio API 生成旁白、配音、无障碍朗读、音频提示或批量语音。使用附带的 `scripts/text_to_speech.py` 和内置音色，实际调用需要 `OPENAI_API_KEY`。自定义音色超出适用范围。 | 安装 |
| `transcribe` | `openai/skills` | 将录音、音频或视频中的语音转为文本，可区分说话人并提供已知说话人的提示，适用于访谈和会议等场景。 | 安装 |
| `slack-gif-creator` | `anthropics/skills` | 制作适合在 Slack 中使用的 GIF 动图，提供格式约束、验证工具和动画制作方法。 | 安装 |

## 第 7 章 第三方技能仓库

以下收录 6 个提供多个公开技能入口的仓库。每个技能名称链接到核对时的 `SKILL.md`，同名平台副本只计一次。单技能项目见 [第三方独立技能清单](3rd_lists.md)。

### 7.1 Matt Pocock 工程与生产力技能集

面向代码代理的工程工作流。核心流程从需求访谈、领域建模和规格拆票推进到测试驱动实现、代码审查和复盘。上游将技能分为工程、生产力、杂项及开发中四组，所处阶段在表中标明。

上游支持使用 `npx skills` 选择技能，工程流程首次使用前可运行 `setup-matt-pocock-skills` 配置议题跟踪器、分诊标签和领域文档。 [mattpocock/skills](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/README.md)

| 用途 | 技能名称 | 中文简介 |
| --- | --- | --- |
| 工程 | [`ask-matt`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/ask-matt/SKILL.md) | 根据当前任务推荐本仓库的技能或工作流程。 |
| 工程 | [`code-review`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/code-review/SKILL.md) | 从仓库编码规范和原始规格两条线审查指定基点之后的变更。 |
| 工程 | [`codebase-design`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/codebase-design/SKILL.md) | 用深模块、接口和替换点等概念设计模块，提高可测试性和代码可导航性。 |
| 工程 | [`diagnosing-bugs`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/diagnosing-bugs/SKILL.md) | 建立复现与验证闭环，定位疑难缺陷或性能回归。 |
| 工程 | [`domain-modeling`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/domain-modeling/SKILL.md) | 推敲项目术语和领域边界，维护词汇表与架构决策记录。 |
| 工程 | [`grill-with-docs`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/grill-with-docs/SKILL.md) | 逐步追问方案，并将确认的术语和决策写入词汇表及架构决策记录。 |
| 工程 | [`implement`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/implement/SKILL.md) | 按规格或议题实现一项工作，在约定边界使用测试驱动开发并收尾审查。 |
| 工程 | [`implement-spec`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/implement-spec/SKILL.md) | 按议题依赖图实施整份规格，在集成分支汇总并审查结果。 |
| 工程 | [`improve-codebase-architecture`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/improve-codebase-architecture/SKILL.md) | 扫描模块边界和可加深的接口，生成 HTML 报告并深入讨论选中的改进项。 |
| 工程 | [`pr`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/pr/SKILL.md) | 撰写拉取请求正文。 |
| 工程 | [`prototype`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/prototype/SKILL.md) | 搭建一次性原型，验证状态模型、逻辑或界面设计问题。 |
| 工程 | [`research`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/research/SKILL.md) | 使用可信的一手资料调查技术问题，并把结果记录成 Markdown。 |
| 工程 | [`retro`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/retro/SKILL.md) | 复盘一次编码会话。 |
| 工程 | [`setup-matt-pocock-skills`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/setup-matt-pocock-skills/SKILL.md) | 配置项目的议题跟踪器、分诊标签和领域文档布局。 |
| 工程 | [`tdd`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/tdd/SKILL.md) | 用红、绿、重构循环实现功能或修复缺陷，支持集成测试。 |
| 工程 | [`to-spec`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/to-spec/SKILL.md) | 将已经讨论清楚的内容综合为规格并发布到配置的议题跟踪器。 |
| 工程 | [`to-tickets`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/to-tickets/SKILL.md) | 将方案拆成可贯通验证的议题，标记阻塞依赖并发布到跟踪器。 |
| 工程 | [`triage`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/triage/SKILL.md) | 对议题与外部拉取请求分类、核实和跟踪，生成代理可执行的任务说明。 |
| 工程 | [`wayfinder`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/wayfinder/SKILL.md) | 把跨多次会话的大任务拆成一张决策议题图，逐个解决阻塞决策。 |
| 工程 | [`wizard`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/engineering/wizard/SKILL.md) | 生成交互式 Bash 向导，引导用户完成需亲自执行的配置、迁移或切换。 |
| 生产力 | [`grill-me`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/grill-me/SKILL.md) | 逐项追问计划或设计，直到关键分支得到明确答案。 |
| 生产力 | [`grilling`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/grilling/SKILL.md) | 为设计、决策或想法提供可被其他技能复用的追问流程。 |
| 生产力 | [`handoff`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/handoff/SKILL.md) | 将当前会话压缩成供另一代理继续工作的交接文档。 |
| 生产力 | [`teach`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/teach/SKILL.md) | 在当前工作区讲解新的技能或概念。 |
| 生产力 | [`to-questionnaire`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/to-questionnaire/SKILL.md) | 把未决问题整理成可交由他人填写的问卷。 |
| 生产力 | [`wait-what`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/wait-what/SKILL.md) | 用直白语言和项目词汇重新解释上一段难懂的内容。 |
| 生产力 | [`writing-for-agents`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/productivity/writing-for-agents/SKILL.md) | 为代理编写或编辑技能文档、AGENTS.md 或 CLAUDE.md。 |
| 杂项 | [`git-guardrails-claude-code`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/misc/git-guardrails-claude-code/SKILL.md) | 配置 Claude Code Hook，在危险 Git 命令执行前拦截。 |
| 杂项 | [`migrate-to-shoehorn`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/misc/migrate-to-shoehorn/SKILL.md) | 将测试中的类型断言迁移为使用 @total-typescript/shoehorn 的测试数据写法。 |
| 杂项 | [`scaffold-exercises`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/misc/scaffold-exercises/SKILL.md) | 生成包含题目、解法和讲解的课程练习目录。 |
| 杂项 | [`setup-pre-commit`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/misc/setup-pre-commit/SKILL.md) | 配置 Husky 和 lint-staged，在提交前执行格式化、类型检查和测试。 |
| 开发中 | [`chief-of-staff`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/chief-of-staff/SKILL.md) | 委派工作给新子代理，并将结果记录到带日期的维基供后续会话接续。 |
| 开发中 | [`claude-handoff`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/claude-handoff/SKILL.md) | 把当前 Claude 会话移交给新启动的后台代理继续处理。 |
| 开发中 | [`loop-me`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/loop-me/SKILL.md) | 通过追问澄清当前工作区中待设计工作流的规格。 |
| 开发中 | [`perfect-docs`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/perfect-docs/SKILL.md) | 设计、重构或审查库文档站，检查内容归属、示例、链接和导出覆盖。 |
| 开发中 | [`setup-ts-deep-modules`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/setup-ts-deep-modules/SKILL.md) | 配置 dependency-cruiser，约束 TypeScript 包只通过入口文件暴露实现。 |
| 开发中 | [`software-factory`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/software-factory/SKILL.md) | 用共享术语设计自动化软件生产流程及其集成服务。 |
| 开发中 | [`writing-beats`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/writing-beats/SKILL.md) | 把已有素材排成有推进顺序的内容节点，提前交代后文依赖的术语。 |
| 开发中 | [`writing-fragments`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/writing-fragments/SKILL.md) | 从写作素材中提取有用片段，供后续组稿。 |
| 开发中 | [`writing-shape`](https://github.com/mattpocock/skills/blob/fe3b143d813e0d9f0b22531e4e4c5f239745d643/skills/in-progress/writing-shape/SKILL.md) | 把已有的内容结构逐段写成文章。 |

### 7.2 Ponytail 极简工程技能套件

将复用现有代码、控制改动范围和简明回复设为编码工作方式。主技能支持 `lite`、`full` 和 `ultra`，配套入口覆盖变更审查、仓库审计与技术债跟踪。

按上游安装指南选择平台，仓库提供 Claude Code 与 Codex 插件配置。OpenClaw 目录中的同名技能为平台副本。 [DietrichGebert/ponytail](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/README.md)

| 用途 | 技能名称 | 中文简介 |
| --- | --- | --- |
| 开发约束 | [`ponytail`](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/skills/ponytail/SKILL.md) | 指导代理复用已有实现，用足以解决任务的最小改动完成编码工作。 |
| 审查与审计 | [`ponytail-review`](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/skills/ponytail-review/SKILL.md) | 结合差异和相关代码审查逻辑、安全性、负载、测试、性能与可删减内容。 |
| 审查与审计 | [`ponytail-audit`](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/skills/ponytail-audit/SKILL.md) | 面向整个仓库做只读审计，按重要性说明问题和改进方向。 |
| 审查与审计 | [`ponytail-debt`](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/skills/ponytail-debt/SKILL.md) | 汇总代码中的 shortcut 或旧版 ponytail 注释，整理延期事项。 |
| 参考 | [`ponytail-gain`](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/skills/ponytail-gain/SKILL.md) | 查看上游基准中的代码量、成本与耗时数据。 |
| 参考 | [`ponytail-help`](https://github.com/DietrichGebert/ponytail/blob/ebd8654c2c627f721eb8f9c0d1bd4090a29f9e10/skills/ponytail-help/SKILL.md) | 查看工作模式和命令速查。 |

### 7.3 Caveman 令牌压缩与开发工作流套件

提供可单独使用的短回复技能，以及用于压缩工具输出的本地代理。仓库还包含面向编码流程和 Caveman Cloud 的独立技能，具体可用项取决于安装方式。

上游提供技能模式与本地代理的安装说明。表格按仓库根 `skills/` 目录收录，同名插件副本合并计数。 [JuliusBrussee/caveman](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/README.md)

| 用途 | 技能名称 | 中文简介 |
| --- | --- | --- |
| 回复与会话 | [`caveman`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman/SKILL.md) | 启用简明回复模式，保留必要技术事实和代码、命令等原文。 |
| 回复与会话 | [`ultracave`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/ultracave/SKILL.md) | 显式启用更高强度的短句压缩模式。 |
| 回复与会话 | [`megacave`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/megacave/SKILL.md) | 显式启用文言文短回复模式，保留技术术语。 |
| 回复与会话 | [`caveman-compress`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-compress/SKILL.md) | 压缩代理记忆文件或待办说明并保留可读备份。处理时会将文本发给已配置的模型提供方。 |
| 回复与会话 | [`caveman-stats`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-stats/SKILL.md) | 查看当前 Claude Code 会话记录中的输出与缓存读取令牌用量。 |
| 回复与会话 | [`caveman-help`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-help/SKILL.md) | 查看回复模式和相关命令。 |
| 回复与会话 | [`caveman-commit`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-commit/SKILL.md) | 生成一句话的 Conventional Commits 提交说明。 |
| 回复与会话 | [`caveman-review`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-review/SKILL.md) | 把每个代码审查发现压缩成一行，保留位置、问题和修复建议。 |
| 代码探索与实现 | [`cavecrew`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/cavecrew/SKILL.md) | 按需把定位代码、小范围编辑和差异审查交给对应子代理，压缩其回报。 |
| 代码探索与实现 | [`caveman-explore`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-explore/SKILL.md) | 只读探索陌生仓库或定位跨文件问题，返回文件和行号。 |
| 代码探索与实现 | [`investigate-first`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/investigate-first/SKILL.md) | 遇到原因不明、间歇性故障或回归时，先调查并按证据排列假设。 |
| 代码探索与实现 | [`lean-build`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/lean-build/SKILL.md) | 优先复用现有实现，控制新功能范围并明确停止条件。 |
| 代码探索与实现 | [`surgical-patch`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/surgical-patch/SKILL.md) | 在负责该行为的最小范围内修复缺陷，验证回归与相邻行为。 |
| 代码探索与实现 | [`safe-refactor`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/safe-refactor/SKILL.md) | 通过前后验证重组代码并保持行为。 |
| 代码探索与实现 | [`migration`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/migration/SKILL.md) | 执行可回滚的模式、数据、接口、协议、配置或依赖迁移。 |
| 代码探索与实现 | [`verify-and-stop`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/verify-and-stop/SKILL.md) | 针对验收条件验证现有工作，收集足够证据后结束。 |
| 用量与云端优化 | [`caveman-setup`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-setup/SKILL.md) | 接入 Caveman Cloud 网关，测量项目的模型请求。 |
| 用量与云端优化 | [`caveman-discover`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-discover/SKILL.md) | 发现并标记仓库中的大模型工作流，以工作流维度归集成本。 |
| 用量与云端优化 | [`caveman-learn`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-learn/SKILL.md) | 依据令牌开销报告，逐项评估并经同意应用优化。 |
| 用量与云端优化 | [`caveman-manage`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-manage/SKILL.md) | 检查和管理云端实验的启动、审批、取消、提升或回滚。 |
| 用量与云端优化 | [`caveman-optimize`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-optimize/SKILL.md) | 把优化发现转成候选方案，与同一基线做配对评估。 |
| 用量与云端优化 | [`caveman-evidence-review`](https://github.com/JuliusBrussee/caveman/blob/41d4d9afb04a62a4ced3285326998b44895493b1/skills/caveman-evidence-review/SKILL.md) | 只读核对云端成本、延迟、调用链、错误、路由及节省数据。 |

### 7.4 Addy Osmani 软件交付技能集

覆盖生产软件从需求、规划、实现和验证到发布的工程流程。技能可按问题单独使用，整库还附带角色、检查清单、平台命令和 Hook。

上游支持用 `npx skills` 列出或选择技能，并提供 Codex、Claude Code 等平台的集成说明。 [addyosmani/agent-skills](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/README.md)

| 用途 | 技能名称 | 中文简介 |
| --- | --- | --- |
| 入口与需求 | [`using-agent-skills`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/using-agent-skills/SKILL.md) | 选择适合当前工作阶段的技能，并应用套件自带的工作规则。 |
| 入口与需求 | [`interview-me`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/interview-me/SKILL.md) | 每次提出一个问题，从模糊要求中提取目标和约束。 |
| 入口与需求 | [`idea-refine`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/idea-refine/SKILL.md) | 先发散探索概念，再收敛成可执行方案。 |
| 入口与需求 | [`spec-driven-development`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/spec-driven-development/SKILL.md) | 在编码前撰写规格，明确目标、范围、结构、测试和约束。 |
| 入口与需求 | [`constraint-driven-development`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/constraint-driven-development/SKILL.md) | 把性能、可访问性和覆盖率等质量要求写入 CONSTRAINTS.md 并落实检查。 |
| 入口与需求 | [`planning-and-task-breakdown`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/planning-and-task-breakdown/SKILL.md) | 把规格拆成有依赖顺序与验收条件的小任务。 |
| 设计与实现 | [`context-engineering`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/context-engineering/SKILL.md) | 配置规则文件、任务上下文和工具集成，让代理在合适时机获得信息。 |
| 设计与实现 | [`source-driven-development`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/source-driven-development/SKILL.md) | 根据官方文档核实框架或库的用法，并记录依据。 |
| 设计与实现 | [`doubt-driven-development`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/doubt-driven-development/SKILL.md) | 用独立上下文质询重要假设和方案，识别隐藏失败模式。 |
| 设计与实现 | [`incremental-implementation`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/incremental-implementation/SKILL.md) | 按可验证的纵向切片实现、测试和交付，兼顾功能开关与回滚。 |
| 设计与实现 | [`test-driven-development`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/test-driven-development/SKILL.md) | 通过红、绿、重构循环实现逻辑或验证缺陷修复。 |
| 设计与实现 | [`frontend-ui-engineering`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/frontend-ui-engineering/SKILL.md) | 构建响应式、可访问的前端界面，覆盖组件、布局和状态管理。 |
| 设计与实现 | [`api-and-interface-design`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/api-and-interface-design/SKILL.md) | 为 REST、GraphQL 和模块边界设计稳定契约、错误语义与输入校验。 |
| 调试与质量 | [`browser-testing-with-devtools`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/browser-testing-with-devtools/SKILL.md) | 通过 Chrome DevTools MCP 检查真实浏览器的 DOM、控制台、网络和性能。 |
| 调试与质量 | [`debugging-and-error-recovery`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/debugging-and-error-recovery/SKILL.md) | 复现、定位并缩小故障，修复根因并验证回归。 |
| 调试与质量 | [`code-review-and-quality`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/code-review-and-quality/SKILL.md) | 从多个维度审查差异或拉取请求，按严重性组织发现。 |
| 调试与质量 | [`code-simplification`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/code-simplification/SKILL.md) | 在保持行为的前提下减少嵌套和冗余复杂度。 |
| 调试与质量 | [`security-and-hardening`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/security-and-hardening/SKILL.md) | 从输入、鉴权、数据、密钥、依赖和集成边界开展防御性加固。 |
| 调试与质量 | [`performance-optimization`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/performance-optimization/SKILL.md) | 先测量和定位，再优化前端、后端、查询或数据库瓶颈。 |
| 调试与质量 | [`accessibility-engineering`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/accessibility-engineering/SKILL.md) | 按 WCAG 2.2 AA 审计并修复界面，结合工具、键盘和读屏验证。 |
| 维护与交付 | [`git-workflow-and-versioning`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/git-workflow-and-versioning/SKILL.md) | 组织分支、原子提交、拉取请求和语义化版本发布。 |
| 维护与交付 | [`ci-cd-and-automation`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/ci-cd-and-automation/SKILL.md) | 建立构建、测试、质量门禁和部署自动化。 |
| 维护与交付 | [`deprecation-and-migration`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/deprecation-and-migration/SKILL.md) | 规划旧特性、接口或数据模式的兼容迁移和退役。 |
| 维护与交付 | [`documentation-and-adrs`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/documentation-and-adrs/SKILL.md) | 记录架构决策、设计理由与公开接口，并检查文档与代码的一致性。 |
| 维护与交付 | [`observability-and-instrumentation`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/observability-and-instrumentation/SKILL.md) | 增加结构化日志、指标、追踪与告警，支持生产问题定位。 |
| 维护与交付 | [`shipping-and-launch`](https://github.com/addyosmani/agent-skills/blob/e997ac5b9a74eab332d5e9793bb38a38c8cfdd74/skills/shipping-and-launch/SKILL.md) | 规划生产上线前检查、分批发布、监控和回滚。 |

### 7.5 Archify 交互图解套件

把需求、Mermaid 或代码仓库转为可交互的独立 HTML 图解及单页说明。重点是可讲解和分享的架构、流程与变更视图，支持图形和故事视频导出。

上游默认安装包含核心技能与 PR 伴随技能。表格收录这两项公开交付入口。 [tt-a1i/archify](https://github.com/tt-a1i/archify/blob/3dccf81688933b5a019b2487c806ccf2c54e840b/README.md)

| 用途 | 技能名称 | 中文简介 |
| --- | --- | --- |
| 可视化 | [`archify`](https://github.com/tt-a1i/archify/blob/3dccf81688933b5a019b2487c806ccf2c54e840b/archify/SKILL.md) | 生成经校验的架构图、流程图、时序图、数据流图、状态图、ERD、类图、树图、时间线和瀑布图。可结合仓库证据分析依赖与耦合。 |
| 可视化 | [`archify-pr`](https://github.com/tt-a1i/archify/blob/3dccf81688933b5a019b2487c806ccf2c54e840b/archify-pr/SKILL.md) | 依赖 archify，把分支差异或 GitHub PR、GitLab MR 的实质变更转为可供审阅的图解。 |

### 7.6 Understand Anything 代码与知识导览套件

结合 Tree-sitter 的结构提取和大模型语义分析生成可探索的知识图，适用于熟悉陌生项目、分析变更影响和团队入职，也覆盖业务流程、维基与 Figma 设计。

上游提供 Claude Code 插件及 Codex 等平台的安装脚本，可在仪表盘查看生成的知识图。 [Egonex-AI/Understand-Anything](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/README.md)

| 用途 | 技能名称 | 中文简介 |
| --- | --- | --- |
| 代码理解 | [`understand`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand/SKILL.md) | 分析代码库的架构、组件和关系，生成知识图，支持增量更新。 |
| 代码理解 | [`understand-dashboard`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-dashboard/SKILL.md) | 启动交互式 Web 仪表盘浏览已有知识图。 |
| 代码理解 | [`understand-chat`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-chat/SKILL.md) | 根据知识图回答关于代码库的问题。 |
| 代码理解 | [`understand-explain`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-explain/SKILL.md) | 深入讲解指定文件、函数或模块。 |
| 代码理解 | [`understand-diff`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-diff/SKILL.md) | 分析 Git 差异或拉取请求涉及的组件、影响和风险。 |
| 代码理解 | [`understand-onboard`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-onboard/SKILL.md) | 根据项目结构和关键路径生成团队新人入职指南。 |
| 业务与其他知识源 | [`understand-domain`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-domain/SKILL.md) | 从代码或已有知识图抽取业务领域、流程和步骤并生成流程图。 |
| 业务与其他知识源 | [`understand-knowledge`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-knowledge/SKILL.md) | 分析 Karpathy 式大模型维基，提取实体、隐含关系和主题聚类。 |
| 业务与其他知识源 | [`understand-figma`](https://github.com/Egonex-AI/Understand-Anything/blob/b232f356446295e4eaa05b9b285e08ce5cd5e8a0/understand-anything-plugin/skills/understand-figma/SKILL.md) | 通过 Figma REST API 分析页面、组件、实例和设计令牌，生成设计知识图。 |
