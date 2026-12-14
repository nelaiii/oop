#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Хранит зависимости между курсами и строит порядок их прохождения.
class CoursePlanner {
private:
    int courseCount;
    vector<vector<int>> nextCourses;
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
        vector<int> order;
        vector<int> degree = prerequisitesCount;
        queue<int> q;

        // Сначала добавляем курсы, у которых нет обязательных условий.
        for (int i = 0; i < courseCount; i++) {
            if (degree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int course = q.front();
            q.pop();
            order.push_back(course);

            // После прохождения курса уменьшаем число зависимостей
            // у курсов, для которых он был обязательным.
            for (int next : nextCourses[course]) {
                degree[next]--;

                if (degree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // Если не удалось добавить все курсы, зависимости образуют цикл.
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
