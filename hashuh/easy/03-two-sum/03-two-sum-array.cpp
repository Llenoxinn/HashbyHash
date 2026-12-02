#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class IndexMap {
private:
    int keys[MAX];
    int vals[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    IndexMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            vals[i] = -1;
            state[i] = EMPTY;
        }
    }

    void put(int key, int val) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY || (state[pos] == OCCUPIED && keys[pos] == key)) {
                keys[pos] = key;
                vals[pos] = val;
                state[pos] = OCCUPIED;
                return;
            }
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
};

void twoSum(int nums[], int n, int target, int outIdx[]) {
    IndexMap seen;
    outIdx[0] = -1;
    outIdx[1] = -1;

    for (int i = 0; i < n; i++) {
        int need = target - nums[i];
        int match = seen.get(need);
        if (match != -1) {
            outIdx[0] = match;
            outIdx[1] = i;
            return;
        }
        seen.put(nums[i], i);
    }
}

int main() {
    int out[2];

    int t1[] = {2, 7, 11, 15};
    twoSum(t1, 4, 9, out);
    cout << "Test 1: [" << out[0] << ", " << out[1] << "]\n";

    int t2[] = {-3, 4, 3, 90};
    twoSum(t2, 4, 0, out);
    cout << "Test 2: [" << out[0] << ", " << out[1] << "]\n";

    return 0;
}
