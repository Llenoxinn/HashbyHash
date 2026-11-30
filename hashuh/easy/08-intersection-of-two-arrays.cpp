#include <iostream>
#include <vector>
using namespace std;

class IntSet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    IntSet() {
        cap = 1009;
        buckets.resize(cap);
    }

    void add(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return;
        }
        buckets[idx].push_back(key);
    }

    bool removeIfPresent(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) {
                buckets[idx][i] = buckets[idx].back();
                buckets[idx].pop_back();
                return true;
            }
        }
        return false;
    }
};

vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
    IntSet seen;
    for (int i = 0; i < (int)nums1.size(); i++) {
        seen.add(nums1[i]);
    }

    vector<int> result;
    for (int i = 0; i < (int)nums2.size(); i++) {
        if (seen.removeIfPresent(nums2[i])) {
            result.push_back(nums2[i]);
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
    vector<int> a1 = {1, 2, 2, 1};
    vector<int> a2 = {2, 2};
    vector<int> r1 = intersection(a1, a2);
    cout << "Test 1: ";
    printVec(r1);

    vector<int> b1 = {4, 9, 5};
    vector<int> b2 = {9, 4, 9, 8, 4};
    vector<int> r2 = intersection(b1, b2);
    cout << "Test 2: ";
    printVec(r2);

    vector<int> c1 = {-3, 0, 5, 1014};
    vector<int> c2 = {1014, -3, -3, 7};
    vector<int> r3 = intersection(c1, c2);
    cout << "Test 3: ";
    printVec(r3);

    return 0;
}
