#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// Closed Hashing (Open Addressing with Linear Probing) HashSet using raw arrays
class MyHashSet {
private:
    int keys[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    MyHashSet() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    void add(int key) {
        int idx = hash(key);
        int firstDeleted = -1;

        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == key) return;
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = key;
                state[target] = OCCUPIED;
                return;
            }
        }

        if (firstDeleted != -1) {
            keys[firstDeleted] = key;
            state[firstDeleted] = OCCUPIED;
        }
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

    bool contains(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == key) return true;
        }
        return false;
    }
};

int main() {
    MyHashSet set;
    set.add(10);
    set.add(1019); // collides with 10 (1019 % 1009 == 10)
    set.add(2028); // collides again

    cout << "contains(10): " << (set.contains(10) ? "true" : "false") << "\n";
    cout << "contains(1019): " << (set.contains(1019) ? "true" : "false") << "\n";
    cout << "contains(2028): " << (set.contains(2028) ? "true" : "false") << "\n";

    // Deleting 10 leaves a DELETED tombstone so 1019 and 2028 remain reachable
    set.remove(10);
    cout << "after remove(10), contains(10): " << (set.contains(10) ? "true" : "false") << "\n";
    cout << "after remove(10), contains(1019): " << (set.contains(1019) ? "true" : "false") << "\n";
    cout << "after remove(10), contains(2028): " << (set.contains(2028) ? "true" : "false") << "\n";

    return 0;
}
