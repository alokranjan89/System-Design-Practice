# Mediator

## Definition

Mediator centralizes communication rules among a group of objects. Colleagues send requests to a mediator instead of referring to one another directly.

## Problem it solves

Many direct connections create a web of dependencies: changing one object's communication behavior can require changes in several others. A mediator moves coordination into one place.

## Roles and flow

In [`mediator.cpp`](mediator.cpp):

| Role | Class | Responsibility |
|---|---|---|
| Mediator interface | `Mediator` | Defines the communication operation |
| Concrete mediator | `ChatRoom` | Keeps users and forwards messages |
| Colleague | `User` | Sends and receives messages through the mediator |
| Client | `main()` | Creates the chat room and users, then registers them |

The sender asks the mediator to distribute a message; the mediator decides which other colleagues receive it. [`airport.cpp`](airport.cpp) shows an airport control-tower scenario.

## When to use

- Several objects have many-to-many communication.
- Coordination rules should change independently from colleague classes.
- Direct dependencies are making the interaction flow hard to extend.

## Advantages

- Reduces direct coupling between colleagues.
- Makes interaction rules visible in one coordinator.
- Colleagues can remain focused on their own work.

## Disadvantages

- The mediator can become a large “god object” containing too many rules.
- Colleagues depend on the mediator, so coupling is relocated rather than eliminated.
- Indirect calls can make control flow harder to trace.

## Avoid it when

Only a small number of objects have simple interactions; direct calls may be easier to understand.

## Build

From this directory:

```powershell
g++ -std=c++17 -Wall -Wextra mediator.cpp -o mediator.exe
.\mediator.exe
```
