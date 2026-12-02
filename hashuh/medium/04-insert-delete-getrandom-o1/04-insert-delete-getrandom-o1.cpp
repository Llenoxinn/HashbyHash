#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

struct Slot {
    int key;
    int idx;
};

class RandomizedSet {
private:
    int cap;
    vector<vector<Slot>> buckets;
    vector<int> vals;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

    int findIndex(int val) {
        int b = hash(val);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == val) return buckets[b][i].idx;
        }
        return -1;
    }

    void putIndex(int val, int idx) {
        int b = hash(val);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == val) {
                buckets[b][i].idx = idx;
                return;
            }
        }
        Slot s;
        s.key = val;
        s.idx = idx;
        buckets[b].push_back(s);
    }

    void eraseKey(int val) {
        int b = hash(val);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == val) {
                buckets[b][i] = buckets[b].back();
                buckets[b].pop_back();
                return;
            }
        }
    }

public:
    RandomizedSet() {
        cap = 769;
        buckets.resize(cap);
    }

    bool insert(int val) {
        if (findIndex(val) != -1) return false;
        vals.push_back(val);
        putIndex(val, (int)vals.size() - 1);
        return true;
    }

    bool remove(int val) {
        int idx = findIndex(val);
        if (idx == -1) return false;

        int lastVal = vals.back();
        vals[idx] = lastVal;
        vals.pop_back();
        if (idx < (int)vals.size()) {
            putIndex(lastVal, idx);
        }
        eraseKey(val);
        return true;
    }

    int getRandom() {
        return vals[rand() % vals.size()];
    }
};

int main() {
    srand(42);
    RandomizedSet rs;
    cout << "insert(1): " << rs.insert(1) << "\n";
    cout << "remove(2): " << rs.remove(2) << "\n";
    cout << "insert(2): " << rs.insert(2) << "\n";
    cout << "getRandom(): " << rs.getRandom() << "\n";
    cout << "remove(1): " << rs.remove(1) << "\n";
    cout << "insert(2): " << rs.insert(2) << "\n";
    cout << "getRandom(): " << rs.getRandom() << "\n";
    return 0;
}
