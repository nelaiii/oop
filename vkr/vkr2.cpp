#include <iostream>
#include <vector>
#include <windows.h>

// До разделения наследников все операции описывались одним классом Operation, а вид операции определялся знаком суммы (+ поступление, - выплата).
// Пользователь сам следит за знаком - ошибка в знаке ломает календарь. Поступления и выплаты имеют разные значимые атрибуты (у поступления — источник/покупатель, у выплаты — категория расхода).
// Я разделяю денежную операцию на Income и Outcome.

// Разделение позволяет менять поведение отдельных видов операций, не трогая остальные. 
// Например, при расширении предметной области и включении рисков, в частности риска повышения стоимости сырья - нужно будет
// увеличить на заданный процент только выплаты с категорией "закупка сырья" - это делается точечно среди объектов Outcome нужной категории, а поступления и прочие расходы не затрагиваются.

using namespace std;
// одиночное наследование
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


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Scenario base(150000, 5);
    base.addOutcome(1, 2000, "Зарплата");
    base.addIncome("Аванс", 2, 2000, "Покупатель 1");
    base.addOutcome(3, 5000, "Закупка сырья");

    base.printCalendar();
    return 0;
}
