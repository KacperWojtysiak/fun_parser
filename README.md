# C Function Parser

A simple C parser that extracts function signatures from a source file.

## Requirements

- C compiler (GCC or Clang)
- CMake
- Make

## Build

```bash
cmake -S . -B build
cmake --build build
```

The executable will be generated at:

```text
build/c-function-parser
```

## Run

Pass the input C file as the first command-line argument:

```bash
./build/c-function-parser test/input.c
```

## Test

Run the parser against the provided test file:

```bash
./build/c-function-parser test/input.c
```

The program prints detected function signatures to standard output.

## Limitations

- Maximum input file size: 1 MiB.
- Supports basic C function signatures.
- Not a full C language parser.