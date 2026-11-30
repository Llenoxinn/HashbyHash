#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CountEntry {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap
class CharCountMap {
private:
    int cap;
    vector<vector<CountEntry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    CharCountMap() {
        cap = 131;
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
        CountEntry e;
        e.key = key;
        e.count = delta;
        buckets[b].push_back(e);
        return e.count;
    }
};

string minWindow(string s, string t) {
    int n = (int)s.size();
    int m = (int)t.size();
    if (m == 0 || n < m) return "";

    CharCountMap need;
    int required = 0;
    for (int i = 0; i < m; i++) {
        int ch = (unsigned char)t[i];
        if (need.add(ch, 1) == 1) {
            required++;
        }
    }

    CharCountMap window;
    int formed = 0;
    int left = 0;
    int bestLen = n + 1;
    int bestStart = 0;

    for (int right = 0; right < n; right++) {
        int ch = (unsigned char)s[right];
        int winCount = window.add(ch, 1);
        int needCount = need.get(ch);
        if (needCount > 0 && winCount == needCount) {
            formed++;
        }

        while (formed == required) {
            int curLen = right - left + 1;
            if (curLen < bestLen) {
                bestLen = curLen;
                bestStart = left;
            }
            int outCh = (unsigned char)s[left];
            int outNeed = need.get(outCh);
            int outWin = window.get(outCh);
            if (outNeed > 0 && outWin == outNeed) {
                formed--;
            }
            window.add(outCh, -1);
            left++;
        }
    }

    if (bestLen > n) return "";
    return s.substr(bestStart, bestLen);
}

int main() {
    cout << "Test 1: \"" << minWindow("ADOBECODEBANC", "ABC") << "\"\n";
    cout << "Test 2: \"" << minWindow("a", "a") << "\"\n";
    cout << "Test 3: \"" << minWindow("a", "aa") << "\"\n";
    cout << "Test 4: \"" << minWindow("AAABBC", "AABC") << "\"\n";
    return 0;
}
