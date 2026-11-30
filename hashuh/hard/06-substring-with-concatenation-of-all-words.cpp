#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct WordEntry {
    string key;
    int count;
};

// Custom Separate-Chaining String Frequency HashMap
class WordFreqMap {
private:
    int cap;
    vector<vector<WordEntry>> buckets;

    int hash(string& s) {
        long long h = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            h = (h * 131 + (unsigned char)s[i]) % cap;
        }
        return (int)h;
    }

public:
    WordFreqMap() {
        cap = 509;
        buckets.resize(cap);
    }

    void clear() {
        for (int i = 0; i < cap; i++) {
            buckets[i].clear();
        }
    }

    int get(string& key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].count;
        }
        return 0;
    }

    int add(string& key, int delta) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count += delta;
                return buckets[b][i].count;
            }
        }
        WordEntry e;
        e.key = key;
        e.count = delta;
        buckets[b].push_back(e);
        return e.count;
    }
};

vector<int> findSubstring(string s, vector<string>& words) {
    vector<int> result;
    int n = (int)s.size();
    int wordCount = (int)words.size();
    if (wordCount == 0) return result;
    int wordLen = (int)words[0].size();
    if (wordLen == 0 || n < wordCount * wordLen) return result;

    WordFreqMap need;
    for (int i = 0; i < wordCount; i++) {
        need.add(words[i], 1);
    }

    WordFreqMap window;
    for (int offset = 0; offset < wordLen; offset++) {
        window.clear();
        int left = offset;
        int matchedWords = 0;

        for (int right = offset; right + wordLen <= n; right += wordLen) {
            string chunk = s.substr(right, wordLen);
            int targetCount = need.get(chunk);

            if (targetCount == 0) {
                window.clear();
                matchedWords = 0;
                left = right + wordLen;
            } else {
                int curCount = window.add(chunk, 1);
                matchedWords++;

                while (curCount > targetCount) {
                    string leftChunk = s.substr(left, wordLen);
                    window.add(leftChunk, -1);
                    matchedWords--;
                    left += wordLen;
                    curCount = window.get(chunk);
                }

                if (matchedWords == wordCount) {
                    result.push_back(left);
                }
            }
        }
    }
    return result;
}

void printVec(vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i];
        if (i + 1 < (int)v.size()) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    vector<string> w1 = {"foo", "bar"};
    vector<int> r1 = findSubstring("barfoothefoobarman", w1);
    cout << "Test 1: ";
    printVec(r1);

    vector<string> w2 = {"word", "good", "best", "word"};
    vector<int> r2 = findSubstring("wordgoodgoodgoodbestword", w2);
    cout << "Test 2: ";
    printVec(r2);

    vector<string> w3 = {"bar", "foo", "the"};
    vector<int> r3 = findSubstring("barfoofoobarthefoobarman", w3);
    cout << "Test 3: ";
    printVec(r3);

    vector<string> w4 = {"foo", "bar"};
    vector<int> r4 = findSubstring("xbarfoo", w4);
    cout << "Test 4 (offset=1): ";
    printVec(r4);

    return 0;
}
