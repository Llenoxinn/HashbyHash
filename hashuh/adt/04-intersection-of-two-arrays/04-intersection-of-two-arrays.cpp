#include <iostream>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

// Black-box Set ADT intersection: uses ONLY insert(), remove(), isEmpty()
template <typename SetADT>
vector<int> intersectionADT(vector<int>& nums1, vector<int>& nums2) {
    SetADT seen;
    for (int i = 0; i < (int)nums1.size(); i++) {
        seen.insert(nums1[i]);
    }

    vector<int> ans;
    for (int i = 0; i < (int)nums2.size(); i++) {
        if (seen.isEmpty()) break;
        if (seen.remove(nums2[i])) {
            ans.push_back(nums2[i]);
        }
    }
    return ans;
}

void printVec(vector<int> v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i];
        if (i + 1 < (int)v.size()) cout << ", ";
    }
    cout << "]";
}

int main() {
    vector<int> a1 = {1, 2, 2, 1}, a2 = {2, 2};
    cout << "Test 1: ";
    printVec(intersectionADT<HashTableChaining>(a1, a2));
    cout << " / ";
    printVec(intersectionADT<HashTableProbing>(a1, a2));
    cout << "\n";

    vector<int> b1 = {4, 9, 5}, b2 = {9, 4, 9, 8, 4};
    cout << "Test 2: ";
    printVec(intersectionADT<HashTableChaining>(b1, b2));
    cout << " / ";
    printVec(intersectionADT<HashTableProbing>(b1, b2));
    cout << "\n";

    return 0;
}
