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

int longestConsecutive(int nums[], int n) {
    IntSet set;
    for (int i = 0; i < n; i++) {
        set.insert(nums[i]);
    }

    int best = 0;
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        if (!set.contains(x - 1)) {
            int len = 1;
            while (set.contains(x + len)) {
                len++;
            }
            if (len > best) best = len;
        }
    }
    return best;
}

int main() {
    int t1[] = {100, 4, 200, 1, 3, 2};
    cout << "Test 1: " << longestConsecutive(t1, 6) << "\n";

    int t2[] = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
    cout << "Test 2: " << longestConsecutive(t2, 10) << "\n";

    return 0;
}
