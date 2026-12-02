# Strategy

## Definition

Strategy puts interchangeable algorithms behind a common interface. A context delegates the variable part of its work to the selected strategy.

## Problem it solves

When one task has several implementations, conditionals inside the context can grow and mix each algorithm with its caller. Strategy separates the implementations and makes the choice explicit.

## Roles and flow

| Role | Example |
|---|---|
| Strategy interface | `PaymentStrategy` or `NotificationStrategy` |
| Concrete strategies | `CreditCardPayment`, `UpiPayment`, `PaypalPayment`; `EmailNotification`, `SMSNotification`, `WhatsAppNotification` |
| Context | `ShoppingCart` or `NotificationService` |
| Client | `main()` selects/configures the behavior and invokes the context |

The context calls the common strategy operation; the concrete strategy performs the selected behavior.

## When to use

- Several algorithms solve the same task and the caller needs to choose among them.
- The behavior may vary by configuration, request, or runtime condition.
- You want to test or replace each algorithm independently.

## Advantages

- Separates each algorithm from the context that uses it.
- Avoids putting every implementation into one conditional-heavy class.
- Makes swapping implementations straightforward when they share a suitable interface.

## Disadvantages

- Adds strategy types and object wiring.
- Client code still needs a rule for selecting the right strategy.
- A shared interface may be awkward if the algorithms do not actually have compatible inputs and results.

## Avoid it when

There is only one fixed behavior, or a small conditional is clearer than a family of classes. Strategy supports extension but does not guarantee the rest of the system never needs modification.

## Examples and build

- [`payment.cpp`](payment.cpp): payment methods.
- [`notification.cpp`](notification.cpp): notification channels.

Compile one source file from this directory:

```powershell
g++ -std=c++17 -Wall -Wextra payment.cpp -o payment.exe
.\payment.exe
```
