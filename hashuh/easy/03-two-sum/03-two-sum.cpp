#include <iostream>
#include <vector>
using namespace std;

struct Entry {
    int key;
    int val;
};

class IndexMap {
private:
    int cap;
    vector<vector<Entry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    IndexMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    void put(int key, int val) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i].val = val;
                return;
            }
        }
        Entry e;
        e.key = key;
        e.val = val;
        buckets[idx].push_back(e);
    }

    int get(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) return buckets[idx][i].val;
        }
        return -1;
    }
};

vector<int> twoSum(vector<int>& nums, int target) {
    IndexMap seen;
    for (int i = 0; i < (int)nums.size(); i++) {
        int need = target - nums[i];
        int match = seen.get(need);
        if (match != -1) {
            return {match, i};
        }
        seen.put(nums[i], i);
    }
    return {};
}

int main() {
    vector<int> a = {2, 7, 11, 15};
    vector<int> ans1 = twoSum(a, 9);
    cout << "Test 1: [" << ans1[0] << ", " << ans1[1] << "]\n";

    vector<int> b = {3, 2, 4};
    vector<int> ans2 = twoSum(b, 6);
    cout << "Test 2: [" << ans2[0] << ", " << ans2[1] << "]\n";

    vector<int> c = {3, 3};
    vector<int> ans3 = twoSum(c, 6);
    cout << "Test 3: [" << ans3[0] << ", " << ans3[1] << "]\n";

    return 0;
}
