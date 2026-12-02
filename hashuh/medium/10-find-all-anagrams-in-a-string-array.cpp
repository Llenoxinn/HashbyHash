#include <iostream>
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

int findAnagrams(char s[], char p[], int out[]) {
    int n = strLen(s);
    int m = strLen(p);
    if (n < m) return 0;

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

    int count = 0;
    for (int right = m; right < n; right++) {
        if (matches == 26) out[count++] = right - m;

        int inIdx = s[right] - 'a';
        sCount[inIdx]++;
        if (sCount[inIdx] == pCount[inIdx]) matches++;
        else if (sCount[inIdx] == pCount[inIdx] + 1) matches--;

        int outIdx = s[right - m] - 'a';
        sCount[outIdx]--;
        if (sCount[outIdx] == pCount[outIdx]) matches++;
        else if (sCount[outIdx] == pCount[outIdx] - 1) matches--;
    }

    if (matches == 26) out[count++] = n - m;
    return count;
}

int main() {
    int out[64];

    char s1[] = "cbaebabacd", p1[] = "abc";
    int k1 = findAnagrams(s1, p1, out);
    cout << "Test 1: [";
    for (int i = 0; i < k1; i++) cout << out[i] << (i + 1 < k1 ? ", " : "");
    cout << "]\n";

    char s2[] = "abab", p2[] = "ab";
    int k2 = findAnagrams(s2, p2, out);
    cout << "Test 2: [";
    for (int i = 0; i < k2; i++) cout << out[i] << (i + 1 < k2 ? ", " : "");
    cout << "]\n";

    return 0;
}
