#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

class LRUCache {
private:
    int capacity;
    int count;
    int nextAlloc;
    int head;
    int tail;

    int keys[MAX];
    int vals[MAX];
    int prevIdx[MAX];
    int nextIdx[MAX];

    int mapKeys[MAX];
    int mapNode[MAX];
    int mapState[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

    int mapGet(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (mapState[pos] == EMPTY) return -1;
            if (mapState[pos] == OCCUPIED && mapKeys[pos] == key) return mapNode[pos];
        }
        return -1;
    }

    void mapPut(int key, int nodeIdx) {
        int idx = hash(key);
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (mapState[pos] == OCCUPIED) {
                if (mapKeys[pos] == key) {
                    mapNode[pos] = nodeIdx;
                    return;
                }
            } else if (mapState[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                mapKeys[target] = key;
                mapNode[target] = nodeIdx;
                mapState[target] = OCCUPIED;
                return;
            }
        }
    }

    void mapErase(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (mapState[pos] == EMPTY) return;
            if (mapState[pos] == OCCUPIED && mapKeys[pos] == key) {
                mapState[pos] = DELETED;
                return;
            }
        }
    }

    void unlink(int idx) {
        int p = prevIdx[idx];
        int n = nextIdx[idx];
        nextIdx[p] = n;
        prevIdx[n] = p;
    }

    void insertFront(int idx) {
        int first = nextIdx[head];
        nextIdx[idx] = first;
        prevIdx[idx] = head;
        prevIdx[first] = idx;
        nextIdx[head] = idx;
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        count = 0;
        head = 0;
        tail = 1;
        nextAlloc = 2;

        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            vals[i] = 0;
            prevIdx[i] = -1;
            nextIdx[i] = -1;
            mapKeys[i] = 0;
            mapNode[i] = -1;
            mapState[i] = EMPTY;
        }
        nextIdx[head] = tail;
        prevIdx[tail] = head;
    }

    int get(int key) {
        int idx = mapGet(key);
        if (idx == -1) return -1;
        unlink(idx);
        insertFront(idx);
        return vals[idx];
    }

    void put(int key, int value) {
        int idx = mapGet(key);
        if (idx != -1) {
            vals[idx] = value;
            unlink(idx);
            insertFront(idx);
            return;
        }

        if (count == capacity) {
            int lru = prevIdx[tail];
            unlink(lru);
            mapErase(keys[lru]);
            keys[lru] = key;
            vals[lru] = value;
            insertFront(lru);
            mapPut(key, lru);
            return;
        }

        int newIdx = nextAlloc;
        nextAlloc++;
        keys[newIdx] = key;
        vals[newIdx] = value;
        insertFront(newIdx);
        mapPut(key, newIdx);
        count++;
    }
};

int main() {
    LRUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    cout << "get(1): " << cache.get(1) << "\n";
    cache.put(3, 30);
    cout << "get(2): " << cache.get(2) << "\n";
    cout << "get(3): " << cache.get(3) << "\n";
    return 0;
}
