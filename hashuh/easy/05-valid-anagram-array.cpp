#include <iostream>
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Pure raw-array direct-address frequency table (perfect hash: ch - 'a')
bool isAnagram(char s[], char t[]) {
    int n = strLen(s);
    int m = strLen(t);
    if (n != m) return false;

    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;

    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
        freq[t[i] - 'a']--;
    }

    for (int i = 0; i < 26; i++) {
        if (freq[i] != 0) return false;
    }
    return true;
}

int main() {
    char s1[] = "anagram";
    char t1[] = "nagaram";
    char s2[] = "rat";
    char t2[] = "car";
    char s3[] = "aacc";
    char t3[] = "ccac";

    cout << "anagram vs nagaram: " << (isAnagram(s1, t1) ? "true" : "false") << "\n";
    cout << "rat vs car: " << (isAnagram(s2, t2) ? "true" : "false") << "\n";
    cout << "aacc vs ccac: " << (isAnagram(s3, t3) ? "true" : "false") << "\n";
    return 0;
}
