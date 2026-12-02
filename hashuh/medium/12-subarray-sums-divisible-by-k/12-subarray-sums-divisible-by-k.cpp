#include <iostream>
#include <vector>
using namespace std;

struct RemSlot {
    int rem;
    int count;
};

class RemFreqMap {
private:
    int cap;
    vector<vector<RemSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    RemFreqMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    int get(int rem) {
        int b = hash(rem);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].rem == rem) return buckets[b][i].count;
        }
        return 0;
    }

    void increment(int rem) {
        int b = hash(rem);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].rem == rem) {
                buckets[b][i].count++;
                return;
            }
        }
        RemSlot s;
        s.rem = rem;
        s.count = 1;
        buckets[b].push_back(s);
    }
};

// Solution 1: Custom HashMap (works even when k is huge)
int subarraysDivByKHash(vector<int>& nums, int k) {
    RemFreqMap seen;
    seen.increment(0);

    int rem = 0;
    int ans = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        rem = ((rem + nums[i]) % k + k) % k;
        ans += seen.get(rem);
        seen.increment(rem);
    }
    return ans;
}

// Solution 2 (Fastest): Direct-address remainder table of size k
int subarraysDivByKFastest(vector<int>& nums, int k) {
    vector<int> remCount(k, 0);
    remCount[0] = 1;

    int rem = 0;
    int ans = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        rem = ((rem + nums[i]) % k + k) % k;
        ans += remCount[rem];
        remCount[rem]++;
    }
    return ans;
}

int main() {
    vector<int> t1 = {4, 5, 0, -2, -3, 1};
    cout << "Test 1: " << subarraysDivByKHash(t1, 5)
         << " / " << subarraysDivByKFastest(t1, 5) << "\n";

    vector<int> t2 = {5};
    cout << "Test 2: " << subarraysDivByKHash(t2, 9)
         << " / " << subarraysDivByKFastest(t2, 9) << "\n";

    vector<int> t3 = {-1, 2, 9};
    cout << "Test 3: " << subarraysDivByKHash(t3, 2)
         << " / " << subarraysDivByKFastest(t3, 2) << "\n";

    return 0;
}
