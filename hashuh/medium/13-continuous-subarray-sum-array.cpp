#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class RemIndexMap {
private:
    int keys[MAX];
    int vals[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    RemIndexMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            vals[i] = -2;
            state[i] = EMPTY;
        }
    }

    int get(int rem) {
        int idx = hash(rem);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return -2;
            if (state[pos] == OCCUPIED && keys[pos] == rem) return vals[pos];
        }
        return -2;
    }

    void putIfAbsent(int rem, int firstIdx) {
        int idx = hash(rem);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED && keys[pos] == rem) return;
            if (state[pos] == EMPTY) {
                keys[pos] = rem;
                vals[pos] = firstIdx;
                state[pos] = OCCUPIED;
                return;
            }
        }
    }
};

bool checkSubarraySum(int nums[], int n, int k) {
    if (n < 2) return false;
    RemIndexMap firstSeen;
    firstSeen.putIfAbsent(0, -1);

    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        int rem = (int)(((sum % k) + k) % k);
        int prev = firstSeen.get(rem);
        if (prev != -2) {
            if (i - prev >= 2) return true;
        } else {
            firstSeen.putIfAbsent(rem, i);
        }
    }
    return false;
}

int main() {
    int t1[] = {23, 2, 4, 6, 7};
    cout << "Test 1: " << (checkSubarraySum(t1, 5, 6) ? "true" : "false") << "\n";

    int t2[] = {23, 2, 6, 4, 7};
    cout << "Test 2: " << (checkSubarraySum(t2, 5, 13) ? "true" : "false") << "\n";

    int t3[] = {0, 0};
    cout << "Test 3: " << (checkSubarraySum(t3, 2, 100000) ? "true" : "false") << "\n";

    return 0;
}
