#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CharSlot {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap (general character set)
class CharFreqMap {
private:
    int cap;
    vector<vector<CharSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    CharFreqMap() {
        cap = 67;
        buckets.resize(cap);
    }

    int add(int key, int delta) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count += delta;
                return buckets[b][i].count;
            }
        }
        CharSlot s;
        s.key = key;
        s.count = delta;
        buckets[b].push_back(s);
        return s.count;
    }
};

// Solution 1: General HashMap (works for any ASCII / arbitrary character keys)
bool canConstructHash(string ransomNote, string magazine) {
    if (ransomNote.size() > magazine.size()) return false;

    CharFreqMap supply;
    for (int i = 0; i < (int)magazine.size(); i++) {
        supply.add((unsigned char)magazine[i], 1);
    }
    for (int i = 0; i < (int)ransomNote.size(); i++) {
        if (supply.add((unsigned char)ransomNote[i], -1) < 0) {
            return false;
        }
    }
    return true;
}

// Solution 2 (Fastest): Direct-address 26-slot array with early length check
bool canConstructFastest(string ransomNote, string magazine) {
    if (ransomNote.size() > magazine.size()) return false;

    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;

    for (int i = 0; i < (int)magazine.size(); i++) {
        freq[magazine[i] - 'a']++;
    }
    for (int i = 0; i < (int)ransomNote.size(); i++) {
        int idx = ransomNote[i] - 'a';
        freq[idx]--;
        if (freq[idx] < 0) return false;
    }
    return true;
}

int main() {
    cout << "Test 1 (a, b): "
         << (canConstructHash("a", "b") ? "true" : "false") << " / "
         << (canConstructFastest("a", "b") ? "true" : "false") << "\n";

    cout << "Test 2 (aa, ab): "
         << (canConstructHash("aa", "ab") ? "true" : "false") << " / "
         << (canConstructFastest("aa", "ab") ? "true" : "false") << "\n";

    cout << "Test 3 (aa, aab): "
         << (canConstructHash("aa", "aab") ? "true" : "false") << " / "
         << (canConstructFastest("aa", "aab") ? "true" : "false") << "\n";

    cout << "Test 4 (empty, abc): "
         << (canConstructHash("", "abc") ? "true" : "false") << " / "
         << (canConstructFastest("", "abc") ? "true" : "false") << "\n";

    return 0;
}
