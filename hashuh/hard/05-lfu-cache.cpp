#include <iostream>
#include <vector>
using namespace std;

struct KeySlot {
    int key;
    int nodeIdx;
};

// LFU Cache using HashMap + per-frequency index-based Doubly Linked Lists
class LFUCache {
private:
    int capacity;
    int count;
    int minFreq;

    vector<int> keys;
    vector<int> vals;
    vector<int> freqs;
    vector<int> prevIdx;
    vector<int> nextIdx;

    vector<int> freqHead;
    vector<int> freqTail;
    vector<int> freqSize;

    int bucketCap;
    vector<vector<KeySlot>> buckets;

    int hash(int key) {
        return ((key % bucketCap) + bucketCap) % bucketCap;
    }

    int mapGet(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].nodeIdx;
        }
        return -1;
    }

    void mapPut(int key, int nodeIdx) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].nodeIdx = nodeIdx;
                return;
            }
        }
        KeySlot s;
        s.key = key;
        s.nodeIdx = nodeIdx;
        buckets[b].push_back(s);
    }

    void mapErase(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i] = buckets[b].back();
                buckets[b].pop_back();
                return;
            }
        }
    }

    void ensureFreqSlot(int f) {
        while ((int)freqHead.size() <= f) {
            freqHead.push_back(-1);
            freqTail.push_back(-1);
            freqSize.push_back(0);
        }
    }

    void pushFrontFreq(int idx, int f) {
        ensureFreqSlot(f);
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
        minFreq = 0;
        bucketCap = 769;
        buckets.resize(bucketCap);
        ensureFreqSlot(1);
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

        int newIdx = (int)keys.size();
        keys.push_back(key);
        vals.push_back(value);
        freqs.push_back(1);
        prevIdx.push_back(-1);
        nextIdx.push_back(-1);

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
    cout << "get(1): " << cache.get(1) << "\n"; // 1 (freq[1]=2)
    cache.put(3, 3);                            // evicts key 2 (freq=1)
    cout << "get(2): " << cache.get(2) << "\n"; // -1
    cout << "get(3): " << cache.get(3) << "\n"; // 3 (freq[3]=2, more recent than 1)
    cache.put(4, 4);                            // tie at freq=2 -> evicts LRU key 1
    cout << "get(1): " << cache.get(1) << "\n"; // -1
    cout << "get(3): " << cache.get(3) << "\n"; // 3
    cout << "get(4): " << cache.get(4) << "\n"; // 4
    return 0;
}
