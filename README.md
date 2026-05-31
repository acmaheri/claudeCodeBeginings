# claudeCodeBeginings

[![CI](https://github.com/acmaheri/claudeCodeBeginings/actions/workflows/ci.yml/badge.svg)](https://github.com/acmaheri/claudeCodeBeginings/actions/workflows/ci.yml)

A Hello World program in C++ with a zero-dependency unit test suite, created as part of learning Claude Code.

## Files

- `hello_world.cpp` — implements `greet()` and `main()`
- `hello_world_test.cpp` — 6 unit tests covering return value, whitespace, and stdout output

## Build & Run

```bash
# Main program
g++ -std=c++11 hello_world.cpp -o hello_world
./hello_world

# Test suite
g++ -std=c++11 -DTESTING hello_world_test.cpp hello_world.cpp -o hello_world_test
./hello_world_test
```

## Requirements

- g++ with C++11 support (`g++ --version`)
