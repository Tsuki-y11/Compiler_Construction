# The-O 编译器前端

[English README](README.md)

本项目使用 C 语言实现教学语言 The-O 的编译器前端，包括词法分析、
SLR 语法分析、语法树生成、类型检查及符号表管理。它分析程序并生成
四份输出文件，不执行源程序，也不生成机器码。

> **课程与公开权限：** 本项目源自 COMP3173 2026 Fall 个人课程作业。
> 文法及解析表来自课程资料。评分期间请勿公开或分享作业解答；
> 在教师及相关权利人明确允许前，请保持仓库私有。本仓库不对课程
> 配套资料授予开源许可证，请遵守课程学术诚信规定。

## 运行环境

- GCC（支持 C11，已加入 PATH），不需要额外 C 库。
- Linux/macOS 需要 Make；Windows 使用 GCC 与 PowerShell。
- 自动化回归测试额外需要 Python 3.8 或以上，仅使用标准库。

## 快速开始

下载或 clone 有权访问的仓库，在包含 `parsing_table.csv` 的
**仓库根目录** 打开终端。

Linux/macOS：

```bash
make
./fun examples/demo
```

Windows PowerShell：

```powershell
.\make.bat
.\fun.exe examples/demo
```

`make.bat` 只负责编译，不会自动运行样例。`examples/demo` 是合法程序，
包括变量声明、循环、条件判断、整数加法、比较和布尔 xor。
`examples/sample` 保留原始压缩包中的样例，包含类型错误。

运行成功的 demo 后，输入文件旁边会生成：

| 输出文件 | 作用 |
| --- | --- |
| `demo_lex.json` | Token 序列 |
| `demo_parse.json` | 类型检查前的语法树 |
| `demo_type.json` | 类型检查后的语法树 |
| `demo_symbol.json` | 类型更新后的符号表 |

终端还会显示 Shift / Reduce 日志与分析结果。合法 demo 的符号表
包含 `count: int` 和 `active: bool`，变量值字段为空，因为程序仅
进行静态分析。

## 架构

源程序 → Lexer → Token 序列 → SLR Parser → Parse Tree → Type Checker

Lexer 产生词法输出；符号表收集标识符；Parser 使用根目录的 CSV
分析表，利用 Shift / Reduce 构建语法树；Type Checker 按程序顺序
检查表达式和语句，更新树节点与符号表中的类型。

## 每个文件的作用

| 文件 | 功能 |
| --- | --- |
| `src/main.c` | 程序入口、文件读取、组织各阶段、词法 JSON 与错误输出 |
| `src/lexer.c` | 字符扫描、词素切分、Token 分类及词法错误识别 |
| `src/lexer.h` | `Token` 结构体和 Lexer 接口声明 |
| `src/parser.c` | 加载 CSV、查询 ACTION/GOTO、维护状态栈及构建树 |
| `src/parser.h` | Parser 接口声明，依赖 `Token` 定义 |
| `src/ast_gen.c` | 创建和保存语法树节点，递归输出树的 JSON |
| `src/ast_gen.h` | `AstNode` 结构体与语法树操作接口 |
| `src/type_checker.c` | 类型检查、标识符查找、错误传播及类型更新 |
| `src/type_checker.h` | 类型检查接口，依赖 AST 与 Symbol 定义 |
| `src/symbol_table.c` | 符号去重、插入、打印、JSON 输出 |
| `src/symbol_table.h` | `Symbol` 结构体和符号表操作接口 |
| `src/lib.c` | 保留原有辅助模块占位函数，目前不参与核心分析流程 |
| `src/lib.h` | 辅助函数接口 |
| `parsing_table.csv` | 运行时必需的 SLR ACTION/GOTO 表（42 个状态） |
| `grammar/grammar.txt` | 文法产生式说明，供理解归约规则；运行时不读取 |
| `Makefile` | Linux/macOS 编译、测试及清理 |
| `make.bat` | Windows 编译脚本 |
| `examples/demo` | 新增的合法完整示例 |
| `examples/sample` | 原始样例（类型错误） |
| `tests/test_ok` | 合法声明 |
| `tests/test_lex` | 大写标识符导致词法错误 |
| `tests/test_syntax` | 缺少分号导致语法错误 |
| `tests/test_type` | 布尔加法导致类型错误 |
| `tests/test_empty` | 空输入文件 |
| `tests/run_tests.py` | 运行 7 组输入并验证全部四份输出 |
| `tests/expected/<case>/lex.json` 或 `lex.txt` | 词法预期输出 |
| `tests/expected/<case>/parse.json` 或 `parse.txt` | 语法预期输出 |
| `tests/expected/<case>/type.json` 或 `type.txt` | 类型检查预期输出 |
| `tests/expected/<case>/symbol.json` 或 `symbol.txt` | 符号表预期输出 |
| `.gitignore` | 排除编译产物、运行输出和本地临时文件 |
| `README.md` | 英文项目说明 |
| `README.zh-CN.md` | 中文项目说明 |

`ast_gen` 沿用原始命名，但实际输出保留文法产生式和 Token 叶节点，
更准确地说是 Parse Tree，而不是经过精简的抽象语法树。
原 C 模块中的 `_test` 函数多为旧占位函数，不是自动化回归测试。

## 自动化回归测试

Linux/macOS：

```bash
make test
```

Windows：

```powershell
.\make.bat
python tests/run_tests.py
```

测试运行器会检查 5 个独立测试输入和 2 个示例，包括退出码、
阶段状态和四份输出。JSON 比较的是数据结构，错误信息比较文本，
所以格式化和换行方式的差异不会导致误判。测试在临时目录生成
文件，不会覆盖仓库中保存的预期输出。

`tests/expected/` 中的 7 组基线来自当前实现本身，不是老师的
官方参考程序，因此通过回归测试不代表通过所有 AUTOLAB 隐藏测试。

## 已知限制

- 最多 500 个 Token、500 个符号，词素长度最多 99 个字符；
  超出容量时可能报告词法错误。
- Parser 有 1000 个栈槽，语法树有 6000 个节点槽，
  输入/输出路径使用 512 字节缓冲区。
- 词法错误的四份输出和语法错误的 parse/type 输出虽然使用
  `.json` 后缀，但实际内容为纯文本错误信息。
- Type error 会写出含 `error` 的类型树，但当前实现的退出码仍为 0，
  不能仅凭退出码判断语义分析成功。
- Parser 需要从当前工作目录读取 `parsing_table.csv`，请从仓库根目录运行。
- `ast_reduce` 的 `rule` 参数未使用，GCC 会报告一条警告；保留原代码，
  不影响普通编译。
- 打包时已验证 Linux/GCC/Make；Windows 和 macOS 命令尚未在对应
  系统实测。

## GitHub 与课程提交

本仓库是独立的展示/复现版本，不是 AUTOLAB 提交包。
13 个 C 源码及头文件、原始 grammar、CSV 和 sample 均原样保留；
调整的是目录结构和编译脚本，并补充文档与测试。

不需要提交 `.exe`、`.o`、运行产生的四份输出或老师参考程序。
`tests/expected/` 中的预期输出应保留。未添加 MIT 或其他开源许可证，
因为课程提供的文件及源码公开权限尚需确认。
