#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class FreqMap {
private:
    int keys[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    FreqMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    void add(int key, int delta) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                counts[pos] = delta;
                state[pos] = OCCUPIED;
                return;
            }
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                counts[pos] += delta;
                return;
            }
        }
    }

    int get(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return 0;
            if (state[pos] == OCCUPIED && keys[pos] == key) return counts[pos];
        }
        return 0;
    }
};

int subarraySum(int nums[], int n, int k) {
    FreqMap prefixCount;
    prefixCount.add(0, 1);

    int sum = 0;
    int total = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        total += prefixCount.get(sum - k);
        prefixCount.add(sum, 1);
    }
    return total;
}

int main() {
    int t1[] = {1, 1, 1};
    cout << "Test 1 (k=2): " << subarraySum(t1, 3, 2) << "\n";

    int t2[] = {1, 2, 3};
    cout << "Test 2 (k=3): " << subarraySum(t2, 3, 3) << "\n";

    int t3[] = {3, 4, 7, 2, -3, 1, 4, 2};
    cout << "Test 3 (k=7): " << subarraySum(t3, 8, 7) << "\n";

    return 0;
}
