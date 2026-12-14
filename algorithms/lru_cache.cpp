#include <iostream>
#include <list>
#include <unordered_map>

using namespace std;

// Кэш хранит пары ключ-значение и запоминает порядок обращений.
// В начале списка находится недавно использованный элемент,
// в конце — тот, к которому обращались давно.
class LRUCache {
    int capacity;
    list<pair<int, int>> items;
    unordered_map<int, list<pair<int, int>>::iterator> positions;

public:
    LRUCache(int capacity) : capacity(capacity) {
    }

    int get(int key) {
        auto it = positions.find(key);

        if (it == positions.end()) {
            return -1;
        }

        // Перемещаем найденный элемент в начало списка.
        items.splice(items.begin(), items, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        if (capacity <= 0) return;

        auto it = positions.find(key);

        if (it != positions.end()) {
            // Если ключ уже есть, обновляем значение и его положение.
            it->second->second = value;
            items.splice(items.begin(), items, it->second);
            return;
        }

        if (items.size() == capacity) {
            // Последний элемент использовался дольше всего.
            int oldKey = items.back().first;
            items.pop_back();
            positions.erase(oldKey);
        }

        items.push_front({ key, value });
        positions[key] = items.begin();
    }

    void print() const {
        cout << "Кэш (от недавно использованных к давно использованным): ";
        for (const auto& item : items) {
            cout << "[" << item.first << ": " << item.second << "] ";
        }
        cout << endl;
    }
};

int main() {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.print();

    cout << "get(1) = " << cache.get(1) << endl;
    cache.put(3, 30); // Ключ 2 удаляется как давно не использовавшийся.
    cache.print();

    cout << "get(2) = " << cache.get(2) << endl;
    cout << "get(3) = " << cache.get(3) << endl;

    return 0;
}
