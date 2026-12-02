#include <iostream>
#include <vector>
using namespace std;

class SeenSet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    SeenSet() {
        cap = 257;
        buckets.resize(cap);
    }

    bool insert(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return false;
        }
        buckets[idx].push_back(key);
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
