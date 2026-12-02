# Builder

## Definition

Builder constructs an object through a series of named steps, then returns the completed object. It separates the construction process from the product's use.

## Problem it solves

A constructor with many optional arguments can be hard to read and easy to call incorrectly. Builder makes each chosen option visible at the call site and can validate required settings before returning the object.

## Roles and flow

| Role | Responsibility | Example |
|---|---|---|
| Product | Final object | `Computer` in `builder.cpp`; `Pizza` in `pizza.cpp` |
| Builder | Collects settings and constructs the product | `ComputerBuilder`; `PizzaBuilder` |
| Client | Chooses steps and asks for the final product | `main()` |

Client creates a builder, sets options, calls `build()`, then uses the returned product.

## When to use

- An object has many optional settings or valid configurations.
- A long parameter list makes construction calls unclear.
- Construction requires ordered steps or validation before completion.

## Advantages

- Construction calls name the options being set.
- Different configurations can share the same construction interface.
- Required fields can be checked in `build()`.

## Disadvantages

- Adds builder types and repeated setter code.
- Can be unnecessary for small objects with a few required values.
- A mutable/reused builder can retain old settings unless reset or used carefully.

## Avoid it when

A regular constructor or aggregate initialization is already clear and safe. Builder is not automatically better for every object with more than one field.

## Examples and build

- [`builder.cpp`](builder.cpp): computer configuration.
- [`pizza.cpp`](pizza.cpp): pizza with optional toppings.

Compile one file at a time from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra builder.cpp -o builder.exe
.\builder.exe
```
