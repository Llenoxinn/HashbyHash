#include <iostream>
#define MAX_HASH 1009
#define MAX_STR 256
using namespace std;

int strLength(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

bool sameSubstring(char s[], int a, int b, int len) {
    for (int k = 0; k < len; k++) {
        if (s[a + k] != s[b + k]) return false;
    }
    return true;
}

int findDuplicateOfLen(char s[], int n, int len) {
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

    int bucketHead[MAX_HASH];
    int nextStart[MAX_STR];
    for (int i = 0; i < MAX_HASH; i++) bucketHead[i] = -1;
    for (int i = 0; i < n; i++) nextStart[i] = -1;

    int firstBucket = (int)(h % MAX_HASH);
    bucketHead[firstBucket] = 0;

    for (int i = 1; i + len <= n; i++) {
        long long leftOut = ((unsigned char)s[i - 1] * power) % mod;
        h = (h - leftOut + mod) % mod;
        h = (h * base + (unsigned char)s[i + len - 1]) % mod;

        int b = (int)(h % MAX_HASH);
        int prev = bucketHead[b];
        while (prev != -1) {
            if (sameSubstring(s, prev, i, len)) {
                return i;
            }
            prev = nextStart[prev];
        }
        nextStart[i] = bucketHead[b];
        bucketHead[b] = i;
    }
    return -1;
}

void longestDupSubstring(char s[]) {
    int n = strLength(s);
    int low = 1;
    int high = n - 1;
    int bestStart = 0;
    int bestLen = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int start = findDuplicateOfLen(s, n, mid);
        if (start != -1) {
            bestStart = start;
            bestLen = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    cout << "\"";
    for (int k = 0; k < bestLen; k++) {
        cout << s[bestStart + k];
    }
    cout << "\"";
}

int main() {
    char t1[] = "banana";
    cout << "Test 1 (banana): ";
    longestDupSubstring(t1);
    cout << "\n";

    char t2[] = "abcd";
    cout << "Test 2 (abcd): ";
    longestDupSubstring(t2);
    cout << "\n";

    char t3[] = "mississippi";
    cout << "Test 3 (mississippi): ";
    longestDupSubstring(t3);
    cout << "\n";

    return 0;
}
