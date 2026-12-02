#include <iostream>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

// Black-box Map ADT solution: uses ONLY containsKey(), get(), put()
template <typename MapADT>
int subarraySumADT(vector<int>& nums, int k) {
    MapADT prefixFreq;
    prefixFreq.put(0, 1);

    int sum = 0;
    int total = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        sum += nums[i];
        int need = sum - k;
        if (prefixFreq.containsKey(need)) {
            total += prefixFreq.get(need);
        }
        int cur = prefixFreq.containsKey(sum) ? prefixFreq.get(sum) : 0;
        prefixFreq.put(sum, cur + 1);
    }
    return total;
}

int main() {
    vector<int> t1 = {1, 1, 1};
    cout << "Test 1: " << subarraySumADT<HashMapChaining<int, int>>(t1, 2)
         << " / " << subarraySumADT<HashMapProbing<int, int>>(t1, 2) << "\n";

    vector<int> t2 = {1, 2, 3};
    cout << "Test 2: " << subarraySumADT<HashMapChaining<int, int>>(t2, 3)
         << " / " << subarraySumADT<HashMapProbing<int, int>>(t2, 3) << "\n";

    vector<int> t3 = {1, -1, 0};
    cout << "Test 3: " << subarraySumADT<HashMapChaining<int, int>>(t3, 0)
         << " / " << subarraySumADT<HashMapProbing<int, int>>(t3, 0) << "\n";

    return 0;
}
