#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class RemFreqMap {
private:
    int keys[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    RemFreqMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    int get(int rem) {
        int idx = hash(rem);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return 0;
            if (state[pos] == OCCUPIED && keys[pos] == rem) return counts[pos];
        }
        return 0;
    }

    void increment(int rem) {
        int idx = hash(rem);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = rem;
                counts[pos] = 1;
                state[pos] = OCCUPIED;
                return;
            }
            if (state[pos] == OCCUPIED && keys[pos] == rem) {
                counts[pos]++;
                return;
            }
        }
    }
};

int subarraysDivByKHash(int nums[], int n, int k) {
    RemFreqMap seen;
    seen.increment(0);
    int rem = 0;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        rem = ((rem + nums[i]) % k + k) % k;
        ans += seen.get(rem);
        seen.increment(rem);
    }
    return ans;
}

int subarraysDivByKFastest(int nums[], int n, int k) {
    int remCount[MAX];
    for (int i = 0; i < k; i++) remCount[i] = 0;
    remCount[0] = 1;

    int rem = 0;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        rem = ((rem + nums[i]) % k + k) % k;
        ans += remCount[rem];
        remCount[rem]++;
    }
    return ans;
}

int main() {
    int t1[] = {4, 5, 0, -2, -3, 1};
    cout << "Test 1: " << subarraysDivByKHash(t1, 6, 5)
         << " / " << subarraysDivByKFastest(t1, 6, 5) << "\n";

    int t2[] = {5};
    cout << "Test 2: " << subarraysDivByKHash(t2, 1, 9)
         << " / " << subarraysDivByKFastest(t2, 1, 9) << "\n";

    return 0;
}
