#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class IntFreqMap {
private:
    int keys[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    IntFreqMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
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

    int add(int key, int delta) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                counts[pos] = delta;
                state[pos] = OCCUPIED;
                return counts[pos];
            }
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                counts[pos] += delta;
                return counts[pos];
            }
        }
        return 0;
    }
};

int atMostK(int nums[], int n, int k) {
    if (k <= 0) return 0;
    IntFreqMap freq;
    int left = 0, distinct = 0, total = 0;
    for (int right = 0; right < n; right++) {
        if (freq.add(nums[right], 1) == 1) distinct++;
        while (distinct > k) {
            if (freq.add(nums[left], -1) == 0) distinct--;
            left++;
        }
        total += right - left + 1;
    }
    return total;
}

int subarraysWithKDistinctHash(int nums[], int n, int k) {
    return atMostK(nums, n, k) - atMostK(nums, n, k - 1);
}

int subarraysWithKDistinctFastest(int nums[], int n, int k) {
    if (k <= 0) return 0;
    IntFreqMap freq;
    int leftFar = 0, leftNear = 0, distinct = 0, total = 0;
    for (int right = 0; right < n; right++) {
        if (freq.add(nums[right], 1) == 1) distinct++;
        if (distinct > k) {
            freq.add(nums[leftNear], -1);
            leftNear++;
            distinct--;
            leftFar = leftNear;
        }
        while (freq.get(nums[leftNear]) > 1) {
            freq.add(nums[leftNear], -1);
            leftNear++;
        }
        if (distinct == k) total += leftNear - leftFar + 1;
    }
    return total;
}

int main() {
    int t1[] = {1, 2, 1, 2, 3};
    cout << "Test 1: " << subarraysWithKDistinctHash(t1, 5, 2)
         << " / " << subarraysWithKDistinctFastest(t1, 5, 2) << "\n";

    int t2[] = {1, 2, 1, 3, 4};
    cout << "Test 2: " << subarraysWithKDistinctHash(t2, 5, 3)
         << " / " << subarraysWithKDistinctFastest(t2, 5, 3) << "\n";

    return 0;
}
