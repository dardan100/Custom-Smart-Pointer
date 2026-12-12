# Custom Smart Pointers in C++

An educational implementation of custom smart pointers in modern C++17, designed to explore resource management, ownership semantics, reference counting, object lifetime, and RAII.

The project implements simplified versions of `std::unique_ptr`, `std::shared_ptr`, and `std::weak_ptr` from scratch to demonstrate how smart pointers work internally.

## Project Goals

- Understand RAII and automatic resource management.
- Implement exclusive and shared ownership.
- Understand raw pointers and dynamic memory allocation.
- Explore copy and move semantics.
- Implement reference counting.
- Understand control block management.
- Understand resource and object lifetime.
- Explore circular ownership and its prevention.
- Prevent memory leaks, dangling pointers, and double deletion.
- Practice exception safety.
- Develop comprehensive unit tests.

## Features

### UniquePtr

A smart pointer that provides exclusive ownership of a dynamically allocated resource.

- Generic class template.
- Default and explicit parameterized constructors.
- Automatic resource destruction.
- Deleted copy constructor and copy assignment operator.
- Move constructor and move assignment operator.
- Ownership transfer using `std::move()`.
- Pointer access through `get()`.
- Dereference operator `operator*`.
- Member access operator `operator->`.
- Explicit boolean conversion.
- Ownership release through `release()`.
- Resource replacement through `reset()`.
- Self-move assignment protection.
- Custom `makeUnique()` factory function.
- Variadic templates and perfect forwarding.

### SharedPtr

A smart pointer that allows multiple owners to manage the same dynamically allocated resource.

- Generic class template.
- Default and explicit parameterized constructors.
- Shared resource ownership.
- Reference counting through a control block.
- Copy constructor and copy assignment operator.
- Move constructor and move assignment operator.
- Automatic resource destruction when the last owner releases ownership.
- Pointer access through `get()`.
- Dereference operator `operator*`.
- Member access operator `operator->`.
- Explicit boolean conversion.
- Ownership count through `use_count()`.
- Resource replacement through `reset()`.
- Ownership exchange through `swap()`.
- Self-assignment protection.
- Copy-and-swap assignment technique.
- Exception handling during control block allocation.

### WeakPtr

A non-owning smart pointer that observes a resource managed by `SharedPtr` without extending its lifetime.

- Generic class template.
- Default constructor.
- Construction from `SharedPtr`.
- Copy constructor and copy assignment operator.
- Move constructor and move assignment operator.
- Weak reference counting.
- Resource lifetime observation.
- Ownership count through `use_count()`.
- Resource availability checking through `expired()`.
- Temporary shared ownership through `lock()`.
- Observation release through `reset()`.
- Observer exchange through `swap()`.
- Circular ownership prevention.
- Control block lifetime management.

### ControlBlock

An internal structure responsible for managing reference counts and coordinating resource lifetime.

- Strong reference counting.
- Weak reference counting.
- Shared ownership tracking.
- Weak observer tracking.
- Resource destruction when strong ownership reaches zero.
- Control block cleanup after ownership and observation end.

## Ownership Comparison

| Feature | UniquePtr | SharedPtr | WeakPtr |
|---|---|---|---|
| Exclusive ownership | Yes | No | No |
| Shared ownership | No | Yes | No |
| Non-owning observation | No | No | Yes |
| Copyable | No | Yes | Yes |
| Movable | Yes | Yes | Yes |
| Reference counting | No | Yes | Yes |
| Extends resource lifetime | Yes | Yes | No |
| Direct resource access | Yes | Yes | No |
| Control block | No | Yes | Yes |
| Automatic resource destruction | Yes | Yes | No |
| Circular ownership prevention | Not applicable | No | Yes |

## Project Structure

```
CustomSmartPointer/
│
├── include/
│   ├── UniquePtr.h
│   ├── SharedPtr.h
│   ├── WeakPtr.h
│   └── ControlBlock.h
│
├── tests/
│   ├── UniquePtrTests.cpp
│   ├── SharedPtrTests.cpp
│   ├── WeakPtrTests.cpp
│   └── CircularOwnership.cpp
│
├── main.cpp
├── run_tests.bat
└── README.md
```

## Usage Examples

### UniquePtr – Exclusive Ownership

