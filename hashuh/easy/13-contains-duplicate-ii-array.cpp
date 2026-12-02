#include <iostream>
#define MAX 2003
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

class LastIndexMap {
private:
    int keys[MAX];
    int idxs[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    LastIndexMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            idxs[i] = -1;
            state[i] = EMPTY;
        }
    }

    int get(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return -1;
            if (state[pos] == OCCUPIED && keys[pos] == key) return idxs[pos];
        }
        return -1;
    }

    void put(int key, int valIdx) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY || (state[pos] == OCCUPIED && keys[pos] == key)) {
                keys[pos] = key;
                idxs[pos] = valIdx;
                state[pos] = OCCUPIED;
                return;
            }
        }
    }
};

class WindowSet {
private:
    int keys[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    WindowSet() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insertIfNew(int key) {
        int idx = hash(key);
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED && keys[pos] == key) return false;
            if (state[pos] == DELETED && firstDeleted == -1) firstDeleted = pos;
            if (state[pos] == EMPTY) {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = key;
                state[target] = OCCUPIED;
                return true;
            }
        }
        if (firstDeleted != -1) {
            keys[firstDeleted] = key;
            state[firstDeleted] = OCCUPIED;
            return true;
        }
        return false;
    }

    void erase(int key) {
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

bool containsNearbyDuplicateHash(int nums[], int n, int k) {
    if (k <= 0) return false;
    LastIndexMap seen;
    for (int i = 0; i < n; i++) {
        int prev = seen.get(nums[i]);
        if (prev != -1 && i - prev <= k) return true;
        seen.put(nums[i], i);
    }
    return false;
}

bool containsNearbyDuplicateFastest(int nums[], int n, int k) {
    if (k <= 0) return false;
    WindowSet window;
    for (int i = 0; i < n; i++) {
        if (i > k) window.erase(nums[i - k - 1]);
        if (!window.insertIfNew(nums[i])) return true;
    }
    return false;
}

int main() {
    int t1[] = {1, 2, 3, 1};
    cout << "Test 1: " << (containsNearbyDuplicateHash(t1, 4, 3) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t1, 4, 3) ? "true" : "false") << "\n";

    int t2[] = {1, 0, 1, 1};
    cout << "Test 2: " << (containsNearbyDuplicateHash(t2, 4, 1) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t2, 4, 1) ? "true" : "false") << "\n";

    int t3[] = {1, 2, 3, 1, 2, 3};
    cout << "Test 3: " << (containsNearbyDuplicateHash(t3, 6, 2) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t3, 6, 2) ? "true" : "false") << "\n";

    return 0;
}
