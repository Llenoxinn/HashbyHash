#include <iostream>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class SeenSet {
private:
    int keys[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    SeenSet() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insert(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == key) return false;
            } else {
                keys[pos] = key;
                state[pos] = OCCUPIED;
                return true;
            }
        }
        return true;
    }
};

bool containsDuplicate(int nums[], int n) {
    SeenSet seen;
    for (int i = 0; i < n; i++) {
        if (!seen.insert(nums[i])) return true;
    }
    return false;
}

int main() {
    int t1[] = {1, 2, 3, 1};
    int t2[] = {1, 2, 3, 4};
    int t3[] = {-5, 0, 7, -5};

    cout << "Test 1: " << (containsDuplicate(t1, 4) ? "true" : "false") << "\n";
    cout << "Test 2: " << (containsDuplicate(t2, 4) ? "true" : "false") << "\n";
    cout << "Test 3: " << (containsDuplicate(t3, 4) ? "true" : "false") << "\n";

    return 0;
}
