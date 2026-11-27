#include <iostream>
#include <vector>
using namespace std;

// In-place cyclic index hashing: place value v at index (v - 1)
int firstMissingPositive(vector<int>& nums) {
    int n = (int)nums.size();
    for (int i = 0; i < n; i++) {
        while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) {
            int target = nums[i] - 1;
            int temp = nums[i];
            nums[i] = nums[target];
            nums[target] = temp;
        }
    }

    for (int i = 0; i < n; i++) {
        if (nums[i] != i + 1) return i + 1;
    }
    return n + 1;
}

int main() {
    vector<int> t1 = {1, 2, 0};
    cout << "Test 1: " << firstMissingPositive(t1) << "\n";

    vector<int> t2 = {3, 4, -1, 1};
    cout << "Test 2: " << firstMissingPositive(t2) << "\n";

    vector<int> t3 = {7, 8, 9, 11, 12};
    cout << "Test 3: " << firstMissingPositive(t3) << "\n";

    return 0;
}
