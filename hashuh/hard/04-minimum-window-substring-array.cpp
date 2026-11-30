#include <iostream>
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Pure raw-array two-frequency-table sliding window for full ASCII (0..255)
void minWindow(char s[], char t[], char out[]) {
    int n = strLen(s);
    int m = strLen(t);
    out[0] = '\0';
    if (m == 0 || n < m) return;

    int need[256];
    int window[256];
    for (int i = 0; i < 256; i++) {
        need[i] = 0;
        window[i] = 0;
    }

    int required = 0;
    for (int i = 0; i < m; i++) {
        int ch = (unsigned char)t[i];
        if (need[ch] == 0) required++;
        need[ch]++;
    }

    int formed = 0;
    int left = 0;
    int bestLen = n + 1;
    int bestStart = 0;

    for (int right = 0; right < n; right++) {
        int ch = (unsigned char)s[right];
        window[ch]++;
        if (need[ch] > 0 && window[ch] == need[ch]) {
            formed++;
        }

        while (formed == required) {
            int curLen = right - left + 1;
            if (curLen < bestLen) {
                bestLen = curLen;
                bestStart = left;
            }
            int outCh = (unsigned char)s[left];
            if (need[outCh] > 0 && window[outCh] == need[outCh]) {
                formed--;
            }
            window[outCh]--;
            left++;
        }
    }

    if (bestLen > n) return;
    for (int i = 0; i < bestLen; i++) {
        out[i] = s[bestStart + i];
    }
    out[bestLen] = '\0';
}

int main() {
    char out[256];

    char s1[] = "ADOBECODEBANC";
    char t1[] = "ABC";
    minWindow(s1, t1, out);
    cout << "Test 1: \"" << out << "\"\n";

    char s2[] = "a";
    char t2[] = "a";
    minWindow(s2, t2, out);
    cout << "Test 2: \"" << out << "\"\n";

    char s3[] = "a";
    char t3[] = "aa";
    minWindow(s3, t3, out);
    cout << "Test 3: \"" << out << "\"\n";

    char s4[] = "AAABBC";
    char t4[] = "AABC";
    minWindow(s4, t4, out);
    cout << "Test 4: \"" << out << "\"\n";

    return 0;
}
