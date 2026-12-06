# Strategy Design Pattern

The **Strategy pattern** is a behavioral pattern that defines a family of algorithms or behaviors, puts each one behind a common interface, and lets a client choose or replace the implementation without changing the client.

## Files

| File | Purpose |
| --- | --- |
| [`strategy-design-pattern.cpp`](./strategy-design-pattern.cpp) | Demonstrates independently configurable robot behaviors: walking, talking, and flying. |
| [`payment-system.cpp`](./payment-system.cpp) | Demonstrates selecting and changing a payment method at runtime. |
| [`uml-diagram.png`](./uml-diagram.png) | Class diagram for the pattern. |
| [`conclusion.png`](./conclusion.png) | Summary diagram. |

## The Main Idea

Instead of putting every possible behavior in a class and branching on its type, define an interface for the behavior and implement each variation separately:

```text
Context (PaymentProcessor) HAS-A PaymentStrategy
Concrete strategies (EsewaPayment, KhaltiPayment, UPIPayment)
    IMPLEMENT PaymentStrategy
```

The context delegates the operation to its current strategy. It depends on the abstraction, not on a specific payment provider.

In the robot example, the behaviors are split into separate interfaces (`WalkableRobot`, `TalkableRobot`, and `FlyableRobot`). A robot can combine capabilities independently, so a new robot type does not need a subclass for every possible combination.

## Key Points to Remember

- **Encapsulate what varies.** Put each interchangeable algorithm or behavior in its own strategy implementation.
- **Program to an interface.** The context should call the strategy abstraction, not check which concrete strategy it received.
- **Prefer composition over inheritance for variable behavior.** The context *has a* strategy and delegates work to it; it does not inherit every behavior variation.
- **Strategies should be interchangeable.** Implementations of the same interface must honor its contract.
- **A strategy can be replaced at runtime.** The payment example changes providers using `changePaymentStrategy()`.
- **Keep responsibilities focused.** The context coordinates the operation; the strategy performs the selected behavior.
- **The pattern supports the Open/Closed Principle.** A new strategy can usually be added without modifying the context.
- **Use it when behavior varies or needs to be selected independently.** It is unnecessary overhead when there is only one stable algorithm and no need to vary it.

## C++ Notes

- A polymorphic strategy interface should have a **virtual destructor** so deleting a concrete strategy through a base pointer is safe.
- Use clear ownership. `payment-system.cpp` stores its strategy in `std::unique_ptr`, which expresses ownership and lets the processor safely replace the strategy.
- The payment processor checks for a missing strategy and reports it with an exception instead of silently doing nothing.
- `strategy-design-pattern.cpp` uses raw pointers for its robot behaviors as a simple illustration. In production code, define who owns those objects and prefer an ownership-aware approach such as `std::unique_ptr` or suitable shared references. Polymorphic base classes that may be deleted through base pointers need virtual destructors.

## Quick Reminder

**Strategy = interchangeable behavior + a shared interface + delegation from a context.**

If adding a new variation means editing a growing `if`/`switch` statement in the context, consider whether that variation should be a strategy.
