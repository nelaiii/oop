#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

enum class OperationCategory {
    INCOME,
    RAW_MATERIAL,
    FIXED_EXPENSE,
    CREDIT,
    MEASURE_FEE
};

struct CashFlowOperation {
    int day;
    double amount; // поступление - положительное, выплата - отрицательное
    OperationCategory category;
};

struct RiskScenario {
    string name;
    double probability;
    double initialBalance;
    int horizon;
    vector<CashFlowOperation> operations;
};

class LiquidityEvaluator {
public:
    // риск измеряется суммой дефицита денежных средств по дням
    // например, дефицит 1000 рублей в течение трех дней дает 3000 рубле-дней
    double calculateRisk(const RiskScenario &scenario) const {
        double balance = scenario.initialBalance;
        double risk = 0;

        for (int day = 1; day <= scenario.horizon; day++) {
            for (const CashFlowOperation &operation : scenario.operations) {
                if (operation.day == day) {
                    balance += operation.amount;
                }
            }

            if (balance < 0) {
                risk += -balance;
            }
        }

        return risk;
    }

    double calculateExpectedRisk(const vector<RiskScenario> &scenarios) const {
        double result = 0;

        for (const RiskScenario &scenario : scenarios) {
            result += scenario.probability * calculateRisk(scenario);
        }

        return result;
    }
};

class MitigationMeasure {
public:
    virtual ~MitigationMeasure() = default;

    virtual string getName() const = 0;
    virtual double getCost() const = 0;

    // если includeCost = false, применяется только эффект меры
    // это нужно для оптимистичной оценки в методе ветвей и границ
    virtual void apply(RiskScenario &scenario, bool includeCost) const = 0;
};

class CustomerAdvance : public MitigationMeasure {
    double advancePercent;
    int daysEarly;
    double fee;

public:
    CustomerAdvance(double advancePercent, int daysEarly, double fee)
        : advancePercent(advancePercent), daysEarly(daysEarly), fee(fee) {
    }

    string getName() const override {
        return "Предоплата от покупателя";
    }

    double getCost() const override {
        return fee;
    }

    void apply(RiskScenario &scenario, bool includeCost) const override {
        vector<CashFlowOperation> advancedPayments;

        for (CashFlowOperation &operation : scenario.operations) {
            if (operation.category == OperationCategory::INCOME && operation.amount > 0) {
                double advancedAmount = operation.amount * advancePercent / 100;
                operation.amount -= advancedAmount;

                int advanceDay = max(1, operation.day - daysEarly);
                advancedPayments.push_back({
                    advanceDay, advancedAmount, OperationCategory::INCOME
                });
            }
        }

        for (const CashFlowOperation &operation : advancedPayments) {
            scenario.operations.push_back(operation);
        }

        if (includeCost && fee > 0) {
            scenario.operations.push_back({
                1, -fee, OperationCategory::MEASURE_FEE
            });
        }
    }
};

class SupplierDeferral : public MitigationMeasure {
    int daysLater;
    double fee;

public:
    SupplierDeferral(int daysLater, double fee)
        : daysLater(daysLater), fee(fee) {
    }

    string getName() const override {
        return "Отсрочка платежа поставщику";
    }

    double getCost() const override {
        return fee;
    }

    void apply(RiskScenario &scenario, bool includeCost) const override {
        for (CashFlowOperation &operation : scenario.operations) {
            if (operation.category == OperationCategory::RAW_MATERIAL &&
                operation.amount < 0) {
                operation.day = min(scenario.horizon, operation.day + daysLater);
            }
        }

        if (includeCost && fee > 0) {
            scenario.operations.push_back({
                1, -fee, OperationCategory::MEASURE_FEE
            });
        }
    }
};

class CreditLine : public MitigationMeasure {
    double creditAmount;
    int drawDay;
    double interest;

public:
    CreditLine(double creditAmount, int drawDay, double interest)
        : creditAmount(creditAmount), drawDay(drawDay), interest(interest) {
    }

    string getName() const override {
        return "Краткосрочная кредитная линия";
    }

    double getCost() const override {
        return interest;
    }

