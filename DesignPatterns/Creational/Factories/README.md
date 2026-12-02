# Factory Patterns

Factory patterns move object creation behind a function or creator interface. They help clients work with products without embedding every construction detail in client code. “Simple Factory” is a common idiom; Factory Method and Abstract Factory are GoF patterns.

## Simple Factory

**Definition:** one factory function chooses a concrete product from an input or condition.

**Example:** `vehicleFactory` creates `Car`, `Bike`, or `Truck` in [`simple_factory.cpp`](simple_factory.cpp).

**Use it when:** the choice is small, centralized, and unlikely to need a different creator for each product.

**Advantages:** one place owns the selection; client code stays shorter; easy to understand.

**Disadvantages:** adding a product usually changes the factory; a growing selection can become a large conditional.

**Avoid it when:** object creation needs subclass-specific variation or families of related products.

## Factory Method

**Definition:** a creator declares a factory method, and concrete creator subclasses override it to choose the product.

**Roles in [`factory_method.cpp`](factory_method.cpp):** `VehicleFactory` is the creator; `CarFactory`, `BikeFactory`, and `TruckFactory` are concrete creators; `Vehicle` and its subclasses are product types.

**Use it when:** different creator types should decide what to construct while client workflow stays expressed in terms of a creator/product abstraction.

**Advantages:** creation decisions can vary by creator; client code can use common interfaces; new creator/product pairs can be added without editing the creator base class.

**Disadvantages:** adds factory subclasses and indirection; choosing which concrete creator to instantiate still has to happen somewhere.

**Avoid it when:** a small conditional factory is clearer and there is no meaningful creator variation.

## Abstract Factory

**Definition:** an abstract factory creates a family of related products without exposing their concrete classes to the client.

**Roles in [`abstract_factory.cpp`](abstract_factory.cpp):** `GUIFactory` is the abstract factory; `WindowsFactory` and `MacFactory` create matching `Button` and `Checkbox` products.

**Use it when:** clients must use products from one consistent family, such as platform-specific UI components.

**Advantages:** keeps related products consistent; client depends on product/factory interfaces; concrete families can be swapped together.

**Disadvantages:** adding a new family is straightforward, but adding a new product category often requires changing every factory; introduces several interfaces and classes.

**Avoid it when:** there is only one product type or the product families do not need to vary together.

## Compare and choose

| Pattern | What varies | Choose it when |
|---|---|---|
| Simple Factory | Product choice inside one function | Creation logic is small and centralized |
| Factory Method | Creator subclass chooses a product | Creator types have different creation behavior |
| Abstract Factory | Concrete family of related products | Products must be selected as a matching set |

Factories add indirection; they do not automatically make a design scalable or follow SOLID. Start with the simplest creation approach that isolates a real source of change. The [quick reference](factory_method_quick_reference.md) summarizes the roles.

## Build

Run from this directory, compiling one example at a time:

```powershell
g++ -std=c++17 -Wall -Wextra simple_factory.cpp -o simple_factory.exe
.\simple_factory.exe
```

Substitute `factory_method.cpp` or `abstract_factory.cpp` for the other examples.
