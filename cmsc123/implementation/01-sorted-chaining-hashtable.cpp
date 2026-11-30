#include <cassert>
#include <iostream>
#define MAX 11
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class SortedChainHashTable {
private:
    Node *table[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

public:
    SortedChainHashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            table[i] = nullptr;
        }
    }

    // Constraint: O(n + MAX) time, O(1) space, NOT allowed to call remove() or any helper
    ~SortedChainHashTable() {
        for (int i = 0; i < MAX; i++) {
            Node *curr = table[i];
            while (curr != nullptr) {
                Node *nextNode = curr->next;
                delete curr;
                curr = nextNode;
            }
            table[i] = nullptr;
        }
        size = 0;
    }

    // Constraint: keep bucket sorted ascending, reject duplicates, single pass (no calling search()), O(1) space
    bool insert(int x) {
        int idx = hash(x);
        Node *prev = nullptr;
        Node *curr = table[idx];

        while (curr != nullptr && curr->data < x) {
            prev = curr;
            curr = curr->next;
        }

        // Duplicate check BEFORE allocating memory
        if (curr != nullptr && curr->data == x) {
            return false;
        }

        Node *newNode = new Node(x);
        newNode->next = curr;
        if (prev == nullptr) {
            table[idx] = newNode;
        } else {
            prev->next = newNode;
        }
        size++;
        return true;
    }

    // Early-exit search leveraging sorted bucket order
    bool search(int x) {
        int idx = hash(x);
        Node *curr = table[idx];
        while (curr != nullptr && curr->data <= x) {
            if (curr->data == x) return true;
            curr = curr->next;
        }
        return false;
    }

    bool remove(int x) {
        int idx = hash(x);
        Node *prev = nullptr;
        Node *curr = table[idx];

        while (curr != nullptr && curr->data < x) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr || curr->data != x) {
            return false;
        }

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

    void display() {
        for (int i = 0; i < MAX; i++) {
            cout << "[" << i << "]: ";
            Node *curr = table[i];
            while (curr != nullptr) {
                cout << curr->data;
                if (curr->next != nullptr) cout << " -> ";
                curr = curr->next;
            }
            cout << "\n";
        }
    }
};

int main() {
    SortedChainHashTable ht;

    // All of 36, 14, 25, 3, -8 hash to bucket 3 (mod 11)
    assert(ht.insert(36) == true);
    assert(ht.insert(14) == true);
    assert(ht.insert(25) == true);
    assert(ht.insert(14) == false); // duplicate rejected
    assert(ht.insert(3) == true);
    assert(ht.insert(-8) == true);  // ((-8 % 11) + 11) % 11 == 3
    assert(ht.insert(47) == true);
    assert(ht.getSize() == 6);

    assert(ht.search(25) == true);
    assert(ht.search(20) == false); // early exit at 25
    assert(ht.search(-8) == true);

    assert(ht.remove(-8) == true);  // remove head
    assert(ht.remove(25) == true);  // remove middle
    assert(ht.remove(47) == true);  // remove tail
    assert(ht.remove(99) == false); // missing
    assert(ht.getSize() == 3);

    cout << "01-sorted-chaining-hashtable passed all assertions!\n";
    ht.display();
    return 0;
}
