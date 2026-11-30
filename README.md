# Eagle Compiler

A compiler for Simple Eagle, written in C++17 with Flex and Bison. It reads an Eagle program and writes x86-64 assembly, which `gcc` assembles and links into a native executable. The program's result is returned as the process exit status.

Simple Eagle is an expression language with typed variable declarations (`int`, `rat`, `text`), nested `let ... in` scopes, and the arithmetic operators `+`, `-`, `*`, `/`, `%` and unary minus. Code generation currently covers integer programs.

```
let
    a : int = 3;
    b : int = let x : int = 5; y : int = 26; in y / x;
    c : int = 4;
    d : int = b + 2;
in
    (a + b * (c + 3)) % (d + 6)
```

## Pipeline

1. **Lexing** (`eagle.lex`): a Flex scanner turns source text into tokens.
2. **Parsing** (`eagle.grm`): a Bison parser builds an abstract syntax tree (`eagle.h`, `eagle.cpp`).
3. **Semantic analysis** (`semantics.cpp`): checks types and variable declarations.
4. **IR translation** (`ir.cpp`): lowers the AST to a simple intermediate representation, with variables in stack slots and one variable table per `let` scope.
5. **Code generation** (`cg.cpp`): emits AT&T-syntax x86-64 assembly for Linux or macOS.

## Build & Run

Requires `flex`, `bison` and `g++`. On macOS: `brew install flex bison`.

```bash
make
./eagle input_pa7.egl        # writes input_pa7.s  (add -m on macOS)
gcc input_pa7.s -o input_pa7
./input_pa7; echo $?         # prints 12
```

Or in one step: `./run.sh input_pa7.egl`.

Flags: `-p` prints the AST, `-i` prints the IR, `-m` targets macOS.

## Testing

```bash
chmod u+x test_pa7.sh
./test_pa7.sh
```

## Author

Dennis T Sherpa, Compilers, Boston College (Fall 2026). Course framework files (`eagle.h`, `lexer.h`, `utility.*`, `semantics.h`, test scripts) by Prof. Amittai Aviram.
