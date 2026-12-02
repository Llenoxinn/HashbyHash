#ifndef HASH_ADT_HPP
#define HASH_ADT_HPP

#include <string>
#include <vector>
using namespace std;

// Hash helper overloads for standard key types (no std::unordered_map / std::hash)
inline int adtHashKey(int key, int cap) {
    long long k = key;
    return (int)(((k % cap) + cap) % cap);
}

inline int adtHashKey(long long key, int cap) {
    return (int)(((key % cap) + cap) % cap);
}

inline int adtHashKey(string key, int cap) {
    long long h = 0;
    for (int i = 0; i < (int)key.size(); i++) {
        h = (h * 131 + (unsigned char)key[i]) % cap;
    }
    return (int)h;
}

// ============================================================================
// Set ADT Contract:
//   bool insert(int x)
//   bool remove(int x)
//   bool search(int x)
//   int  getSize()
//   bool isEmpty()
// ============================================================================

class HashTableChaining {
private:
    int cap;
    int count;
    vector<vector<int>> buckets;

public:
    HashTableChaining() {
        cap = 1009;
        count = 0;
        buckets.resize(cap);
    }

    bool search(int x) {
        int b = adtHashKey(x, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == x) return true;
        }
        return false;
    }

    bool insert(int x) {
        int b = adtHashKey(x, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == x) return false;
        }
        buckets[b].push_back(x);
        count++;
        return true;
    }

    bool remove(int x) {
        int b = adtHashKey(x, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == x) {
                buckets[b][i] = buckets[b].back();
                buckets[b].pop_back();
                count--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

class HashTableProbing {
private:
    int cap;
    int count;
    int occupiedOrDeleted;
    vector<int> keys;
    vector<int> state; // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED

    void rehash() {
        int oldCap = cap;
        vector<int> oldKeys = keys;
        vector<int> oldState = state;

        cap = oldCap * 2 + 1;
        count = 0;
        occupiedOrDeleted = 0;
        keys.assign(cap, 0);
        state.assign(cap, 0);

        for (int i = 0; i < oldCap; i++) {
            if (oldState[i] == 1) {
                insert(oldKeys[i]);
            }
        }
    }

public:
    HashTableProbing() {
        cap = 1009;
        count = 0;
        occupiedOrDeleted = 0;
        keys.assign(cap, 0);
        state.assign(cap, 0);
    }

    bool search(int x) {
        int idx = adtHashKey(x, cap);
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 0) return false;
            if (state[pos] == 1 && keys[pos] == x) return true;
        }
        return false;
    }

    bool insert(int x) {
        if (occupiedOrDeleted * 2 >= cap) rehash();
        int idx = adtHashKey(x, cap);
        int firstDel = -1;
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 1) {
                if (keys[pos] == x) return false;
            } else if (state[pos] == 2) {
                if (firstDel == -1) firstDel = pos;
            } else {
                int target = (firstDel != -1) ? firstDel : pos;
                if (state[target] == 0) occupiedOrDeleted++;
                keys[target] = x;
                state[target] = 1;
                count++;
                return true;
            }
        }
        return false;
    }

    bool remove(int x) {
        int idx = adtHashKey(x, cap);
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 0) return false;
            if (state[pos] == 1 && keys[pos] == x) {
                state[pos] = 2;
                count--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

// ============================================================================
// Map ADT Contract:
//   void put(K key, V val)
//   V    get(K key)
//   bool containsKey(K key)
//   bool remove(K key)
//   int  getSize()
//   bool isEmpty()
// ============================================================================

template <typename K, typename V>
struct AdtEntry {
    K key;
    V val;
};

template <typename K, typename V>
class HashMapChaining {
private:
    int cap;
    int count;
    vector<vector<AdtEntry<K, V>>> buckets;

public:
    HashMapChaining() {
        cap = 1009;
        count = 0;
        buckets.resize(cap);
    }

    bool containsKey(K key) {
        int b = adtHashKey(key, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return true;
        }
        return false;
    }

    V get(K key) {
        int b = adtHashKey(key, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].val;
        }
        return V();
    }

    void put(K key, V val) {
        int b = adtHashKey(key, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].val = val;
                return;
            }
        }
        AdtEntry<K, V> e;
        e.key = key;
        e.val = val;
        buckets[b].push_back(e);
        count++;
    }

    bool remove(K key) {
        int b = adtHashKey(key, cap);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i] = buckets[b].back();
                buckets[b].pop_back();
                count--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

template <typename K, typename V>
class HashMapProbing {
private:
    int cap;
    int count;
    int occupiedOrDeleted;
    vector<K> keys;
    vector<V> vals;
    vector<int> state; // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED

    void rehash() {
        int oldCap = cap;
        vector<K> oldKeys = keys;
        vector<V> oldVals = vals;
        vector<int> oldState = state;

        cap = oldCap * 2 + 1;
        count = 0;
        occupiedOrDeleted = 0;
        keys.assign(cap, K());
        vals.assign(cap, V());
        state.assign(cap, 0);

        for (int i = 0; i < oldCap; i++) {
            if (oldState[i] == 1) {
                put(oldKeys[i], oldVals[i]);
            }
        }
    }

public:
    HashMapProbing() {
        cap = 1009;
        count = 0;
        occupiedOrDeleted = 0;
        keys.assign(cap, K());
        vals.assign(cap, V());
        state.assign(cap, 0);
    }

    bool containsKey(K key) {
        int idx = adtHashKey(key, cap);
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 0) return false;
            if (state[pos] == 1 && keys[pos] == key) return true;
        }
        return false;
    }

    V get(K key) {
        int idx = adtHashKey(key, cap);
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 0) return V();
            if (state[pos] == 1 && keys[pos] == key) return vals[pos];
        }
        return V();
    }

    void put(K key, V val) {
        if (occupiedOrDeleted * 2 >= cap) rehash();
        int idx = adtHashKey(key, cap);
        int firstDel = -1;
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 1) {
                if (keys[pos] == key) {
                    vals[pos] = val;
                    return;
                }
            } else if (state[pos] == 2) {
                if (firstDel == -1) firstDel = pos;
            } else {
                int target = (firstDel != -1) ? firstDel : pos;
                if (state[target] == 0) occupiedOrDeleted++;
                keys[target] = key;
                vals[target] = val;
                state[target] = 1;
                count++;
                return;
            }
        }
    }

    bool remove(K key) {
        int idx = adtHashKey(key, cap);
        for (int step = 0; step < cap; step++) {
            int pos = (idx + step) % cap;
            if (state[pos] == 0) return false;
            if (state[pos] == 1 && keys[pos] == key) {
                state[pos] = 2;
                count--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

#endif
