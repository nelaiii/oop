# Диаграммы классов

Диаграммы соответствуют исходникам трех защищенных версий и текущей расширенной реализации.

## Версия 1. Ассоциативная связь

~~~mermaid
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
~~~

## Версия 2. Наследование

~~~mermaid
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
~~~

## Версия 3. Полиморфизм и риск изменения цены

~~~mermaid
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
    class Income
    class Outcome {
        -string category
        +getCategory() string
    }
    class Scenario {
        -vector~Operation*~ operations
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
    Scenario o-- Operation : хранит
    Risk <|-- RawMaterialPriceRisk
    RawMaterialPriceRisk ..> Scenario : изменяет
~~~

## Расширенная версия

~~~mermaid
classDiagram
    class Material {
        -string name
        -double price
    }
    class Product {
        -string name
        -double salePrice
        -Material* material
        -double materialPerUnit
    }
    class ProductionOrder {
        -int quantity
        -int productionDay
        -int paymentDelay
        +addToScenario(Scenario&, Product&) void
    }
    class Operation {
        <<abstract>>
        #int day
        #double amount
        #string description
        +getAmount() double
        +getCategory() string
        +raiseAmount(percent) void
        +delay(days) void
        +clone()* Operation*
        +show()* void
    }
    class Income {
        +clone() Operation*
        +show() void
    }
    class Outcome {
        -string category
        +getCategory() string
        +raiseAmount(percent) void
        +clone() Operation*
        +show() void
    }
    class Scenario {
        -double initialBalance
        -int horizon
        -vector~Operation*~ operations
        +Scenario(other)
        +operator=(other) Scenario&
        +addIncome(...) void
        +addOutcome(...) void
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
    class PaymentDelayRisk {
        -int delayDays
        +apply(Scenario&) void
    }
    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- "0..*" Operation : владеет
    Risk <|-- RawMaterialPriceRisk
    Risk <|-- PaymentDelayRisk
    RawMaterialPriceRisk ..> Scenario : изменяет
    PaymentDelayRisk ..> Scenario : изменяет
    Product --> Material : использует
    ProductionOrder ..> Product : рассчитывает операции
    ProductionOrder ..> Scenario : добавляет операции
~~~

## Пояснение расширения

Производственные классы не заменяют финансовые. ProductionOrder создает в Scenario выплату за сырье и ожидаемое поступление от покупателя. После этого сценарий копируется и к копиям применяются разные риски. Центральными для задачи остаются Scenario и Risk.
