#include <iostream>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

// Black-box Set ADT solution: uses ONLY insert() and search()
template <typename SetADT>
int longestConsecutiveADT(vector<int>& nums) {
    SetADT set;
    for (int i = 0; i < (int)nums.size(); i++) {
        set.insert(nums[i]);
    }

    int best = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        int x = nums[i];
        if (!set.search(x - 1)) {
            int cur = x;
            int len = 1;
            while (set.search(cur + 1)) {
                cur++;
                len++;
            }
            if (len > best) best = len;
        }
    }
    return best;
}

int main() {
    vector<int> t1 = {100, 4, 200, 1, 3, 2};
    cout << "Test 1: " << longestConsecutiveADT<HashTableChaining>(t1)
         << " / " << longestConsecutiveADT<HashTableProbing>(t1) << "\n";

    vector<int> t2 = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
    cout << "Test 2: " << longestConsecutiveADT<HashTableChaining>(t2)
         << " / " << longestConsecutiveADT<HashTableProbing>(t2) << "\n";

    return 0;
}
