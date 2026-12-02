# State

## Definition

State lets an object's behavior change when its internal state changes. The context delegates an operation to its current state object; state transitions select which behavior handles the next operation.

## Problem it solves

Repeated conditionals for each state can mix state-specific rules into one context class. As states and operations grow, it becomes harder to see which actions are valid and what each action does.

## Roles and flow

In [`vending.cpp`](vending.cpp):

| Role | Class | Responsibility |
|---|---|---|
| Context | `VendingMachine` | Holds the current state and delegates actions |
| State interface | `State` | Declares the operations supported in each state |
| Concrete states | `NoMoneyState`, `HasMoneyState`, `ProductSelectedState` | Implement state-specific actions and transitions |
| Client | `main()` | Calls the vending machine's operations |

The machine delegates `insertMoney()`, `selectProduct()`, or `dispense()` to its current state. A state may update the machine to the next state.

## When to use

- The same operation has different rules depending on the object's current state.
- State checks are repeated across methods and transitions should be explicit.
- State-specific behavior is complex enough to deserve its own unit.

## Advantages

- Keeps behavior and rules for each state together.
- Makes allowed transitions more explicit.
- Reduces large conditional blocks in the context.

## Disadvantages

- Adds a class per state and more indirection.
- State transitions can be spread across state classes and harder to audit.
- May be unnecessary overhead for a few trivial states.

## Avoid it when

A small enum and a short conditional are easier to read. Do not create state classes solely because a class has a state field.

## Build

From this directory:

```powershell
g++ -std=c++17 -Wall -Wextra vending.cpp -o vending.exe
.\vending.exe
```
