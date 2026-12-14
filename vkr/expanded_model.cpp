#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <windows.h>

using namespace std;

// Материал, который используется при изготовлении продукции.
class Material {
    string name;
    string unit;
    double price;

public:
    Material(string name, string unit, double price)
        : name(name), unit(unit), price(price) {
    }

    string getName() const { return name; }
    string getUnit() const { return unit; }
    double getPrice() const { return price; }
};

// Сколько материала требуется для изготовления одного изделия.
struct MaterialNeed {
    Material* material;
    double quantity;
};

// Продукция: цена продажи, время изготовления и состав.
class Product {
    string name;
    double salePrice;
    double productionHours;
    vector<MaterialNeed> materials;

public:
    Product(string name, double salePrice, double productionHours)
        : name(name), salePrice(salePrice), productionHours(productionHours) {
    }

    void addMaterial(Material& material, double quantity) {
        materials.push_back({ &material, quantity });
    }

    string getName() const { return name; }
    double getSalePrice() const { return salePrice; }
    double getProductionHours(int amount) const {
        return productionHours * amount;
    }

    const vector<MaterialNeed>& getMaterials() const {
        return materials;
    }
};

// Условия работы с покупателем.
class Customer {
    string name;
    int paymentDelay;

public:
    Customer(string name, int paymentDelay)
        : name(name), paymentDelay(paymentDelay) {
    }

    string getName() const { return name; }
    int getPaymentDay(int completionDay) const {
        return completionDay + paymentDelay;
    }
};

// Условия закупки сырья у поставщика.
class Supplier {
    string name;
    int deliveryDays;

public:
    Supplier(string name, int deliveryDays)
        : name(name), deliveryDays(deliveryDays) {
    }

    string getName() const { return name; }
    int getDeliveryDay(int orderDay) const {
        return orderDay + deliveryDays;
    }
};

// Склад хранит остаток каждого материала по его названию.
class Inventory {
    map<string, double> stock;

public:
    void add(Material& material, double quantity) {
        stock[material.getName()] += quantity;
    }

    double getAmount(Material& material) const {
        auto it = stock.find(material.getName());
        if (it == stock.end()) return 0;
        return it->second;
    }

    bool hasEnough(Material& material, double quantity) const {
        return getAmount(material) >= quantity;
    }

    void consume(Material& material, double quantity) {
        stock[material.getName()] -= quantity;
    }

    void print() const {
        cout << "Остатки на складе:" << endl;
        for (const auto& item : stock) {
            cout << "  " << item.first << ": " << item.second << endl;
        }
    }
};

// Один ресурс имеет ограниченное количество рабочих часов в день.
// В этой учебной версии один заказ должен помещаться в один рабочий день.
class ProductionResource {
    string name;
    double hoursPerDay;
    map<int, double> bookedHours;

public:
    ProductionResource(string name, double hoursPerDay)
        : name(name), hoursPerDay(hoursPerDay) {
    }

    int findDay(double requiredHours, int firstDay) const {
        if (requiredHours > hoursPerDay) return -1;

        int day = firstDay;
        while (true) {
            auto it = bookedHours.find(day);
            double busy = (it == bookedHours.end()) ? 0 : it->second;

            if (hoursPerDay - busy >= requiredHours) {
                return day;
            }
            day++;
        }
    }

    void reserve(int day, double hours) {
        bookedHours[day] += hours;
    }

    string getName() const { return name; }
};

// Денежная операция хранит день и изменение остатка.
// Поступление положительное, выплата отрицательная.
class Operation {
protected:
    int day;
    double amount;
    string description;

public:
    Operation(int day, double amount, string description)
        : day(day), amount(amount), description(description) {
    }

    virtual ~Operation() {}
    int getDay() const { return day; }
    virtual double getAmount() const { return amount; }
    virtual void show() const {
        cout << "  " << description << ": " << amount << " руб." << endl;
    }
};

