#include <iostream>
#include <vector>
using namespace std;

struct RandNode {
    int val;
    int next;
    int random;
};

struct IdEntry {
    int oldId;
    int newId;
};

// Custom Separate-Chaining HashMap (oldNodeId -> clonedNodeId)
class NodeIdMap {
private:
    int cap;
    vector<vector<IdEntry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    NodeIdMap() {
        cap = 503;
        buckets.resize(cap);
    }

    void put(int oldId, int newId) {
        int b = hash(oldId);
        IdEntry e;
        e.oldId = oldId;
        e.newId = newId;
        buckets[b].push_back(e);
    }

    int get(int oldId) {
        if (oldId == -1) return -1;
        int b = hash(oldId);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].oldId == oldId) return buckets[b][i].newId;
        }
        return -1;
    }
};

// Solution 1: Hashing (2-pass oldNode -> newNode HashMap) - O(n) time, O(n) extra space
int copyRandomListHash(vector<RandNode>& pool, int head) {
    if (head == -1) return -1;
    NodeIdMap cloneOf;

    int cur = head;
    while (cur != -1) {
        int newId = (int)pool.size();
        RandNode copy;
        copy.val = pool[cur].val;
        copy.next = -1;
        copy.random = -1;
        pool.push_back(copy);
        cloneOf.put(cur, newId);
        cur = pool[cur].next;
    }

    cur = head;
    while (cur != -1) {
        int copyId = cloneOf.get(cur);
        pool[copyId].next = cloneOf.get(pool[cur].next);
        pool[copyId].random = cloneOf.get(pool[cur].random);
        cur = pool[cur].next;
    }

    return cloneOf.get(head);
}

// Solution 2 (Fastest): 3-pass O(1) extra-space node interweaving (A -> A' -> B -> B')
int copyRandomListFastest(vector<RandNode>& pool, int head) {
    if (head == -1) return -1;

    // Pass 1: Interleave clone right after each original node
    int cur = head;
    while (cur != -1) {
        int nxt = pool[cur].next;
        int copyId = (int)pool.size();
        RandNode copy;
        copy.val = pool[cur].val;
        copy.next = nxt;
        copy.random = -1;
        pool.push_back(copy);
        pool[cur].next = copyId;
        cur = nxt;
    }

    // Pass 2: Wire random links using cur.next as clone
    cur = head;
    while (cur != -1) {
        int copyId = pool[cur].next;
        int origRand = pool[cur].random;
        if (origRand != -1) {
            pool[copyId].random = pool[origRand].next;
        }
        cur = pool[copyId].next;
    }

    // Pass 3: Unweave original list and cloned list
    int newHead = pool[head].next;
    cur = head;
    while (cur != -1) {
        int copyId = pool[cur].next;
        int nextOrig = pool[copyId].next;
        pool[cur].next = nextOrig;
        if (nextOrig != -1) {
            pool[copyId].next = pool[nextOrig].next;
        } else {
            pool[copyId].next = -1;
        }
        cur = nextOrig;
    }

    return newHead;
}

void printList(vector<RandNode>& pool, int head) {
    int cur = head;
    cout << "[";
    while (cur != -1) {
        cout << "(" << pool[cur].val << ", rand=";
        if (pool[cur].random == -1) cout << "null";
        else cout << pool[pool[cur].random].val;
        cout << ")";
        if (pool[cur].next != -1) cout << " -> ";
        cur = pool[cur].next;
    }
    cout << "]\n";
}

int main() {
    // List: 7 -> 13 -> 11 -> 10 -> 1
    vector<RandNode> pool = {
        {7, 1, -1},
        {13, 2, 0},
        {11, 3, 4},
        {10, 4, 2},
        {1, -1, 0}
    };

    int copy1 = copyRandomListHash(pool, 0);
    int copy2 = copyRandomListFastest(pool, 0);

    cout << "Original: "; printList(pool, 0);
    cout << "HashCopy: "; printList(pool, copy1);
    cout << "FastCopy: "; printList(pool, copy2);

    return 0;
}
