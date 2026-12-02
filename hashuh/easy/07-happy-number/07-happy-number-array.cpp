#include <iostream>
#define MAX 257
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class SeenSet {
private:
    int keys[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    SeenSet() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool insert(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == key) return false;
            } else {
                keys[pos] = key;
                state[pos] = OCCUPIED;
                return true;
            }
        }
        return true;
    }
};

int sumOfSquares(int n) {
    int total = 0;
    while (n > 0) {
        int d = n % 10;
        total += d * d;
        n /= 10;
    }
    return total;
}

bool isHappy(int n) {
    SeenSet seen;
    while (n != 1) {
        if (!seen.insert(n)) return false;
        n = sumOfSquares(n);
    }
    return true;
}

int main() {
    cout << "isHappy(19): " << (isHappy(19) ? "true" : "false") << "\n";
    cout << "isHappy(2): " << (isHappy(2) ? "true" : "false") << "\n";
    cout << "isHappy(1): " << (isHappy(1) ? "true" : "false") << "\n";
    cout << "isHappy(7): " << (isHappy(7) ? "true" : "false") << "\n";
    return 0;
}
