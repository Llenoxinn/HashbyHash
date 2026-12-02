#include <iostream>
#define MAX 1009
#define MAX_FREQ 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// Pure raw-array LFU Cache: Linear Probing HashMap + per-frequency index DLLs
class LFUCache {
private:
    int capacity;
    int count;
    int nextAlloc;
    int minFreq;

    int keys[MAX];
    int vals[MAX];
    int freqs[MAX];
    int prevIdx[MAX];
    int nextIdx[MAX];

    int freqHead[MAX_FREQ];
    int freqTail[MAX_FREQ];
    int freqSize[MAX_FREQ];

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

    void pushFrontFreq(int idx, int f) {
        prevIdx[idx] = -1;
        nextIdx[idx] = freqHead[f];
        if (freqHead[f] != -1) {
            prevIdx[freqHead[f]] = idx;
        } else {
            freqTail[f] = idx;
        }
        freqHead[f] = idx;
        freqSize[f]++;
    }

    void unlinkFromFreq(int idx, int f) {
        int p = prevIdx[idx];
        int n = nextIdx[idx];
        if (p != -1) {
            nextIdx[p] = n;
        } else {
            freqHead[f] = n;
        }
        if (n != -1) {
            prevIdx[n] = p;
        } else {
            freqTail[f] = p;
        }
        prevIdx[idx] = -1;
        nextIdx[idx] = -1;
        freqSize[f]--;
    }

    void touch(int idx) {
        int oldF = freqs[idx];
        unlinkFromFreq(idx, oldF);
        if (oldF == minFreq && freqSize[oldF] == 0) {
            minFreq = oldF + 1;
        }
        freqs[idx] = oldF + 1;
        pushFrontFreq(idx, oldF + 1);
    }

public:
    LFUCache(int cap) {
        capacity = cap;
        count = 0;
        nextAlloc = 0;
        minFreq = 0;

        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            vals[i] = 0;
            freqs[i] = 0;
            prevIdx[i] = -1;
            nextIdx[i] = -1;
            mapKeys[i] = 0;
            mapNode[i] = -1;
            mapState[i] = EMPTY;
        }
        for (int f = 0; f < MAX_FREQ; f++) {
            freqHead[f] = -1;
            freqTail[f] = -1;
            freqSize[f] = 0;
        }
    }

    int get(int key) {
        if (capacity == 0) return -1;
        int idx = mapGet(key);
        if (idx == -1) return -1;
        touch(idx);
        return vals[idx];
    }

    void put(int key, int value) {
        if (capacity == 0) return;

        int idx = mapGet(key);
        if (idx != -1) {
            vals[idx] = value;
            touch(idx);
            return;
        }

        if (count == capacity) {
            int victim = freqTail[minFreq];
            unlinkFromFreq(victim, minFreq);
            mapErase(keys[victim]);

            keys[victim] = key;
            vals[victim] = value;
            freqs[victim] = 1;
            pushFrontFreq(victim, 1);
            mapPut(key, victim);
            minFreq = 1;
            return;
        }

        int newIdx = nextAlloc;
        nextAlloc++;
        keys[newIdx] = key;
        vals[newIdx] = value;
        freqs[newIdx] = 1;
        pushFrontFreq(newIdx, 1);
        mapPut(key, newIdx);
        minFreq = 1;
        count++;
    }
};

int main() {
    LFUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    cout << "get(1): " << cache.get(1) << "\n";
    cache.put(3, 3);
    cout << "get(2): " << cache.get(2) << "\n";
    cout << "get(3): " << cache.get(3) << "\n";
    cache.put(4, 4);
    cout << "get(1): " << cache.get(1) << "\n";
    cout << "get(3): " << cache.get(3) << "\n";
    cout << "get(4): " << cache.get(4) << "\n";
    return 0;
}
