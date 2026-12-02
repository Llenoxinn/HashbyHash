#include <iostream>
#include <vector>
using namespace std;

struct SumEntry {
    int key;
    int count;
};

// Custom Separate-Chaining HashMap
class SumFreqMap {
private:
    int cap;
    vector<vector<SumEntry>> buckets;

    int hash(int key) {
        long long k = key;
        return (int)(((k % cap) + cap) % cap);
    }

public:
    SumFreqMap() {
        cap = 4099;
        buckets.resize(cap);
    }

    void add(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count++;
                return;
            }
        }
        SumEntry e;
        e.key = key;
        e.count = 1;
        buckets[b].push_back(e);
    }

    int get(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].count;
        }
        return 0;
    }
};

// Fastest Flat Open-Addressing HashMap (cache-friendly linear probing)
class FlatSumMap {
private:
    int cap;
    vector<int> keys;
    vector<int> counts;
    vector<int> used;

    int hash(int key) {
        long long k = key;
        return (int)(((k % cap) + cap) % cap);
    }

public:
    FlatSumMap(int tableCap) {
        cap = tableCap;
        keys.assign(cap, 0);
        counts.assign(cap, 0);
        used.assign(cap, 0);
    }

    void add(int key) {
        int idx = hash(key);
        while (used[idx] != 0) {
            if (keys[idx] == key) {
                counts[idx]++;
                return;
            }
            idx = (idx + 1) % cap;
        }
        used[idx] = 1;
        keys[idx] = key;
        counts[idx] = 1;
    }

    int get(int key) {
        int idx = hash(key);
        while (used[idx] != 0) {
            if (keys[idx] == key) return counts[idx];
            idx = (idx + 1) % cap;
        }
        return 0;
    }
};

// Solution 1: Separate-Chaining Meet-in-the-Middle HashMap
int fourSumCountHash(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
    SumFreqMap ab;
    int n = (int)nums1.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ab.add(nums1[i] + nums2[j]);
        }
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            total += ab.get(-(nums3[i] + nums4[j]));
        }
    }
    return total;
}

// Solution 2 (Fastest): Flat Open-Addressing HashMap sized for low load factor
int fourSumCountFastest(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
    int n = (int)nums1.size();
    int cap = n * n * 2 + 17;
    if (cap < 101) cap = 101;
    FlatSumMap ab(cap);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ab.add(nums1[i] + nums2[j]);
        }
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            total += ab.get(-(nums3[i] + nums4[j]));
        }
    }
    return total;
}

int main() {
    vector<int> a1 = {1, 2}, a2 = {-2, -1}, a3 = {-1, 2}, a4 = {0, 2};
    cout << "Test 1: " << fourSumCountHash(a1, a2, a3, a4)
         << " / " << fourSumCountFastest(a1, a2, a3, a4) << "\n";

    vector<int> b1 = {0}, b2 = {0}, b3 = {0}, b4 = {0};
    cout << "Test 2: " << fourSumCountHash(b1, b2, b3, b4)
         << " / " << fourSumCountFastest(b1, b2, b3, b4) << "\n";

    vector<int> c1 = {-1, -1}, c2 = {-1, 1}, c3 = {-1, 1}, c4 = {1, -1};
    cout << "Test 3: " << fourSumCountHash(c1, c2, c3, c4)
         << " / " << fourSumCountFastest(c1, c2, c3, c4) << "\n";

    return 0;
}
