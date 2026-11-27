# The-O Compiler Frontend

[中文说明](README.zh-CN.md)

A small table-driven compiler frontend in C for The-O, an educational
programming language. It tokenizes source programs, performs SLR parsing,
constructs a parse tree, and checks types using a symbol table. It produces
four analysis files rather than executing programs or generating machine code.

> **Coursework / sharing notice:** This repository contains material from
> an individual COMP3173 (2026 Fall) course project, including the course
> grammar and parsing table. Keep it private unless the instructor and
> applicable rights holders permit sharing. Do not distribute solutions
> during the assessment period. No open-source license is asserted for
> course-provided material. Follow the course's academic-integrity rules.

## Features

- Lexical classification of identifiers, literals, keywords and punctuation.
- Table-driven SLR shift/reduce parsing (42 states, ACTION and GOTO).
- Parse tree construction using the `AstNode` representation.
- Semantic type checking and propagation of `error` types.
- Symbol table collection and type updates.
- Integer and Boolean declarations, assignments, `if` and `while`.
- Addition (`+`), greater-than comparison (`>`), and Boolean XOR (`xor`).
  Precedence from highest to lowest: `+`, `>`, `xor`.

## Requirements

- A C11-capable GCC compiler in your PATH (no external C libraries).
- Linux/macOS: Make and a shell; `make CC=clang` can select Clang.
- Windows: GCC for Windows, e.g. MinGW-w64, and PowerShell or Command Prompt.
- Optional: Python 3.8+ to run the regression suite; it uses only the
  Python standard library.

## Quick start

Clone or download this repository, if you have permission to access it.
Open a terminal **in the repository root**, where `parsing_table.csv` is
located. The current parser opens that filename relative to the working
directory, not relative to the executable or the input file.

### Linux / macOS

```sh
make
./fun examples/demo
```

### Windows (PowerShell)

```powershell
.\make.bat
.\fun.exe examples/demo
```

The batch script only builds the executable; it does not run an input
automatically or pause for keyboard input. Use the second command to run it.

### Example input

`examples/demo` contains a valid declaration, loop, conditional, and
integer/Boolean operations:

```text
int count = 0 ;
bool active = true ;
while ( active ) {
    count = count + 1 ;
    if ( count > 2 ) {
        active = active xor true ;
    }
}
```

The analyzer prints the shift/reduce trace, `Parsing successful`,
`Type checking successful`, and token and symbol information.
Four output files are created next to the input:

| Output | Contents |
| --- | --- |
| `examples/demo_lex.json` | Token records (`name`, `value`, `type`) |
| `examples/demo_parse.json` | Parse tree before type checking |
| `examples/demo_type.json` | The same tree with updated types |
| `examples/demo_symbol.json` | Symbol records after semantic analysis |

The symbol output records `count` as `int` and `active` as `bool`.
The `value` fields remain empty: this frontend does not evaluate statements.

## Architecture

```mermaid
flowchart TD
    Input["Source file"] --> Lexer["Lexical analysis"]
    Lexer --> Tokens["Token sequence"]
    Tokens --> LexJSON["lex output"]
    Tokens --> Symbols["Initial symbol table"]
    Tokens --> Parser["SLR parser"]
    Table["parsing_table.csv"] --> Parser
    Parser --> Tree["Parse tree"]
    Tree --> ParseJSON["parse output"]
    Tree --> Checker["Type checker"]
    Symbols --> Checker
    Checker --> TypeJSON["type output"]
    Checker --> SymbolJSON["symbol output"]
```

`main.c` coordinates the pipeline. The lexer classifies tokens; the symbol
table collects unique identifiers; the parser shifts tokens and reduces
grammar productions while constructing the tree. The parse output is saved
before the type checker updates the tree and symbol types in program order.

## Repository layout

```text
the-o-compiler-frontend/
|-- README.md
|-- README.zh-CN.md
|-- .gitignore
|-- Makefile
|-- make.bat
|-- parsing_table.csv
|-- grammar/
|   `-- grammar.txt
|-- src/
|   |-- main.c
|   |-- lexer.c
|   |-- lexer.h
|   |-- parser.c
|   |-- parser.h
|   |-- ast_gen.c
|   |-- ast_gen.h
|   |-- type_checker.c
|   |-- type_checker.h
|   |-- symbol_table.c
|   |-- symbol_table.h
|   |-- lib.c
|   `-- lib.h
|-- examples/
|   |-- demo
|   `-- sample
`-- tests/
    |-- test_ok
    |-- test_lex
    |-- test_syntax
    |-- test_type
    |-- test_empty
    |-- run_tests.py
    `-- expected/
        `-- <case>/{lex,parse,type,symbol}.{json,txt}
```

### C implementation: file-by-file

