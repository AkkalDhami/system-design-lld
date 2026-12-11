# Factory Design Patterns

Factory patterns centralize object creation behind an interface. They separate the code that **uses** objects from the code that **creates** them, so the client does not need to know every concrete class or construction detail.

This folder demonstrates three levels of increasing flexibility:

```text
Simple Factory -> Factory Method -> Abstract Factory
```

## Files

| File | Purpose |
| --- | --- |
| [`simple-factory.cpp`](./simple-factory.cpp) | Creates one kind of burger through a factory method that selects a concrete burger with `if`/`else`. |
| [`factory-method.cpp`](./factory-method.cpp) | Defines a factory interface and lets each concrete factory decide which family of burgers to create. |
| [`abstract-factory.cpp`](./abstract-factory.cpp) | Creates families of related products: burgers and garlic bread from the same meal factory. |
| [`abstract-factory-uml.png`](./abstract-factory-uml.png) | UML diagram for the abstract factory example. |

## 1. Simple Factory

A simple factory moves object-creation logic into one place:

```text
Client -> BurgerFactory -> BasicBurger / StandardBurger / PremiumBurger
```

`BurgerFactory::createBurger()` receives a type and returns the matching `Burger` implementation. The client only works with the `Burger` interface.

The product family is still selected inside one `if`/`else` chain. This is easy for a small, stable set of types, but adding a type requires changing the factory.

## 2. Factory Method

A factory method puts creation behind an overridden operation:

```text
BurgerFactory
    |
    +-- SinghBurger  -> regular burgers
    |
    +-- KingBurger   -> wheat burgers
```

`SinghBurger` and `KingBurger` implement the same `BurgerFactory` interface but create different variations of a burger. The client can select a factory and then request a burger through the shared API.

This is useful when each concrete creator produces a corresponding hierarchy of products. It moves type-specific creation into subclasses instead of keeping all brands and types in one factory.

## 3. Abstract Factory

An abstract factory creates multiple related products together:

```text
MealFactory
    |
    +-- SinghBurger
    |       +-- regular Burger
    |       +-- regular GarlicBread
    |
    +-- KingBurger
            +-- wheat Burger
            +-- wheat GarlicBread
```

`MealFactory` declares creation methods for both `Burger` and `GarlicBread`. Choosing `KingBurger` consistently creates the wheat meal-family products. Choosing `SinghBurger` creates the regular meal-family products.

Use this pattern when objects must be used together and should come from a consistent family.

## Key Points to Remember

- **Separate creation from use.** The client should request an abstraction instead of constructing many concrete classes directly.
- **Simple Factory is a creation helper, not a formal GoF pattern name.** It centralizes construction and is often the first step toward Factory Method or Abstract Factory.
- **Factory Method creates one product family through subclassed factories.** Subclasses decide *which concrete product* to create.
- **Abstract Factory creates several related product types.** It ensures that one selected factory creates a compatible family.
- **Program to abstractions.** The client uses `Burger`, `GarlicBread`, or `MealFactory`, not concrete implementation names.
- **Construction decisions can still contain branches.** Each factory may use `if`/`switch`; the benefit is that this variation is isolated outside the client.
- **Adding a new product family often means implementing a new factory.** This may require updating the abstract factory interface if the set of product types changes.
- **Adding a new type can change existing factory code.** Factory patterns reduce coupling, but they do not eliminate all creation decisions.

## When to Use Each

| Pattern | Use when |
| --- | --- |
| Simple Factory | Creation has a few fixed cases and centralizing a constructor is enough. |
| Factory Method | Different creators must produce different implementations of one product type. |
| Abstract Factory | A client needs a set of related products that must remain compatible. |

Do not introduce a factory for every `new` expression. A factory adds interfaces and classes; use it when creation rules, product families, or future extension justify that extra structure.

## C++ Notes

- Base product and factory classes should use virtual destructors when objects may be deleted through base pointers.
- A factory should handle invalid input and return `nullptr` only when the caller checks it; otherwise the caller can dereference a null pointer.
- Prefer `std::unique_ptr` or `std::shared_ptr` for ownership instead of manually managing raw `new` pointers.
- `override` should be used on concrete factory methods so the compiler verifies the base interface.
- Pure virtual methods (`= 0`) prevent a base interface from being instantiated directly.

## Quick Reminder

**Factory patterns = centralize object creation + hide concrete types + create through abstractions.**

- Simple Factory: one place chooses a concrete product.
- Factory Method: subclasses choose a concrete product.
- Abstract Factory: one concrete factory creates a compatible family of products.
