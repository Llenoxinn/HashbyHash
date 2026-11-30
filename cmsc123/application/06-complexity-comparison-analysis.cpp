#include <cassert>
#include <iostream>
#define MAX 1009
#define LMAX 256
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

// ===== PROVIDED BLACK-BOX ADTs =====
class HashTable {
private:
    int keys[MAX];
    int state[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

public:
    HashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool search(int x) {
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) return true;
        }
        return false;
    }

    bool insert(int x) {
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == x) return false;
            } else {
                keys[pos] = x;
                state[pos] = OCCUPIED;
                size++;
                return true;
            }
        }
        return false;
    }

    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
};

class List {
private:
    int data[LMAX];
    int count;

public:
    List() { count = 0; }

    void push_back(int x) {
        data[count] = x;
        count++;
    }

    void pop_front() {
        if (count == 0) return;
        for (int i = 1; i < count; i++) {
            data[i - 1] = data[i];
        }
        count--;
    }

    int getItem(int pos) { return data[pos]; }
    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

// ===== EXAM SOLUTION A: Indexed getItem(i) =====
// Fast O(n) avg on Array/Vector List; degrades to O(n^2) on Linked List!
bool hasAllUniqueByIndex(List& l) {
    HashTable seen;
    int n = l.getSize();
    for (int i = 0; i < n; i++) {
        int x = l.getItem(i);
        if (seen.search(x)) return false;
        seen.insert(x);
    }
    return true;
}

// ===== EXAM SOLUTION B: Front-Rotation (pop_front + push_back) =====
// Fast O(n) avg on Doubly/Singly Linked List (with tail); degrades to O(n^2) on Array List!
// IMPORTANT: Must complete all n rotations even after finding a duplicate so l's order is restored!
bool hasAllUniqueByRotate(List& l) {
    HashTable seen;
    int n = l.getSize();
    bool unique = true;

    for (int i = 0; i < n; i++) {
        int x = l.getItem(0);
        l.pop_front();
        if (seen.search(x)) {
            unique = false;
        } else {
            seen.insert(x);
        }
        l.push_back(x);
    }
    return unique;
}

int main() {
    List l1;
    l1.push_back(10);
    l1.push_back(20);
    l1.push_back(30);
    l1.push_back(40);
    assert(hasAllUniqueByIndex(l1) == true);
    assert(hasAllUniqueByRotate(l1) == true);
    // Verify order preserved after rotation
    assert(l1.getItem(0) == 10 && l1.getItem(3) == 40);

    List l2;
    l2.push_back(5);
    l2.push_back(9);
    l2.push_back(5);
    l2.push_back(12);
    assert(hasAllUniqueByIndex(l2) == false);
    assert(hasAllUniqueByRotate(l2) == false);
    // Verify order STILL preserved even when returning false!
    assert(l2.getItem(0) == 5 && l2.getItem(1) == 9 && l2.getItem(2) == 5 && l2.getItem(3) == 12);

    cout << "06-complexity-comparison-analysis passed all assertions!\n";
    return 0;
}
