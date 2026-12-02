#include <iostream>
#include <vector>
using namespace std;

// Custom Separate-Chaining HashSet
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
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == key) return;
        }
        buckets[b].push_back(key);
    }

    bool contains(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i] == key) return true;
        }
        return false;
    }
};

// Solution 1: Hashing (HashSet membership check) - O(n) time, O(n) space
int missingNumberHash(vector<int>& nums) {
    IntSet seen;
    int n = (int)nums.size();
    for (int i = 0; i < n; i++) {
        seen.insert(nums[i]);
    }
    for (int x = 0; x <= n; x++) {
        if (!seen.contains(x)) return x;
    }
    return -1;
}

// Solution 2 (Fastest): Bitwise XOR cancellation - O(n) time, O(1) space
int missingNumberFastest(vector<int>& nums) {
    int n = (int)nums.size();
    int ans = n;
    for (int i = 0; i < n; i++) {
        ans ^= i ^ nums[i];
    }
    return ans;
}

int main() {
    vector<int> t1 = {3, 0, 1};
    cout << "Test 1: " << missingNumberHash(t1) << " / " << missingNumberFastest(t1) << "\n";

    vector<int> t2 = {0, 1};
    cout << "Test 2: " << missingNumberHash(t2) << " / " << missingNumberFastest(t2) << "\n";

    vector<int> t3 = {9, 6, 4, 2, 3, 5, 7, 0, 1};
    cout << "Test 3: " << missingNumberHash(t3) << " / " << missingNumberFastest(t3) << "\n";

    vector<int> t4 = {1, 2};
    cout << "Test 4: " << missingNumberHash(t4) << " / " << missingNumberFastest(t4) << "\n";

    return 0;
}
