#include <iostream>
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

bool checkInclusion(char s1[], char s2[]) {
    int m = strLen(s1);
    int n = strLen(s2);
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
    char a1[] = "ab", a2[] = "eidbaooo";
    cout << "Test 1: " << (checkInclusion(a1, a2) ? "true" : "false") << "\n";

    char b1[] = "ab", b2[] = "eidboaoo";
    cout << "Test 2: " << (checkInclusion(b1, b2) ? "true" : "false") << "\n";

    char c1[] = "adc", c2[] = "dcda";
    cout << "Test 3: " << (checkInclusion(c1, c2) ? "true" : "false") << "\n";

    return 0;
}
