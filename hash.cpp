#include <cassert>
#include <iostream>
#include <stack>
#define MAX 11

using namespace std;

struct Node {
    int data;
    Node *left;
    Node *right;
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
private:
    Node *root;
public:
    BST();
    ~BST();
    bool search(int);
    bool insert(int);
    bool remove(int);
    void display();
};

class HashTable {
private:
    BST *table[MAX];
    int size;
    int hash(int);
public:
    HashTable();
    ~HashTable();
    bool search(int);
    bool insert(int);
    bool remove(int);
    int getSize();
    void display();
};

int main() {
    HashTable ht;

    int values[] = {39, 14, 54, 31, 30, 44, 6, 20, 112, 87, 62, 518, 77, 25, 36, 3, 47, -8};
    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < count; i++) {
        assert(ht.insert(values[i]) == true);
    }
    assert(ht.getSize() == count);

    // Duplicate insert fails
    assert(ht.insert(14) == false);
    assert(ht.getSize() == count);

    // Search existing and missing elements
    for (int i = 0; i < count; i++) {
        assert(ht.search(values[i]) == true);
    }
    assert(ht.search(999) == false);

    // Remove leaf, one-child, two-child, negative, and missing elements
    assert(ht.remove(14) == true);
    assert(ht.search(14) == false);
    assert(ht.search(25) == true);
    assert(ht.search(36) == true);
    assert(ht.search(3) == true);
    assert(ht.search(47) == true);

    assert(ht.remove(36) == true);
    assert(ht.remove(-8) == true);
    assert(ht.remove(999) == false);
    assert(ht.getSize() == count - 3);

    cout << "All HashTable tests passed! Current size: " << ht.getSize() << "\n";
    ht.display();

    return 0;
}

BST::BST() {
    root = nullptr;
}

BST::~BST() {
    while (root != nullptr) {
        remove(root->data);
    }
}

bool BST::search(int x) {
    Node *curr = root;
    while (curr != nullptr) {
        if (x == curr->data) return true;
        if (x < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return false;
}

bool BST::insert(int x) {
    Node *parent = nullptr;
    Node *curr = root;

    while (curr != nullptr) {
        if (x == curr->data) return false;
        parent = curr;
        if (x < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    Node *newNode = new Node(x);
    if (parent == nullptr) {
        root = newNode;
    } else if (x < parent->data) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    return true;
}

bool BST::remove(int x) {
    Node *parent = nullptr;
    Node *curr = root;

    while (curr != nullptr && curr->data != x) {
        parent = curr;
        if (x < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    if (curr == nullptr) return false;

    if (curr->left != nullptr && curr->right != nullptr) {
        Node *succParent = curr;
        Node *succ = curr->right;
        while (succ->left != nullptr) {
            succParent = succ;
            succ = succ->left;
        }
        curr->data = succ->data;
        parent = succParent;
        curr = succ;
    }

    Node *child = (curr->left != nullptr) ? curr->left : curr->right;
    if (parent == nullptr) {
        root = child;
    } else if (parent->left == curr) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    delete curr;
    return true;
}

void BST::display() {
    stack<Node *> s;
    Node *curr = root;
    while (curr != nullptr || !s.empty()) {
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->left;
        }
        curr = s.top();
        s.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
}

int HashTable::hash(int x) {
    return ((x % MAX) + MAX) % MAX;
}

HashTable::HashTable() {
    size = 0;
    for (int i = 0; i < MAX; i++) {
        table[i] = new BST();
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < MAX; i++) {
        delete table[i];
    }
}

bool HashTable::search(int x) {
    int idx = hash(x);
    return table[idx]->search(x);
}

bool HashTable::insert(int x) {
    int idx = hash(x);
    if (table[idx]->insert(x)) {
        size++;
        return true;
    }
    return false;
}

bool HashTable::remove(int x) {
    int idx = hash(x);
    if (table[idx]->remove(x)) {
        size--;
        return true;
    }
    return false;
}

int HashTable::getSize() {
    return size;
}

void HashTable::display() {
    for (int i = 0; i < MAX; i++) {
        cout << "[" << i << "]: ";
        table[i]->display();
        cout << "\n";
    }
}
