#include <iostream>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

// Black-box Set ADT sliding window: uses ONLY insert() and remove()
template <typename SetADT>
bool containsNearbyDuplicateADT(vector<int>& nums, int k) {
    if (k <= 0) return false;
    SetADT window;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > k) {
            window.remove(nums[i - k - 1]);
        }
        if (!window.insert(nums[i])) {
            return true;
        }
    }
    return false;
}

int main() {
    vector<int> t1 = {1, 2, 3, 1};
    cout << "Test 1: " << (containsNearbyDuplicateADT<HashTableChaining>(t1, 3) ? "true" : "false")
         << " / " << (containsNearbyDuplicateADT<HashTableProbing>(t1, 3) ? "true" : "false") << "\n";

    vector<int> t2 = {1, 0, 1, 1};
    cout << "Test 2: " << (containsNearbyDuplicateADT<HashTableChaining>(t2, 1) ? "true" : "false")
         << " / " << (containsNearbyDuplicateADT<HashTableProbing>(t2, 1) ? "true" : "false") << "\n";

    vector<int> t3 = {1, 2, 3, 1, 2, 3};
    cout << "Test 3: " << (containsNearbyDuplicateADT<HashTableChaining>(t3, 2) ? "true" : "false")
         << " / " << (containsNearbyDuplicateADT<HashTableProbing>(t3, 2) ? "true" : "false") << "\n";

    return 0;
}
