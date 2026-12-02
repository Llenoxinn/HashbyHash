#include <iostream>
#include <vector>
using namespace std;

// Open Hashing (Separate Chaining) HashSet using vector buckets
class MyHashSet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    MyHashSet() {
        cap = 769;
        buckets.resize(cap);
    }

    void add(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return;
        }
        buckets[idx].push_back(key);
    }

    void remove(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) {
                buckets[idx][i] = buckets[idx].back();
                buckets[idx].pop_back();
                return;
            }
        }
    }

    bool contains(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return true;
        }
        return false;
    }
};

int main() {
    MyHashSet set;
    set.add(1);
    set.add(2);
    set.add(770); // collides with 1 (770 % 769 == 1)

    cout << "contains(1): " << (set.contains(1) ? "true" : "false") << "\n";
    cout << "contains(3): " << (set.contains(3) ? "true" : "false") << "\n";
    cout << "contains(770): " << (set.contains(770) ? "true" : "false") << "\n";

    set.add(2); // duplicate
    cout << "contains(2): " << (set.contains(2) ? "true" : "false") << "\n";

    set.remove(1);
    cout << "after remove(1), contains(1): " << (set.contains(1) ? "true" : "false") << "\n";
    cout << "after remove(1), contains(770): " << (set.contains(770) ? "true" : "false") << "\n";

    return 0;
}
