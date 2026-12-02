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

    int increment(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                counts[pos] = 1;
                state[pos] = OCCUPIED;
                return 1;
            }
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                counts[pos]++;
                return counts[pos];
            }
        }
        return 0;
    }
};

int majorityElementHash(int nums[], int n) {
    FreqMap counts;
    int need = n / 2;
    for (int i = 0; i < n; i++) {
        if (counts.increment(nums[i]) > need) {
            return nums[i];
        }
    }
    return nums[0];
}

int majorityElementFastest(int nums[], int n) {
    int candidate = 0;
    int votes = 0;
    for (int i = 0; i < n; i++) {
        if (votes == 0) {
            candidate = nums[i];
        }
        if (nums[i] == candidate) {
            votes++;
        } else {
            votes--;
        }
    }
    return candidate;
}

int main() {
    int t1[] = {3, 2, 3};
    cout << "Test 1: " << majorityElementHash(t1, 3) << " / " << majorityElementFastest(t1, 3) << "\n";

    int t2[] = {2, 2, 1, 1, 1, 2, 2};
    cout << "Test 2: " << majorityElementHash(t2, 7) << " / " << majorityElementFastest(t2, 7) << "\n";

    int t3[] = {-5, 4, -5, -5, 2};
    cout << "Test 3: " << majorityElementHash(t3, 5) << " / " << majorityElementFastest(t3, 5) << "\n";

    return 0;
}
