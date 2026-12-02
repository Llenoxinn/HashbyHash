#include <iostream>
#include <string>
#include <vector>
#include "../hash_adt.hpp"
using namespace std;

string makeSignature(string word) {
    int counts[26];
    for (int i = 0; i < 26; i++) counts[i] = 0;
    for (int i = 0; i < (int)word.size(); i++) {
        counts[word[i] - 'a']++;
    }
    string sig = "";
    for (int i = 0; i < 26; i++) {
        sig += '#';
        sig += to_string(counts[i]);
    }
    return sig;
}

// Black-box Map ADT solution: uses ONLY containsKey(), get(), put()
template <typename StringIntMapADT>
vector<vector<string>> groupAnagramsADT(vector<string>& strs) {
    StringIntMapADT sigToGroup;
    vector<vector<string>> groups;

    for (int i = 0; i < (int)strs.size(); i++) {
        string sig = makeSignature(strs[i]);
        int groupIdx = -1;
        if (sigToGroup.containsKey(sig)) {
            groupIdx = sigToGroup.get(sig);
        } else {
            groupIdx = (int)groups.size();
            groups.push_back({});
            sigToGroup.put(sig, groupIdx);
        }
        groups[groupIdx].push_back(strs[i]);
    }
    return groups;
}

void printGroups(vector<vector<string>> groups) {
    cout << "[";
    for (int i = 0; i < (int)groups.size(); i++) {
        cout << "[";
        for (int j = 0; j < (int)groups[i].size(); j++) {
            cout << "\"" << groups[i][j] << "\"";
            if (j + 1 < (int)groups[i].size()) cout << ", ";
        }
        cout << "]";
        if (i + 1 < (int)groups.size()) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};
    cout << "Chaining: ";
    printGroups(groupAnagramsADT<HashMapChaining<string, int>>(strs));
    cout << "Probing:  ";
    printGroups(groupAnagramsADT<HashMapProbing<string, int>>(strs));
    return 0;
}
