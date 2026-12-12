#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

class Operation {
protected:
    string name;
    int day;
    double amount;

public:
    Operation(string name, int day, double amount) : name(name), day(day), amount(amount) {
    }

    int getDay() { return day; }
    virtual double getAmount() { return amount; }
    virtual string getCategory() { return ""; }          
    void raiseAmount(double percent) {                          
        amount = amount * (1 + percent / 100);
    }

    virtual void showInfo() const {
        cout << name << ", сумма: " << amount;
    }
};

class Income : public Operation {
    string buyer;

public:
    Income(string name, int day, double amount, string buyer)
        : Operation(name, day, amount), buyer(buyer) {
    }

    double getAmount() override { return amount; }

    void showInfo() const override {
        cout << "Поступление: " << name << ", покупатель: " << buyer << ", сумма: +" << amount;
    }
};

class Outcome : public Operation {
    string category;

public:
    Outcome(int day, double amount, string category): Operation("", day, amount), category(category) {
    }
    double getAmount() override { return -amount; }
    string getCategory() override { return category; }     

    void showInfo() const override {
        cout << "Выплата: " << category << ", сумма: -" << amount;
    }
};

class Scenario {
    double initialBalance;
    int horizon;
    vector<Operation*> operations;

public:
    Scenario(double initialBalance, int horizon) : initialBalance(initialBalance), horizon(horizon) {
    }

    vector<Operation*>& getOperations() { return operations; }  // добавлено

    void addIncome(string name, int day, double amount, string buyer) {
        operations.push_back(new Income(name, day, amount, buyer));
    }

    void addOutcome(int day, double amount, string category) {
        operations.push_back(new Outcome(day, amount, category));
    }

    void printCalendar() {
        double balance = initialBalance;
        for (int day = 1; day <= horizon; day++) {
            double opening = balance;
            double income = 0;
            double outcome = 0;

            cout << "День " << day << ":" << endl;

            for (Operation* operation : operations) {
                if (operation->getDay() == day) {
                    cout << "  ";
                    operation->showInfo();
                    cout << endl;

                    if (operation->getAmount() > 0) {
                        income += operation->getAmount();
                    }
                    else outcome -= operation->getAmount();
                }
            }

            balance = opening + income - outcome;

            cout << "  На начало: " << opening << ", поступления: " << income << ", выплаты: " << outcome << ", на конец: " << balance;

            if (balance < 0) cout << "  < Разрыв!";
            cout << endl;
        }
    }
};

// Абстрактный класс риска                                        // добавлено
class Risk {
public:
    virtual ~Risk() {}
    virtual void apply(Scenario& scenario) = 0;
};

// Риск повышения стоимости сырья                                 // добавлено
class RawMaterialPriceRisk : public Risk {
    double percent;

public:
    RawMaterialPriceRisk(double percent) : percent(percent) {
    }

    void apply(Scenario& scenario) override {
        for (Operation* operation : scenario.getOperations()) {
            if (operation->getCategory() == "Закупка сырья") {
                operation->raiseAmount(percent);
            }
        }
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Scenario base(5000, 5);
    base.addOutcome(1, 2000, "Зарплата");
    base.addIncome("Аванс", 2, 2000, "Покупатель 1");
    base.addOutcome(3, 5000, "Закупка сырья");

    cout << "=== Без риска ===" << endl;
    base.printCalendar();

    Risk* risk = new RawMaterialPriceRisk(50);
    risk->apply(base);
    delete risk;

    cout << "=== Рост стоимости сырья на 50% ===" << endl;
    base.printCalendar();
    return 0;
}