```cpp
#include "include/UniquePtr.h"
#include <iostream>
#include <utility>

int main()
{
    UniquePtr<int> a(new int(100));

    std::cout << *a << '\n';

    UniquePtr<int> b(std::move(a));

    std::cout << *b << '\n';
    std::cout << std::boolalpha
              << static_cast<bool>(a) << '\n';
}
```

Expected output:

```
100
100
false
```

Ownership is transferred from `a` to `b`. The original pointer becomes empty.

### UniquePtr – Factory Function

```cpp
auto ptr = makeUnique<int>(100);

std::cout << *ptr << '\n';
```

The factory function constructs a resource and returns a `UniquePtr` that owns it.

### UniquePtr – Release Ownership

```cpp
UniquePtr<int> ptr(new int(100));

int* raw = ptr.release();

std::cout << *raw << '\n';

delete raw;
```

The `release()` function relinquishes ownership without destroying the resource. The caller becomes responsible for managing the resource.

### SharedPtr – Shared Ownership

```cpp
#include "include/SharedPtr.h"
#include <iostream>

int main()
{
    SharedPtr<int> a(new int(100));

    std::cout << a.use_count() << '\n';

    {
        SharedPtr<int> b(a);
        SharedPtr<int> c(b);

        std::cout << a.use_count() << '\n';
        std::cout << b.use_count() << '\n';
        std::cout << c.use_count() << '\n';
    }

    std::cout << a.use_count() << '\n';
}
```

Expected output:

```
1
3
3
3
1
```

All three smart pointers share the same resource and control block. The resource is destroyed only when the last owner releases ownership.

### SharedPtr – Resource Replacement

```cpp
SharedPtr<int> a(new int(100));
SharedPtr<int> b(a);

a.reset(new int(200));

std::cout << *a << '\n';
std::cout << *b << '\n';

std::cout << a.use_count() << '\n';
std::cout << b.use_count() << '\n';
```

Expected output:

```
200
100
1
1
```

The original resource remains alive because `b` still owns it.

### WeakPtr – Observing a Resource

```cpp
#include "include/SharedPtr.h"
#include "include/WeakPtr.h"
#include <iostream>

int main()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    std::cout << shared.use_count() << '\n';

    if (auto locked = weak.lock())
    {
        std::cout << *locked << '\n';
        std::cout << locked.use_count() << '\n';
    }

    shared.reset();

    std::cout << std::boolalpha
              << weak.expired() << '\n';
}
```

Expected output:

```
1
100
2
true
```

Creating a `WeakPtr` does not increase the strong reference count. Calling `lock()` temporarily creates a shared owner if the resource is still alive.

## Memory Management Model

### Exclusive Ownership

```
UniquePtr
    |
    | owns
    v
Resource
```

Only one `UniquePtr` owns the resource at a time.

### Shared Ownership

```
SharedPtr A ----+
                |
SharedPtr B ----+----> Resource
                |
SharedPtr C ----+

ControlBlock
+------------------+
| strongCount = 3  |
| weakCount   = 0  |
+------------------+
```

Multiple smart pointers share the same resource and control block.

### Weak Observation

```
SharedPtr ---------> Resource
    |
    v
ControlBlock <------ WeakPtr

strongCount = 1
weakCount   = 1
```

A `WeakPtr` observes the ownership state without keeping the resource alive.

### Resource and Control Block Lifetime

| Strong Count | Weak Count | Resource | Control Block |
|---:|---:|---|---|
| 1 | 0 | Alive | Alive |
| 2 | 1 | Alive | Alive |
| 1 | 1 | Alive | Alive |
| 0 | 1 | Destroyed | Alive |
| 0 | 0 | Destroyed | Destroyed |

The resource and its control block have independent lifetimes.

## Circular Ownership

Circular ownership occurs when two or more objects keep each other alive through shared ownership.

```
Person ---- SharedPtr ----> Company
   ^                           |
   |                           |
   +-------- SharedPtr --------+
```

Even when external owners are destroyed, the internal strong references can prevent the resources from being released.

Replacing one of the shared references with a weak reference breaks the ownership cycle.

```
Person ---- SharedPtr ----> Company
   ^                           |
   |                           |
   +--------- WeakPtr ---------+
```

