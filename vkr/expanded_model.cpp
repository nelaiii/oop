#include <iostream>
#include <vector>
#include <string>
#ifndef EXPANDED_MODEL_TESTS
#include <windows.h>
#endif
using namespace std;

class Material {
    string name;
    double price;

public:
    Material(string name, double price) : name(name), price(price) {
    }

    string getName() const { return name; }
    double getPrice() const { return price; }
};

class Product {
    string name;
    double salePrice;
    Material *material;
    double materialPerUnit;

public:
    Product(string name, double salePrice, Material &material, double materialPerUnit)
        : name(name), salePrice(salePrice), material(&material), materialPerUnit(materialPerUnit) {
    }

    string getName() const { return name; }
    double getSalePrice() const { return salePrice; }
    Material &getMaterial() const { return *material; }
    double getMaterialPerUnit() const { return materialPerUnit; }
};

enum class OperationCategory {
    INCOME,
    RAW_MATERIAL_PURCHASE,
    SALARY,
    TAX,
    RENT,
    ADVERTISING,
    LOAN_PAYMENT,
    OTHER
};

class Operation {
protected:
    int day;
    double amount;
    string description;

public:
    Operation(int day, double amount, string description)
        : day(day), amount(amount), description(description) {
    }

    virtual ~Operation() {
    }

    int getDay() const { return day; }
    virtual double getAmount() const { return amount; }
    virtual OperationCategory getCategory() const { return OperationCategory::OTHER; }
    virtual void raiseAmount(double percent) { amount *= 1 + percent / 100; }
    void delay(int days) { day += days; }

    virtual Operation *clone() const = 0;

    virtual void show() const = 0;
};

class Income : public Operation {
public:
    Income(int day, double amount, string description)
        : Operation(day, amount, description) {
    }

    OperationCategory getCategory() const override { return OperationCategory::INCOME; }
    Operation *clone() const override { return new Income(*this); }

    void show() const override {
        cout << "  Поступление (" << description << "): +" << amount << " руб." << endl;
    }
};

class Outcome : public Operation {
    OperationCategory category;

public:
    Outcome(int day, double amount, OperationCategory category, string description)
        : Operation(day, -amount, description), category(category) {
    }

    OperationCategory getCategory() const override { return category; }
    void raiseAmount(double percent) override { amount *= 1 + percent / 100; }
    Operation *clone() const override { return new Outcome(*this); }

    void show() const override {
        cout << "  Выплата (" << description << "): " << amount << " руб." << endl;
    }
};

class Scenario {
    double initialBalance;
    int horizon;
    vector<Operation *> operations;

    void clear() {
        for (Operation *operation: operations) delete operation;
        operations.clear();
    }

public:
    Scenario(double initialBalance, int horizon)
        : initialBalance(initialBalance), horizon(horizon) {
    }

    Scenario(const Scenario &other)
        : initialBalance(other.initialBalance), horizon(other.horizon) {
        for (Operation *operation: other.operations) operations.push_back(operation->clone());
    }

    Scenario &operator=(const Scenario &other) {
        if (this != &other) {
            clear();
            initialBalance = other.initialBalance;
            horizon = other.horizon;
            for (Operation *operation: other.operations) operations.push_back(operation->clone());
        }
        return *this;
    }

    ~Scenario() { clear(); }

    void addIncome(int day, double amount, string description) {
        if (day >= 1 && day <= horizon && amount > 0)
            operations.push_back(new Income(day, amount, description));
    }

    void addOutcome(int day, double amount, OperationCategory category, string description) {
        if (day >= 1 && day <= horizon && amount > 0)
            operations.push_back(new Outcome(day, amount, category, description));
    }

    int getHorizon() const { return horizon; }
    double getInitialBalance() const { return initialBalance; }
    const vector<Operation *> &getOperations() const { return operations; }
};

