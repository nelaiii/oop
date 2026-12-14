#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Хранит зависимости между курсами и находит допустимый порядок их прохождения.
class CoursePlanner {
private:
    int courseCount;
    // nextCourses хранит курсы, которые можно проходить после текущего курса.
    vector<vector<int>> nextCourses;
    // prerequisitesCount показывает, сколько обязательных курсов еще не пройдено.
    vector<int> prerequisitesCount;

public:
    CoursePlanner(int n)
        : courseCount(n), nextCourses(n), prerequisitesCount(n, 0) {}

    // prerequisite нужно пройти до course.
    void addPrerequisite(int course, int prerequisite) {
        nextCourses[prerequisite].push_back(course);
        prerequisitesCount[course]++;
    }

    vector<int> findOrder() {
        // В order постепенно собираем итоговый порядок курсов.
        vector<int> order;
        // Работаем с копией счетчиков, чтобы исходные зависимости не изменились.
        vector<int> degree = prerequisitesCount;
        // В очередь помещаем курсы, которые уже можно проходить.
        queue<int> q;

        // Сначала добавляем курсы, у которых нет обязательных условий.
        for (int i = 0; i < courseCount; i++) {
            if (degree[i] == 0) {
                q.push(i);
            }
        }

        // Каждый раз берем курс, для которого больше нет невыполненных требований.
        while (!q.empty()) {
            int course = q.front();
            q.pop();
            // Добавляем его в ответ: все его обязательные курсы уже пройдены.
            order.push_back(course);

            // После прохождения курса уменьшаем число зависимостей
            // у курсов, для которых он был обязательным.
            for (int next : nextCourses[course]) {
                degree[next]--;

                // Если требования для следующего курса выполнены, его тоже можно пройти.
                if (degree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // Если не удалось добавить все курсы, зависимости образуют цикл.
        // Если в ответе не все курсы, значит, есть замкнутая зависимость:
        // ни один из курсов такого цикла нельзя начать проходить.
        if (static_cast<int>(order.size()) != courseCount) {
            return {};
        }

        return order;
    }
};

int main() {
    CoursePlanner planner(4);

    // Формат: курс, обязательный предварительный курс.
    planner.addPrerequisite(1, 0);
    planner.addPrerequisite(2, 0);
    planner.addPrerequisite(3, 1);
    planner.addPrerequisite(3, 2);

    vector<int> order = planner.findOrder();

    if (order.empty()) {
        cout << "Невозможно пройти все курсы: есть циклическая зависимость."
             << endl;
    } else {
        cout << "Порядок прохождения курсов: ";
        for (int course : order) {
            cout << course << " ";
        }
        cout << endl;
    }

    return 0;
}
