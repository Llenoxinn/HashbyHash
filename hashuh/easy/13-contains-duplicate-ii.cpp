#include <iostream>
#include <vector>
using namespace std;

struct IndexEntry {
    int key;
    int idx;
};

// Custom Separate-Chaining HashMap (val -> lastSeenIndex)
class LastIndexMap {
private:
    int cap;
    vector<vector<IndexEntry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    LastIndexMap() {
        cap = 2003;
        buckets.resize(cap);
    }

    int get(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].idx;
        }
        return -1;
    }

    void put(int key, int idx) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].idx = idx;
                return;
            }
        }
        IndexEntry e;
        e.key = key;
        e.idx = idx;
        buckets[b].push_back(e);
    }
};

// Custom Separate-Chaining HashSet supporting O(1) erase for sliding window
class WindowSet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    WindowSet() {
        cap = 2003;
        buckets.resize(cap);
    }

    bool insertIfNew(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == key) return false;
        }
        buckets[b].push_back(key);
        return true;
    }

    void erase(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == key) {
                buckets[b][i] = buckets[b].back();
                buckets[b].pop_back();
                return;
            }
        }
    }
};

// Solution 1: Last-Seen Index HashMap - O(n) time, O(n) space
bool containsNearbyDuplicateHash(vector<int>& nums, int k) {
    if (k <= 0) return false;
    LastIndexMap seen;
    for (int i = 0; i < (int)nums.size(); i++) {
        int prev = seen.get(nums[i]);
        if (prev != -1 && i - prev <= k) return true;
        seen.put(nums[i], i);
    }
    return false;
}

// Solution 2 (Fastest Space / Bounded Load): Sliding-Window HashSet - O(n) time, O(min(n, k)) space
bool containsNearbyDuplicateFastest(vector<int>& nums, int k) {
    if (k <= 0) return false;
    WindowSet window;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > k) {
            window.erase(nums[i - k - 1]);
        }
        if (!window.insertIfNew(nums[i])) return true;
    }
    return false;
}

int main() {
    vector<int> t1 = {1, 2, 3, 1};
    cout << "Test 1: " << (containsNearbyDuplicateHash(t1, 3) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t1, 3) ? "true" : "false") << "\n";

    vector<int> t2 = {1, 0, 1, 1};
    cout << "Test 2: " << (containsNearbyDuplicateHash(t2, 1) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t2, 1) ? "true" : "false") << "\n";

    vector<int> t3 = {1, 2, 3, 1, 2, 3};
    cout << "Test 3: " << (containsNearbyDuplicateHash(t3, 2) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t3, 2) ? "true" : "false") << "\n";

    vector<int> t4 = {1, 1};
    cout << "Test 4 (k=0): " << (containsNearbyDuplicateHash(t4, 0) ? "true" : "false")
         << " / " << (containsNearbyDuplicateFastest(t4, 0) ? "true" : "false") << "\n";

    return 0;
}
