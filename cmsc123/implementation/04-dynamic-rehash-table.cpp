#include <cassert>
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class DynamicHashTable {
private:
    Node **table;
    int capacity;
    int size;

    int hash(int x) {
        return ((x % capacity) + capacity) % capacity;
    }

    bool isPrime(int n) {
        if (n < 2) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        for (int d = 3; d * d <= n; d += 2) {
            if (n % d == 0) return false;
        }
        return true;
    }

    int nextPrime(int start) {
        int cand = start;
        while (!isPrime(cand)) cand++;
        return cand;
    }

    // Constraint: NO calling insert(), ZERO new Node / delete Node — relink existing Node* directly!
    void rehash() {
        int oldCap = capacity;
        Node **oldTable = table;

        int newCap = nextPrime(oldCap * 2);
        Node **newTable = new Node*[newCap];
        for (int i = 0; i < newCap; i++) {
            newTable[i] = nullptr;
        }

        // Update capacity & table BEFORE calling hash()
        capacity = newCap;
        table = newTable;

        for (int i = 0; i < oldCap; i++) {
            Node *curr = oldTable[i];
            while (curr != nullptr) {
                Node *nextNode = curr->next;
                int newIdx = hash(curr->data);
                curr->next = table[newIdx];
                table[newIdx] = curr;
                curr = nextNode;
            }
        }

        delete[] oldTable;
    }

public:
    DynamicHashTable(int initialCap) {
        capacity = nextPrime(initialCap);
        size = 0;
        table = new Node*[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }

    ~DynamicHashTable() {
        for (int i = 0; i < capacity; i++) {
            Node *curr = table[i];
            while (curr != nullptr) {
                Node *nextNode = curr->next;
                delete curr;
                curr = nextNode;
            }
        }
        delete[] table;
        table = nullptr;
        size = 0;
    }

    bool insert(int x) {
        int idx = hash(x);
        Node *curr = table[idx];
        while (curr != nullptr) {
            if (curr->data == x) return false;
            curr = curr->next;
        }

        Node *newNode = new Node(x);
        newNode->next = table[idx];
        table[idx] = newNode;
        size++;

        // Exact integer check for load factor > 0.7
        if (size * 10 > capacity * 7) {
            rehash();
        }
        return true;
    }

    bool search(int x) {
        int idx = hash(x);
        Node *curr = table[idx];
        while (curr != nullptr) {
            if (curr->data == x) return true;
            curr = curr->next;
        }
        return false;
    }

    bool remove(int x) {
        int idx = hash(x);
        Node *prev = nullptr;
        Node *curr = table[idx];
        while (curr != nullptr && curr->data != x) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) return false;

        if (prev == nullptr) {
            table[idx] = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
        size--;
        return true;
    }

    int getSize() {
        return size;
    }

    int getCapacity() {
        return capacity;
    }
};

int main() {
    DynamicHashTable ht(5);
    assert(ht.getCapacity() == 5);

    // Insert 3 items -> load factor 0.6 (no rehash yet)
    assert(ht.insert(10) == true);
    assert(ht.insert(15) == true);
    assert(ht.insert(20) == true);
    assert(ht.getCapacity() == 5);

    // 4th item -> load factor 0.8 > 0.7 -> rehashes to nextPrime(10) = 11
    assert(ht.insert(7) == true);
    assert(ht.getCapacity() == 11);
    assert(ht.getSize() == 4);

    // Insert 5 more items -> size = 9, 9/11 = 0.818 > 0.7 -> rehashes to nextPrime(22) = 23
    for (int v = -2; v <= 2; v++) {
        ht.insert(v * 3);
    }
    assert(ht.getCapacity() == 23);

    // Insert 10 more items -> size = 18, 18/23 = 0.782 > 0.7 -> rehashes to nextPrime(46) = 47
    for (int v = 3; v <= 12; v++) {
        ht.insert(v * 3);
    }
    assert(ht.getCapacity() == 47);

    // Verify all keys survived multiple rehashes
    assert(ht.search(10) == true);
    assert(ht.search(15) == true);
    assert(ht.search(20) == true);
    assert(ht.search(7) == true);
    for (int v = -2; v <= 12; v++) {
        assert(ht.search(v * 3) == true);
    }

    assert(ht.remove(15) == true);
    assert(ht.search(15) == false);

    cout << "04-dynamic-rehash-table passed all assertions! Final size="
         << ht.getSize() << ", capacity=" << ht.getCapacity() << "\n";
    return 0;
}
