# Prototype

## Definition

Prototype creates a new object by copying an existing configured object. The object being copied is the prototype; a clone operation returns a separate object with corresponding initial state.

## Problem it solves

It can avoid repeating complex initialization when many similar objects are needed, or when the concrete type is only known at runtime. Copying is only useful if its semantics are well defined.

## Roles and flow

| Role | Example |
|---|---|
| Prototype contract | `Cloneable` in `prototype.cpp` |
| Concrete prototype | `NPC`, which implements `clone()` |
| Client | Creates/configures a template, clones it, and customizes the clone |
| Standalone concrete prototype | `Character` in `game.cpp` |

The client calls `clone()` on a configured object and receives a new object. In `prototype.cpp`, the clone uses a copy constructor.

## When to use

- Initialization is expensive or has many repeated setup steps.
- New objects should start with the state of a configured template.
- The concrete object type is selected at runtime and should clone itself polymorphically.

## Advantages

- Reuses configured state without repeating setup code.
- Can create objects without coupling the client to each concrete constructor.
- Clones can be customized independently when copying is implemented correctly.

## Disadvantages

- Shallow copies can accidentally share mutable data or resources.
- Correct deep-copy behavior may be difficult for complex object graphs.
- Copying can be more expensive or less clear than ordinary construction.
- The example uses raw pointers for clones, so ownership and deletion are manual.

## Avoid it when

Construction is simple, or the object owns resources whose copy semantics are unclear. Define whether cloning is shallow or deep before relying on it.

## Examples and build

- [`prototype.cpp`](prototype.cpp): cloneable NPC template.
- [`game.cpp`](game.cpp): clone and customize a character.

Compile one file at a time from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra prototype.cpp -o prototype.exe
.\prototype.exe
```
