#define ALGORITHM_TEST
#include "liquidity_optimizer.cpp"
#include <cassert>
#include <cmath>

int main() {
    RiskScenario scenario;
    scenario.name = "Тестовый сценарий";
    scenario.probability = 1.0;
    scenario.initialBalance = 0;
    scenario.horizon = 3;
    scenario.operations = {
        {1, -100, OperationCategory::RAW_MATERIAL},
        {2, 50, OperationCategory::INCOME}
    };

    LiquidityEvaluator evaluator;

    // Дефицит составляет 100, затем 50 и еще 50 рубле-дней.
    assert(std::abs(evaluator.calculateRisk(scenario) - 200.0) < 0.000001);

    // Кредитная линия покрывает дефицит и снижает риск до нуля.
    CreditLine credit(100, 1, 10);
    RiskScenario withCredit = scenario;
    credit.apply(withCredit, true);
    assert(std::abs(evaluator.calculateRisk(withCredit) - 0.0) < 0.000001);

    // При достаточном бюджете оптимизатор выбирает кредитную линию.
    vector<const MitigationMeasure *> measures = {&credit};
    PortfolioOptimizer optimizer({scenario}, measures, 10);
    OptimizationResult result = optimizer.optimize();
    assert(result.selectedMeasures.size() == 1);
    assert(std::abs(result.expectedRisk) < 0.000001);
    assert(std::abs(result.totalCost - 10.0) < 0.000001);

    // Если бюджета не хватает, мера не выбирается и риск не меняется.
    PortfolioOptimizer noBudgetOptimizer({scenario}, measures, 5);
    OptimizationResult noBudgetResult = noBudgetOptimizer.optimize();
    assert(noBudgetResult.selectedMeasures.empty());
    assert(std::abs(noBudgetResult.expectedRisk - 200.0) < 0.000001);

    return 0;
}
