#include <iostream>
#include <vector>
using namespace std;

struct Pair {
    int key;
    int val;
};

// Open Hashing (Separate Chaining) HashMap
class MyHashMap {
private:
    int cap;
    vector<vector<Pair>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    MyHashMap() {
        cap = 769;
        buckets.resize(cap);
    }

    void put(int key, int value) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i].val = value;
                return;
            }
        }
        Pair p;
        p.key = key;
        p.val = value;
        buckets[idx].push_back(p);
    }

    int get(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                return buckets[idx][i].val;
            }
        }
        return -1;
    }

    void remove(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i] = buckets[idx].back();
                buckets[idx].pop_back();
                return;
            }
        }
    }
};

int main() {
    MyHashMap map;
    map.put(1, 100);
    map.put(2, 200);
    map.put(770, 999); // collides with key 1

    cout << "get(1): " << map.get(1) << "\n";
    cout << "get(3): " << map.get(3) << "\n";
    cout << "get(770): " << map.get(770) << "\n";

    map.put(2, 250); // overwrite
    cout << "after put(2, 250), get(2): " << map.get(2) << "\n";

    map.remove(1);
    cout << "after remove(1), get(1): " << map.get(1) << "\n";
    cout << "after remove(1), get(770): " << map.get(770) << "\n";

    return 0;
}
