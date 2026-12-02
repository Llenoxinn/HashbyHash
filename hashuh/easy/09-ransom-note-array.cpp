#include <iostream>
#define MAX 67
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

class CharFreqMap {
private:
    int keys[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    CharFreqMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    int add(int key, int delta) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                counts[pos] = delta;
                state[pos] = OCCUPIED;
                return counts[pos];
            }
            if (state[pos] == OCCUPIED && keys[pos] == key) {
                counts[pos] += delta;
                return counts[pos];
            }
        }
        return -1;
    }
};

bool canConstructHash(char ransomNote[], char magazine[]) {
    int n = strLen(ransomNote);
    int m = strLen(magazine);
    if (n > m) return false;

    CharFreqMap supply;
    for (int i = 0; i < m; i++) {
        supply.add((unsigned char)magazine[i], 1);
    }
    for (int i = 0; i < n; i++) {
        if (supply.add((unsigned char)ransomNote[i], -1) < 0) return false;
    }
    return true;
}

bool canConstructFastest(char ransomNote[], char magazine[]) {
    int n = strLen(ransomNote);
    int m = strLen(magazine);
    if (n > m) return false;

    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;

    for (int i = 0; i < m; i++) {
        freq[magazine[i] - 'a']++;
    }
    for (int i = 0; i < n; i++) {
        int idx = ransomNote[i] - 'a';
        freq[idx]--;
        if (freq[idx] < 0) return false;
    }
    return true;
}

int main() {
    char r1[] = "a", m1[] = "b";
    cout << "Test 1: " << (canConstructHash(r1, m1) ? "true" : "false")
         << " / " << (canConstructFastest(r1, m1) ? "true" : "false") << "\n";

    char r2[] = "aa", m2[] = "ab";
    cout << "Test 2: " << (canConstructHash(r2, m2) ? "true" : "false")
         << " / " << (canConstructFastest(r2, m2) ? "true" : "false") << "\n";

    char r3[] = "aa", m3[] = "aab";
    cout << "Test 3: " << (canConstructHash(r3, m3) ? "true" : "false")
         << " / " << (canConstructFastest(r3, m3) ? "true" : "false") << "\n";

    return 0;
}
