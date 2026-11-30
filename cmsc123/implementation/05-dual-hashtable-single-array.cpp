#include <cassert>
#include <iostream>
#define MAX 11
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// Two independent HashTables hosted inside ONE shared array (inspired by CMSC 123 Exam 1C)
class DualHashTable {
private:
    int keys[MAX];
    int owner[MAX];
    int state[MAX];
    int size1;
    int size2;

    int startIndex(int tableIndex, int x) {
        int base = ((x % MAX) + MAX) % MAX;
        return (tableIndex == 1) ? base : (MAX - 1 - base);
    }

    int probePos(int start, int step, int tableIndex) {
        if (tableIndex == 1) {
            return (start + step) % MAX;
        }
        return (start - step + MAX) % MAX;
    }

public:
    DualHashTable() {
        size1 = 0;
        size2 = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            owner[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insert(int tableIndex, int data) {
        if (tableIndex != 1 && tableIndex != 2) return false;
        if (size1 + size2 == MAX) return false;

        int start = startIndex(tableIndex, data);
        int firstDeleted = -1;

        for (int step = 0; step < MAX; step++) {
            int pos = probePos(start, step, tableIndex);
            if (state[pos] == OCCUPIED) {
                if (owner[pos] == tableIndex && keys[pos] == data) {
                    return false; // duplicate within the same table
                }
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = data;
                owner[target] = tableIndex;
                state[target] = OCCUPIED;
                if (tableIndex == 1) size1++;
                else size2++;
                return true;
            }
        }

        if (firstDeleted != -1) {
            keys[firstDeleted] = data;
            owner[firstDeleted] = tableIndex;
            state[firstDeleted] = OCCUPIED;
            if (tableIndex == 1) size1++;
            else size2++;
            return true;
        }
        return false;
    }

    bool search(int tableIndex, int data) {
        if (tableIndex != 1 && tableIndex != 2) return false;
        int start = startIndex(tableIndex, data);

        for (int step = 0; step < MAX; step++) {
            int pos = probePos(start, step, tableIndex);
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && owner[pos] == tableIndex && keys[pos] == data) {
                return true;
            }
        }
        return false;
    }

    bool remove(int tableIndex, int data) {
        if (tableIndex != 1 && tableIndex != 2) return false;
        int start = startIndex(tableIndex, data);

        for (int step = 0; step < MAX; step++) {
            int pos = probePos(start, step, tableIndex);
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && owner[pos] == tableIndex && keys[pos] == data) {
                state[pos] = DELETED;
                owner[pos] = 0;
                if (tableIndex == 1) size1--;
                else size2--;
                return true;
            }
        }
        return false;
    }

    int getSize(int tableIndex) {
        if (tableIndex == 1) return size1;
        if (tableIndex == 2) return size2;
        return 0;
    }
};

int main() {
    DualHashTable dht;

    // Exact trace: same key 5 in both tables independently
    assert(dht.insert(1, 5) == true);
    assert(dht.insert(2, 5) == true);
    assert(dht.insert(1, 5) == false);  // duplicate in Table 1 rejected
    assert(dht.insert(1, 16) == true);  // collides with 5 in Table 1

    assert(dht.remove(1, 5) == true);   // removes ONLY from Table 1
    assert(dht.search(1, 5) == false);
    assert(dht.search(2, 5) == true);   // Table 2 unaffected!
    assert(dht.search(1, 16) == true);  // still reachable past tombstone!
    assert(dht.getSize(1) == 1);
    assert(dht.getSize(2) == 1);

    // Space-sharing stress test: push Table 2 well past MAX/2 (9 items in T2 + 1 in T1 = 10 <= 11)
    for (int k = 100; k < 108; k++) {
        assert(dht.insert(2, k) == true);
    }
    assert(dht.getSize(2) == 9);
    assert(dht.getSize(1) == 1);
    for (int k = 100; k < 108; k++) {
        assert(dht.search(2, k) == true);
        assert(dht.search(1, k) == false);
    }

    cout << "05-dual-hashtable-single-array passed all assertions!\n";
    return 0;
}