    void apply(RiskScenario &scenario, bool includeCost) const override {
        if (drawDay >= 1 && drawDay <= scenario.horizon) {
            scenario.operations.push_back({
                drawDay, creditAmount, OperationCategory::CREDIT
            });
        }

        if (includeCost && interest > 0) {
            scenario.operations.push_back({
                1, -interest, OperationCategory::MEASURE_FEE
            });
        }
    }
};

struct OptimizationResult {
    vector<const MitigationMeasure *> selectedMeasures;
    double totalCost = 0;
    double expectedRisk = 0;
    size_t visitedNodes = 0;
};

class PortfolioOptimizer {
    vector<RiskScenario> scenarios;
    vector<const MitigationMeasure *> measures;
    double budget;
    LiquidityEvaluator evaluator;

    double bestRisk;
    double bestCost;
    vector<const MitigationMeasure *> bestMeasures;
    size_t visitedNodes = 0;

    double evaluateSelected(
        const vector<const MitigationMeasure *> &selected
    ) const {
        vector<RiskScenario> changedScenarios = scenarios;

        for (RiskScenario &scenario : changedScenarios) {
            for (const MitigationMeasure *measure : selected) {
                measure->apply(scenario, true);
            }
        }

        return evaluator.calculateExpectedRisk(changedScenarios);
    }

    // нижняя оценка, применяем все еще не рассмотренные меры,
    // но не учитываем их стоимость
    // это заведомо оптимистичный вариант
    double calculateLowerBound(
        const vector<const MitigationMeasure *> &selected,
        int nextIndex
    ) const {
        vector<RiskScenario> changedScenarios = scenarios;

        for (RiskScenario &scenario : changedScenarios) {
            for (const MitigationMeasure *measure : selected) {
                measure->apply(scenario, true);
            }

            for (int i = nextIndex; i < static_cast<int>(measures.size()); i++) {
                measures[i]->apply(scenario, false);
            }
        }

        return evaluator.calculateExpectedRisk(changedScenarios);
    }

    void search(
        int index,
        double currentCost,
        vector<const MitigationMeasure *> &selected
    ) {
        visitedNodes++;

        double currentRisk = evaluateSelected(selected);

        if (currentRisk < bestRisk - 0.000001 ||
            (abs(currentRisk - bestRisk) < 0.000001 && currentCost < bestCost)) {
            bestRisk = currentRisk;
            bestCost = currentCost;
            bestMeasures = selected;
        }

        if (index == static_cast<int>(measures.size())) {
            return;
        }

        double lowerBound = calculateLowerBound(selected, index);

        // даже идеальный результат из оставшихся мер не улучшит ответ
        if (lowerBound > bestRisk + 0.000001) {
            return;
        }

        const MitigationMeasure *measure = measures[index];

        // ветвь, в которой выбираем текущую меру
        if (currentCost + measure->getCost() <= budget) {
            selected.push_back(measure);
            search(index + 1, currentCost + measure->getCost(), selected);
            selected.pop_back();
        }

        // ветвь, в которой отказываемся от текущей меры
        search(index + 1, currentCost, selected);
    }

public:
    PortfolioOptimizer(
        const vector<RiskScenario> &scenarios,
        const vector<const MitigationMeasure *> &measures,
        double budget
    )
        : scenarios(scenarios),
          measures(measures),
          budget(budget),
          bestRisk(0),
          bestCost(0) {
    }

    OptimizationResult optimize() {
        bestRisk = evaluator.calculateExpectedRisk(scenarios);
        bestCost = 0;
        bestMeasures.clear();
        visitedNodes = 0;

        // сначала рассматриваем меры с наибольшим самостоятельным эффектом
        // на единицу стоимости, на точность результата порядок не влияет
        double baseRisk = bestRisk;
        sort(measures.begin(), measures.end(),
             [this, baseRisk](const MitigationMeasure *left,
                              const MitigationMeasure *right) {
                 vector<const MitigationMeasure *> leftOnly{left};
                 vector<const MitigationMeasure *> rightOnly{right};

                 double leftBenefit = baseRisk - evaluateSelected(leftOnly);
                 double rightBenefit = baseRisk - evaluateSelected(rightOnly);

                 double leftRatio = left->getCost() == 0
                     ? leftBenefit * 1000000
                     : leftBenefit / left->getCost();
                 double rightRatio = right->getCost() == 0
                     ? rightBenefit * 1000000
                     : rightBenefit / right->getCost();

                 return leftRatio > rightRatio;
             });

        vector<const MitigationMeasure *> selected;
        search(0, 0, selected);

        OptimizationResult result;
        result.selectedMeasures = bestMeasures;
        result.totalCost = bestCost;
        result.expectedRisk = bestRisk;
        result.visitedNodes = visitedNodes;
        return result;
    }
};

