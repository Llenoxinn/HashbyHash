#include <iostream>
#define MAX_DIM 64
#define MAX_MAP 503
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class PrefixFreqMap {
private:
    int keys[MAX_MAP];
    int counts[MAX_MAP];
    int state[MAX_MAP];

    int hash(int key) {
        return ((key % MAX_MAP) + MAX_MAP) % MAX_MAP;
    }

public:
    PrefixFreqMap() {
        reset();
    }

    void reset() {
        for (int i = 0; i < MAX_MAP; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    int get(int sum) {
        int idx = hash(sum);
        for (int step = 0; step < MAX_MAP; step++) {
            int pos = (idx + step) % MAX_MAP;
            if (state[pos] == EMPTY) return 0;
            if (state[pos] == OCCUPIED && keys[pos] == sum) return counts[pos];
        }
        return 0;
    }

    void increment(int sum) {
        int idx = hash(sum);
        for (int step = 0; step < MAX_MAP; step++) {
            int pos = (idx + step) % MAX_MAP;
            if (state[pos] == EMPTY) {
                keys[pos] = sum;
                counts[pos] = 1;
                state[pos] = OCCUPIED;
                return;
            }
            if (state[pos] == OCCUPIED && keys[pos] == sum) {
                counts[pos]++;
                return;
            }
        }
    }
};

int numSubmatrixSumTarget(int mat[][MAX_DIM], int rows, int cols, int target) {
    int total = 0;
    PrefixFreqMap seen;
    int colSum[MAX_DIM];

    for (int r1 = 0; r1 < rows; r1++) {
        for (int c = 0; c < cols; c++) colSum[c] = 0;
        for (int r2 = r1; r2 < rows; r2++) {
            seen.reset();
            seen.increment(0);
            int prefix = 0;
            for (int c = 0; c < cols; c++) {
                colSum[c] += mat[r2][c];
                prefix += colSum[c];
                total += seen.get(prefix - target);
                seen.increment(prefix);
            }
        }
    }
    return total;
}

int main() {
    int t1[MAX_DIM][MAX_DIM] = {
        {0, 1, 0},
        {1, 1, 1},
        {0, 1, 0}
    };
    cout << "Test 1: " << numSubmatrixSumTarget(t1, 3, 3, 0) << "\n";

    int t2[MAX_DIM][MAX_DIM] = {
        {1, -1},
        {-1, 1}
    };
    cout << "Test 2: " << numSubmatrixSumTarget(t2, 2, 2, 0) << "\n";

    return 0;
}
