#include <iostream>
#include <vector>
using namespace std;

struct FreqSlot {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap
class IntFreqMap {
private:
    int cap;
    vector<vector<FreqSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    IntFreqMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    int get(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].count;
        }
        return 0;
    }

    int add(int key, int delta) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count += delta;
                return buckets[b][i].count;
            }
        }
        FreqSlot s;
        s.key = key;
        s.count = delta;
        buckets[b].push_back(s);
        return s.count;
    }
};

int atMostK(vector<int>& nums, int k) {
    if (k <= 0) return 0;
    IntFreqMap freq;
    int left = 0;
    int distinct = 0;
    int total = 0;

    for (int right = 0; right < (int)nums.size(); right++) {
        if (freq.add(nums[right], 1) == 1) distinct++;
        while (distinct > k) {
            if (freq.add(nums[left], -1) == 0) distinct--;
            left++;
        }
        total += right - left + 1;
    }
    return total;
}

// Solution 1: Classic 2-pass atMost(k) - atMost(k - 1)
int subarraysWithKDistinctHash(vector<int>& nums, int k) {
    return atMostK(nums, k) - atMostK(nums, k - 1);
}

// Solution 2 (Fastest): Single-pass 3-pointer sliding window (leftFar, leftNear, right)
int subarraysWithKDistinctFastest(vector<int>& nums, int k) {
    if (k <= 0) return 0;
    IntFreqMap freq;
    int leftFar = 0;
    int leftNear = 0;
    int distinct = 0;
    int total = 0;

    for (int right = 0; right < (int)nums.size(); right++) {
        if (freq.add(nums[right], 1) == 1) distinct++;

        if (distinct > k) {
            freq.add(nums[leftNear], -1);
            leftNear++;
            distinct--;
            leftFar = leftNear;
        }

        while (freq.get(nums[leftNear]) > 1) {
            freq.add(nums[leftNear], -1);
            leftNear++;
        }

        if (distinct == k) {
            total += leftNear - leftFar + 1;
        }
    }
    return total;
}

int main() {
    vector<int> t1 = {1, 2, 1, 2, 3};
    cout << "Test 1: " << subarraysWithKDistinctHash(t1, 2)
         << " / " << subarraysWithKDistinctFastest(t1, 2) << "\n";

    vector<int> t2 = {1, 2, 1, 3, 4};
    cout << "Test 2: " << subarraysWithKDistinctHash(t2, 3)
         << " / " << subarraysWithKDistinctFastest(t2, 3) << "\n";

    vector<int> t3 = {2, 2, 2, 2};
    cout << "Test 3: " << subarraysWithKDistinctHash(t3, 1)
         << " / " << subarraysWithKDistinctFastest(t3, 1) << "\n";

    return 0;
}
