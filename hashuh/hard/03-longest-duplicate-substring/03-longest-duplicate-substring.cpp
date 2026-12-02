#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool sameSubstring(string& s, int a, int b, int len) {
    for (int k = 0; k < len; k++) {
        if (s[a + k] != s[b + k]) return false;
    }
    return true;
}

int findDuplicateOfLen(string& s, int len) {
    int n = (int)s.size();
    if (len == 0) return 0;

    long long mod = 1000000007LL;
    long long base = 131LL;
    long long power = 1LL;
    long long h = 0LL;

    for (int i = 0; i < len - 1; i++) {
        power = (power * base) % mod;
    }
    for (int i = 0; i < len; i++) {
        h = (h * base + (unsigned char)s[i]) % mod;
    }

    int cap = 1009;
    vector<vector<int>> buckets(cap);
    buckets[(int)(h % cap)].push_back(0);

    for (int i = 1; i + len <= n; i++) {
        long long leftOut = ((unsigned char)s[i - 1] * power) % mod;
        h = (h - leftOut + mod) % mod;
        h = (h * base + (unsigned char)s[i + len - 1]) % mod;

        int b = (int)(h % cap);
        for (int j = 0; j < (int)buckets[b].size(); j++) {
            int prev = buckets[b][j];
            if (sameSubstring(s, prev, i, len)) {
                return i;
            }
        }
        buckets[b].push_back(i);
    }
    return -1;
}

string longestDupSubstring(string s) {
    int n = (int)s.size();
    int low = 1;
    int high = n - 1;
    int bestStart = 0;
    int bestLen = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int start = findDuplicateOfLen(s, mid);
        if (start != -1) {
            bestStart = start;
            bestLen = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return s.substr(bestStart, bestLen);
}

int main() {
    cout << "Test 1 (banana): \"" << longestDupSubstring("banana") << "\"\n";
    cout << "Test 2 (abcd): \"" << longestDupSubstring("abcd") << "\"\n";
    cout << "Test 3 (mississippi): \"" << longestDupSubstring("mississippi") << "\"\n";
    return 0;
}
