#include <iostream>
#include <vector>
#include <deque>
#include <utility>
#include <limits>

using namespace std;

// Хранит карту: в каждой клетке записано направление стрелки.
// По этим стрелкам можно пройти от левого верхнего угла к правому нижнему.
class Grid {
private:
    vector<vector<int>> cells;

public:
    Grid(const vector<vector<int>>& cells) : cells(cells) {}

    int getRows() const {
        return cells.size();
    }

    int getCols() const {
        return cells[0].size();
    }

    int getDirection(int row, int col) const {
        return cells[row][col];
    }
};

// Ищет путь, на котором придется изменить минимальное число стрелок.
// Для этого используется 0-1 BFS: переход по стрелке стоит 0,
// а переход в другом направлении — 1.
class PathFinder {
private:
    const int dr[4] = {0, 0, 1, -1};
    const int dc[4] = {1, -1, 0, 0};

public:
    int findMinChanges(const Grid& grid) {
        int rows = grid.getRows();
        int cols = grid.getCols();

        // dist хранит минимальное число изменений, найденное до каждой клетки.
        // В начале считаем, что до всех клеток путь еще не найден.
        const int INF = numeric_limits<int>::max();
        vector<vector<int>> dist(rows, vector<int>(cols, INF));
        deque<pair<int, int>> q;

        // Начинаем из первой клетки: менять ее стрелку пока не требуется.
        dist[0][0] = 0;
        q.push_front({0, 0});

        // Обрабатываем клетки, пока в очереди остаются возможные переходы.
        while (!q.empty()) {
            int row = q.front().first;
            int col = q.front().second;
            q.pop_front();

            // Проверяем все четыре направления: вправо, влево, вниз и вверх.
            for (int i = 0; i < 4; i++) {
                int nextRow = row + dr[i];
                int nextCol = col + dc[i];

                if (nextRow < 0 || nextRow >= rows ||
                    nextCol < 0 || nextCol >= cols) {
                    continue;
                }

                // Если идем по стрелке, стоимость перехода равна 0.
                // Иначе нужно изменить стрелку, стоимость равна 1.
                int cost = (grid.getDirection(row, col) == i + 1) ? 0 : 1;
                int newDist = dist[row][col] + cost;

                // Обновляем результат, только если нашли путь с меньшей стоимостью.
                if (newDist < dist[nextRow][nextCol]) {
                    dist[nextRow][nextCol] = newDist;

                    // Переход без изменения стрелки выгоднее, поэтому ставим его
                    // в начало очереди. Переход с изменением — в конец.
                    if (cost == 0) {
                        q.push_front({nextRow, nextCol});
                    } else {
                        q.push_back({nextRow, nextCol});
                    }
                }
            }
        }

        // В правом нижнем углу хранится минимальное число изменений для всего пути.
        return dist[rows - 1][cols - 1];
    }
};

int main() {
    // 1 - вправо, 2 - влево, 3 - вниз, 4 - вверх.
    vector<vector<int>> cells = {
        {1, 1, 3},
        {3, 2, 2},
        {1, 1, 4}
    };

    Grid grid(cells);
    PathFinder finder;

    cout << "Минимальное количество изменений: "
         << finder.findMinChanges(grid) << endl;

    return 0;
}
