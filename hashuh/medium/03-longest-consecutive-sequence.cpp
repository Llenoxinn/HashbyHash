#include <iostream>
#include <vector>
using namespace std;

class IntSet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    IntSet() {
        cap = 1009;
        buckets.resize(cap);
    }

    void insert(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return;
        }
        buckets[idx].push_back(key);
    }

    bool contains(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return true;
        }
        return false;
    }
};

int longestConsecutive(vector<int>& nums) {
    IntSet set;
    for (int i = 0; i < (int)nums.size(); i++) {
        set.insert(nums[i]);
    }

    int best = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        int x = nums[i];
        // Only start counting when x is the beginning of a sequence
        if (!set.contains(x - 1)) {
            int len = 1;
            while (set.contains(x + len)) {
                len++;
            }
            if (len > best) best = len;
        }
    }
    return best;
}

int main() {
    vector<int> t1 = {100, 4, 200, 1, 3, 2};
    cout << "Test 1: " << longestConsecutive(t1) << "\n";

    vector<int> t2 = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
    cout << "Test 2: " << longestConsecutive(t2) << "\n";

    return 0;
}
