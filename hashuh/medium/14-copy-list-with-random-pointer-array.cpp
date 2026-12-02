#include <iostream>
#define MAX 503
#define MAX_NODES 256
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class NodeIdMap {
private:
    int keys[MAX];
    int vals[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    NodeIdMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = -1;
            vals[i] = -1;
            state[i] = EMPTY;
        }
    }

    void put(int oldId, int newId) {
        int idx = hash(oldId);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY || (state[pos] == OCCUPIED && keys[pos] == oldId)) {
                keys[pos] = oldId;
                vals[pos] = newId;
                state[pos] = OCCUPIED;
                return;
            }
        }
    }

    int get(int oldId) {
        if (oldId == -1) return -1;
        int idx = hash(oldId);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return -1;
            if (state[pos] == OCCUPIED && keys[pos] == oldId) return vals[pos];
        }
        return -1;
    }
};

int copyRandomListHash(int val[], int nextIdx[], int randIdx[], int& totalNodes, int head) {
    if (head == -1) return -1;
    NodeIdMap cloneOf;

    int cur = head;
    while (cur != -1) {
        int newId = totalNodes++;
        val[newId] = val[cur];
        nextIdx[newId] = -1;
        randIdx[newId] = -1;
        cloneOf.put(cur, newId);
        cur = nextIdx[cur];
    }

    cur = head;
    while (cur != -1) {
        int copyId = cloneOf.get(cur);
        nextIdx[copyId] = cloneOf.get(nextIdx[cur]);
        randIdx[copyId] = cloneOf.get(randIdx[cur]);
        cur = nextIdx[cur];
    }

    return cloneOf.get(head);
}

int copyRandomListFastest(int val[], int nextIdx[], int randIdx[], int& totalNodes, int head) {
    if (head == -1) return -1;

    int cur = head;
    while (cur != -1) {
        int nxt = nextIdx[cur];
        int copyId = totalNodes++;
        val[copyId] = val[cur];
        nextIdx[copyId] = nxt;
        randIdx[copyId] = -1;
        nextIdx[cur] = copyId;
        cur = nxt;
    }

    cur = head;
    while (cur != -1) {
        int copyId = nextIdx[cur];
        int origRand = randIdx[cur];
        if (origRand != -1) randIdx[copyId] = nextIdx[origRand];
        cur = nextIdx[copyId];
    }

    int newHead = nextIdx[head];
    cur = head;
    while (cur != -1) {
        int copyId = nextIdx[cur];
        int nextOrig = nextIdx[copyId];
        nextIdx[cur] = nextOrig;
        nextIdx[copyId] = (nextOrig != -1) ? nextIdx[nextOrig] : -1;
        cur = nextOrig;
    }
    return newHead;
}

void printList(int val[], int nextIdx[], int randIdx[], int head) {
    int cur = head;
    cout << "[";
    while (cur != -1) {
        cout << "(" << val[cur] << ", rand=";
        if (randIdx[cur] == -1) cout << "null";
        else cout << val[randIdx[cur]];
        cout << ")";
        if (nextIdx[cur] != -1) cout << " -> ";
        cur = nextIdx[cur];
    }
    cout << "]\n";
}

int main() {
    int val[MAX_NODES] = {7, 13, 11, 10, 1};
    int nextIdx[MAX_NODES] = {1, 2, 3, 4, -1};
    int randIdx[MAX_NODES] = {-1, 0, 4, 2, 0};
    int totalNodes = 5;

    int copy1 = copyRandomListHash(val, nextIdx, randIdx, totalNodes, 0);
    int copy2 = copyRandomListFastest(val, nextIdx, randIdx, totalNodes, 0);

    cout << "Original: "; printList(val, nextIdx, randIdx, 0);
    cout << "HashCopy: "; printList(val, nextIdx, randIdx, copy1);
    cout << "FastCopy: "; printList(val, nextIdx, randIdx, copy2);

    return 0;
}
