#include <iostream>
#include <vector>
#include <deque>
#include <utility>
#include <limits>

using namespace std;

// Хранит направления стрелок в клетках.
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

// Ищет путь, для которого нужно изменить минимальное число стрелок.
class PathFinder {
private:
    const int dr[4] = {0, 0, 1, -1};
    const int dc[4] = {1, -1, 0, 0};

public:
    int findMinChanges(const Grid& grid) {
        int rows = grid.getRows();
        int cols = grid.getCols();

        const int INF = numeric_limits<int>::max();
        vector<vector<int>> dist(rows, vector<int>(cols, INF));
        deque<pair<int, int>> q;

        dist[0][0] = 0;
        q.push_front({0, 0});

        while (!q.empty()) {
            int row = q.front().first;
            int col = q.front().second;
            q.pop_front();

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

                if (newDist < dist[nextRow][nextCol]) {
                    dist[nextRow][nextCol] = newDist;

                    if (cost == 0) {
                        q.push_front({nextRow, nextCol});
                    } else {
                        q.push_back({nextRow, nextCol});
                    }
                }
            }
        }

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
