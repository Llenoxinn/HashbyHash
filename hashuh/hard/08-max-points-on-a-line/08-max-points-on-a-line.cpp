#include <iostream>
#include <vector>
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

struct SlopeSlot {
    int dy;
    int dx;
    int count;
};

// Custom Separate-Chaining Slope HashMap
class SlopeMap {
private:
    int cap;
    vector<vector<SlopeSlot>> buckets;

    int hash(int dy, int dx) {
        long long h = (long long)dy * 1000003LL + (long long)dx;
        return (int)(((h % cap) + cap) % cap);
    }

public:
    SlopeMap(int tableCap) {
        cap = tableCap;
        buckets.resize(cap);
    }

    int increment(int dy, int dx) {
        int b = hash(dy, dx);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].dy == dy && buckets[b][i].dx == dx) {
                buckets[b][i].count++;
                return buckets[b][i].count;
            }
        }
        SlopeSlot s;
        s.dy = dy;
        s.dx = dx;
        s.count = 1;
        buckets[b].push_back(s);
        return 1;
    }
};

// Solution 1: Anchor + Normalized GCD Slope HashMap with early bound pruning
int maxPoints(vector<vector<int>>& points) {
    int n = (int)points.size();
    if (n <= 2) return n;

    int best = 2;
    for (int i = 0; i < n; i++) {
        if (n - i <= best) break;
        SlopeMap slopes(n * 2 + 17);
        int localMax = 0;

        for (int j = i + 1; j < n; j++) {
            int dx = points[j][0] - points[i][0];
            int dy = points[j][1] - points[i][1];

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
    vector<vector<int>> t1 = {{1, 1}, {2, 2}, {3, 3}};
    cout << "Test 1: " << maxPoints(t1) << "\n";

    vector<vector<int>> t2 = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
    cout << "Test 2: " << maxPoints(t2) << "\n";

    // Precision test where double division can fail on large integers
    vector<vector<int>> t3 = {{0, 0}, {94911151, 94911150}, {94911152, 94911151}};
    cout << "Test 3 (large near-1 slopes): " << maxPoints(t3) << "\n";

    return 0;
}
