#include <iostream>
#include <vector>
using namespace std;

struct MapSlot {
    int key;
    int nodeIdx;
};

// LRU Cache using HashMap + index-based Doubly Linked List (no Node* parameters)
class LRUCache {
private:
    int capacity;
    int count;
    int head;
    int tail;

    vector<int> keys;
    vector<int> vals;
    vector<int> prevIdx;
    vector<int> nextIdx;

    int bucketCap;
    vector<vector<MapSlot>> buckets;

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
        MapSlot s;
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
        bucketCap = 769;
        buckets.resize(bucketCap);

        // 0 = dummy head (most recent side), 1 = dummy tail (least recent side)
        head = 0;
        tail = 1;
        keys.assign(2, 0);
        vals.assign(2, 0);
        prevIdx.assign(2, -1);
        nextIdx.assign(2, -1);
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

        int newIdx = (int)keys.size();
        keys.push_back(key);
        vals.push_back(value);
        prevIdx.push_back(-1);
        nextIdx.push_back(-1);
        insertFront(newIdx);
        mapPut(key, newIdx);
        count++;
    }
};

int main() {
    LRUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    cout << "get(1): " << cache.get(1) << "\n"; // 1
    cache.put(3, 3);                            // evicts key 2
    cout << "get(2): " << cache.get(2) << "\n"; // -1
    cache.put(4, 4);                            // evicts key 1
    cout << "get(1): " << cache.get(1) << "\n"; // -1
    cout << "get(3): " << cache.get(3) << "\n"; // 3
    cout << "get(4): " << cache.get(4) << "\n"; // 4
    return 0;
}
