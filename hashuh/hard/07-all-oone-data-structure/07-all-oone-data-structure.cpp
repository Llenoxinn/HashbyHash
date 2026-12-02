#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct KeyLoc {
    string key;
    int bucketIdx;
    int posInBucket;
};

// Custom Separate-Chaining HashMap (key -> {bucketIdx, posInBucket})
class KeyLocMap {
private:
    int cap;
    vector<vector<KeyLoc>> buckets;

    int hash(string key) {
        long long h = 0;
        for (int i = 0; i < (int)key.size(); i++) {
            h = (h * 131 + (unsigned char)key[i]) % cap;
        }
        return (int)h;
    }

public:
    KeyLocMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    bool find(string key, int& bucketIdx, int& posInBucket) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                bucketIdx = buckets[b][i].bucketIdx;
                posInBucket = buckets[b][i].posInBucket;
                return true;
            }
        }
        return false;
    }

    void put(string key, int bucketIdx, int posInBucket) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].bucketIdx = bucketIdx;
                buckets[b][i].posInBucket = posInBucket;
                return;
            }
        }
        KeyLoc entry;
        entry.key = key;
        entry.bucketIdx = bucketIdx;
        entry.posInBucket = posInBucket;
        buckets[b].push_back(entry);
    }

    void erase(string key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i] = buckets[b].back();
                buckets[b].pop_back();
                return;
            }
        }
    }
};

struct CountBucket {
    int count;
    int prev;
    int next;
    vector<string> keys;
};

class AllOne {
private:
    int head;
    int tail;
    vector<CountBucket> nodes;
    vector<int> freeList;
    KeyLocMap keyMap;

    int allocBucket(int count) {
        if (!freeList.empty()) {
            int idx = freeList.back();
            freeList.pop_back();
            nodes[idx].count = count;
            nodes[idx].prev = -1;
            nodes[idx].next = -1;
            nodes[idx].keys.clear();
            return idx;
        }
        CountBucket cb;
        cb.count = count;
        cb.prev = -1;
        cb.next = -1;
        nodes.push_back(cb);
        return (int)nodes.size() - 1;
    }

    void insertAfter(int anchor, int newIdx) {
        int nxt = nodes[anchor].next;
        nodes[newIdx].prev = anchor;
        nodes[newIdx].next = nxt;
        nodes[anchor].next = newIdx;
        nodes[nxt].prev = newIdx;
    }

    void removeBucketIfEmpty(int b) {
        if (!nodes[b].keys.empty()) return;
        int p = nodes[b].prev;
        int n = nodes[b].next;
        nodes[p].next = n;
        nodes[n].prev = p;
        freeList.push_back(b);
    }

    void removeKeyFromBucket(int b, int pos) {
        int last = (int)nodes[b].keys.size() - 1;
        if (pos != last) {
            string movedKey = nodes[b].keys[last];
            nodes[b].keys[pos] = movedKey;
            keyMap.put(movedKey, b, pos);
        }
        nodes[b].keys.pop_back();
    }

    void addKeyToBucket(string key, int b) {
        int pos = (int)nodes[b].keys.size();
        nodes[b].keys.push_back(key);
        keyMap.put(key, b, pos);
    }

public:
    AllOne() {
        head = 0;
        tail = 1;
        CountBucket h;
        h.count = 0;
        h.prev = -1;
        h.next = 1;
        CountBucket t;
        t.count = 2000000000;
        t.prev = 0;
        t.next = -1;
        nodes.push_back(h);
        nodes.push_back(t);
    }

    void inc(string key) {
        int b = -1;
        int pos = -1;
        if (!keyMap.find(key, b, pos)) {
            int first = nodes[head].next;
            int target = first;
            if (first == tail || nodes[first].count != 1) {
                target = allocBucket(1);
                insertAfter(head, target);
            }
            addKeyToBucket(key, target);
            return;
        }

        int newCount = nodes[b].count + 1;
        int nxt = nodes[b].next;
        int target = nxt;
        if (nxt == tail || nodes[nxt].count != newCount) {
            target = allocBucket(newCount);
            insertAfter(b, target);
        }
        removeKeyFromBucket(b, pos);
        addKeyToBucket(key, target);
        removeBucketIfEmpty(b);
    }

    void dec(string key) {
        int b = -1;
        int pos = -1;
        if (!keyMap.find(key, b, pos)) return;

        int newCount = nodes[b].count - 1;
        removeKeyFromBucket(b, pos);
        if (newCount == 0) {
            keyMap.erase(key);
        } else {
            int prv = nodes[b].prev;
            int target = prv;
            if (prv == head || nodes[prv].count != newCount) {
                target = allocBucket(newCount);
                insertAfter(prv, target);
            }
            addKeyToBucket(key, target);
        }
        removeBucketIfEmpty(b);
    }

    string getMaxKey() {
        int b = nodes[tail].prev;
        if (b == head) return "";
        return nodes[b].keys[0];
    }

    string getMinKey() {
        int b = nodes[head].next;
        if (b == tail) return "";
        return nodes[b].keys[0];
    }
};

int main() {
    AllOne ao;
    ao.inc("hello");
    ao.inc("hello");
    cout << "max: " << ao.getMaxKey() << ", min: " << ao.getMinKey() << "\n";

    ao.inc("leet");
    cout << "max: " << ao.getMaxKey() << ", min: " << ao.getMinKey() << "\n";

    ao.inc("leet");
    ao.inc("leet");
    cout << "max: " << ao.getMaxKey() << ", min: " << ao.getMinKey() << "\n";

    ao.dec("leet");
    ao.dec("leet");
    cout << "max: " << ao.getMaxKey() << ", min: " << ao.getMinKey() << "\n";

    ao.dec("leet");
    cout << "max: " << ao.getMaxKey() << ", min: " << ao.getMinKey() << "\n";

    return 0;
}
