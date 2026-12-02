#include <iostream>
#define MAX_KEYS 257
#define MAX_HIST 64
#define MAX_STR 32
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

bool sameStr(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

void copyStr(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0' && i < MAX_STR - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

class TimeMap {
private:
    char keys[MAX_KEYS][MAX_STR];
    int state[MAX_KEYS];
    int tsHist[MAX_KEYS][MAX_HIST];
    char valHist[MAX_KEYS][MAX_HIST][MAX_STR];
    int histLen[MAX_KEYS];

    int hash(char key[]) {
        long long h = 0;
        for (int i = 0; key[i] != '\0'; i++) {
            h = (h * 131 + (unsigned char)key[i]) % MAX_KEYS;
        }
        return (int)h;
    }

    int findSlot(char key[], bool create) {
        int idx = hash(key);
        for (int step = 0; step < MAX_KEYS; step++) {
            int pos = (idx + step) % MAX_KEYS;
            if (state[pos] == OCCUPIED && sameStr(keys[pos], key)) return pos;
            if (state[pos] == EMPTY) {
                if (!create) return -1;
                copyStr(keys[pos], key);
                state[pos] = OCCUPIED;
                histLen[pos] = 0;
                return pos;
            }
        }
        return -1;
    }

public:
    TimeMap() {
        for (int i = 0; i < MAX_KEYS; i++) {
            keys[i][0] = '\0';
            state[i] = EMPTY;
            histLen[i] = 0;
        }
    }

    void set(char key[], char value[], int timestamp) {
        int slot = findSlot(key, true);
        if (slot == -1 || histLen[slot] >= MAX_HIST) return;
        int idx = histLen[slot]++;
        tsHist[slot][idx] = timestamp;
        copyStr(valHist[slot][idx], value);
    }

    void get(char key[], int timestamp, char out[]) {
        out[0] = '\0';
        int slot = findSlot(key, false);
        if (slot == -1 || histLen[slot] == 0) return;

        int n = histLen[slot];
        if (timestamp < tsHist[slot][0]) return;
        if (timestamp >= tsHist[slot][n - 1]) {
            copyStr(out, valHist[slot][n - 1]);
            return;
        }

        int lo = 0;
        int hi = n - 1;
        int ans = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (tsHist[slot][mid] <= timestamp) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        if (ans != -1) copyStr(out, valHist[slot][ans]);
    }
};

int main() {
    TimeMap tm;
    char out[MAX_STR];

    char kFoo[] = "foo";
    char vBar[] = "bar";
    char vBar2[] = "bar2";
    char vBar3[] = "bar3";

    tm.set(kFoo, vBar, 1);
    tm.get(kFoo, 1, out); cout << "get(foo, 1): " << out << "\n";
    tm.get(kFoo, 3, out); cout << "get(foo, 3): " << out << "\n";

    tm.set(kFoo, vBar2, 4);
    tm.get(kFoo, 4, out); cout << "get(foo, 4): " << out << "\n";
    tm.get(kFoo, 5, out); cout << "get(foo, 5): " << out << "\n";
    tm.get(kFoo, 0, out); cout << "get(foo, 0): \"" << out << "\"\n";

    tm.set(kFoo, vBar3, 10);
    tm.get(kFoo, 6, out); cout << "get(foo, 6): " << out << "\n";

    return 0;
}
