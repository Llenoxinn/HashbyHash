#include <iostream>
#include <vector>
using namespace std;

struct SumSlot {
    int sum;
    int count;
};

class PrefixFreqMap {
private:
    int cap;
    vector<vector<SumSlot>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    PrefixFreqMap(int tableCap) {
        cap = tableCap;
        buckets.resize(cap);
    }

    int get(int sum) {
        int b = hash(sum);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].sum == sum) return buckets[b][i].count;
        }
        return 0;
    }

    void increment(int sum) {
        int b = hash(sum);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].sum == sum) {
                buckets[b][i].count++;
                return;
            }
        }
        SumSlot s;
        s.sum = sum;
        s.count = 1;
        buckets[b].push_back(s);
    }
};

// Fastest flat open-addressing table for inner 1D scan
class FlatPrefixMap {
private:
    int cap;
    vector<int> keys;
    vector<int> counts;
    vector<int> used;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    FlatPrefixMap(int tableCap) {
        cap = tableCap;
        keys.assign(cap, 0);
        counts.assign(cap, 0);
        used.assign(cap, 0);
    }

    int get(int key) {
        int idx = hash(key);
        while (used[idx] != 0) {
            if (keys[idx] == key) return counts[idx];
            idx = (idx + 1) % cap;
        }
        return 0;
    }

    void increment(int key) {
        int idx = hash(key);
        while (used[idx] != 0) {
            if (keys[idx] == key) {
                counts[idx]++;
                return;
            }
            idx = (idx + 1) % cap;
        }
        used[idx] = 1;
        keys[idx] = key;
        counts[idx] = 1;
    }
};

// Solution 1: 2D row compression + Chained LC #560 HashMap
int numSubmatrixSumTargetHash(vector<vector<int>>& matrix, int target) {
    int rows = (int)matrix.size();
    int cols = (int)matrix[0].size();
    int total = 0;

    for (int r1 = 0; r1 < rows; r1++) {
        vector<int> colSum(cols, 0);
        for (int r2 = r1; r2 < rows; r2++) {
            for (int c = 0; c < cols; c++) {
                colSum[c] += matrix[r2][c];
            }

            PrefixFreqMap seen(cols * 2 + 17);
            seen.increment(0);
            int prefix = 0;
            for (int c = 0; c < cols; c++) {
                prefix += colSum[c];
                total += seen.get(prefix - target);
                seen.increment(prefix);
            }
        }
    }
    return total;
}

// Solution 2 (Fastest): Compress along shorter dimension + Flat Open-Addressing HashMap
int numSubmatrixSumTargetFastest(vector<vector<int>>& matrix, int target) {
    int rows = (int)matrix.size();
    int cols = (int)matrix[0].size();
    bool compressRows = (rows <= cols);
    int outerLen = compressRows ? rows : cols;
    int innerLen = compressRows ? cols : rows;

    int total = 0;
    int cap = innerLen * 2 + 17;
    if (cap < 37) cap = 37;

    for (int a = 0; a < outerLen; a++) {
        vector<int> lineSum(innerLen, 0);
        for (int b = a; b < outerLen; b++) {
            FlatPrefixMap seen(cap);
            seen.increment(0);
            int prefix = 0;
            for (int k = 0; k < innerLen; k++) {
                lineSum[k] += compressRows ? matrix[b][k] : matrix[k][b];
                prefix += lineSum[k];
                total += seen.get(prefix - target);
                seen.increment(prefix);
            }
        }
    }
    return total;
}

int main() {
    vector<vector<int>> t1 = {{0, 1, 0}, {1, 1, 1}, {0, 1, 0}};
    cout << "Test 1: " << numSubmatrixSumTargetHash(t1, 0)
         << " / " << numSubmatrixSumTargetFastest(t1, 0) << "\n";

    vector<vector<int>> t2 = {{1, -1}, {-1, 1}};
    cout << "Test 2: " << numSubmatrixSumTargetHash(t2, 0)
         << " / " << numSubmatrixSumTargetFastest(t2, 0) << "\n";

    vector<vector<int>> t3 = {{904}};
    cout << "Test 3: " << numSubmatrixSumTargetHash(t3, 0)
         << " / " << numSubmatrixSumTargetFastest(t3, 0) << "\n";

    return 0;
}
