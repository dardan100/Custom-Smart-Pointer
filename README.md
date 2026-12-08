# Custom Smart Pointers in C++

An educational implementation of custom smart pointers in modern C++17, designed to explore resource management, ownership semantics, and RAII.

## Project Goals

- Understand RAII and automatic resource management.
- Implement exclusive and shared ownership.
- Explore move semantics and reference counting.
- Understand control blocks and circular ownership.
- Prevent memory leaks and double deletion.

## Development Progress

### Phase 01 – Basic UniquePtr

- [x] Generic class template
- [x] Default constructor
- [x] Explicit parameterized constructor
- [x] Automatic resource destruction
- [x] Basic RAII tests
- [ ] Deleted copy operations
- [ ] Move semantics
- [ ] Pointer access operators
- [ ] SharedPtr implementation
- [ ] WeakPtr implementation

## Build and Run Tests

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/UniquePtrTests.cpp -o UniquePtrTests.exe
```

On Windows:

```cmd
.\UniquePtrTests.exe
```

## Project Status

Under active development.

This project is intended for educational purposes and is not a replacement for the standard C++ smart pointers.
