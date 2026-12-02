#include <iostream>
#include <vector>
using namespace std;

struct FreqSlot {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap
class FreqMap {
private:
    int cap;
    vector<vector<FreqSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    FreqMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    int increment(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count++;
                return buckets[b][i].count;
            }
        }
        FreqSlot s;
        s.key = key;
        s.count = 1;
        buckets[b].push_back(s);
        return 1;
    }
};

// Solution 1: Hashing (Frequency HashMap with early exit) - O(n) time, O(n) space
int majorityElementHash(vector<int>& nums) {
    FreqMap counts;
    int need = (int)nums.size() / 2;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (counts.increment(nums[i]) > need) {
            return nums[i];
        }
    }
    return nums[0];
}

// Solution 2 (Fastest): Boyer-Moore Majority Voting - O(n) time, O(1) space
int majorityElementFastest(vector<int>& nums) {
    int candidate = 0;
    int votes = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (votes == 0) {
            candidate = nums[i];
        }
        if (nums[i] == candidate) {
            votes++;
        } else {
            votes--;
        }
    }
    return candidate;
}

int main() {
    vector<int> t1 = {3, 2, 3};
    cout << "Test 1: " << majorityElementHash(t1) << " / " << majorityElementFastest(t1) << "\n";

    vector<int> t2 = {2, 2, 1, 1, 1, 2, 2};
    cout << "Test 2: " << majorityElementHash(t2) << " / " << majorityElementFastest(t2) << "\n";

    vector<int> t3 = {-1, -1, 2147483647};
    cout << "Test 3: " << majorityElementHash(t3) << " / " << majorityElementFastest(t3) << "\n";

    return 0;
}