class Income : public Operation {
public:
    Income(int day, double amount, string description)
        : Operation(day, amount, description) {
    }

    void show() const override {
        cout << "  Поступление (" << description << "): +" << amount << " руб." << endl;
    }
};

class Outcome : public Operation {
public:
    Outcome(int day, double amount, string description)
        : Operation(day, -amount, description) {
    }

    void show() const override {
        cout << "  Выплата (" << description << "): -" << -amount << " руб." << endl;
    }
};

// Сценарий владеет созданными операциями и удаляет их в деструкторе.
class Scenario {
    double initialBalance;
    int horizon;
    vector<Operation*> operations;

public:
    Scenario(double initialBalance, int horizon)
        : initialBalance(initialBalance), horizon(horizon) {
    }

    ~Scenario() {
        for (Operation* operation : operations) {
            delete operation;
        }
    }

    Scenario(const Scenario&) = delete;
    Scenario& operator=(const Scenario&) = delete;

    int getHorizon() const { return horizon; }

    void addIncome(int day, double amount, string description) {
        if (day < 1 || day > horizon || amount <= 0) return;
        operations.push_back(new Income(day, amount, description));
    }

    void addOutcome(int day, double amount, string description) {
        if (day < 1 || day > horizon || amount <= 0) return;
        operations.push_back(new Outcome(day, amount, description));
    }

    void printCalendar() const {
        double balance = initialBalance;
        cout << endl << "Платежный календарь:" << endl;

        for (int day = 1; day <= horizon; day++) {
            double change = 0;
            cout << "День " << day << ":" << endl;

            for (Operation* operation : operations) {
                if (operation->getDay() == day) {
                    operation->show();
                    change += operation->getAmount();
                }
            }

            balance += change;
            cout << "  Остаток на конец дня: " << balance << " руб.";
            if (balance < 0) cout << " — кассовый разрыв";
            cout << endl;
        }
    }
};

enum OrderStatus {
    ACCEPTED,
    WAITING_FOR_MATERIALS,
    PLANNED,
    COMPLETED
};

// Заказ связывает покупателя с продукцией и количеством изделий.
class ProductionOrder {
    int id;
    Customer* customer;
    Product* product;
    int quantity;
    int orderDay;
    int completionDay;
    OrderStatus status;

public:
    ProductionOrder(int id, Customer& customer, Product& product,
                    int quantity, int orderDay)
        : id(id), customer(&customer), product(&product),
          quantity(quantity), orderDay(orderDay),
          completionDay(-1), status(ACCEPTED) {
    }

    int getId() const { return id; }
    Customer& getCustomer() const { return *customer; }
    Product& getProduct() const { return *product; }
    int getQuantity() const { return quantity; }
    int getOrderDay() const { return orderDay; }
    int getCompletionDay() const { return completionDay; }
    void setCompletionDay(int day) { completionDay = day; }
    void setStatus(OrderStatus newStatus) { status = newStatus; }

    string getStatus() const {
        if (status == ACCEPTED) return "принят";
        if (status == WAITING_FOR_MATERIALS) return "ожидает сырье";
        if (status == PLANNED) return "запланирован";
        return "выполнен";
    }

    void show() const {
        cout << "Заказ №" << id << ": " << product->getName()
             << ", количество: " << quantity
             << ", покупатель: " << customer->getName()
             << ", статус: " << getStatus() << endl;
    }
};

// Предприятие связывает заказ, склад, поставщика, ресурс и денежный сценарий.
class Enterprise {
    string name;
    Inventory inventory;
    Supplier* supplier;
    ProductionResource resource;
    Scenario scenario;
    vector<ProductionOrder> orders;
    int nextOrderId;

public:
    Enterprise(string name, Supplier& supplier, double hoursPerDay,
               double initialBalance, int horizon)
        : name(name), supplier(&supplier),
          resource("Производственный станок", hoursPerDay),
          scenario(initialBalance, horizon), nextOrderId(1) {
    }

