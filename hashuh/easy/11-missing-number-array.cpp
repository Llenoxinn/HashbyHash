#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class IntSet {
private:
    int keys[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    IntSet() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    void insert(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                state[pos] = OCCUPIED;
                return;
            }
            if (state[pos] == OCCUPIED && keys[pos] == key) return;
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

int missingNumberHash(int nums[], int n) {
    IntSet seen;
    for (int i = 0; i < n; i++) {
        seen.insert(nums[i]);
    }
    for (int x = 0; x <= n; x++) {
        if (!seen.contains(x)) return x;
    }
    return -1;
}

int missingNumberFastest(int nums[], int n) {
    int ans = n;
    for (int i = 0; i < n; i++) {
        ans ^= i ^ nums[i];
    }
    return ans;
}

int main() {
    int t1[] = {3, 0, 1};
    cout << "Test 1: " << missingNumberHash(t1, 3) << " / " << missingNumberFastest(t1, 3) << "\n";

    int t2[] = {0, 1};
    cout << "Test 2: " << missingNumberHash(t2, 2) << " / " << missingNumberFastest(t2, 2) << "\n";

    int t3[] = {9, 6, 4, 2, 3, 5, 7, 0, 1};
    cout << "Test 3: " << missingNumberHash(t3, 9) << " / " << missingNumberFastest(t3, 9) << "\n";

    return 0;
}
