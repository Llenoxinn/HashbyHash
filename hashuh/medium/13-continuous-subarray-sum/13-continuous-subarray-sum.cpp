#include <iostream>
#include <vector>
using namespace std;

struct RemIdxEntry {
    int rem;
    int firstIdx;
};

// Custom Separate-Chaining HashMap (rem -> earliestIndex, -2 = absent)
class RemIndexMap {
private:
    int cap;
    vector<vector<RemIdxEntry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    RemIndexMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    int get(int rem) {
        int b = hash(rem);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].rem == rem) return buckets[b][i].firstIdx;
        }
        return -2;
    }

    void putIfAbsent(int rem, int idx) {
        int b = hash(rem);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].rem == rem) return;
        }
        RemIdxEntry e;
        e.rem = rem;
        e.firstIdx = idx;
        buckets[b].push_back(e);
    }
};

// Fastest Flat Open-Addressing RemIndexMap
class FlatRemIndexMap {
private:
    int cap;
    vector<int> keys;
    vector<int> vals;
    vector<int> used;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    FlatRemIndexMap(int tableCap) {
        cap = tableCap;
        keys.assign(cap, 0);
        vals.assign(cap, -2);
        used.assign(cap, 0);
    }

    int get(int rem) {
        int idx = hash(rem);
        while (used[idx] != 0) {
            if (keys[idx] == rem) return vals[idx];
            idx = (idx + 1) % cap;
        }
        return -2;
    }

    void putIfAbsent(int rem, int firstIdx) {
        int idx = hash(rem);
        while (used[idx] != 0) {
            if (keys[idx] == rem) return;
            idx = (idx + 1) % cap;
        }
        used[idx] = 1;
        keys[idx] = rem;
        vals[idx] = firstIdx;
    }
};

// Solution 1: Custom Chained HashMap
bool checkSubarraySumHash(vector<int>& nums, int k) {
    RemIndexMap firstSeen;
    firstSeen.putIfAbsent(0, -1);

    long long sum = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        sum += nums[i];
        int rem = (int)(((sum % k) + k) % k);
        int prev = firstSeen.get(rem);
        if (prev != -2) {
            if (i - prev >= 2) return true;
        } else {
            firstSeen.putIfAbsent(rem, i);
        }
    }
    return false;
}

// Solution 2 (Fastest): Flat Open-Addressing HashMap
bool checkSubarraySumFastest(vector<int>& nums, int k) {
    int n = (int)nums.size();
    if (n < 2) return false;

    int cap = n * 2 + 17;
    if (cap < 101) cap = 101;
    FlatRemIndexMap firstSeen(cap);
    firstSeen.putIfAbsent(0, -1);

    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        int rem = (int)(((sum % k) + k) % k);
        int prev = firstSeen.get(rem);
        if (prev != -2) {
            if (i - prev >= 2) return true;
        } else {
            firstSeen.putIfAbsent(rem, i);
        }
    }
    return false;
}

int main() {
    vector<int> t1 = {23, 2, 4, 6, 7};
    cout << "Test 1: " << (checkSubarraySumHash(t1, 6) ? "true" : "false")
         << " / " << (checkSubarraySumFastest(t1, 6) ? "true" : "false") << "\n";

    vector<int> t2 = {23, 2, 6, 4, 7};
    cout << "Test 2: " << (checkSubarraySumHash(t2, 13) ? "true" : "false")
         << " / " << (checkSubarraySumFastest(t2, 13) ? "true" : "false") << "\n";

    vector<int> t3 = {0, 0};
    cout << "Test 3: " << (checkSubarraySumHash(t3, 100000) ? "true" : "false")
         << " / " << (checkSubarraySumFastest(t3, 100000) ? "true" : "false") << "\n";

    vector<int> t4 = {6};
    cout << "Test 4: " << (checkSubarraySumHash(t4, 6) ? "true" : "false")
         << " / " << (checkSubarraySumFastest(t4, 6) ? "true" : "false") << "\n";

    return 0;
}
