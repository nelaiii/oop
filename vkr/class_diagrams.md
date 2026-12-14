# Диаграммы классов

Диаграммы показывают, из каких классов состоит каждая версия программы и как эти классы связаны между собой. Для простоты в полях и методах не указываются специальные обозначения доступа.

## Версия 1. Ассоциативная связь

~~~mermaid
classDiagram
    class Operation {
        string name
        int day
        double amount
        getDay() int
        getAmount() double
    }
    class Model {
        double initialBalance
        int horizon
        vector~Operation~ operations
        addOperation(name, day, amount) void
        printCalendar() void
    }
    Model o-- Operation : хранит операции
~~~

**Как читать диаграмму:** класс Model хранит список операций. Каждая операция содержит название, день и сумму.

## Версия 2. Наследование

~~~mermaid
classDiagram
    class Operation {
        string name
        int day
        double amount
        getDay() int
        getAmount() double
        showInfo() void
    }
    class Income {
        string buyer
        getAmount() double
        showInfo() void
    }
    class Outcome {
        string category
        getAmount() double
        showInfo() void
    }
    class Scenario {
        double initialBalance
        int horizon
        vector~Operation*~ operations
        addIncome(...) void
        addOutcome(...) void
        printCalendar() void
    }
    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- Operation : хранит операции
~~~

**Как читать диаграмму:** Income и Outcome являются разновидностями Operation и наследуют общие данные и методы. Scenario хранит операции разных видов.

## Версия 3. Полиморфизм и риск изменения цены

~~~mermaid
classDiagram
    class Operation {
        string name
        int day
        double amount
        getDay() int
        getAmount() double
        getCategory() string
        raiseAmount(percent) void
        showInfo() void
    }
    class Income
    class Outcome {
        string category
        getCategory() string
    }
    class Scenario {
        vector~Operation*~ operations
        getOperations() vector
        printCalendar() void
    }
    class Risk {
        <<abstract>>
        apply(Scenario&)
    }
    class RawMaterialPriceRisk {
        double percent
        apply(Scenario&) void
    }
    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- Operation : хранит операции
    Risk <|-- RawMaterialPriceRisk
    RawMaterialPriceRisk ..> Scenario : изменяет
~~~

**Как читать диаграмму:** Risk — общий абстрактный класс для рисков. RawMaterialPriceRisk наследуется от него и реализует применение риска к сценарию. Сам риск изменяет денежные операции в Scenario.

## Расширенная версия

~~~mermaid
classDiagram
    class Material {
        string name
        double price
    }
    class Product {
        string name
        double salePrice
        Material* material
        double materialPerUnit
    }
    class ProductionOrder {
        int quantity
        int productionDay
        int paymentDelay
        addToScenario(Scenario&, Product&) void
    }
    class Operation {
        <<abstract>>
        int day
        double amount
        string description
        getAmount() double
        getCategory() string
        raiseAmount(percent) void
        delay(days) void
        clone() Operation*
        show() void
    }
    class Income {
        clone() Operation*
        show() void
    }
    class Outcome {
        string category
        getCategory() string
        raiseAmount(percent) void
        clone() Operation*
        show() void
    }
    class Scenario {
        double initialBalance
        int horizon
        vector~Operation*~ operations
        Scenario(other)
        operator=(other) Scenario&
        addIncome(...) void
        addOutcome(...) void
        printCalendar() void
    }
    class Risk {
        <<abstract>>
        apply(Scenario&)
    }
    class RawMaterialPriceRisk {
        double percent
        apply(Scenario&) void
    }
    class PaymentDelayRisk {
        int delayDays
        apply(Scenario&) void
    }
    Operation <|-- Income
    Operation <|-- Outcome
    Scenario o-- Operation : хранит операции
    Risk <|-- RawMaterialPriceRisk
    Risk <|-- PaymentDelayRisk
    RawMaterialPriceRisk ..> Scenario : изменяет
    PaymentDelayRisk ..> Scenario : изменяет
    Product --> Material : использует
    ProductionOrder ..> Product : рассчитывает операции
    ProductionOrder ..> Scenario : добавляет операции
~~~

**Как читать диаграмму:**
- Product использует Material: для изготовления продукта требуется сырье.
- ProductionOrder использует Product и добавляет рассчитанные денежные операции в Scenario.
- Scenario хранит операции двух видов: Income и Outcome.
- RawMaterialPriceRisk и PaymentDelayRisk — разные виды риска. Оба применяются к сценарию и изменяют его операции.

## Обозначения на диаграммах

- Стрелка с пустым треугольником показывает наследование. Например, Income наследуется от Operation.
- Обычная стрелка показывает, что один класс использует другой.
- Связь с подписью «хранит операции» показывает, что объект содержит список операций.
- Надписи `<<abstract>>` отмечают абстрактные классы: нельзя создать объект такого класса напрямую, он нужен как общий тип для наследников.

Специальные символы доступа и количество объектов у связей не указаны, чтобы диаграммы было проще читать.
 
## Пояснение расширения

Производственные классы не заменяют финансовые. ProductionOrder создает в Scenario выплату за сырье и ожидаемое поступление от покупателя. После этого сценарий копируется и к копиям применяются разные риски. Центральными для задачи остаются Scenario и Risk.
