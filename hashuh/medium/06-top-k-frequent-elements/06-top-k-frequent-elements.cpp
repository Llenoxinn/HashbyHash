#include <iostream>
#include <vector>
using namespace std;

struct FreqSlot {
    int key;
    int count;
};

class FreqMap {
private:
    int cap;
    vector<vector<FreqSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    FreqMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    void increment(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i].count++;
                return;
            }
        }
        FreqSlot s;
        s.key = key;
        s.count = 1;
        buckets[idx].push_back(s);
    }

    void fillFrequencyBuckets(vector<vector<int>>& freqBuckets) {
        for (int b = 0; b < cap; b++) {
            for (int i = 0; i < (int)buckets[b].size(); i++) {
                int val = buckets[b][i].key;
                int freq = buckets[b][i].count;
                freqBuckets[freq].push_back(val);
            }
        }
    }
};

vector<int> topKFrequent(vector<int>& nums, int k) {
    int n = (int)nums.size();
    FreqMap freqMap;
    for (int i = 0; i < n; i++) {
        freqMap.increment(nums[i]);
    }

    vector<vector<int>> freqBuckets(n + 1);
    freqMap.fillFrequencyBuckets(freqBuckets);

    vector<int> result;
    for (int f = n; f >= 1 && (int)result.size() < k; f--) {
        for (int i = 0; i < (int)freqBuckets[f].size(); i++) {
            result.push_back(freqBuckets[f][i]);
            if ((int)result.size() == k) break;
        }
    }
    return result;
}

void printVec(vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i];
        if (i + 1 < (int)v.size()) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    vector<int> t1 = {1, 1, 1, 2, 2, 3};
    vector<int> r1 = topKFrequent(t1, 2);
    cout << "Test 1 (k=2): ";
    printVec(r1);

    vector<int> t2 = {1};
    vector<int> r2 = topKFrequent(t2, 1);
    cout << "Test 2 (k=1): ";
    printVec(r2);

    vector<int> t3 = {4, -1, -1, 2, -1, 2, 3};
    vector<int> r3 = topKFrequent(t3, 2);
    cout << "Test 3 (k=2): ";
    printVec(r3);

    return 0;
}
