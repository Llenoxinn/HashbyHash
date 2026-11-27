#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct GroupBucket {
    string key;
    int groupIdx;
};

string makeSignature(string word) {
    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;
    for (int i = 0; i < (int)word.size(); i++) {
        freq[word[i] - 'a']++;
    }
    string sig = "";
    for (int i = 0; i < 26; i++) {
        sig += '#';
        sig += to_string(freq[i]);
    }
    return sig;
}

int hashString(string s, int cap) {
    long long h = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        h = (h * 131 + (unsigned char)s[i]) % cap;
    }
    return (int)h;
}

vector<vector<string>> groupAnagrams(vector<string>& strs) {
    int cap = 1009;
    vector<vector<GroupBucket>> table(cap);
    vector<vector<string>> groups;

    for (int i = 0; i < (int)strs.size(); i++) {
        string sig = makeSignature(strs[i]);
        int idx = hashString(sig, cap);
        int foundGroup = -1;

        for (int j = 0; j < (int)table[idx].size(); j++) {
            if (table[idx][j].key == sig) {
                foundGroup = table[idx][j].groupIdx;
                break;
            }
        }

        if (foundGroup == -1) {
            foundGroup = (int)groups.size();
            groups.push_back({});
            GroupBucket entry;
            entry.key = sig;
            entry.groupIdx = foundGroup;
            table[idx].push_back(entry);
        }
        groups[foundGroup].push_back(strs[i]);
    }
    return groups;
}

int main() {
    vector<string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<vector<string>> res = groupAnagrams(words);

    for (int i = 0; i < (int)res.size(); i++) {
        cout << "[";
        for (int j = 0; j < (int)res[i].size(); j++) {
            cout << res[i][j];
            if (j + 1 < (int)res[i].size()) cout << ", ";
        }
        cout << "]\n";
    }
    return 0;
}