| File | Responsibility |
| --- | --- |
| `src/main.c` | CLI entry point, input opening, pipeline coordination, token JSON and error output |
| `src/lexer.c` | Reads characters, separates lexemes, recognizes token categories and rejects invalid input |
| `src/lexer.h` | Defines `Token` and declares the public lexer functions |
| `src/parser.c` | Loads the CSV table, looks up ACTION/GOTO entries, maintains parser stacks, shifts/reduces and constructs the tree |
| `src/parser.h` | Declares the parser interface; uses the `Token` type from `lexer.h` |
| `src/ast_gen.c` | Stores and creates leaf/internal nodes, sets the root, and recursively serializes the parse tree |
| `src/ast_gen.h` | Defines `AstNode` and declares tree construction and output functions |
| `src/type_checker.c` | Resolves identifier types; validates declarations, assignments, guards and expressions; updates tree and symbol types |
| `src/type_checker.h` | Declares the type-checking interface; requires the AST and symbol definitions |
| `src/symbol_table.c` | Finds duplicate identifiers, inserts unique symbols, and prints or writes the symbol table |
| `src/symbol_table.h` | Defines `Symbol` and declares the symbol table functions |
| `src/lib.c` | Retained helper-module placeholder (`lib_test`); not needed by the current analysis pipeline |
| `src/lib.h` | Declaration for the helper-module placeholder |

The existing `_test` helper functions in the C modules are legacy stubs,
not the automated regression suite. The `ast_gen` naming is retained from
the source package; the generated tree includes grammar productions and
token leaves rather than being a reduced abstract syntax tree.

### Build, grammar, examples and documentation

| File | Responsibility |
| --- | --- |
| `Makefile` | Builds `fun` on Unix-like systems; also provides `test` and `clean` targets |
| `make.bat` | Builds `fun.exe` with GCC on Windows |
| `parsing_table.csv` | Required runtime ACTION/GOTO table; keep it in the repository root |
| `grammar/grammar.txt` | Grammar productions, useful for understanding parser reductions; not read at runtime |
| `examples/demo` | New valid input showing the main language constructs |
| `examples/sample` | Original input from the supplied archive; intentionally contains type errors |
| `.gitignore` | Excludes compiled binaries, generated output and local editor files |
| `README.md` | English project guide |
| `README.zh-CN.md` | Chinese project guide |
| `tests/run_tests.py` | Cross-platform regression runner (optional Python 3 dependency) |
| `tests/expected/` | Output snapshots grouped by input case; four phase files per case |

All files in `tests/expected/<case>/` are baseline outputs of the supplied
implementation. `lex.json`, `parse.json`, `type.json`, and `symbol.json`
store JSON data. A `*.txt` file instead records an error message where
the analyzer writes plain text to a file ending in `.json`.

## Regression tests

| Input | Expected analyzer behavior | Exit code |
| --- | --- | --- |
| `tests/test_ok` | Valid declaration; parse and type check succeed | 0 |
| `tests/test_lex` | Uppercase identifier triggers lexical error | 1 |
| `tests/test_syntax` | Missing semicolon triggers syntax error | 1 |
| `tests/test_type` | Boolean addition triggers type error | 0 |
| `tests/test_empty` | Empty source triggers lexical error | 1 |
| `examples/demo` | Valid control flow and expressions | 0 |
| `examples/sample` | Original mixed program parses but has type errors | 0 |

Linux/macOS:

```sh
make test
```

Windows:

```powershell
.\make.bat
python tests/run_tests.py
```

The runner copies each input to a temporary directory, invokes the compiled
analyzer from the repository root, checks the exit code and phase status,
and compares all four outputs with the committed snapshots. JSON is
compared as data rather than as formatting; error messages are compared
as text. Temporary generated files are removed automatically.

The snapshots were generated by this implementation, not by the
instructor's reference executable. They test reproducibility and
selected behaviors, not full conformance with all grading test cases.

## Known limitations

- Fixed capacities: 500 tokens and 500 symbols; lexemes can contain at
  most 99 characters. Over-capacity input can be reported as a lexical
  error.
- The parser has 1,000 stack slots, the tree has 6,000 node slots, and
  input/output path buffers are 512 bytes.
- The language supports only the specified educational grammar and a
  single symbol table, not a full C implementation or runtime evaluator.
- Lexical errors are written as plain text to all four output paths.
  Syntax errors leave lexical and symbol JSON but write plain text to
  the parse and type paths.
- Type errors produce a typed tree with `error` nodes and may still
  return exit code 0. Inspect the type output or status message.
- Run from the repository root so the parser can find its CSV table.
- GCC may warn about the unused `rule` parameter in `ast_reduce`.
The original function is retained unchanged; this is not a build error.
- Packaging was verified using GCC and Make on Linux. The Windows and
  macOS commands are provided for use with compatible toolchains but
  were not executed on those operating systems during packaging.

## Cleaning generated files

Run `make clean` on Linux/macOS to remove `fun`, or delete `fun.exe` on
Windows. Generated `*_lex.json`, `*_parse.json`, `*_type.json` and
`*_symbol.json` files may be deleted and are excluded from Git. Keep
`tests/expected/`: these are versioned regression baselines.

## Provenance

Based on the COMP3173 2026 Fall educational The-O project and its
supplied starter structure. The original C files, grammar, parsing table
and original sample have been preserved byte-for-byte from the supplied
archive. The repository build scripts, documentation, additional inputs,
regression runner and baseline outputs were prepared for reproducibility.
This is not the instructor's official reference implementation or an
AUTOLAB submission archive. Public release requires appropriate permission.
