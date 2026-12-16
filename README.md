# ForgeVM

A lightweight bytecode compiler and stack-based virtual machine written in C++17. ForgeVM tokenizes custom source scripts (`.cvm`), builds an Abstract Syntax Tree (AST), lowers statements into custom stack-machine bytecode, and executes them in an isolated VM runtime or interactive REPL.

## Features
- **Four-Stage Execution Pipeline:** Lexer (`src/lexer.cpp`), recursive-descent Parser (`src/parser.cpp`), Bytecode Compiler (`src/compiler.cpp`), and Stack VM (`src/vm.cpp`).
- **Signed Integer & String Support:** Supports signed integer arithmetic (`+`, `-`, `*`, `/`, unary `-`/`+`, negative sums), comparisons (`==`, `<`), and string output.
- **Control Flow & Variables:** Supports `let` declarations, reassignments, `if`/`else` branching, `while` loops, `input()`, and `print()`.
- **Dual Execution Modes:** Run `.cvm` script files directly or launch an interactive REPL with `--debug` AST/bytecode inspection.

## Project Structure
```text
ForgeVM/
├── src/
│   ├── lexer.h / lexer.cpp
│   ├── parser.h / parser.cpp
│   ├── compiler.h / compiler.cpp
│   ├── vm.h / vm.cpp
│   └── main.cpp
├── scripts/
│   ├── hello.cvm
│   ├── math.cvm
│   ├── variables.cvm
│   └── calculator.cvm
├── .gitignore
└── README.md
```

## Build & Run
```bash
g++ -std=c++17 src/lexer.cpp src/parser.cpp src/compiler.cpp src/vm.cpp src/main.cpp -o forgevm
./forgevm scripts/math.cvm
```
