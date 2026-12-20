#define ALGORITHM_TEST
#include "bus_routes.cpp"
#include <cassert>

int main() {
    RoutePlanner planner;

    // Доехать можно на одном автобусе.
    BusNetwork oneBus;
    oneBus.addRoute(BusRoute({1, 2, 3, 4}));
    assert(planner.findMinBuses(oneBus, 1, 4) == 1);

    // Для поездки нужны две пересадки, то есть три автобуса.
    BusNetwork transfers;
    transfers.addRoute(BusRoute({1, 2}));
    transfers.addRoute(BusRoute({2, 3}));
    transfers.addRoute(BusRoute({3, 4}));
    assert(planner.findMinBuses(transfers, 1, 4) == 3);

    // Если маршруты не связаны, путь не найден.
    BusNetwork disconnected;
    disconnected.addRoute(BusRoute({1, 2}));
    disconnected.addRoute(BusRoute({7, 8}));
    assert(planner.findMinBuses(disconnected, 1, 8) == -1);

    // Если начало и конец совпадают, автобус не нужен.
    assert(planner.findMinBuses(oneBus, 2, 2) == 0);

    return 0;
}
