#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// Closed Hashing (Linear Probing) HashMap using parallel raw arrays
class MyHashMap {
private:
    int keys[MAX];
    int vals[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    MyHashMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            vals[i] = 0;
            state[i] = EMPTY;
        }
    }

    void put(int key, int value) {
        int idx = hash(key);
        int firstDeleted = -1;

        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == key) {
                    vals[pos] = value;
                    return;
                }
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = key;
                vals[target] = value;
                state[target] = OCCUPIED;
                return;
            }
        }

        if (firstDeleted != -1) {
            keys[firstDeleted] = key;
            vals[firstDeleted] = value;
            state[firstDeleted] = OCCUPIED;
        }
    }

    int get(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return -1;
            if (state[pos] == OCCUPIED && keys[pos] == key) return vals[pos];
        }
        return -1;
    }

    void remove(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return;
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                state[pos] = DELETED;
                return;
            }
        }
    }
};

int main() {
    MyHashMap map;
    map.put(5, 50);
    map.put(1014, 75); // collides with 5 (1014 % 1009 == 5)
    map.put(5, 55);    // update existing key

    cout << "get(5): " << map.get(5) << "\n";
    cout << "get(1014): " << map.get(1014) << "\n";

    map.remove(5);
    cout << "after remove(5), get(5): " << map.get(5) << "\n";
    cout << "after remove(5), get(1014): " << map.get(1014) << "\n";

    return 0;
}
