#include <iostream>
#define MAX 503
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

int absVal(int x) {
    return (x < 0) ? -x : x;
}

int gcdInt(int a, int b) {
    a = absVal(a);
    b = absVal(b);
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return (a == 0) ? 1 : a;
}

class SlopeMap {
private:
    int dyKey[MAX];
    int dxKey[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int dy, int dx) {
        long long h = (long long)dy * 1000003LL + (long long)dx;
        return (int)(((h % MAX) + MAX) % MAX);
    }

public:
    SlopeMap() {
        reset();
    }

    void reset() {
        for (int i = 0; i < MAX; i++) {
            dyKey[i] = 0;
            dxKey[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    int increment(int dy, int dx) {
        int idx = hash(dy, dx);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                dyKey[pos] = dy;
                dxKey[pos] = dx;
                counts[pos] = 1;
                state[pos] = OCCUPIED;
                return 1;
            }
            if (state[pos] == OCCUPIED && dyKey[pos] == dy && dxKey[pos] == dx) {
                counts[pos]++;
                return counts[pos];
            }
        }
        return 0;
    }
};

int maxPoints(int px[], int py[], int n) {
    if (n <= 2) return n;

    int best = 2;
    SlopeMap slopes;
    for (int i = 0; i < n; i++) {
        if (n - i <= best) break;
        slopes.reset();
        int localMax = 0;

        for (int j = i + 1; j < n; j++) {
            int dx = px[j] - px[i];
            int dy = py[j] - py[i];

            if (dx == 0) {
                dy = 1;
            } else if (dy == 0) {
                dx = 1;
            } else {
                if (dx < 0) {
                    dx = -dx;
                    dy = -dy;
                }
                int g = gcdInt(dy, dx);
                dy /= g;
                dx /= g;
            }

            int cnt = slopes.increment(dy, dx);
            if (cnt > localMax) localMax = cnt;
        }

        if (localMax + 1 > best) best = localMax + 1;
    }
    return best;
}

int main() {
    int x1[] = {1, 2, 3}, y1[] = {1, 2, 3};
    cout << "Test 1: " << maxPoints(x1, y1, 3) << "\n";

    int x2[] = {1, 3, 5, 4, 2, 1}, y2[] = {1, 2, 3, 1, 3, 4};
    cout << "Test 2: " << maxPoints(x2, y2, 6) << "\n";

    int x3[] = {0, 94911151, 94911152}, y3[] = {0, 94911150, 94911151};
    cout << "Test 3: " << maxPoints(x3, y3, 3) << "\n";

    return 0;
}
