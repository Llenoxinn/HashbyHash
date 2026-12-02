#include <iostream>
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

char findTheDifferenceHash(char s[], char t[]) {
    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;

    int n = strLen(s);
    int m = strLen(t);
    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }
    for (int i = 0; i < m; i++) {
        int idx = t[i] - 'a';
        freq[idx]--;
        if (freq[idx] < 0) return t[i];
    }
    return '\0';
}

char findTheDifferenceFastest(char s[], char t[]) {
    int n = strLen(s);
    char x = t[n];
    for (int i = 0; i < n; i++) {
        x = (char)(x ^ s[i] ^ t[i]);
    }
    return x;
}

int main() {
    char s1[] = "abcd", t1[] = "abcde";
    cout << "Test 1: " << findTheDifferenceHash(s1, t1)
         << " / " << findTheDifferenceFastest(s1, t1) << "\n";

    char s2[] = "", t2[] = "y";
    cout << "Test 2: " << findTheDifferenceHash(s2, t2)
         << " / " << findTheDifferenceFastest(s2, t2) << "\n";

    char s3[] = "a", t3[] = "aa";
    cout << "Test 3: " << findTheDifferenceHash(s3, t3)
         << " / " << findTheDifferenceFastest(s3, t3) << "\n";

    return 0;
}
