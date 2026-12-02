#include <iostream>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

// Black-box ADT solution: uses ONLY containsKey(), get(), put()
template <typename MapADT>
vector<int> twoSumADT(vector<int>& nums, int target) {
    MapADT seen;
    for (int i = 0; i < (int)nums.size(); i++) {
        int need = target - nums[i];
        if (seen.containsKey(need)) {
            return {seen.get(need), i};
        }
        seen.put(nums[i], i);
    }
    return {};
}

int main() {
    vector<int> a = {2, 7, 11, 15};
    vector<int> c1 = twoSumADT<HashMapChaining<int, int>>(a, 9);
    vector<int> p1 = twoSumADT<HashMapProbing<int, int>>(a, 9);
    cout << "Test 1: [" << c1[0] << ", " << c1[1] << "] / [" << p1[0] << ", " << p1[1] << "]\n";

    vector<int> b = {3, 3};
    vector<int> c2 = twoSumADT<HashMapChaining<int, int>>(b, 6);
    vector<int> p2 = twoSumADT<HashMapProbing<int, int>>(b, 6);
    cout << "Test 2: [" << c2[0] << ", " << c2[1] << "] / [" << p2[0] << ", " << p2[1] << "]\n";

    vector<int> d = {-3, 4, 3, 90};
    vector<int> c3 = twoSumADT<HashMapChaining<int, int>>(d, 0);
    vector<int> p3 = twoSumADT<HashMapProbing<int, int>>(d, 0);
    cout << "Test 3: [" << c3[0] << ", " << c3[1] << "] / [" << p3[0] << ", " << p3[1] << "]\n";

    return 0;
}
