#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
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

    void add(int key) {
        int idx = hash(key);
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == key) return;
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = key;
                state[target] = OCCUPIED;
                return;
            }
        }
    }

    bool removeIfPresent(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                state[pos] = DELETED;
                return true;
            }
        }
        return false;
    }
};

int intersection(int nums1[], int n1, int nums2[], int n2, int out[]) {
    IntSet seen;
    for (int i = 0; i < n1; i++) {
        seen.add(nums1[i]);
    }

    int outLen = 0;
    for (int i = 0; i < n2; i++) {
        if (seen.removeIfPresent(nums2[i])) {
            out[outLen] = nums2[i];
            outLen++;
        }
    }
    return outLen;
}

void printArr(int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    int out[100];

    int a1[] = {1, 2, 2, 1};
    int a2[] = {2, 2};
    int len1 = intersection(a1, 4, a2, 2, out);
    cout << "Test 1: ";
    printArr(out, len1);

    int b1[] = {4, 9, 5};
    int b2[] = {9, 4, 9, 8, 4};
    int len2 = intersection(b1, 3, b2, 5, out);
    cout << "Test 2: ";
    printArr(out, len2);

    // Collision test: 5 and 1014 both hash to slot 5; removing 5 must leave 1014 reachable
    int c1[] = {5, 1014, -3};
    int c2[] = {5, 1014, 1014, -3};
    int len3 = intersection(c1, 3, c2, 4, out);
    cout << "Test 3: ";
    printArr(out, len3);

    return 0;
}
