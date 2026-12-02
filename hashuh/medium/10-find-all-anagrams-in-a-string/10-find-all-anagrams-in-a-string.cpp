#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CharSlot {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap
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

// Solution 1: Custom HashMap sliding window (works for any charset)
vector<int> findAnagramsHash(string s, string p) {
    vector<int> ans;
    int n = (int)s.size();
    int m = (int)p.size();
    if (n < m) return ans;

    CharFreqMap need;
    int required = 0;
    for (int i = 0; i < m; i++) {
        int ch = (unsigned char)p[i];
        if (need.add(ch, 1) == 1) required++;
    }

    CharFreqMap window;
    int formed = 0;
    for (int right = 0; right < n; right++) {
        int inCh = (unsigned char)s[right];
        int winIn = window.add(inCh, 1);
        int needIn = need.get(inCh);
        if (needIn > 0 && winIn == needIn) formed++;

        if (right >= m) {
            int outCh = (unsigned char)s[right - m];
            int needOut = need.get(outCh);
            int winOut = window.get(outCh);
            if (needOut > 0 && winOut == needOut) formed--;
            window.add(outCh, -1);
        }

        if (right >= m - 1 && formed == required) {
            ans.push_back(right - m + 1);
        }
    }
    return ans;
}

// Solution 2 (Fastest): Direct freq[26] + matches counter (O(1) per slide, no 26-loop)
vector<int> findAnagramsFastest(string s, string p) {
    vector<int> ans;
    int n = (int)s.size();
    int m = (int)p.size();
    if (n < m) return ans;

    int pCount[26];
    int sCount[26];
    for (int i = 0; i < 26; i++) {
        pCount[i] = 0;
        sCount[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        pCount[p[i] - 'a']++;
        sCount[s[i] - 'a']++;
    }

    int matches = 0;
    for (int i = 0; i < 26; i++) {
        if (pCount[i] == sCount[i]) matches++;
    }

    for (int right = m; right < n; right++) {
        if (matches == 26) ans.push_back(right - m);

        int inIdx = s[right] - 'a';
        sCount[inIdx]++;
        if (sCount[inIdx] == pCount[inIdx]) matches++;
        else if (sCount[inIdx] == pCount[inIdx] + 1) matches--;

        int outIdx = s[right - m] - 'a';
        sCount[outIdx]--;
        if (sCount[outIdx] == pCount[outIdx]) matches++;
        else if (sCount[outIdx] == pCount[outIdx] - 1) matches--;
    }

    if (matches == 26) ans.push_back(n - m);
    return ans;
}

void printVec(vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i];
        if (i + 1 < (int)v.size()) cout << ", ";
    }
    cout << "]";
}

int main() {
    vector<int> h1 = findAnagramsHash("cbaebabacd", "abc");
    vector<int> f1 = findAnagramsFastest("cbaebabacd", "abc");
    cout << "Test 1: "; printVec(h1); cout << " / "; printVec(f1); cout << "\n";

    vector<int> h2 = findAnagramsHash("abab", "ab");
    vector<int> f2 = findAnagramsFastest("abab", "ab");
    cout << "Test 2: "; printVec(h2); cout << " / "; printVec(f2); cout << "\n";

    return 0;
}
