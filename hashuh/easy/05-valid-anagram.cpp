#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CharEntry {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap (handles any character set / ASCII)
class CharFreqMap {
private:
    int cap;
    vector<vector<CharEntry>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    CharFreqMap() {
        cap = 67;
        buckets.resize(cap);
    }

    int add(int key, int delta) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i].count += delta;
                return buckets[idx][i].count;
            }
        }
        CharEntry e;
        e.key = key;
        e.count = delta;
        buckets[idx].push_back(e);
        return e.count;
    }
};

bool isAnagram(string s, string t) {
    if (s.size() != t.size()) return false;

    CharFreqMap freq;
    for (int i = 0; i < (int)s.size(); i++) {
        freq.add((unsigned char)s[i], 1);
    }
    for (int i = 0; i < (int)t.size(); i++) {
        int remaining = freq.add((unsigned char)t[i], -1);
        if (remaining < 0) return false;
    }
    return true;
}

int main() {
    cout << "anagram vs nagaram: " << (isAnagram("anagram", "nagaram") ? "true" : "false") << "\n";
    cout << "rat vs car: " << (isAnagram("rat", "car") ? "true" : "false") << "\n";
    cout << "aacc vs ccac: " << (isAnagram("aacc", "ccac") ? "true" : "false") << "\n";
    cout << "empty vs empty: " << (isAnagram("", "") ? "true" : "false") << "\n";
    return 0;
}
