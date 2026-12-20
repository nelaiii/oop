#define ALGORITHM_TEST
#include "grid_path.cpp"
#include <cassert>

int main() {
    PathFinder finder;

    // Если все стрелки ведут по выбранному пути, менять их не нужно.
    Grid noChanges({{3, 1}, {1, 1}});
    assert(finder.findMinChanges(noChanges) == 0);

    // Для достижения цели нужно изменить одну стрелку.
    Grid oneChange({{1, 1}, {1, 1}});
    assert(finder.findMinChanges(oneChange) == 1);

    // В сетке из одной клетки путь уже завершен.
    Grid oneCell({{4}});
    assert(finder.findMinChanges(oneCell) == 0);

    return 0;
}
