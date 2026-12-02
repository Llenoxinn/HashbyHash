#include <iostream>
#define MAX_N 500
#define UNSEEN -2
using namespace std;

// Pure raw-array perfect hash: balance in [-n, +n] maps directly to slot (balance + n)
int findMaxLength(int nums[], int n) {
    int firstSeen[2 * MAX_N + 1];
    for (int i = 0; i <= 2 * n; i++) {
        firstSeen[i] = UNSEEN;
    }

    firstSeen[0 + n] = -1;
    int balance = 0;
    int best = 0;

    for (int i = 0; i < n; i++) {
        balance += (nums[i] == 1) ? 1 : -1;
        int slot = balance + n;
        if (firstSeen[slot] != UNSEEN) {
            int len = i - firstSeen[slot];
            if (len > best) best = len;
        } else {
            firstSeen[slot] = i;
        }
    }
    return best;
}

int main() {
    int t1[] = {0, 1};
    cout << "Test 1: " << findMaxLength(t1, 2) << "\n";

    int t2[] = {0, 1, 0};
    cout << "Test 2: " << findMaxLength(t2, 3) << "\n";

    int t3[] = {0, 1, 1, 0, 1, 1, 1, 0};
    cout << "Test 3: " << findMaxLength(t3, 8) << "\n";

    int t4[] = {0, 1, 1, 1, 1, 1, 0, 0, 0};
    cout << "Test 4: " << findMaxLength(t4, 9) << "\n";

    return 0;
}
