#include <cassert>
#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// ===== PROVIDED BLACK-BOX ADT (DO NOT ACCESS PRIVATE MEMBERS IN SOLUTION) =====
class HashTable {
private:
    int keys[MAX];
    int state[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

public:
    HashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool search(int x) {
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) return true;
        }
        return false;
    }

    bool insert(int x) {
        int idx = hash(x);
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == x) return false;
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = x;
                state[target] = OCCUPIED;
                size++;
                return true;
            }
        }
        return false;
    }

    bool remove(int x) {
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) {
                state[pos] = DELETED;
                size--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
};

// ===== EXAM SOLUTIONS (STRICTLY PUBLIC HashTable ADT OPERATIONS ONLY) =====
bool hasPairWithSum(int arr[], int n, int target) {
    HashTable seen;
    for (int i = 0; i < n; i++) {
        int need = target - arr[i];
        if (seen.search(need)) {
            return true;
        }
        seen.insert(arr[i]);
    }
    return false;
}

int countUniquePairs(int arr[], int n, int target) {
    HashTable seen;
    HashTable usedLow;

    for (int i = 0; i < n; i++) {
        int need = target - arr[i];
        if (seen.search(need)) {
            int low = (arr[i] < need) ? arr[i] : need;
            usedLow.insert(low);
        }
        seen.insert(arr[i]);
    }
    return usedLow.getSize();
}

int main() {
    int a1[] = {3, 1, 8};
    assert(hasPairWithSum(a1, 3, 6) == false); // single 3 must NOT pair with itself!
    assert(hasPairWithSum(a1, 3, 9) == true);  // 1 + 8

    int a2[] = {1, 5, 1, 5, 3, 3, 2};
    assert(countUniquePairs(a2, 7, 6) == 2);   // {1,5} and {3,3}

    int a3[] = {3, 1, 5};
    assert(countUniquePairs(a3, 3, 6) == 1);   // {1,5} only

    int a4[] = {-4, 10, 6, 0, -4, 10, 3, 3};
    assert(countUniquePairs(a4, 8, 6) == 3);   // {-4,10}, {0,6}, {3,3}

    cout << "02-pair-sum-and-triplet-check passed all assertions!\n";
    return 0;
}
