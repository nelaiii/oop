#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class MedianFinder {
    priority_queue<int> lower;
    priority_queue<int, vector<int>, greater<int>> upper;
public:
    void addNum(int number) {
        if (lower.empty() || number <= lower.top()) lower.push(number);
        else upper.push(number);

        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        }
        else if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

    double findMedian() const {
        if (lower.size() > upper.size()) return lower.top();
        return (lower.top() + upper.top()) / 2.0;
    }
};

int main() {
    MedianFinder finder;
    vector<int> numbers = { 5, 2, 10, 4 };
    for (int number : numbers) {
        finder.addNum(number);
        cout << "После добавления " << number
             << " медиана = " << finder.findMedian() << endl;
    }
    return 0;
}
