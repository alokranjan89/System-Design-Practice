# Singleton

## Definition

Singleton restricts a class to one shared instance and provides a way to access it. In C++, a private constructor and a static accessor are common parts of the implementation.

## Problem it solves

It prevents callers from independently creating multiple instances when the program truly requires one shared object. It does not make the object's operations thread-safe, and it introduces global state.

## Roles and flow

| Role | Example |
|---|---|
| Singleton class | `Singleton` in `singleton.cpp` and `singleton_example.cpp` |
| Shared service | `Logger` in `logger.cpp` |
| Client | `main()` calls the accessor and uses the returned instance |

The constructor controls creation; the accessor returns the shared instance. The function-local-static examples initialize on first access and use C++11's thread-safe static initialization guarantee.

## When to use

- One process-wide instance is a real requirement, such as a single configuration registry.
- Passing the dependency through constructors or function parameters is impractical for a specific reason.

## Advantages

- Centralizes creation of the shared object.
- Prevents accidental creation of multiple instances through the public API.
- Function-local static initialization is concise and thread-safe during construction in modern C++.

## Disadvantages

- Global access hides dependencies and makes isolated tests harder.
- Shared mutable state can create concurrency problems.
- Lifetime and shutdown ordering can be difficult when other global objects use it.
- It can make replacing the implementation harder.

## Avoid it when

An ordinary object passed to its users is simpler, or when the class has no requirement to be unique. A Singleton is not automatically a safe database connection pool or a thread-safe service.

## Examples and build

- [`singleton.cpp`](singleton.cpp): basic example.
- [`singleton_example.cpp`](singleton_example.cpp): function-local static example.
- [`singleton_variants.cpp`](singleton_variants.cpp): alternative implementations and notes.
- [`logger.cpp`](logger.cpp): logger example.

Compile one source file from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra singleton_example.cpp -o singleton_example.exe
.\singleton_example.exe
```
