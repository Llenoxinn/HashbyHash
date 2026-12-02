#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CharSlot {
    int key;
    int count;
};

class CharFreqMap {
private:
    int cap;
    vector<vector<CharSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    CharFreqMap() {
        cap = 67;
        buckets.resize(cap);
    }

    int get(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].count;
        }
        return 0;
    }

    int add(int key, int delta) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count += delta;
                return buckets[b][i].count;
            }
        }
        CharSlot s;
        s.key = key;
        s.count = delta;
        buckets[b].push_back(s);
        return s.count;
    }
};

// Solution 1: Custom HashMap sliding window
bool checkInclusionHash(string s1, string s2) {
    int m = (int)s1.size();
    int n = (int)s2.size();
    if (m > n) return false;

    CharFreqMap need;
    int required = 0;
    for (int i = 0; i < m; i++) {
        int ch = (unsigned char)s1[i];
        if (need.add(ch, 1) == 1) required++;
    }

    CharFreqMap window;
    int formed = 0;
    for (int right = 0; right < n; right++) {
        int inCh = (unsigned char)s2[right];
        int winIn = window.add(inCh, 1);
        int needIn = need.get(inCh);
        if (needIn > 0 && winIn == needIn) formed++;

        if (right >= m) {
            int outCh = (unsigned char)s2[right - m];
            int needOut = need.get(outCh);
            int winOut = window.get(outCh);
            if (needOut > 0 && winOut == needOut) formed--;
            window.add(outCh, -1);
        }

        if (right >= m - 1 && formed == required) return true;
    }
    return false;
}

// Solution 2 (Fastest): Direct freq[26] + matches counter with early exit
bool checkInclusionFastest(string s1, string s2) {
    int m = (int)s1.size();
    int n = (int)s2.size();
    if (m > n) return false;

    int c1[26];
    int c2[26];
    for (int i = 0; i < 26; i++) {
        c1[i] = 0;
        c2[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        c1[s1[i] - 'a']++;
        c2[s2[i] - 'a']++;
    }

    int matches = 0;
    for (int i = 0; i < 26; i++) {
        if (c1[i] == c2[i]) matches++;
    }

    for (int right = m; right < n; right++) {
        if (matches == 26) return true;

        int inIdx = s2[right] - 'a';
        c2[inIdx]++;
        if (c2[inIdx] == c1[inIdx]) matches++;
        else if (c2[inIdx] == c1[inIdx] + 1) matches--;

        int outIdx = s2[right - m] - 'a';
        c2[outIdx]--;
        if (c2[outIdx] == c1[outIdx]) matches++;
        else if (c2[outIdx] == c1[outIdx] - 1) matches--;
    }

    return matches == 26;
}

int main() {
    cout << "Test 1: " << (checkInclusionHash("ab", "eidbaooo") ? "true" : "false")
         << " / " << (checkInclusionFastest("ab", "eidbaooo") ? "true" : "false") << "\n";

    cout << "Test 2: " << (checkInclusionHash("ab", "eidboaoo") ? "true" : "false")
         << " / " << (checkInclusionFastest("ab", "eidboaoo") ? "true" : "false") << "\n";

    cout << "Test 3: " << (checkInclusionHash("adc", "dcda") ? "true" : "false")
         << " / " << (checkInclusionFastest("adc", "dcda") ? "true" : "false") << "\n";

    return 0;
}
