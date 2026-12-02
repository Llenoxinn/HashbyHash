#include <iostream>
#include "../hash_adt.hpp"
using namespace std;

int nextDigitSquareSum(int n) {
    int sum = 0;
    while (n > 0) {
        int d = n % 10;
        sum += d * d;
        n /= 10;
    }
    return sum;
}

// Black-box Set ADT cycle detection: uses ONLY search() and insert()
template <typename SetADT>
bool isHappyADT(int n) {
    SetADT seen;
    while (n != 1 && !seen.search(n)) {
        seen.insert(n);
        n = nextDigitSquareSum(n);
    }
    return n == 1;
}

int main() {
    cout << "19: " << (isHappyADT<HashTableChaining>(19) ? "true" : "false")
         << " / " << (isHappyADT<HashTableProbing>(19) ? "true" : "false") << "\n";
    cout << "2: " << (isHappyADT<HashTableChaining>(2) ? "true" : "false")
         << " / " << (isHappyADT<HashTableProbing>(2) ? "true" : "false") << "\n";
    cout << "1: " << (isHappyADT<HashTableChaining>(1) ? "true" : "false")
         << " / " << (isHappyADT<HashTableProbing>(1) ? "true" : "false") << "\n";
    return 0;
}
