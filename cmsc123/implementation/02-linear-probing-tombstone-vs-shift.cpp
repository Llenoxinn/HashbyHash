#include <cassert>
#include <iostream>
#define MAX 11
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// Variant A: Linear Probing with Tombstones (DELETED) + slot reuse
class TombstoneHashTable {
private:
    int keys[MAX];
    int state[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

public:
    TombstoneHashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insert(int x) {
        int idx = hash(x);
        int firstDeleted = -1;

        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == x) return false; // reject duplicate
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
        return false; // table full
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

    int getSize() {
        return size;
    }
};

// Variant B: Linear Probing with Backward-Shift Deletion (NO TOMBSTONES ALLOWED)
class BackwardShiftHashTable {
private:
    int keys[MAX];
    bool occupied[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

    int cyclicDist(int from, int to) {
        return (to - from + MAX) % MAX;
    }

public:
    BackwardShiftHashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            occupied[i] = false;
        }
    }

    bool insert(int x) {
        if (size == MAX) return false;
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (!occupied[pos]) {
                keys[pos] = x;
                occupied[pos] = true;
                size++;
                return true;
            }
            if (keys[pos] == x) return false;
        }
        return false;
    }

    bool search(int x) {
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (!occupied[pos]) return false;
            if (keys[pos] == x) return true;
        }
        return false;
    }

    bool remove(int x) {
        int idx = hash(x);
        int hole = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (!occupied[pos]) return false;
            if (keys[pos] == x) {
                hole = pos;
                break;
            }
        }
        if (hole == -1) return false;

        int curr = (hole + 1) % MAX;
        while (occupied[curr] && curr != hole) {
            int home = hash(keys[curr]);
            if (cyclicDist(home, hole) < cyclicDist(home, curr)) {
                keys[hole] = keys[curr];
                hole = curr;
            }
            curr = (curr + 1) % MAX;
        }

        occupied[hole] = false;
        size--;
        return true;
    }

    int getSize() {
        return size;
    }
};

int main() {
    // Test Variant A: Tombstone reuse without duplicate creation
    TombstoneHashTable tomb;
    assert(tomb.insert(10) == true);
    assert(tomb.insert(21) == true); // collides at 10 -> wraps to 0
    assert(tomb.insert(32) == true); // collides at 10 -> wraps to 1
    assert(tomb.remove(10) == true);
    assert(tomb.insert(21) == false); // MUST detect 21 past tombstone!
    assert(tomb.insert(43) == true);  // reuses tombstone at slot 10
    assert(tomb.search(21) == true);
    assert(tomb.search(32) == true);
    assert(tomb.search(43) == true);
    assert(tomb.getSize() == 3);

    // Test Variant B: Wrap-around Backward-Shift Deletion (exact trace from guide!)
    BackwardShiftHashTable bs;
    assert(bs.insert(10) == true); // slot 10 (home 10)
    assert(bs.insert(0) == true);  // slot 0  (home 0)
    assert(bs.insert(21) == true); // home 10 -> probes 0 -> slot 1
    assert(bs.insert(11) == true); // home 0  -> probes 1 -> slot 2
    assert(bs.remove(10) == true); // pulls 21 -> 10, 11 -> 1, leaves 0 untouched!

    assert(bs.search(10) == false);
    assert(bs.search(0) == true);
    assert(bs.search(21) == true);
    assert(bs.search(11) == true);
    assert(bs.getSize() == 3);

    // Further deletions down to empty
    assert(bs.remove(0) == true);
    assert(bs.search(11) == true);
    assert(bs.search(21) == true);
    assert(bs.remove(11) == true);
    assert(bs.remove(21) == true);
    assert(bs.getSize() == 0);

    cout << "02-linear-probing-tombstone-vs-shift passed all assertions!\n";
    return 0;
}
