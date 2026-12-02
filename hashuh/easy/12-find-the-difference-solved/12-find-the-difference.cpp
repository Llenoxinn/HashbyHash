#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CharEntry {
    int key;
    int count;
};

// Custom Separate-Chaining Frequency HashMap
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
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].count += delta;
                return buckets[b][i].count;
            }
        }
        CharEntry e;
        e.key = key;
        e.count = delta;
        buckets[b].push_back(e);
        return e.count;
    }
};

// Solution 1: Hashing (Frequency HashMap) - O(n) time, O(k) space
char findTheDifferenceHash(string s, string t) {
    CharFreqMap counts;
    for (int i = 0; i < (int)s.size(); i++) {
        counts.add((unsigned char)s[i], 1);
    }
    for (int i = 0; i < (int)t.size(); i++) {
        if (counts.add((unsigned char)t[i], -1) < 0) {
            return t[i];
        }
    }
    return '\0';
}

// Solution 2 (Fastest): Bitwise XOR - O(n) time, O(1) space
char findTheDifferenceFastest(string s, string t) {
    int n = (int)s.size();
    char x = t[n];
    for (int i = 0; i < n; i++) {
        x = (char)(x ^ s[i] ^ t[i]);
    }
    return x;
}

int main() {
    cout << "Test 1: " << findTheDifferenceHash("abcd", "abcde")
         << " / " << findTheDifferenceFastest("abcd", "abcde") << "\n";

    cout << "Test 2: " << findTheDifferenceHash("", "y")
         << " / " << findTheDifferenceFastest("", "y") << "\n";

    cout << "Test 3: " << findTheDifferenceHash("a", "aa")
         << " / " << findTheDifferenceFastest("a", "aa") << "\n";

    return 0;
}
