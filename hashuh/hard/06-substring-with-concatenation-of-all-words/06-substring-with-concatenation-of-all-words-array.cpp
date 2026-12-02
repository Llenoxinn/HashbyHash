#include <iostream>
#define MAX 509
#define WORD_MAX 32
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

bool strEqual(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void strCopy(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void sliceWord(char s[], int start, int len, char out[]) {
    for (int i = 0; i < len; i++) {
        out[i] = s[start + i];
    }
    out[len] = '\0';
}

// Pure raw-array Linear Probing Word Frequency HashMap
class WordFreqMap {
private:
    char keys[MAX][WORD_MAX];
    int counts[MAX];
    int state[MAX];

    int hash(char s[]) {
        long long h = 0;
        for (int i = 0; s[i] != '\0'; i++) {
            h = (h * 131 + (unsigned char)s[i]) % MAX;
        }
        return (int)h;
    }

public:
    WordFreqMap() {
        clear();
    }

    void clear() {
        for (int i = 0; i < MAX; i++) {
            state[i] = EMPTY;
            counts[i] = 0;
            keys[i][0] = '\0';
        }
    }

    int get(char key[]) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return 0;
            if (state[pos] == OCCUPIED && strEqual(keys[pos], key)) {
                return counts[pos];
            }
        }
        return 0;
    }

    int add(char key[], int delta) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (strEqual(keys[pos], key)) {
                    counts[pos] += delta;
                    return counts[pos];
                }
            } else {
                strCopy(keys[pos], key);
                counts[pos] = delta;
                state[pos] = OCCUPIED;
                return counts[pos];
            }
        }
        return 0;
    }
};

int findSubstring(char s[], char words[][WORD_MAX], int wordCount, int out[]) {
    int n = strLen(s);
    if (wordCount == 0) return 0;
    int wordLen = strLen(words[0]);
    if (wordLen == 0 || n < wordCount * wordLen) return 0;

    WordFreqMap need;
    for (int i = 0; i < wordCount; i++) {
        need.add(words[i], 1);
    }

    WordFreqMap window;
    char chunk[WORD_MAX];
    char leftChunk[WORD_MAX];
    int outLen = 0;

    for (int offset = 0; offset < wordLen; offset++) {
        window.clear();
        int left = offset;
        int matchedWords = 0;

        for (int right = offset; right + wordLen <= n; right += wordLen) {
            sliceWord(s, right, wordLen, chunk);
            int targetCount = need.get(chunk);

            if (targetCount == 0) {
                window.clear();
                matchedWords = 0;
                left = right + wordLen;
            } else {
                int curCount = window.add(chunk, 1);
                matchedWords++;

                while (curCount > targetCount) {
                    sliceWord(s, left, wordLen, leftChunk);
                    window.add(leftChunk, -1);
                    matchedWords--;
                    left += wordLen;
                    curCount = window.get(chunk);
                }

                if (matchedWords == wordCount) {
                    out[outLen] = left;
                    outLen++;
                }
            }
        }
    }
    return outLen;
}

void printArr(int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    int out[100];

    char s1[] = "barfoothefoobarman";
    char w1[2][WORD_MAX] = {"foo", "bar"};
    int len1 = findSubstring(s1, w1, 2, out);
    cout << "Test 1: ";
    printArr(out, len1);

    char s2[] = "wordgoodgoodgoodbestword";
    char w2[4][WORD_MAX] = {"word", "good", "best", "word"};
    int len2 = findSubstring(s2, w2, 4, out);
    cout << "Test 2: ";
    printArr(out, len2);

    char s3[] = "barfoofoobarthefoobarman";
    char w3[3][WORD_MAX] = {"bar", "foo", "the"};
    int len3 = findSubstring(s3, w3, 3, out);
    cout << "Test 3: ";
    printArr(out, len3);

    char s4[] = "xbarfoo";
    char w4[2][WORD_MAX] = {"foo", "bar"};
    int len4 = findSubstring(s4, w4, 2, out);
    cout << "Test 4 (offset=1): ";
    printArr(out, len4);

    return 0;
}
