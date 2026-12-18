#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;
// cдача 1, ассоциативная связь
class Operation {
    string name;
    int day;
    double amount;

public:
    Operation(string name, int day, double amount) : name(name), day(day), amount(amount) {
    }

    int getDay() { return day; }
    double getAmount() { return amount; }
};

class Model {
    double initialBalance;
    int horizon;
    vector<Operation> operations;

public:
    Model(double initialBalance, int horizon) : initialBalance(initialBalance), horizon(horizon) {
    }

    void addOperation(string name, int day, double amount) {
        operations.push_back(Operation(name, day, amount));
    }

    void printCalendar() {
        double balance = initialBalance;
        for (int day = 1; day <= horizon; day++) {
            double opening = balance;
            double income = 0;
            double outcome = 0;
            for (Operation operation: operations) {
                if (operation.getDay() == day) {
                    if (operation.getAmount() > 0) {
                        income += operation.getAmount();
                    }
                    else outcome -= operation.getAmount();
                    }
                }
            balance = opening + income - outcome;

            cout << "День " << day << " на начало: " << opening
                 << ", поступления: " << income
                 << ", выплаты: " << outcome
                 << ", на конец: " << balance;

            if (balance < 0) cout << "  <- РАЗРЫВ";
            cout << endl;
        }
    }
};


int main() {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        Model model(150000, 5);
        model.addOperation("Зарплата", 1, -2000);
        model.addOperation("Аванс", 2, 2000);
        model.addOperation("Закупка", 3, -5000);

        model.printCalendar();
        return 0;
}
