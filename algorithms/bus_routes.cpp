#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>

using namespace std;

// хранит остановки одного автобусного маршрута
class BusRoute {
private:
    vector<int> stops;

public:
    BusRoute(const vector<int>& stops) : stops(stops) {}

    const vector<int>& getStops() const {
        return stops;
    }
};

// хранит автобусные маршруты и помогает найти автобусы на нужной остановке
class BusNetwork {
private:
    vector<BusRoute> routes;

    // для каждой остановки запоминаем номера маршрутов, которые через нее проходят
    unordered_map<int, vector<int>> routesByStop;

public:
    void addRoute(const BusRoute& route) {
        int routeIndex = routes.size();
        routes.push_back(route);

        // заполняем справочник остановок при добавлении маршрута
        for (int stop : route.getStops()) {
            routesByStop[stop].push_back(routeIndex);
        }
    }

    int getRouteCount() const {
        return routes.size();
    }

    const BusRoute& getRoute(int routeIndex) const {
        return routes[routeIndex];
    }

    // возвращаем маршруты, проходящие через остановку
    // если остановка неизвестна, возвращаем пустой список
    vector<int> getRoutesAtStop(int stop) const {
        auto it = routesByStop.find(stop);
        if (it == routesByStop.end()) {
            return {};
        }
        return it->second;
    }

    bool hasStop(int stop) const {
        return routesByStop.find(stop) != routesByStop.end();
    }
};

// находит путь, для которого нужно воспользоваться минимальным количеством автобусов
class RoutePlanner {
public:
    int findMinBuses(const BusNetwork& network, int source, int target) {
        // если начало и конец совпадают, ехать на автобусе не нужно
        if (source == target) {
            return 0;
        }

        // если хотя бы одной остановки нет в сети, добраться до цели нельзя
        if (!network.hasStop(source) || !network.hasStop(target)) {
            return -1;
        }

        // в очереди храним номер маршрута и количество автобусов, на которых уже едем
        queue<pair<int, int>> q;
        vector<bool> visitedRoutes(network.getRouteCount(), false);
        unordered_set<int> visitedStops;

        // в самом начале можно сесть на любой автобус, проходящий через source
        vector<int> startRoutes = network.getRoutesAtStop(source);
        for (int routeIndex : startRoutes) {
            q.push({routeIndex, 1});
            visitedRoutes[routeIndex] = true;
        }

        // BFS рассматривает сначала варианты с меньшим количеством автобусов
        while (!q.empty()) {
            int routeIndex = q.front().first;
            int busesCount = q.front().second;
            q.pop();

            const vector<int>& stops = network.getRoute(routeIndex).getStops();
            // на этом автобусе можно доехать до любой его остановки
            for (int stop : stops) {
                if (stop == target) {
                    return busesCount;
                }
                // если остановку уже рассматривали, повторно искать пересадки через нее не нужно
                if (visitedStops.find(stop) != visitedStops.end()) {
                    continue;
                }
                visitedStops.insert(stop);
                // на этой остановке можно пересесть на другие маршруты
                vector<int> nextRoutes = network.getRoutesAtStop(stop);
                for (int nextRoute : nextRoutes) {
                    if (!visitedRoutes[nextRoute]) {
                        visitedRoutes[nextRoute] = true;
                        q.push({nextRoute, busesCount + 1});
                    }
                }
            }
        }
        // очередь закончилась, но целевая остановка так и не встретилась.
        return -1;
    }
};

#ifndef ALGORITHM_TEST
int main() {
    // 1 пример. нужно доехать на первом автобусе до остановки 7, затем пересесть на второй автобус
    BusNetwork network;
    network.addRoute(BusRoute({1, 2, 7}));
    network.addRoute(BusRoute({3, 6, 7}));

    RoutePlanner planner;
    cout << "Пример 1. Минимальное количество автобусов: "
         << planner.findMinBuses(network, 1, 6) << endl;

    // 2 пример. обе остановки находятся на одном маршруте
    BusNetwork oneBusNetwork;
    oneBusNetwork.addRoute(BusRoute({10, 20, 30, 40}));
    cout << "Пример 2. Минимальное количество автобусов: "
         << planner.findMinBuses(oneBusNetwork, 10, 40) << endl;

    // 3 пример. между остановками нет общего маршрута и пересадок
    BusNetwork disconnectedNetwork;
    disconnectedNetwork.addRoute(BusRoute({1, 2, 3}));
    disconnectedNetwork.addRoute(BusRoute({7, 8, 9}));
    cout << "Пример 3. Минимальное количество автобусов: "
         << planner.findMinBuses(disconnectedNetwork, 1, 9) << endl;

    // 4 пример. мы уже на нужной остановке
    cout << "Пример 4. Минимальное количество автобусов: "
         << planner.findMinBuses(network, 1, 1) << endl;

    // 5 пример. для поездки нужны две пересадки, то есть три автобуса
    BusNetwork transferNetwork;
    transferNetwork.addRoute(BusRoute({1, 2}));
    transferNetwork.addRoute(BusRoute({2, 3}));
    transferNetwork.addRoute(BusRoute({3, 6}));
    cout << "Пример 5. Минимальное количество автобусов: "
         << planner.findMinBuses(transferNetwork, 1, 6) << endl;

    return 0;
}

#endif
