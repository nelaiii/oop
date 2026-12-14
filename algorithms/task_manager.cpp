#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>

using namespace std;

// Хранит информацию об одной задаче.
class Task {
private:
    int userId;
    int taskId;
    int priority;

public:
    Task(int userId, int taskId, int priority)
        : userId(userId), taskId(taskId), priority(priority) {}

    int getUserId() const {
        return userId;
    }

    int getTaskId() const {
        return taskId;
    }

    int getPriority() const {
        return priority;
    }
};

// Определяет порядок задач: сначала больший приоритет,
// а при равном приоритете — больший номер задачи.
struct TaskCompare {
    bool operator()(const Task& first, const Task& second) const {
        if (first.getPriority() != second.getPriority()) {
            return first.getPriority() > second.getPriority();
        }

        return first.getTaskId() > second.getTaskId();
    }
};

// Управляет задачами пользователей и выбирает задачу для выполнения.
class TaskManager {
private:
    // Позволяет быстро найти задачу по ее номеру.
    unordered_map<int, Task> tasksById;

    // Хранит задачи в порядке их приоритета.
    set<Task, TaskCompare> priorityTasks;

public:
    // При создании менеджера добавляем начальный список задач.
    TaskManager(const vector<vector<int>>& tasks) {
        for (const vector<int>& task : tasks) {
            add(task[0], task[1], task[2]);
        }
    }

    // Добавляет задачу: номер пользователя, номер задачи, приоритет.
    void add(int userId, int taskId, int priority) {
        Task task(userId, taskId, priority);
        tasksById.emplace(taskId, task);
        priorityTasks.insert(task);
    }

    // Изменяет приоритет уже существующей задачи.
    void edit(int taskId, int newPriority) {
        auto it = tasksById.find(taskId);
        if (it == tasksById.end()) {
            return;
        }

        // Удаляем старую версию из упорядоченного множества.
        priorityTasks.erase(it->second);

        // Создаем задачу с прежними данными, но новым приоритетом.
        Task updatedTask(it->second.getUserId(), taskId, newPriority);
        it->second = updatedTask;
        priorityTasks.insert(updatedTask);
    }

    // Удаляет задачу по ее номеру.
    void rmv(int taskId) {
        auto it = tasksById.find(taskId);
        if (it == tasksById.end()) {
            return;
        }

        priorityTasks.erase(it->second);
        tasksById.erase(it);
    }

    // Выполняет задачу с наивысшим приоритетом и возвращает номер ее владельца.
    // Если задач нет, возвращает -1.
    int execTop() {
        if (priorityTasks.empty()) {
            return -1;
        }

        // Первый элемент множества — задача с наивысшим приоритетом.
        auto it = priorityTasks.begin();
        int userId = it->getUserId();
        int taskId = it->getTaskId();

        priorityTasks.erase(it);
        tasksById.erase(taskId);

        return userId;
    }
};

int main() {
    // Пример из условия: добавление, изменение, выполнение и удаление задач.
    vector<vector<int>> initialTasks = {
        {1, 101, 10},
        {2, 102, 20},
        {3, 103, 15}
    };

    TaskManager manager(initialTasks);
    manager.add(4, 104, 5);
    manager.edit(102, 8);

    cout << "Пример 1. Пользователь выполнившейся задачи: "
         << manager.execTop() << endl; // 3

    manager.rmv(101);
    manager.add(5, 105, 15);

    cout << "Пример 2. Пользователь выполнившейся задачи: "
         << manager.execTop() << endl; // 5

    // Проверяем правило для одинаковых приоритетов.
    TaskManager equalPriorityManager({{1, 201, 10}, {2, 202, 10}});
    cout << "Пример 3. При равном приоритете выбирается задача с большим номером: "
         << equalPriorityManager.execTop() << endl; // 2

    // Проверяем изменение приоритета как в большую, так и в меньшую сторону.
    TaskManager editManager({{1, 301, 4}, {2, 302, 9}});
    editManager.edit(301, 12);
    cout << "Пример 4. После повышения приоритета: "
         << editManager.execTop() << endl; // 1
    editManager.edit(302, 3);
    cout << "Пример 5. После понижения приоритета: "
         << editManager.execTop() << endl; // 2

    // После выполнения всех задач менеджер возвращает -1.
    cout << "Пример 6. Пустая система: "
         << editManager.execTop() << endl; // -1

    return 0;
}
