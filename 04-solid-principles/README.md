# SOLID Principles: Complete Summary (S, O, L, I, D)

> **SOLID** = five design rules that make object-oriented code easier to maintain, extend, and reuse.
> Based on Lecture 6 notes. Sections on **SRP** and **OCP** are expanded with my own examples (marked below), since the notes only gave one-line recaps.

---

## 1. The Five Principles at a Glance

| Letter | Principle                   | One-line meaning                                                               |
| ------ | --------------------------- | ------------------------------------------------------------------------------ |
| **S**  | Single Responsibility (SRP) | A class should have only **one reason to change**                              |
| **O**  | Open/Closed (OCP)           | **Open for extension, closed for modification**                                |
| **L**  | Liskov Substitution (LSP)   | A subclass must be able to **replace its parent** without breaking the program |
| **I**  | Interface Segregation (ISP) | Don't force classes to depend on methods they **don't use**                    |
| **D**  | Dependency Inversion (DIP)  | Depend on **abstractions**, not concrete classes                               |

---

## 2. S: Single Responsibility Principle (SRP)

> **"A class should have only one reason to change."**

**Simple idea:** one class = one job. If a class does many unrelated things, a change to any one of them can break the others.

*(The notes only give the definition. The example below is my own illustration.)*

**Bad: one class doing three jobs**

```cpp
class Invoice {
public:
    double calculateTotal() { ... }   // business logic
    void   printInvoice()   { ... }   // printing/formatting
    void   saveToDatabase() { ... }   // storage
};
```

If the printing format, the tax rules, or the database changes, you must edit this same class.

**Good: split by responsibility**

```cpp
class Invoice        { double calculateTotal() { ... } };
class InvoicePrinter { void print(const Invoice& i) { ... } };
class InvoiceRepository { void save(const Invoice& i) { ... } };
```

**Benefits:** easier to understand, test, and change without side effects.

---

## 3. O: Open/Closed Principle (OCP)

> **"Software entities (classes, modules, functions) should be open for extension but closed for modification."**

**Simple idea:** you should be able to **add new behavior** by writing **new code**, without **editing old, working code**.

*(The notes only give the definition. The example below is my own illustration.)*

**Bad: every new type means editing the old function**

```cpp
double getDiscount(string customerType) {
    if (customerType == "regular") return 0.05;
    if (customerType == "premium") return 0.10;
    // adding "student" means editing this function again
}
```

**Good: extend with new classes instead**

```cpp
class Discount {
public:
    virtual double get() = 0;
};
class RegularDiscount : public Discount { double get() override { return 0.05; } };
class PremiumDiscount : public Discount { double get() override { return 0.10; } };
class StudentDiscount : public Discount { double get() override { return 0.15; } };  // new, nothing old touched
```

**Benefits:** less risk of breaking working code, easy to add features. This works through **abstraction and polymorphism** from earlier lectures.

---

## 4. L: Liskov Substitution Principle (LSP), Deep Dive

> **"Objects of a superclass should be replaceable with objects of a subclass without affecting the correctness of the program."**

### Why does LSP break so often?

Inheritance guarantees a child has the **same methods** as its parent, but not the **same behavior**. A child might throw surprise exceptions, change return values, or ignore the parent's promises, and then the code using it fails.

### The 3 groups of LSP rules

Think of these as a **checklist** when designing a class hierarchy.

---

### A. Signature Rules (the method's "shape")

| Rule                 | What it says                                                                           | Example                                                                                      |
| -------------------- | -------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| **Argument rule**    | Child's method must accept the **same or a broader** argument type                     | Parent takes `String`, so the child can take `String` or `Object`, never `Integer`           |
| **Return type rule** | Child must return the **same or a narrower (sub)type**                                 | Parent returns `Animal`, so the child can return `Dog`, but not `Object`                     |
| **Exception rule**   | Child may throw **fewer or more specific** exceptions, never broader or unrelated ones | Parent throws `RuntimeError`, so the child can throw a subtype of it, not an unrelated error |

---

### B. Property Rules (what must stay true)

| Rule                   | What it says                                                             | Example                                                                                           |
| ---------------------- | ------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------- |
| **Class invariant**    | A condition that's always true in the parent must stay true in the child | `BankAccount` requires `balance >= 0`. A `CheatAccount` allowing negative balances **breaks LSP** |
| **History constraint** | A child can't remove or disable things clients expect to always work     | A `FixedDepositAccount` that throws an error on every withdrawal **breaks LSP**                   |

---

### C. Method Rules (before and after a method runs)

| Rule                                          | What it says                                                                   | Direction        |
| --------------------------------------------- | ------------------------------------------------------------------------------ | ---------------- |
| **Precondition** (what must be true *before*) | Child can **weaken** it (accept more), never **strengthen** it (demand more)   | Be more relaxed  |
| **Postcondition** (what must be true *after*) | Child can **strengthen** it (promise more), never **weaken** it (promise less) | Be more generous |

