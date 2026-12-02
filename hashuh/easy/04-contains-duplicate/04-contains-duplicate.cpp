#include <iostream>
#include <vector>
using namespace std;

class SeenSet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    SeenSet() {
        cap = 1009;
        buckets.resize(cap);
    }

    bool insert(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return false;
        }
        buckets[idx].push_back(key);
        return true;
    }
};

bool containsDuplicate(vector<int>& nums) {
    SeenSet seen;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (!seen.insert(nums[i])) return true;
    }
    return false;
}

int main() {
    vector<int> t1 = {1, 2, 3, 1};
    vector<int> t2 = {1, 2, 3, 4};
    vector<int> t3 = {1, 1, 1, 3, 3, 4, 3, 2, 4, 2};

    cout << "Test 1: " << (containsDuplicate(t1) ? "true" : "false") << "\n";
    cout << "Test 2: " << (containsDuplicate(t2) ? "true" : "false") << "\n";
    cout << "Test 3: " << (containsDuplicate(t3) ? "true" : "false") << "\n";

    return 0;
}
