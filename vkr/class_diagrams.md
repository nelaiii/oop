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

Класс Model хранит список операций. Каждая операция содержит название, день и сумму.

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

Income и Outcome являются разновидностями Operation и наследуют общие данные и методы. Scenario хранит операции разных видов.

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

Risk - общий абстрактный класс для рисков. RawMaterialPriceRisk наследуется от него и реализует применение риска к сценарию. Сам риск изменяет денежные операции в Scenario.

## Расширенная версия

~~~mermaid
classDiagram
    class Material {
        string name
        double price
        getName() string
        getPrice() double
    }
    class Product {
        string name
        double salePrice
        Material* material
        double materialPerUnit
        getName() string
        getSalePrice() double
        getMaterial() Material&
        getMaterialPerUnit() double
    }
    class ProductionOrder {
        int quantity
        int productionDay
        int paymentDelay
        addToScenario(Scenario&, Product&) void
    }
    class OperationCategory {
        <<enumeration>>
        INCOME
        RAW_MATERIAL_PURCHASE
        SALARY
        TAX
        RENT
        ADVERTISING
        LOAN_PAYMENT
        OTHER
    }
    class Operation {
        <<abstract>>
        int day
        double amount
        string description
        getDay() int
        getAmount() double
        getCategory() OperationCategory
        raiseAmount(percent) void
        delay(days) void
        clone() Operation*
        show() void
    }
    class Income {
        getCategory() OperationCategory
        clone() Operation*
        show() void
    }
    class Outcome {
        OperationCategory category
        getCategory() OperationCategory
        raiseAmount(percent) void
        clone() Operation*
        show() void
    }
    class Scenario {
        double initialBalance
        int horizon
        vector~Operation*~ operations
        clear() void
        Scenario(other)
        operator=(other) Scenario&
        ~Scenario()
        addIncome(...) void
        addOutcome(...) void
        getOperations() vector~Operation*~
        printCalendar() void
    }
    class Risk {
        <<abstract>>
        apply(Scenario&) void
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
    Outcome --> OperationCategory : использует
    Scenario *-- Operation : владеет операциями
    Risk <|-- RawMaterialPriceRisk
    Risk <|-- PaymentDelayRisk
    RawMaterialPriceRisk ..> Scenario : изменяет
    PaymentDelayRisk ..> Scenario : изменяет
    Product --> Material : использует
    ProductionOrder ..> Product : рассчитывает операции
    ProductionOrder ..> Scenario : добавляет операции
~~~

- Product использует Material: для изготовления продукта требуется сырье. Product хранит указатель на Material, но не владеет этим объектом.
- ProductionOrder использует Product и добавляет рассчитанные денежные операции в Scenario.
- Scenario владеет созданными операциями: освобождает их в деструкторе, а при копировании создает независимые копии через clone().
- OperationCategory задает категории выплат и поступлений. Метод getCategory() возвращает значение этого перечисления, а не строку.
- Scenario хранит операции двух видов: Income и Outcome.
- RawMaterialPriceRisk и PaymentDelayRisk - разные виды риска. Оба применяются к сценарию и изменяют его операции.
