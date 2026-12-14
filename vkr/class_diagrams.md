# Диаграммы классов

В репозитории представлены три версии программы, которые последовательно развивают одну модель. Поэтому для них приведены отдельные небольшие диаграммы. В конце находится общая диаграмма расширенной предметной области.

## Версия 1. Ассоциативная связь

В первой версии класс `Model` содержит список объектов `Operation`. Модель использует операции при расчете платежного календаря.

```mermaid
classDiagram
    class Operation {
        -string name
        -int day
        -double amount
        +getDay() int
        +getAmount() double
    }

    class Model {
        -double initialBalance
        -int horizon
        -vector~Operation~ operations
        +addOperation(name, day, amount) void
        +printCalendar() void
    }

    Model "1" o-- "0..*" Operation : хранит
```

## Версия 2. Наследование

Во второй версии общие данные операции остаются в `Operation`. Поступления и выплаты представлены отдельными наследниками. Это позволяет хранить дополнительные данные и переопределять вывод информации.

```mermaid
classDiagram
    class Operation {
        #string name
        #int day
        #double amount
        +getDay() int
        +getAmount() double
        +showInfo() void
    }

    class Income {
        -string buyer
        +getAmount() double
        +showInfo() void
    }

    class Outcome {
        -string category
        +getAmount() double
        +showInfo() void
    }

    class Scenario {
        -double initialBalance
        -int horizon
        -vector~Operation*~ operations
        +addIncome(...) void
        +addOutcome(...) void
        +printCalendar() void
    }

    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- "0..*" Operation : хранит
```

## Версия 3. Полиморфизм

В третьей версии добавляется абстрактный класс `Risk`. Конкретный риск реализует метод `apply` и изменяет подходящие выплаты сценария.

```mermaid
classDiagram
    class Operation {
        #string name
        #int day
        #double amount
        +getDay() int
        +getAmount() double
        +getCategory() string
        +raiseAmount(percent) void
        +showInfo() void
    }

    class Income {
        -string buyer
        +getAmount() double
        +showInfo() void
    }

    class Outcome {
        -string category
        +getAmount() double
        +getCategory() string
        +showInfo() void
    }

    class Scenario {
        -double initialBalance
        -int horizon
        -vector~Operation*~ operations
        +addIncome(...) void
        +addOutcome(...) void
        +getOperations() vector
        +printCalendar() void
    }

    class Risk {
        <<abstract>>
        +apply(Scenario&)*
    }

    class RawMaterialPriceRisk {
        -double percent
        +apply(Scenario&) void
    }

    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- "0..*" Operation : хранит
    Risk <|-- RawMaterialPriceRisk
    RawMaterialPriceRisk ..> Scenario : изменяет
```

## Расширенная предметная область

Диаграмма соответствует классам, которые сейчас находятся в `vkr/expanded_model.cpp`.

```mermaid
classDiagram
    class Enterprise {
        -string name
        -Inventory inventory
        -Supplier* supplier
        -ProductionResource resource
        -Scenario scenario
        -vector~ProductionOrder~ orders
        -int nextOrderId
        +processOrder(customer, product, quantity, orderDay) bool
        +showOrders() void
        +showInventory() void
        +showCalendar() void
    }

    class Customer {
        -string name
        -int paymentDelay
        +getPaymentDay(completionDay) int
    }

    class Supplier {
        -string name
        -int deliveryDays
        +getDeliveryDay(orderDay) int
    }

    class Product {
        -string name
        -double salePrice
        -double productionHours
        -vector~MaterialNeed~ materials
        +addMaterial(material, quantity) void
        +getProductionHours(amount) double
    }

    class Material {
        -string name
        -string unit
        -double price
    }

    class MaterialNeed {
        +Material* material
        +double quantity
    }

    class Inventory {
        -map~string, double~ stock
        +add(material, quantity) void
        +getAmount(material) double
        +hasEnough(material, quantity) bool
        +consume(material, quantity) void
        +print() void
    }

    class ProductionOrder {
        -int id
        -Customer* customer
        -Product* product
        -int quantity
        -int orderDay
        -int completionDay
        -OrderStatus status
        +getStatus() string
        +show() void
    }

    class ProductionResource {
        -string name
        -double hoursPerDay
        -map~int, double~ bookedHours
        +findDay(requiredHours, firstDay) int
        +reserve(day, hours) void
    }

    class Scenario {
        -double initialBalance
        -int horizon
        -vector~Operation*~ operations
        +addIncome(day, amount, description) void
        +addOutcome(day, amount, description) void
        +printCalendar() void
    }

    class Operation {
        #int day
        #double amount
        #string description
        +getDay() int
        +getAmount() double
        +show() void
    }

    class Income
    class Outcome

    Enterprise *-- Inventory
    Enterprise --> Supplier
    Enterprise *-- ProductionResource
    Enterprise *-- Scenario
    Enterprise o-- "0..*" ProductionOrder
    ProductionOrder --> Customer
    ProductionOrder --> Product
    Product *-- "0..*" MaterialNeed
    MaterialNeed --> Material
    Inventory ..> Material : учитывает по названию
    Supplier ..> Material : поставляет
    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- "0..*" Operation
```

## Как устроена расширенная модель

1. `ProductionOrder` хранит, кто и что заказал, в каком количестве, а также дату заказа, дату выполнения и статус.
2. `Product` содержит цену, время изготовления и перечень материалов на одно изделие.
3. `MaterialNeed` задает расход конкретного материала на изделие.
4. `Inventory` проверяет наличие сырья, учитывает поступление поставки и списывает материалы.
5. `Supplier` задает срок поставки. Стоимость закупки рассчитывается по цене материалов.
6. `ProductionResource` проверяет, когда можно выделить время на изготовление заказа.
7. После планирования и выполнения заказа `Enterprise` добавляет соответствующие денежные операции в `Scenario`.

В текущем коде `Enterprise` хранит завершенные заказы в векторе. Каждый заказ ссылается на покупателя и продукцию, которые создаются заранее в `main()` и существуют дольше предприятия. Склад хранит количество материалов по их названию. Поставщик задает срок доставки, а закупочная стоимость рассчитывается по цене самого материала.
