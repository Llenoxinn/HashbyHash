#include <iostream>
#define MAX 4099
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class SumFreqMap {
private:
    int keys[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int key) {
        long long k = key;
        return (int)(((k % MAX) + MAX) % MAX);
    }

public:
    SumFreqMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    void add(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                counts[pos] = 1;
                state[pos] = OCCUPIED;
                return;
            }
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                counts[pos]++;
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

int fourSumCount(int nums1[], int nums2[], int nums3[], int nums4[], int n) {
    SumFreqMap ab;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ab.add(nums1[i] + nums2[j]);
        }
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            total += ab.get(-(nums3[i] + nums4[j]));
        }
    }
    return total;
}

int main() {
    int a1[] = {1, 2}, a2[] = {-2, -1}, a3[] = {-1, 2}, a4[] = {0, 2};
    cout << "Test 1: " << fourSumCount(a1, a2, a3, a4, 2) << "\n";

    int b1[] = {0}, b2[] = {0}, b3[] = {0}, b4[] = {0};
    cout << "Test 2: " << fourSumCount(b1, b2, b3, b4, 1) << "\n";

    int c1[] = {-1, -1}, c2[] = {-1, 1}, c3[] = {-1, 1}, c4[] = {1, -1};
    cout << "Test 3: " << fourSumCount(c1, c2, c3, c4, 2) << "\n";

    return 0;
}
