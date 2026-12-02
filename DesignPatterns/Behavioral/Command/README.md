# Command

## Definition

Command packages a request as an object. The invoker triggers the command without knowing which receiver performs the work.

## Problem it solves

If a button or menu directly calls a particular service, the invoker becomes coupled to that service and action. A command gives the invoker one stable operation and moves the receiver call into a separate object.

## Roles and flow

In [`command.cpp`](command.cpp):

| Role | Class | Responsibility |
|---|---|---|
| Receiver | `Light` | Turns the light on or off |
| Command interface | `Command` | Declares `execute()` |
| Concrete command | `TurnOnCommand`, `TurnOffCommand` | Calls a receiver operation |
| Invoker | `RemoteControl` | Executes the configured command |
| Client | `main()` | Creates and wires the objects |

Client connects command to receiver and gives the command to the invoker. Invoker calls `execute()`; the command delegates to the receiver.

## When to use

- Invokers need to trigger different actions through one interface.
- Requests need to be stored, queued, logged, retried, or scheduled.
- Undo/redo is required and commands can capture the information needed to reverse an action.

## Advantages

- Separates the request sender from the receiver.
- Makes it possible to store and pass actions as data.
- New commands can often be added without changing the invoker.

## Disadvantages

- Adds command objects and wiring for each action.
- Client must choose and connect the correct command and receiver.
- Undo is not automatic; each command must define how to reverse its effect and account for intervening changes.

## Avoid it when

A direct method call is clear and there is no need to store, switch, queue, or otherwise manage requests independently.

## Other examples and build

- [`music_player.cpp`](music_player.cpp): play, pause, and stop commands.
- [`home_control.cpp`](home_control.cpp): smart-home commands.

Compile one file at a time from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra command.cpp -o command.exe
.\command.exe
```
