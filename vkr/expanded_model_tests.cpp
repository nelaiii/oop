#include <cassert>
#include <cmath>
#include <iostream>

#define EXPANDED_MODEL_TESTS
#include "expanded_model.cpp"

using namespace std;

bool closeEnough(double first, double second) {
    return std::fabs(first - second) < 0.000001;
}

double balanceAtEndOfDay(Scenario &scenario, int day, double initialBalance) {
    double balance = initialBalance;

    for (Operation *operation : scenario.getOperations()) {
        if (operation->getDay() <= day) {
            balance += operation->getAmount();
        }
    }

    return balance;
}

void testIncomeAndOutcome() {
    Scenario scenario(10000, 5);
    scenario.addOutcome(1, 2000, OperationCategory::SALARY, "Зарплата");
    scenario.addIncome(2, 5000, "Оплата заказа");

    assert(closeEnough(balanceAtEndOfDay(scenario, 1, 10000), 8000));
    assert(closeEnough(balanceAtEndOfDay(scenario, 2, 10000), 13000));
}

void testInvalidOperationsAreIgnored() {
    Scenario scenario(10000, 5);

    scenario.addIncome(1, 0, "Нулевое поступление");
    scenario.addIncome(1, -100, "Отрицательное поступление");
    scenario.addIncome(0, 100, "Неверный день");
    scenario.addIncome(6, 100, "День за пределами модели");

    scenario.addOutcome(1, 0, OperationCategory::RENT, "Нулевая выплата");
    scenario.addOutcome(1, -100, OperationCategory::RENT, "Отрицательная выплата");

    assert(scenario.getOperations().empty());
}

void testRawMaterialPriceRisk() {
    Scenario scenario(10000, 5);
    scenario.addOutcome(1, 1000, OperationCategory::RAW_MATERIAL_PURCHASE, "Сырье");
    scenario.addOutcome(1, 500, OperationCategory::SALARY, "Зарплата");

    RawMaterialPriceRisk risk(30);
    risk.apply(scenario);

    assert(closeEnough(scenario.getOperations()[0]->getAmount(), -1300));
    assert(closeEnough(scenario.getOperations()[1]->getAmount(), -500));
}

void testPaymentDelayRisk() {
    Scenario scenario(10000, 5);
    scenario.addOutcome(1, 500, OperationCategory::RENT, "Аренда");
    scenario.addIncome(2, 2000, "Оплата заказа");

    PaymentDelayRisk risk(2);
    risk.apply(scenario);

    assert(scenario.getOperations()[0]->getDay() == 1);
    assert(scenario.getOperations()[1]->getDay() == 4);
}

void testScenarioCopyIsIndependent() {
    Scenario original(10000, 5);
    original.addOutcome(1, 1000, OperationCategory::RAW_MATERIAL_PURCHASE, "Сырье");

    Scenario copy = original;

    RawMaterialPriceRisk risk(30);
    risk.apply(copy);

    assert(closeEnough(original.getOperations()[0]->getAmount(), -1000));
    assert(closeEnough(copy.getOperations()[0]->getAmount(), -1300));
}

void testProductionOrder() {
    Material material("Доска", 30);
    Product product("Полка", 100, material, 2);
    ProductionOrder order(2, 2, 1);

    Scenario scenario(1000, 5);
    order.addToScenario(scenario, product);

    assert(scenario.getOperations().size() == 2);
    assert(scenario.getOperations()[0]->getDay() == 2);
    assert(closeEnough(scenario.getOperations()[0]->getAmount(), -120));
    assert(scenario.getOperations()[0]->getCategory() == OperationCategory::RAW_MATERIAL_PURCHASE);

    assert(scenario.getOperations()[1]->getDay() == 3);
    assert(closeEnough(scenario.getOperations()[1]->getAmount(), 200));
    assert(scenario.getOperations()[1]->getCategory() == OperationCategory::INCOME);
}

void testProductionOrderRejectsInvalidPaymentDate() {
    Material material("Доска", 30);
    Product product("Полка", 100, material, 2);
    Scenario scenario(1000, 5);

    ProductionOrder negativeDelay(2, 2, -1);
    ProductionOrder paymentAfterHorizon(2, 4, 2);

    assert(!negativeDelay.addToScenario(scenario, product));
    assert(!paymentAfterHorizon.addToScenario(scenario, product));
    assert(scenario.getOperations().empty());
}

void testPaymentRiskDoesNotMoveReceiptsBackwards() {
    Scenario scenario(1000, 5);
    scenario.addIncome(2, 200, "Оплата заказа");

    PaymentDelayRisk risk(-2);
    risk.apply(scenario);

    assert(scenario.getOperations()[0]->getDay() == 2);
}

void testPaymentRiskCanMoveReceiptBeyondHorizon() {
    Scenario scenario(1000, 5);
    scenario.addIncome(4, 200, "Оплата заказа");

    PaymentDelayRisk risk(2);
    risk.apply(scenario);

    assert(scenario.getOperations()[0]->getDay() == 6);
}

int main() {
    testIncomeAndOutcome();
    testInvalidOperationsAreIgnored();
    testRawMaterialPriceRisk();
    testPaymentDelayRisk();
    testScenarioCopyIsIndependent();
    testProductionOrder();
    testProductionOrderRejectsInvalidPaymentDate();
    testPaymentRiskDoesNotMoveReceiptsBackwards();
    testPaymentRiskCanMoveReceiptBeyondHorizon();

    cout << "Все тесты пройдены." << endl;
    return 0;
}
