#include <iostream>
#include <vector>
using namespace std;

struct FreqEntry {
    int key;
    int count;
};

class FreqMap {
private:
    int cap;
    vector<vector<FreqEntry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    FreqMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    void add(int key, int delta) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i].count += delta;
                return;
            }
        }
        FreqEntry e;
        e.key = key;
        e.count = delta;
        buckets[idx].push_back(e);
    }

    int get(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) return buckets[idx][i].count;
        }
        return 0;
    }
};

int subarraySum(vector<int>& nums, int k) {
    FreqMap prefixCount;
    prefixCount.add(0, 1);

    int sum = 0;
    int total = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        sum += nums[i];
        total += prefixCount.get(sum - k);
        prefixCount.add(sum, 1);
    }
    return total;
}

int main() {
    vector<int> t1 = {1, 1, 1};
    cout << "Test 1 (k=2): " << subarraySum(t1, 2) << "\n";

    vector<int> t2 = {1, 2, 3};
    cout << "Test 2 (k=3): " << subarraySum(t2, 3) << "\n";

    vector<int> t3 = {3, 4, 7, 2, -3, 1, 4, 2};
    cout << "Test 3 (k=7): " << subarraySum(t3, 7) << "\n";

    return 0;
}
