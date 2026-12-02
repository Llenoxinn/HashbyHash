#include <iostream>
#include <vector>
using namespace std;

struct BalanceSlot {
    int key;
    int firstIdx;
};

// Custom Separate-Chaining HashMap storing prefixBalance -> earliest index (-2 = absent)
class FirstIndexMap {
private:
    int cap;
    vector<vector<BalanceSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    FirstIndexMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    int get(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].firstIdx;
        }
        return -2;
    }

    void putIfAbsent(int key, int idx) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return;
        }
        BalanceSlot s;
        s.key = key;
        s.firstIdx = idx;
        buckets[b].push_back(s);
    }
};

int findMaxLength(vector<int>& nums) {
    FirstIndexMap firstSeen;
    firstSeen.putIfAbsent(0, -1);

    int balance = 0;
    int best = 0;

    for (int i = 0; i < (int)nums.size(); i++) {
        balance += (nums[i] == 1) ? 1 : -1;
        int prev = firstSeen.get(balance);
        if (prev != -2) {
            int len = i - prev;
            if (len > best) best = len;
        } else {
            firstSeen.putIfAbsent(balance, i);
        }
    }
    return best;
}

int main() {
    vector<int> t1 = {0, 1};
    cout << "Test 1: " << findMaxLength(t1) << "\n";

    vector<int> t2 = {0, 1, 0};
    cout << "Test 2: " << findMaxLength(t2) << "\n";

    vector<int> t3 = {0, 1, 1, 0, 1, 1, 1, 0};
    cout << "Test 3: " << findMaxLength(t3) << "\n";

    vector<int> t4 = {0, 1, 1, 1, 1, 1, 0, 0, 0};
    cout << "Test 4: " << findMaxLength(t4) << "\n";

    return 0;
}
