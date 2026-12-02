# Decorator

Decorator adds behavior to an object by wrapping it in another object that implements the same interface. Wrappers can be combined at runtime, so optional features do not need a separate subclass for every combination.

## Roles in `mario.cpp`

| Role | Class | Responsibility |
|---|---|---|
| Component | `Character` | Common interface for the base object and wrappers |
| Concrete component | `Mario` | Base character |
| Decorator | `CharacterDecorator` | Holds and delegates to another `Character` |
| Concrete decorators | `HeightUp`, `GunPowerUp`, `StarPowerUp` | Add an ability to the wrapped character |

Follow `main()` as it wraps Mario with each power-up. Each decorator keeps the `Character` interface and builds on the wrapped object's abilities.

## When to use

Use Decorator when optional responsibilities should be added to individual objects at runtime and combinations should not require a subclass for every combination.

## Advantages

- Combines features dynamically through composition.
- Adds behavior without modifying the component class.
- Keeps each added behavior in a focused wrapper.

## Disadvantages

- Adds wrapper objects and indirection.
- Deeply nested wrappers can be difficult to inspect and debug.
- Wrapping can affect object identity or behavior that depends on the concrete type.

## Avoid it when

There are only a few fixed variants and a simple class or function is easier to understand. Decorator preserves the component interface; Adapter changes the interface presented to the client.

## Build

Run from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra mario.cpp -o mario.exe
.\mario.exe
```
