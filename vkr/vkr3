#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

// Категории выплат
enum Category {
SALARY,
RAW_MATERIALS,
TAXES,
RENT,
OTHER
};

// Базовый класс денежной операции
class Operation {
protected:
string name;
int day;
double amount;

public:
Operation(string name, int day, double amount)
: name(name), day(day), amount(amount) {
}

virtual int getDay() const {
    return day;
}

virtual double getAmount() const {
    return amount;
}

virtual Category getCategory() const {
    return OTHER;
}

virtual bool isIncome() const {
    return false;
}

void setDay(int newDay) {
    day = newDay;
}

void setAmount(double newAmount) {
    amount = newAmount;
}

virtual void showInfo() const {
    cout << " " << name << ", сумма: " << amount << endl;
}

virtual ~Operation() {
}
};

// Класс поступления
class Income : public Operation {
string buyer;

public:
Income(string name, int day, double amount, string buyer)
: Operation(name, day, amount), buyer(buyer) {
}

double getAmount() const override {
    return amount;
}

bool isIncome() const override {
    return true;
}

void showInfo() const override {
    cout << " Поступление: " << name
         << ", покупатель: " << buyer
         << ", сумма: " << amount << endl;
}
};

// Класс выплаты
class Outcome : public Operation {
Category category;

public:
Outcome(string name, int day, double amount, Category category)
: Operation(name, day, amount), category(category) {
}

double getAmount() const override {
    return -amount;
}

Category getCategory() const override {
    return category;
}

void showInfo() const override {
    cout << " Выплата: " << name
         << ", сумма: " << amount << endl;
}
};

// Модель предприятия
class Model {
double initialBalance;
int horizon;
vector<Operation*> operations;

public:
Model(double initialBalance, int horizon)
: initialBalance(initialBalance), horizon(horizon) {
}

void addIncome(string name, int day, double amount, string buyer) {
    operations.push_back(new Income(name, day, amount, buyer));
}

void addOutcome(string name, int day, double amount, Category category) {
    operations.push_back(new Outcome(name, day, amount, category));
}

vector<Operation*>& getOperations() {
    return operations;
}

void printCalendar() {
    double balance = initialBalance;

    for (int day = 1; day <= horizon; day++) {
        cout << "\nДень " << day << "\nОперации:\n";

        double opening = balance;
        double income = 0;
        double outcome = 0;

        for (Operation* operation : operations) {
            if (operation->getDay() == day) {
                operation->showInfo();

                if (operation->getAmount() > 0) {
                    income += operation->getAmount();
                }
                else {
                    outcome -= operation->getAmount();
                }
            }
        }

        balance = opening + income - outcome;

        cout << "На начало дня: " << opening
             << ", поступления: " << income
             << ", выплаты: " << outcome
             << ", на конец: " << balance;

        if (balance < 0) cout << "  < Разрыв!";

        cout << endl;
    }
}

~Model() {
    for (Operation* operation : operations) {
        delete operation;
    }
}
};

// Абстрактный класс риска
class Risk {
public:
virtual void apply(Model& model) = 0;

virtual ~Risk() {
}
};

// Риск повышения стоимости сырья
class CostIncreaseRisk : public Risk {
double increasePercent;

public:
CostIncreaseRisk(double increasePercent)
: increasePercent(increasePercent) {
}

void apply(Model& model) override {
    for (Operation* operation : model.getOperations()) {
        if (operation->getCategory() == RAW_MATERIALS) {
            double newAmount = -operation->getAmount()
                * (1 + increasePercent / 100);

            operation->setAmount(newAmount);
        }
    }
}
};

// Риск задержки оплаты
class PaymentDelayRisk : public Risk {
int delayDays;

public:
PaymentDelayRisk(int delayDays)
: delayDays(delayDays) {
}

void apply(Model& model) override {
    for (Operation* operation : model.getOperations()) {
        if (operation->isIncome()) {
            operation->setDay(operation->getDay() + delayDays);
        }
    }
}
};

// Применение риска к модели
void applyRisk(Model& model, Risk* risk) {
risk->apply(model);
}

// Заполнение модели исходными операциями
void fillModel(Model& model) {
model.addIncome("Аванс", 2, 2000, "Покупатель 1");
model.addIncome("Оплата", 3, 2000, "Покупатель 2");

model.addOutcome("Зарплата", 1, 2000, SALARY);
model.addOutcome("Аренда", 2, 200000, RENT);
model.addOutcome("Закупка", 3, 5000, RAW_MATERIALS);
}

int main() {
SetConsoleOutputCP(CP_UTF8);
SetConsoleCP(CP_UTF8);

// Создаём три одинаковые модели
Model base(150000, 5);
Model delayed(150000, 5);
Model expensive(150000, 5);

// Заполняем модели одинаковыми операциями
fillModel(base);
fillModel(delayed);
fillModel(expensive);

// Создаём риски
PaymentDelayRisk delay(2);
CostIncreaseRisk increase(20);

// Применяем риски к отдельным моделям
applyRisk(delayed, &delay);
applyRisk(expensive, &increase);

// Выводим платёжные календари
cout << "\n========== ИСХОДНАЯ МОДЕЛЬ ==========\n";
base.printCalendar();

cout << "\n========== ЗАДЕРЖКА ОПЛАТЫ ==========\n";
delayed.printCalendar();

cout << "\n========== ПОВЫШЕНИЕ СТОИМОСТИ СЫРЬЯ ==========\n";
expensive.printCalendar();

return 0;
}
