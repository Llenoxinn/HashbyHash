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

// True iff every element of A is present in B
bool isSubset(int A[], int n, int B[], int m) {
    HashTable setB;
    for (int j = 0; j < m; j++) {
        setB.insert(B[j]);
    }
    for (int i = 0; i < n; i++) {
        if (!setB.search(A[i])) return false;
    }
    return true;
}

// True iff A and B share NO elements (hashes smaller array for O(min(n, m)) space)
bool isDisjoint(int A[], int n, int B[], int m) {
    if (n > m) {
        return isDisjoint(B, m, A, n);
    }
    HashTable setA;
    for (int i = 0; i < n; i++) {
        setA.insert(A[i]);
    }
    for (int j = 0; j < m; j++) {
        if (setA.search(B[j])) return false;
    }
    return true;
}

// Writes unique elements in (A \ B) into out[], returns count
int setDifference(int A[], int n, int B[], int m, int out[]) {
    HashTable blocked;
    for (int j = 0; j < m; j++) {
        blocked.insert(B[j]);
    }

    int outLen = 0;
    for (int i = 0; i < n; i++) {
        if (!blocked.search(A[i])) {
            out[outLen] = A[i];
            outLen++;
            blocked.insert(A[i]); // deduplicates repeated values in A
        }
    }
    return outLen;
}

int main() {
    int A1[] = {2, 5, 2};
    int B1[] = {9, 2, 7, 5, 1};
    assert(isSubset(A1, 3, B1, 5) == true);

    int A2[] = {2, 5, 99};
    assert(isSubset(A2, 3, B1, 5) == false);

    int C1[] = {-4, 0, 8};
    int C2[] = {1, 2, 3, 4};
    int C3[] = {1, 2, -4, 4};
    assert(isDisjoint(C1, 3, C2, 4) == true);
    assert(isDisjoint(C1, 3, C3, 4) == false);

    int D1[] = {5, 2, 8, 2, 9, 5};
    int D2[] = {8, 1, 9};
    int out[20];
    int len = setDifference(D1, 6, D2, 3, out);
    assert(len == 2);
    assert(out[0] == 5 && out[1] == 2);

    cout << "03-array-subset-and-disjoint passed all assertions!\n";
    return 0;
}
