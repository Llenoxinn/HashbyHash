#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct SeenSlot {
    int key;
    int idx;
};

// Custom Separate-Chaining HashMap storing char -> last seen index
class LastSeenMap {
private:
    int cap;
    vector<vector<SeenSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    LastSeenMap() {
        cap = 67;
        buckets.resize(cap);
    }

    int get(int key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].idx;
        }
        return -1;
    }

    void put(int key, int idx) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                buckets[b][i].idx = idx;
                return;
            }
        }
        SeenSlot s;
        s.key = key;
        s.idx = idx;
        buckets[b].push_back(s);
    }
};

int lengthOfLongestSubstring(string s) {
    LastSeenMap lastSeen;
    int left = 0;
    int best = 0;

    for (int right = 0; right < (int)s.size(); right++) {
        int ch = (unsigned char)s[right];
        int prev = lastSeen.get(ch);
        if (prev >= left) {
            left = prev + 1;
        }
        lastSeen.put(ch, right);
        int len = right - left + 1;
        if (len > best) best = len;
    }
    return best;
}

int main() {
    cout << "abcabcbb -> " << lengthOfLongestSubstring("abcabcbb") << "\n";
    cout << "bbbbb -> " << lengthOfLongestSubstring("bbbbb") << "\n";
    cout << "pwwkew -> " << lengthOfLongestSubstring("pwwkew") << "\n";
    cout << "abba -> " << lengthOfLongestSubstring("abba") << "\n";
    cout << "empty -> " << lengthOfLongestSubstring("") << "\n";
    return 0;
}
