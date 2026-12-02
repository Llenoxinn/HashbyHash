#include <iostream>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

// Black-box Map ADT helper: uses ONLY containsKey(), get(), put(), remove(), getSize()
template <typename MapADT>
int atMostKADT(vector<int>& nums, int k) {
    if (k <= 0) return 0;
    MapADT freq;
    int left = 0;
    int total = 0;

    for (int right = 0; right < (int)nums.size(); right++) {
        int cur = freq.containsKey(nums[right]) ? freq.get(nums[right]) : 0;
        freq.put(nums[right], cur + 1);

        while (freq.getSize() > k) {
            int out = nums[left];
            int rem = freq.get(out) - 1;
            if (rem == 0) {
                freq.remove(out);
            } else {
                freq.put(out, rem);
            }
            left++;
        }
        total += right - left + 1;
    }
    return total;
}

template <typename MapADT>
int subarraysWithKDistinctADT(vector<int>& nums, int k) {
    return atMostKADT<MapADT>(nums, k) - atMostKADT<MapADT>(nums, k - 1);
}

int main() {
    vector<int> t1 = {1, 2, 1, 2, 3};
    cout << "Test 1: " << subarraysWithKDistinctADT<HashMapChaining<int, int>>(t1, 2)
         << " / " << subarraysWithKDistinctADT<HashMapProbing<int, int>>(t1, 2) << "\n";

    vector<int> t2 = {1, 2, 1, 3, 4};
    cout << "Test 2: " << subarraysWithKDistinctADT<HashMapChaining<int, int>>(t2, 3)
         << " / " << subarraysWithKDistinctADT<HashMapProbing<int, int>>(t2, 3) << "\n";

    return 0;
}