The weak reference allows observation without extending the lifetime of the observed resource.

## Development Progress

### Phase 01 – Basic UniquePtr

- [x] Generic class template
- [x] Default constructor
- [x] Explicit parameterized constructor
- [x] Automatic resource destruction
- [x] Basic RAII tests

### Phase 02 – UniquePtr Ownership Semantics

- [x] Deleted copy constructor
- [x] Deleted copy assignment operator
- [x] Move constructor
- [x] Move assignment operator
- [x] Ownership transfer
- [x] Self-move assignment protection

### Phase 03 – UniquePtr Interface

- [x] `get()`
- [x] `operator bool()`
- [x] `operator*()`
- [x] `operator->()`
- [x] `release()`
- [x] `reset()`
- [x] `makeUnique()`
- [x] Perfect forwarding

### Phase 04 – SharedPtr Implementation

- [x] Generic class template
- [x] Default constructor
- [x] Explicit parameterized constructor
- [x] Control block implementation
- [x] Strong reference counting
- [x] Copy constructor
- [x] Copy assignment operator
- [x] Move constructor
- [x] Move assignment operator
- [x] Automatic resource destruction
- [x] Ownership release helper
- [x] Pointer access operators
- [x] `use_count()`
- [x] `reset()`
- [x] `swap()`
- [x] Copy-and-swap technique
- [x] Control block allocation exception handling

### Phase 05 – WeakPtr Implementation

- [x] Generic class template
- [x] Default constructor
- [x] Construction from SharedPtr
- [x] Weak reference counting
- [x] Copy constructor
- [x] Copy assignment operator
- [x] Move constructor
- [x] Move assignment operator
- [x] Weak ownership release
- [x] `use_count()`
- [x] `expired()`
- [x] `lock()`
- [x] `reset()`
- [x] `swap()`

### Phase 06 – Circular Ownership

- [x] Circular ownership demonstration
- [x] Shared ownership cycle analysis
- [x] Circular ownership prevention using WeakPtr
- [x] Resource lifetime demonstration
- [x] Control block lifetime demonstration

### Phase 07 – Unit Testing

- [x] UniquePtr test suite
- [x] SharedPtr test suite
- [x] WeakPtr test suite
- [x] Constructor and destructor tests
- [x] Copy semantics tests
- [x] Move semantics tests
- [x] Ownership transfer tests
- [x] Reference counting tests
- [x] Resource lifetime tests
- [x] Self-assignment tests
- [x] Empty pointer tests
- [x] Reset and swap tests
- [x] Weak pointer expiration tests
- [x] Weak pointer locking tests
- [x] Circular ownership prevention tests
- [ ] Final verification of all test suites
- [ ] Full sanitizer validation

## Unit Testing

The project includes 90 prepared unit tests using the standard C++ `assert()` mechanism.

| Test Suite | Number of Tests |
|---|---:|
| UniquePtr | 30 |
| SharedPtr | 35 |
| WeakPtr | 25 |
| **Total** | **90** |

The test suites cover:

- Constructors and destructors.
- RAII and automatic resource cleanup.
- Copy and move semantics.
- Ownership transfer.
- Resource identity.
- Reference counting.
- Resource lifetime.
- Pointer access operators.
- Empty and moved-from states.
- Self-assignment.
- Resource replacement.
- Ownership exchange.
- Weak pointer expiration.
- Temporary shared ownership.
- Circular ownership prevention.

Each test suite uses a dedicated test runner that reports individual test results.

Example output after a successful execution:

```
[RUN]  Default Constructor
[PASS] Default Constructor

[RUN]  Parameterized Constructor
[PASS] Parameterized Constructor

[RUN]  Copy Constructor
[PASS] Copy Constructor
```

Assertions must remain enabled when running the test suites.

## Requirements

- C++17 or later.
- GCC, Clang, or another compatible C++ compiler.
- A terminal or command prompt.
- Git for version control.

No external libraries are required.

## Build and Run Tests

Clone the repository or download the source code, then open a terminal in the project root directory.

### UniquePtr Tests

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/UniquePtrTests.cpp -o UniquePtrTests.exe
```

On Windows:

```cmd
.\UniquePtrTests.exe
```

### SharedPtr Tests

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/SharedPtrTests.cpp -o SharedPtrTests.exe
```

