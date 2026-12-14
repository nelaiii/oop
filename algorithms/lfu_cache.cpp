#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

// LFU-кэш удаляет элемент с наименьшей частотой обращений.
// Если частоты равны, удаляется тот, к которому дольше не обращались.
class LFUCache {
    struct CacheItem {
        int value;
        int frequency;
        list<int>::iterator position;
    };

    int capacity;
    int minFrequency;
    unordered_map<int, CacheItem> items;
    unordered_map<int, list<int>> frequencyLists;

    void increaseFrequency(int key) {
        CacheItem& item = items[key];
        int oldFrequency = item.frequency;

        frequencyLists[oldFrequency].erase(item.position);
        if (frequencyLists[oldFrequency].empty()) {
            frequencyLists.erase(oldFrequency);
            if (minFrequency == oldFrequency) minFrequency++;
        }

        item.frequency++;
        frequencyLists[item.frequency].push_front(key);
        item.position = frequencyLists[item.frequency].begin();
    }

public:
    LFUCache(int capacity) : capacity(capacity), minFrequency(0) {}

    int get(int key) {
        auto it = items.find(key);
        if (it == items.end()) return -1;

        increaseFrequency(key);
        return it->second.value;
    }

    void put(int key, int value) {
        if (capacity <= 0) return;

        auto it = items.find(key);
        if (it != items.end()) {
            it->second.value = value;
            increaseFrequency(key);
            return;
        }

        if ((int)items.size() == capacity) {
            int oldKey = frequencyLists[minFrequency].back();
            frequencyLists[minFrequency].pop_back();
            if (frequencyLists[minFrequency].empty())
                frequencyLists.erase(minFrequency);
            items.erase(oldKey);
        }

        minFrequency = 1;
        frequencyLists[1].push_front(key);
        items[key] = { value, 1, frequencyLists[1].begin() };
    }

    void print() const {
        cout << "Содержимое кэша:" << endl;
        for (const auto& item : items) {
            cout << "  ключ " << item.first << ", значение " << item.second.value
                 << ", частота " << item.second.frequency << endl;
        }
    }
};

int main() {
    LFUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    cout << "get(1) = " << cache.get(1) << endl;
    cache.put(3, 30); // Удаляется ключ 2: у него меньше обращений.
    cout << "get(2) = " << cache.get(2) << endl;
    cout << "get(3) = " << cache.get(3) << endl;
    cache.print();
    return 0;
}
