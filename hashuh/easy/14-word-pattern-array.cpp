#include <iostream>
#define MAX 503
#define MAX_WORD 64
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

bool sameWord(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

void copyWord(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0' && i < MAX_WORD - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

class WordIntMap {
private:
    char keys[MAX][MAX_WORD];
    int vals[MAX];
    int state[MAX];

    int hash(char w[]) {
        long long h = 0;
        for (int i = 0; w[i] != '\0'; i++) {
            h = (h * 131 + (unsigned char)w[i]) % MAX;
        }
        return (int)h;
    }

public:
    WordIntMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i][0] = '\0';
            vals[i] = 0;
            state[i] = EMPTY;
        }
    }

    int get(char w[], int defaultVal) {
        int idx = hash(w);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return defaultVal;
            if (state[pos] == OCCUPIED && sameWord(keys[pos], w)) return vals[pos];
        }
        return defaultVal;
    }

    void put(char w[], int val) {
        int idx = hash(w);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY || (state[pos] == OCCUPIED && sameWord(keys[pos], w))) {
                copyWord(keys[pos], w);
                vals[pos] = val;
                state[pos] = OCCUPIED;
                return;
            }
        }
    }
};

bool wordPatternHash(char pattern[], char s[]) {
    char charToWord[26][MAX_WORD];
    bool hasChar[26];
    for (int i = 0; i < 26; i++) {
        hasChar[i] = false;
        charToWord[i][0] = '\0';
    }

    WordIntMap wordToChar;
    int pLen = strLen(pattern);
    int sLen = strLen(s);
    int idx = 0;

    for (int pIdx = 0; pIdx < pLen; pIdx++) {
        if (idx >= sLen) return false;
        char w[MAX_WORD];
        int wLen = 0;
        while (idx < sLen && s[idx] != ' ') {
            w[wLen++] = s[idx++];
        }
        w[wLen] = '\0';
        if (idx < sLen && s[idx] == ' ') idx++;

        int c = pattern[pIdx] - 'a';
        int mappedChar = wordToChar.get(w, -1);
        if (hasChar[c]) {
            if (!sameWord(charToWord[c], w)) return false;
        } else {
            if (mappedChar != -1) return false;
            hasChar[c] = true;
            copyWord(charToWord[c], w);
            wordToChar.put(w, c);
        }
    }
    return idx == sLen;
}

bool wordPatternFastest(char pattern[], char s[]) {
    int lastChar[26];
    for (int i = 0; i < 26; i++) lastChar[i] = 0;

    WordIntMap lastWord;
    int pLen = strLen(pattern);
    int sLen = strLen(s);
    int idx = 0;

    for (int pIdx = 0; pIdx < pLen; pIdx++) {
        if (idx >= sLen) return false;
        char w[MAX_WORD];
        int wLen = 0;
        while (idx < sLen && s[idx] != ' ') {
            w[wLen++] = s[idx++];
        }
        w[wLen] = '\0';
        if (idx < sLen && s[idx] == ' ') idx++;

        int c = pattern[pIdx] - 'a';
        if (lastChar[c] != lastWord.get(w, 0)) return false;
        lastChar[c] = pIdx + 1;
        lastWord.put(w, pIdx + 1);
    }
    return idx == sLen;
}

int main() {
    char p1[] = "abba", s1[] = "dog cat cat dog";
    cout << "Test 1: " << (wordPatternHash(p1, s1) ? "true" : "false")
         << " / " << (wordPatternFastest(p1, s1) ? "true" : "false") << "\n";

    char p2[] = "abba", s2[] = "dog cat cat fish";
    cout << "Test 2: " << (wordPatternHash(p2, s2) ? "true" : "false")
         << " / " << (wordPatternFastest(p2, s2) ? "true" : "false") << "\n";

    char p3[] = "abba", s3[] = "dog dog dog dog";
    cout << "Test 3: " << (wordPatternHash(p3, s3) ? "true" : "false")
         << " / " << (wordPatternFastest(p3, s3) ? "true" : "false") << "\n";

    return 0;
}
