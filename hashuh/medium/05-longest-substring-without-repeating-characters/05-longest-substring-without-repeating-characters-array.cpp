#include <iostream>
using namespace std;

// Pure raw-array direct-address last-seen table for full ASCII (0..255)
int lengthOfLongestSubstring(char s[]) {
    int lastSeen[256];
    for (int i = 0; i < 256; i++) lastSeen[i] = -1;

    int left = 0;
    int best = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        int ch = (unsigned char)s[right];
        if (lastSeen[ch] >= left) {
            left = lastSeen[ch] + 1;
        }
        lastSeen[ch] = right;
        int len = right - left + 1;
        if (len > best) best = len;
    }
    return best;
}

int main() {
    char s1[] = "abcabcbb";
    char s2[] = "bbbbb";
    char s3[] = "pwwkew";
    char s4[] = "abba";
    char s5[] = "";

    cout << "abcabcbb -> " << lengthOfLongestSubstring(s1) << "\n";
    cout << "bbbbb -> " << lengthOfLongestSubstring(s2) << "\n";
    cout << "pwwkew -> " << lengthOfLongestSubstring(s3) << "\n";
    cout << "abba -> " << lengthOfLongestSubstring(s4) << "\n";
    cout << "empty -> " << lengthOfLongestSubstring(s5) << "\n";
    return 0;
}
