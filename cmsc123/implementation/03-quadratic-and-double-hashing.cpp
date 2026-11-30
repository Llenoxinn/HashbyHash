#include <cassert>
#include <iostream>
#define MAX 11
#define PRIME2 7
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// Closed Hashing Variant 1: Quadratic Probing -> (h(x) + i*i) % MAX
class QuadraticHashTable {
private:
    int keys[MAX];
    int state[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

public:
    QuadraticHashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insert(int x) {
        int idx = hash(x);
        int firstDeleted = -1;

        for (int i = 0; i < MAX; i++) {
            int pos = (int)((idx + (long long)i * i) % MAX);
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

        if (firstDeleted != -1) {
            keys[firstDeleted] = x;
            state[firstDeleted] = OCCUPIED;
            size++;
            return true;
        }
        return false;
    }

    bool search(int x) {
        int idx = hash(x);
        for (int i = 0; i < MAX; i++) {
            int pos = (int)((idx + (long long)i * i) % MAX);
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) return true;
        }
        return false;
    }

    bool remove(int x) {
        int idx = hash(x);
        for (int i = 0; i < MAX; i++) {
            int pos = (int)((idx + (long long)i * i) % MAX);
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) {
                state[pos] = DELETED;
                size--;
                return true;
            }
        }
        return false;
    }

    int getSlotOf(int x) {
        int idx = hash(x);
        for (int i = 0; i < MAX; i++) {
            int pos = (int)((idx + (long long)i * i) % MAX);
            if (state[pos] == EMPTY) return -1;
            if (state[pos] == OCCUPIED && keys[pos] == x) return pos;
        }
        return -1;
    }

    int getSize() {
        return size;
    }
};

// Closed Hashing Variant 2: Double Hashing -> (h1(x) + i * h2(x)) % MAX
class DoubleHashTable {
private:
    int keys[MAX];
    int state[MAX];
    int size;

    int h1(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

    // Guaranteed in [1, PRIME2] and coprime to prime MAX (never 0!)
    int h2(int x) {
        int r = ((x % PRIME2) + PRIME2) % PRIME2;
        return PRIME2 - r;
    }

public:
    DoubleHashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insert(int x) {
        int idx = h1(x);
        int stepSize = h2(x);
        int firstDeleted = -1;

        for (int i = 0; i < MAX; i++) {
            int pos = (idx + i * stepSize) % MAX;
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

        if (firstDeleted != -1) {
            keys[firstDeleted] = x;
            state[firstDeleted] = OCCUPIED;
            size++;
            return true;
        }
        return false;
    }

    bool search(int x) {
        int idx = h1(x);
        int stepSize = h2(x);
        for (int i = 0; i < MAX; i++) {
            int pos = (idx + i * stepSize) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) return true;
        }
        return false;
    }

    bool remove(int x) {
        int idx = h1(x);
        int stepSize = h2(x);
        for (int i = 0; i < MAX; i++) {
            int pos = (idx + i * stepSize) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) {
                state[pos] = DELETED;
                size--;
                return true;
            }
        }
        return false;
    }

    int getSlotOf(int x) {
        int idx = h1(x);
        int stepSize = h2(x);
        for (int i = 0; i < MAX; i++) {
            int pos = (idx + i * stepSize) % MAX;
            if (state[pos] == EMPTY) return -1;
            if (state[pos] == OCCUPIED && keys[pos] == x) return pos;
        }
        return -1;
    }

    int getSize() {
        return size;
    }
};

int main() {
    // Verify Quadratic Probing matches exact trace: 14->3, 25->4, 36->7, 47->1
    QuadraticHashTable qht;
    assert(qht.insert(14) == true);
    assert(qht.insert(25) == true);
    assert(qht.insert(36) == true);
    assert(qht.insert(47) == true);
    assert(qht.getSlotOf(14) == 3);
    assert(qht.getSlotOf(25) == 4);
    assert(qht.getSlotOf(36) == 7);
    assert(qht.getSlotOf(47) == 1);
    assert(qht.remove(25) == true);
    assert(qht.search(47) == true); // probes past DELETED slot 4!
    assert(qht.insert(47) == false);

    // Verify Double Hashing matches exact trace: 14->3, 25->6, 36->9, 47->5
    DoubleHashTable dht;
    assert(dht.insert(14) == true);
    assert(dht.insert(25) == true);
    assert(dht.insert(36) == true);
    assert(dht.insert(47) == true);
    assert(dht.getSlotOf(14) == 3);
    assert(dht.getSlotOf(25) == 6);
    assert(dht.getSlotOf(36) == 9);
    assert(dht.getSlotOf(47) == 5);
    assert(dht.insert(-14) == true); // negative key handled cleanly
    assert(dht.search(-14) == true);
    assert(dht.remove(14) == true);
    assert(dht.search(47) == true);

    cout << "03-quadratic-and-double-hashing passed all assertions!\n";
    return 0;
}
