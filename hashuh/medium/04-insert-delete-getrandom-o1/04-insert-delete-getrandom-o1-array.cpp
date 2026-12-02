#include <cstdlib>
#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

class RandomizedSet {
private:
    int vals[MAX];
    int size;

    int mapKeys[MAX];
    int mapIdx[MAX];
    int mapState[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

    int findIndex(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (mapState[pos] == EMPTY) return -1;
            if (mapState[pos] == OCCUPIED && mapKeys[pos] == key) return mapIdx[pos];
        }
        return -1;
    }

    void putIndex(int key, int arrayIdx) {
        int idx = hash(key);
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (mapState[pos] == OCCUPIED) {
                if (mapKeys[pos] == key) {
                    mapIdx[pos] = arrayIdx;
                    return;
                }
            } else if (mapState[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                mapKeys[target] = key;
                mapIdx[target] = arrayIdx;
                mapState[target] = OCCUPIED;
                return;
            }
        }
    }

    void eraseKey(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (mapState[pos] == EMPTY) return;
            if (mapState[pos] == OCCUPIED && mapKeys[pos] == key) {
                mapState[pos] = DELETED;
                return;
            }
        }
    }

public:
    RandomizedSet() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            vals[i] = 0;
            mapKeys[i] = 0;
            mapIdx[i] = -1;
            mapState[i] = EMPTY;
        }
    }

    bool insert(int val) {
        if (findIndex(val) != -1) return false;
        vals[size] = val;
        putIndex(val, size);
        size++;
        return true;
    }

    bool remove(int val) {
        int idx = findIndex(val);
        if (idx == -1) return false;

        int lastVal = vals[size - 1];
        vals[idx] = lastVal;
        size--;
        if (idx < size) {
            putIndex(lastVal, idx);
        }
        eraseKey(val);
        return true;
    }

    int getRandom() {
        return vals[rand() % size];
    }
};

int main() {
    srand(42);
    RandomizedSet rs;
    cout << "insert(10): " << rs.insert(10) << "\n";
    cout << "insert(20): " << rs.insert(20) << "\n";
    cout << "remove(10): " << rs.remove(10) << "\n";
    cout << "getRandom(): " << rs.getRandom() << "\n";
    return 0;
}