    Inventory& getInventory() { return inventory; }
    Scenario& getScenario() { return scenario; }

    bool processOrder(Customer& customer, Product& product,
                      int quantity, int orderDay) {
        if (quantity <= 0 || orderDay < 1) return false;

        ProductionOrder order(nextOrderId++, customer, product, quantity, orderDay);
        order.show();

        // Сначала проверяем, сколько материала потребуется и чего не хватает.
        int deliveryDay = orderDay;
        double purchaseCost = 0;
        vector<pair<Material*, double>> shortages;

        for (const MaterialNeed& need : product.getMaterials()) {
            double required = need.quantity * quantity;
            double missing = required - inventory.getAmount(*need.material);

            if (missing > 0) {
                shortages.push_back({ need.material, missing });
                purchaseCost += missing * need.material->getPrice();
            }
        }

        if (!shortages.empty()) {
            deliveryDay = supplier->getDeliveryDay(orderDay);
            order.setStatus(WAITING_FOR_MATERIALS);
            cout << "  Не хватает сырья. Поставщик " << supplier->getName()
                 << " доставит его к дню " << deliveryDay << "." << endl;
        }

        // Заказ должен полностью помещаться в доступное время одного дня.
        int productionDay = resource.findDay(
            product.getProductionHours(quantity), deliveryDay);

        if (productionDay == -1) {
            cout << "  Заказ не запланирован: требуется слишком много часов." << endl;
            return false;
        }

        int paymentDay = customer.getPaymentDay(productionDay);
        if (paymentDay > scenario.getHorizon()) {
            cout << "  Заказ не запланирован: оплата выходит за горизонт календаря." << endl;
            return false;
        }

        // После проверки ограничений отражаем закупку и поступление сырья.
        if (!shortages.empty()) {
            for (const auto& shortage : shortages) {
                inventory.add(*shortage.first, shortage.second);
            }
            scenario.addOutcome(deliveryDay, purchaseCost,
                                "Закупка сырья у " + supplier->getName());
        }

        // Сырье списывается при запуске производства.
        for (const MaterialNeed& need : product.getMaterials()) {
            inventory.consume(*need.material, need.quantity * quantity);
        }

        resource.reserve(productionDay, product.getProductionHours(quantity));
        order.setStatus(PLANNED);
        order.setCompletionDay(productionDay);
        order.setStatus(COMPLETED);

        scenario.addIncome(paymentDay, product.getSalePrice() * quantity,
                           "Оплата заказа №" + to_string(order.getId()));

        orders.push_back(order);

        cout << "  Производство запланировано на день " << productionDay << "." << endl;
        cout << "  Оплата ожидается в день " << paymentDay << "." << endl;
        return true;
    }

    void showOrders() const {
        cout << endl << "Заказы предприятия:" << endl;
        for (const ProductionOrder& order : orders) {
            order.show();
            cout << "  Дата выполнения: " << order.getCompletionDay() << endl;
        }
    }

    void showInventory() const {
        inventory.print();
    }

    void showCalendar() const {
        scenario.printCalendar();
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Исходные данные предприятия.
    Material wood("Доска", "шт.", 120);
    Material paint("Краска", "л.", 300);

    Product table("Стол", 5000, 0.5);
    table.addMaterial(wood, 4);
    table.addMaterial(paint, 1);

    Customer customer("Мебельный магазин", 2);
    Supplier supplier("Поставщик материалов", 2);

    Enterprise enterprise("Мебельная мастерская", supplier,
                          8, 10000, 10);

    // На складе уже есть часть материалов.
    enterprise.getInventory().add(wood, 20);
    enterprise.getInventory().add(paint, 3);

    // Заказ на 10 столов: склад проверит нехватку, закупит остаток,
    // производство займет время, а оплата поступит с задержкой.
    enterprise.processOrder(customer, table, 10, 1);

    cout << endl;
    enterprise.showOrders();
    enterprise.showInventory();
    enterprise.showCalendar();

    return 0;
}
