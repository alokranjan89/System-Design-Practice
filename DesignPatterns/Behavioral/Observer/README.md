# Observer

## Definition

Observer creates a one-to-many relationship: when a subject publishes an update, its registered observers are notified.

## Problem it solves

Without Observer, a publisher may need direct knowledge of every object that reacts to an event. This couples the publisher to its consumers and makes new reactions harder to add.

## Roles and flow

[`youtube_notification.cpp`](youtube_notification.cpp) models a channel and subscribers.

| Role | Responsibility in the example |
|---|---|
| Subject interface / concrete subject | `IChannel` / `YouTubeChannel` stores observers and publishes a new video |
| Observer interface / concrete observer | `ISubscriber` / `Subscriber` receive the update |
| Client | `main()` creates the channel and subscribers, then registers them |

The client subscribes observers; the channel later broadcasts the event through the shared observer interface.

## When to use

- Several independent objects need to react to the same event.
- Subscribers should be added or removed while the program runs.
- The publisher should not depend on the consumers' concrete classes.

## Advantages

- Reduces direct coupling between publisher and subscribers.
- Supports dynamic subscription and multiple reactions to one event.
- New observer types can be added behind the common interface.

## Disadvantages

- A single event can trigger indirect behavior that is harder to trace.
- Subscription lifetime must be managed to avoid stale references or missed cleanup.
- Notification order and behavior when observers change the subject need clear rules.

## Avoid it when

There is one fixed consumer and a direct call is clearer. Observer is in-process object notification; it does not provide durable delivery, retries, or distributed messaging by itself.

## Build

From this directory:

```powershell
g++ -std=c++17 -Wall -Wextra youtube_notification.cpp -o youtube_notification.exe
.\youtube_notification.exe
```