On Windows:

```cmd
.\SharedPtrTests.exe
```

### WeakPtr Tests

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/WeakPtrTests.cpp -o WeakPtrTests.exe
```

On Windows:

```cmd
.\WeakPtrTests.exe
```

### Circular Ownership Demonstration

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/CircularOwnership.cpp -o CircularOwnership.exe
```

On Windows:

```cmd
.\CircularOwnership.exe
```

The circular ownership demonstration may intentionally retain resources to illustrate the limitations of shared ownership cycles.

### Run All Tests

On Windows, use the provided batch script:

```cmd
.\run_tests.bat
```

The script compiles and executes the three test suites and stops if compilation or execution fails.

## Memory Safety Validation

AddressSanitizer and UndefinedBehaviorSanitizer can be used to detect memory management errors on supported compiler configurations.

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -fno-omit-frame-pointer tests/SharedPtrTests.cpp -o SharedPtrSan.exe
```

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -fno-omit-frame-pointer tests/WeakPtrTests.cpp -o WeakPtrSan.exe
```

These tools help identify issues such as:

- Use-after-free.
- Double deletion.
- Invalid memory access.
- Undefined behavior.
- Memory leaks, where leak detection is supported.

Passing unit tests alone does not guarantee complete memory safety.

## C++ Concepts Demonstrated

| Concept | Application |
|---|---|
| RAII | Automatic resource management |
| Templates | Generic smart pointer implementation |
| Raw pointers | Internal resource access |
| Dynamic memory | Resource and control block allocation |
| Constructors | Resource acquisition |
| Destructors | Automatic resource cleanup |
| Rule of Five | Ownership-aware special member functions |
| Move semantics | Ownership transfer |
| Copy semantics | Shared ownership |
| Reference counting | Resource lifetime tracking |
| Operator overloading | Pointer-like behavior |
| Const correctness | Safe interface design |
| Variadic templates | Generic factory function |
| Perfect forwarding | Efficient argument forwarding |
| Exception handling | Allocation failure management |
| Copy-and-swap | Safe assignment |
| Forward declarations | Interdependent class definitions |
| Friend declarations | Controlled internal access |
| Object lifetime | Resource and control block management |
| Unit testing | Functional verification |

## Design Principles

The implementation follows several important C++ design principles:

- Resource ownership should be explicit.
- Every dynamically allocated resource should have a clearly defined owner.
- Resource lifetime should be managed automatically whenever possible.
- Copying and moving must preserve valid ownership relationships.
- Shared owners must reference the same control block.
- Non-owning observers must not extend resource lifetime.
- Resources must be destroyed exactly once.
- Allocation failures must not leave resources unmanaged.

## Limitations

This project is a simplified educational implementation and does not aim to provide full compatibility with the standard C++ smart pointers.

Current limitations include:

- No thread-safe atomic reference counting.
- No custom deleter support.
- No custom allocator support.
- No specialized array ownership support.
- No aliasing constructors.
- No `enable_shared_from_this` implementation.
- No optimized single-allocation `makeShared()` implementation.
- Advanced exception safety and control block destruction edge cases require further validation.

For production software, use the smart pointers provided by the C++ Standard Library.

## Future Improvements

- [ ] Implement `makeShared()`.
- [ ] Add custom deleter support.
- [ ] Add array specialization.
- [ ] Add atomic reference counting.
- [ ] Improve control block lifetime safety.
- [ ] Add allocation failure tests.
- [ ] Add advanced exception safety tests.
- [ ] Add CMake build configuration.
- [ ] Add GitHub Actions for automated testing.
- [ ] Add performance benchmarks against standard smart pointers.
- [ ] Complete sanitizer and memory leak validation.

## Technologies

- C++17
- GCC / G++
- Standard Template Library
- Git
- GitHub
- Visual Studio Code

## Project Status

Core implementation completed, with final testing and memory safety validation in progress.

This project was developed to strengthen practical knowledge of modern C++, low-level memory management, ownership semantics, and resource lifetime.

It is intended for educational purposes and is not a replacement for the standard C++ smart pointers.

## Author

**Dardan Nuredini**

Developed as a personal C++ learning and portfolio project.