**Precondition example:**
- Parent accepts `0 ≤ x ≤ 5`
- Child accepts `0 ≤ x ≤ 10` (weaker, so OK)
- Child accepts `0 ≤ x ≤ 3` (stronger, so **not OK**, because a client sending `x = 7` would fail)

**Postcondition example:**
- Parent's `brake()` promises "speed decreases"
- A `HybridCar` that also recharges the battery (stronger, so OK)
- A child that leaves speed unchanged (weaker, so **not OK**)

### Memory trick
- **Inputs** (arguments, preconditions): child can be **more accepting**
- **Outputs** (return types, postconditions): child can be **more specific/promising**

### LSP takeaways
- Don't just check that the code **compiles**. Check that the child **behaves** like its parent.
- Violations show up as unexpected exceptions, wrong return values, or broken invariants.

---

## 5. I: Interface Segregation Principle (ISP)

> **"Clients should not be forced to depend on interfaces they do not use."**

**Simple idea:** many **small, specific** interfaces are better than one **big, do-everything** interface.

### The problem: "Fat" interfaces

If one interface includes every possible method (for example, both 2D and 3D shape operations), classes are forced to implement methods they don't need. Those methods end up as **empty stubs or throw exceptions**, which hurts maintainability and goes against SRP.

### Example: Shapes

**Bad (fat interface)**, my illustration of what the notes describe:

```cpp
class Shape {
public:
    virtual double area() = 0;
    virtual double volume() = 0;   // Square/Rectangle have no volume!
};
```

`Square` and `Rectangle` are forced to implement `volume()`, even though it makes no sense for them.

**Good (segregated into two interfaces):**

```cpp
class TwoDShape {
public:
    virtual double area() = 0;
};
class Square    : public TwoDShape { ... };
class Rectangle : public TwoDShape { ... };

class ThreeDShape {
public:
    virtual double area() = 0;
    virtual double volume() = 0;
};
class Cube : public ThreeDShape { ... };
```

### Benefits
- Each class implements only what it actually uses
- Cleaner code that follows SRP
- No pointless stubs or exceptions

---

## 6. D: Dependency Inversion Principle (DIP)

> 1. **High-level modules should not depend on low-level modules.** Both should depend on **abstractions**.
> 2. **Abstractions should not depend on details.** Details should depend on abstractions.

**In plain words:** don't hard-wire your main logic to specific tools. Connect them through an interface.

### The problem: direct coupling

`UserService` (high-level) directly uses `SqlDatabase` and `MongoDatabase` (low-level).

- The two are **tightly coupled**
- Swapping MongoDB for Cassandra means **editing `UserService`**, which also violates OCP

### The solution: add an abstraction in the middle

**Step 1. Define an abstraction**
```cpp
class Persistence {
public:
    virtual void save(const User& u) = 0;
};
```

**Step 2. Low-level classes implement it**
```cpp
class SqlDatabase   : public Persistence { /* override save(...) */ };
class MongoDatabase : public Persistence { /* override save(...) */ };
```

**Step 3. High-level class depends only on the abstraction**
```cpp
class UserService {
private:
    Persistence* db;                       // injected dependency
public:
    UserService(Persistence* p) : db(p) { }
    void storeUser(const User& u) { db->save(u); }
};
```

### Dependency Injection

The database is **passed in from outside** when you create the object:

```cpp
UserService s1(new SqlDatabase(...));
UserService s2(new MongoDatabase(...));
// Later: new CassandraDatabase(...). UserService never changes!
```

### Real-world analogy

A **CEO** doesn't give orders to each developer directly. A **manager** (the abstraction) passes along requirements. The CEO depends only on the manager, so you can swap developers without changing how the CEO works.

---

## 7. Final Thoughts & Trade-offs

- SOLID principles are **guidelines, not strict laws**.
- Business needs or performance may require breaking them sometimes.
- If you break a principle, make sure it's for a **good reason** (such as performance) and **document why**.
- Following them generally gives code that is **maintainable, scalable, and extensible**, but balance is key.

---

## 8. Quick Recap Table

| Principle | Core idea                                    | Red flag it fixes                                           |
| --------- | -------------------------------------------- | ----------------------------------------------------------- |
| **SRP**   | One class, one job                           | A class that changes for many unrelated reasons             |
| **OCP**   | Add new code, don't edit old code            | Long `if-else` chains that grow with every new type         |
| **LSP**   | Child must truly behave like its parent      | Subclass throws surprise errors or breaks parent's promises |
| **ISP**   | Many small interfaces > one fat interface    | Empty or exception-throwing methods                         |
| **DIP**   | Depend on abstractions, not concrete classes | Changing a database forces changes in business logic        |