#include <iostream>
#define MAX 17
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

class RomanMap {
private:
    char keys[MAX];
    int vals[MAX];
    int state[MAX];

    int hash(char key) {
        return ((int)(unsigned char)key) % MAX;
    }

    void put(char key, int val) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                keys[pos] = key;
                vals[pos] = val;
                state[pos] = OCCUPIED;
                return;
            }
        }
    }

public:
    RomanMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = '\0';
            vals[i] = 0;
            state[i] = EMPTY;
        }
        put('I', 1);
        put('V', 5);
        put('X', 10);
        put('L', 50);
        put('C', 100);
        put('D', 500);
        put('M', 1000);
    }

    int get(char key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return 0;
            if (state[pos] == OCCUPIED && keys[pos] == key) return vals[pos];
        }
        return 0;
    }
};

int romanToIntHash(char s[]) {
    RomanMap table;
    int n = strLen(s);
    int total = 0;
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

int romanToIntFastest(char s[]) {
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
    for (int i = strLen(s) - 1; i >= 0; i--) {
        int cur = table[s[i] - 'A'];
        if (cur < prev) total -= cur;
        else total += cur;
        prev = cur;
    }
    return total;
}

int main() {
    char t1[] = "III";
    cout << "III: " << romanToIntHash(t1) << " / " << romanToIntFastest(t1) << "\n";

    char t2[] = "LVIII";
    cout << "LVIII: " << romanToIntHash(t2) << " / " << romanToIntFastest(t2) << "\n";

    char t3[] = "MCMXCIV";
    cout << "MCMXCIV: " << romanToIntHash(t3) << " / " << romanToIntFastest(t3) << "\n";

    return 0;
}