// Выводит платежный календарь, не изменяя сам сценарий.
void printCalendar(const Scenario &scenario) {
    double balance = scenario.getInitialBalance();
    for (int day = 1; day <= scenario.getHorizon(); day++) {
        double change = 0;
        cout << "День " << day << ":" << endl;
        for (Operation *operation: scenario.getOperations()) {
            if (operation->getDay() == day) {
                operation->show();
                change += operation->getAmount();
            }
        }
        balance += change;
        cout << "  Остаток на конец дня: " << balance << " руб.";
        if (balance < 0) cout << " < кассовый разрыв!";
        cout << endl;
    }

    for (Operation *operation: scenario.getOperations()) {
        if (operation->getDay() > scenario.getHorizon()) {
            cout << "Внимание: операция \"" << operation->getDay()
                 << "\" находится за пределами периода моделирования." << endl;
        }
    }
}

class ProductionOrder {
    int quantity;
    int productionDay;
    int paymentDelay;

public:
    ProductionOrder(int quantity, int productionDay, int paymentDelay)
        : quantity(quantity), productionDay(productionDay), paymentDelay(paymentDelay) {
    }

    bool addToScenario(Scenario &scenario, Product &product) const {
        int paymentDay = productionDay + paymentDelay;
        if (quantity <= 0 || productionDay < 1 || productionDay > scenario.getHorizon()
            || paymentDelay < 0 || paymentDay > scenario.getHorizon()) {
            return false;
        }

        double materialCost = quantity * product.getMaterialPerUnit() * product.getMaterial().getPrice();
        double revenue = quantity * product.getSalePrice();
        scenario.addOutcome(productionDay, materialCost, OperationCategory::RAW_MATERIAL_PURCHASE,
                            "Закупка сырья: " + product.getMaterial().getName());
        scenario.addIncome(paymentDay, revenue, "Оплата заказа: " + product.getName());
        return true;
    }
};

class Risk {
public:
    virtual ~Risk() {
    }

    virtual void apply(Scenario &scenario) = 0;
};

class RawMaterialPriceRisk : public Risk {
    double percent;

public:
    RawMaterialPriceRisk(double percent) : percent(percent) {
    }

    void apply(Scenario &scenario) override {
        for (Operation *operation: scenario.getOperations()) {
            if (operation->getCategory() == OperationCategory::RAW_MATERIAL_PURCHASE)
                operation->raiseAmount(percent);
        }
    }
};

class PaymentDelayRisk : public Risk {
    int delayDays;

public:
    PaymentDelayRisk(int delayDays) : delayDays(delayDays) {
    }

    void apply(Scenario &scenario) override {
        if (delayDays <= 0) return;
        for (Operation *operation: scenario.getOperations()) {
            if (operation->getAmount() > 0) operation->delay(delayDays);
        }
    }
};

#ifndef EXPANDED_MODEL_TESTS
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Material wood("Доска", 120);
    Material metalProfile("Металлический профиль", 300);

    Product table("Стол", 5000, wood, 4);
    Product shelf("Стеллаж", 8000, metalProfile, 6);

    ProductionOrder tableOrder(10, 2, 2);
    ProductionOrder shelfOrder(5, 4, 4);

    Scenario base(25000, 10);

    base.addOutcome(1, 12000, OperationCategory::SALARY, "Зарплата");
    base.addOutcome(1, 6000, OperationCategory::RENT, "Аренда");

    tableOrder.addToScenario(base, table);
    shelfOrder.addToScenario(base, shelf);

    Scenario priceRiskScenario = base;
    Scenario delayRiskScenario = base;

    RawMaterialPriceRisk priceRisk(30);
    PaymentDelayRisk paymentRisk(2);

    priceRisk.apply(priceRiskScenario);
    paymentRisk.apply(delayRiskScenario);

    cout << " Базовый сценарий" << endl;
    printCalendar(base);

    cout << endl << " Рост цены сырья на 30%" << endl;
    printCalendar(priceRiskScenario);

    cout << endl << " Задержка оплаты на 2 дня" << endl;
    printCalendar(delayRiskScenario);

    return 0;
}

#endif // EXPANDED_MODEL_TESTS