RiskScenario makeBaseScenario() {
    RiskScenario scenario;
    scenario.name = "Базовый сценарий";
    scenario.probability = 1;
    scenario.initialBalance = 10000;
    scenario.horizon = 10;

    scenario.operations = {
        {1, -9000, OperationCategory::FIXED_EXPENSE},
        {2, -12000, OperationCategory::RAW_MATERIAL},
        {4, 30000, OperationCategory::INCOME},
        {5, -10000, OperationCategory::RAW_MATERIAL},
        {7, 25000, OperationCategory::INCOME}
    };

    return scenario;
}

RiskScenario makePaymentDelayScenario(const RiskScenario &base) {
    RiskScenario scenario = base;
    scenario.name = "Задержка оплаты покупателей";
    scenario.probability = 0.40;

    for (CashFlowOperation &operation : scenario.operations) {
        if (operation.category == OperationCategory::INCOME) {
            operation.day = min(scenario.horizon, operation.day + 2);
        }
    }

    return scenario;
}

RiskScenario makeRawMaterialPriceScenario(const RiskScenario &base) {
    RiskScenario scenario = base;
    scenario.name = "Рост цены сырья";
    scenario.probability = 0.25;

    for (CashFlowOperation &operation : scenario.operations) {
        if (operation.category == OperationCategory::RAW_MATERIAL) {
            operation.amount *= 1.25;
        }
    }

    return scenario;
}

#ifndef ALGORITHM_TEST
int main() {
    cout << fixed << setprecision(2);

    RiskScenario base = makeBaseScenario();

    vector<RiskScenario> scenarios = {
        base,
        makePaymentDelayScenario(base),
        makeRawMaterialPriceScenario(base)
    };

    // вероятности сценариев в сумме равны единице
    scenarios[0].probability = 0.35;

    CustomerAdvance advance(40, 2, 700);
    SupplierDeferral deferral(2, 500);
    CreditLine credit(15000, 2, 800);

    vector<const MitigationMeasure *> measures = {
        &advance,
        &deferral,
        &credit
    };

    double budget = 1500;
    LiquidityEvaluator evaluator;
    double initialRisk = evaluator.calculateExpectedRisk(scenarios);

    cout << "ОПТИМИЗАЦИЯ МЕР ПО СНИЖЕНИЮ РИСКА ЛИКВИДНОСТИ" << endl;
    cout << "Ожидаемый риск без мер: " << initialRisk << " рубле-дней" << endl;
    cout << "Бюджет на меры: " << budget << " руб." << endl << endl;

    PortfolioOptimizer optimizer(scenarios, measures, budget);
    OptimizationResult result = optimizer.optimize();

    cout << "Выбранные меры:" << endl;

    if (result.selectedMeasures.empty()) {
        cout << "  Подходящих мер в заданном бюджете не найдено." << endl;
    } else {
        for (const MitigationMeasure *measure : result.selectedMeasures) {
            cout << "  - " << measure->getName()
                 << " (стоимость: " << measure->getCost() << " руб.)" << endl;
        }
    }

    cout << endl;
    cout << "Общая стоимость: " << result.totalCost << " руб." << endl;
    cout << "Ожидаемый риск после применения мер: "
         << result.expectedRisk << " рубле-дней" << endl;
    cout << "Снижение риска: "
         << initialRisk - result.expectedRisk << " рубле-дней" << endl;
    cout << "Посещено узлов поиска: " << result.visitedNodes << endl;

    return 0;
}

#endif
