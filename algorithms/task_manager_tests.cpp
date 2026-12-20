#define ALGORITHM_TEST
#include "task_manager.cpp"
#include <cassert>

int main() {
    // Выполняется задача с наибольшим приоритетом.
    TaskManager manager({{1, 101, 5}, {2, 102, 10}});
    assert(manager.execTop() == 2);

    // После изменения приоритета задача становится первой.
    TaskManager edited({{1, 201, 4}, {2, 202, 9}});
    edited.edit(201, 12);
    assert(edited.execTop() == 1);

    // При равном приоритете выбирается задача с большим номером.
    TaskManager equalPriority({{1, 301, 7}, {2, 302, 7}});
    assert(equalPriority.execTop() == 2);

    // Удаленная задача не должна выполняться.
    TaskManager removed({{1, 401, 10}, {2, 402, 5}});
    removed.rmv(401);
    assert(removed.execTop() == 2);

    // Для пустого менеджера возвращается -1.
    TaskManager empty({});
    assert(empty.execTop() == -1);

    return 0;
}
