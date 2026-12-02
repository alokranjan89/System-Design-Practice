# Iterator

## Definition

Iterator provides a way to visit a collection's elements one at a time without making the client manage the collection's traversal state.

## Problem it solves

Direct indexing or knowledge of internal storage ties client code to a particular collection. An iterator moves traversal state and operations behind a small interface.

## Roles and flow

| Role | Example in `iterator.cpp` |
|---|---|
| Iterator interface | `Iterator` declares `hasNext()` and `next()` |
| Concrete iterator | `BookIterator` tracks the current index |
| Collection | `BookCollection` stores books and supplies access |
| Client | `main()` requests and uses the iterator |

The client asks whether an element remains, retrieves the next element, and repeats until traversal ends.

## When to use

- Collection traversal should be separated from client logic.
- Several collection types should expose a common traversal API.
- Multiple traversal orders or independent traversal positions are needed.

## Advantages

- Hides traversal details from clients.
- Keeps traversal state in the iterator.
- Allows separate traversal approaches without changing the collection interface.

## Disadvantages

- Adds iterator types and API surface.
- Behavior can be unclear if the collection changes during iteration.
- A custom iterator may duplicate functionality already provided by a language library.

## Avoid it when

A normal loop, range-based `for`, or standard C++ iterator is sufficient. Prefer STL iterators for standard containers unless the example is specifically teaching the pattern.

## Examples and build

| File | Example |
|---|---|
| [`iterator.cpp`](iterator.cpp) | Book collection (start here) |
| [`student.cpp`](student.cpp) | Student collection |
| [`product.cpp`](product.cpp) | Product collection |
| [`music.cpp`](music.cpp) | Playlist traversal |
| [`employee.cpp`](employee.cpp) | Employee collection |

Compile one file from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra iterator.cpp -o iterator.exe
.\iterator.exe
```
