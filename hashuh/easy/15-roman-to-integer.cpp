#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct RomanEntry {
    char key;
    int val;
};

// Custom Separate-Chaining HashMap for Roman symbols
class RomanMap {
private:
    int cap;
    vector<vector<RomanEntry>> buckets;

    int hash(char key) {
        return ((int)(unsigned char)key) % cap;
    }

public:
    RomanMap() {
        cap = 17;
        buckets.resize(cap);
        put('I', 1);
        put('V', 5);
        put('X', 10);
        put('L', 50);
        put('C', 100);
        put('D', 500);
        put('M', 1000);
    }

    void put(char key, int val) {
        int b = hash(key);
        RomanEntry e;
        e.key = key;
        e.val = val;
        buckets[b].push_back(e);
    }

    int get(char key) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) return buckets[b][i].val;
        }
        return 0;
    }
};

// Solution 1: Hashing (Custom RomanMap lookup, left-to-right lookahead)
int romanToIntHash(string s) {
    RomanMap table;
    int total = 0;
    int n = (int)s.size();
    for (int i = 0; i < n; i++) {
        int cur = table.get(s[i]);
        if (i + 1 < n && cur < table.get(s[i + 1])) {
            total -= cur;
        } else {
            total += cur;
        }
    }
    return total;
}

// Solution 2 (Fastest): Direct-address table[26] + Right-to-Left scan
int romanToIntFastest(string s) {
    int table[26];
    for (int i = 0; i < 26; i++) table[i] = 0;
    table['I' - 'A'] = 1;
    table['V' - 'A'] = 5;
    table['X' - 'A'] = 10;
    table['L' - 'A'] = 50;
    table['C' - 'A'] = 100;
    table['D' - 'A'] = 500;
    table['M' - 'A'] = 1000;

    int total = 0;
    int prev = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        int cur = table[s[i] - 'A'];
        if (cur < prev) {
            total -= cur;
        } else {
            total += cur;
        }
        prev = cur;
    }
    return total;
}

int main() {
    cout << "III: " << romanToIntHash("III") << " / " << romanToIntFastest("III") << "\n";
    cout << "LVIII: " << romanToIntHash("LVIII") << " / " << romanToIntFastest("LVIII") << "\n";
    cout << "MCMXCIV: " << romanToIntHash("MCMXCIV") << " / " << romanToIntFastest("MCMXCIV") << "\n";
    return 0;
}
