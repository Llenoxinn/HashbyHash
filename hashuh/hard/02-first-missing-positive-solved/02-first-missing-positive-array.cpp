#include <iostream>
using namespace std;

int firstMissingPositive(int nums[], int n) {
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
    int t1[] = {1, 2, 0};
    cout << "Test 1: " << firstMissingPositive(t1, 3) << "\n";

    int t2[] = {3, 4, -1, 1};
    cout << "Test 2: " << firstMissingPositive(t2, 4) << "\n";

    int t3[] = {7, 8, 9, 11, 12};
    cout << "Test 3: " << firstMissingPositive(t3, 5) << "\n";

    return 0;
}
