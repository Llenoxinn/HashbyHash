#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct WordIntEntry {
    string key;
    int val;
};

// Custom Separate-Chaining HashMap (string -> int)
class WordIntMap {
private:
    int cap;
    vector<vector<WordIntEntry>> buckets;

    int hash(string key) {
        long long h = 0;
        for (int i = 0; i < (int)key.size(); i++) {
            h = (h * 131 + (unsigned char)key[i]) % cap;
        }
        return (int)h;
    }

public:
    WordIntMap() {
        cap = 503;
        buckets.resize(cap);
    }

    int get(string key, int defaultVal) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].val;
        }
        return defaultVal;
    }

    void put(string key, int val) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].val = val;
                return;
            }
        }
        WordIntEntry e;
        e.key = key;
        e.val = val;
        buckets[b].push_back(e);
    }
};

// Solution 1: Two-way Bijective HashMaps (char -> word & word -> char)
bool wordPatternHash(string pattern, string s) {
    vector<string> words;
    string cur = "";
    for (int i = 0; i <= (int)s.size(); i++) {
        if (i == (int)s.size() || s[i] == ' ') {
            if (!cur.empty()) {
                words.push_back(cur);
                cur = "";
            }
        } else {
            cur += s[i];
        }
    }

    if (words.size() != pattern.size()) return false;

    string charToWord[26];
    bool hasChar[26];
    for (int i = 0; i < 26; i++) hasChar[i] = false;

    WordIntMap wordToChar;
    for (int i = 0; i < (int)pattern.size(); i++) {
        int c = pattern[i] - 'a';
        string w = words[i];
        int mappedChar = wordToChar.get(w, -1);

        if (hasChar[c]) {
            if (charToWord[c] != w) return false;
        } else {
            if (mappedChar != -1) return false;
            hasChar[c] = true;
            charToWord[c] = w;
            wordToChar.put(w, c);
        }
    }
    return true;
}

// Solution 2 (Fastest): Inline streaming + last-seen position index (i + 1)
bool wordPatternFastest(string pattern, string s) {
    int lastChar[26];
    for (int i = 0; i < 26; i++) lastChar[i] = 0;

    WordIntMap lastWord;
    int idx = 0;
    int n = (int)s.size();
    int pLen = (int)pattern.size();

    for (int pIdx = 0; pIdx < pLen; pIdx++) {
        if (idx >= n) return false;
        int start = idx;
        while (idx < n && s[idx] != ' ') idx++;
        string w = s.substr(start, idx - start);
        if (idx < n && s[idx] == ' ') idx++;

        int c = pattern[pIdx] - 'a';
        int prevC = lastChar[c];
        int prevW = lastWord.get(w, 0);
        if (prevC != prevW) return false;

        lastChar[c] = pIdx + 1;
        lastWord.put(w, pIdx + 1);
    }

    return idx == n;
}

int main() {
    cout << "Test 1: " << (wordPatternHash("abba", "dog cat cat dog") ? "true" : "false")
         << " / " << (wordPatternFastest("abba", "dog cat cat dog") ? "true" : "false") << "\n";

    cout << "Test 2: " << (wordPatternHash("abba", "dog cat cat fish") ? "true" : "false")
         << " / " << (wordPatternFastest("abba", "dog cat cat fish") ? "true" : "false") << "\n";

    cout << "Test 3: " << (wordPatternHash("abba", "dog dog dog dog") ? "true" : "false")
         << " / " << (wordPatternFastest("abba", "dog dog dog dog") ? "true" : "false") << "\n";

    cout << "Test 4: " << (wordPatternHash("aaa", "aa aa aa aa") ? "true" : "false")
         << " / " << (wordPatternFastest("aaa", "aa aa aa aa") ? "true" : "false") << "\n";

    return 0;
}
