#include <cassert>
#include <iostream>
#define MAX 11

using namespace std;

struct Node {
    int data;
    Node *left;
    Node *right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

class BST {
private:
    Node *root;
    void destroy(Node *node);
    bool searchNode(Node *node, int x) const;
    bool insertNode(Node *&node, int x);
    bool removeNode(Node *&node, int x);
    Node *findMin(Node *node) const;
    void inorder(Node *node) const;

public:
    BST();
    ~BST();
    bool search(int x) const;
    bool insert(int x);
    bool remove(int x);
    void printInorder() const;
};

class HashTable {
private:
    BST *table[MAX];
    int size;
    int hash(int) const;
public:
    HashTable();
    ~HashTable();
    bool search(int) const;
    bool insert(int);
    bool remove(int);
    int getSize() const;
    void display() const;
};

int main() {
    HashTable ht;

    // Insert elements, including collisions for MAX = 11 (e.g., 14, 25, 36, 3, 47 -> bucket 3)
    int values[] = {39, 14, 54, 31, 30, 44, 6, 20, 112, 87, 62, 518, 77, 25, 36, 3, 47, -8};
    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < count; i++) {
        assert(ht.insert(values[i]) == true);
    }
    assert(ht.getSize() == count);

    // Duplicate insert must fail and leave size unchanged
    assert(ht.insert(14) == false);
    assert(ht.getSize() == count);

    // Search existing and missing elements
    for (int i = 0; i < count; i++) {
        assert(ht.search(values[i]) == true);
    }
    assert(ht.search(999) == false);

    // Remove leaf, one-child, two-child nodes in bucket 3 (14, 25, 36, 3, 47) and root/negative key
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

int HashTable::hash(int x) const {
    return ((x % MAX) + MAX) % MAX;
}

HashTable::HashTable() {
    size=0;
    for(int i = 0; i<MAX; i++) {
        table[i] = new BST();
    }
}

HashTable::~HashTable() {
    for(int i = 0; i<MAX; i++) {
        delete table[i];
    }
}

bool HashTable::search(int x) const {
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

int HashTable::getSize() const {
    return size;
}

void HashTable::display() const {
    for (int i = 0; i < MAX; i++) {
        cout << "[" << i << "]: ";
        table[i]->printInorder();
        cout << "\n";
    }
}

BST::BST() : root(nullptr) {}

BST::~BST() {
    destroy(root);
}

void BST::destroy(Node *node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool BST::searchNode(Node *node, int x) const {
    if (node == nullptr) return false;
    if (x == node->data) return true;
    if (x < node->data) return searchNode(node->left, x);
    return searchNode(node->right, x);
}

bool BST::insertNode(Node *&node, int x) {
    if (node == nullptr) {
        node = new Node(x);
        return true;
    }
    if (x < node->data) return insertNode(node->left, x);
    if (x > node->data) return insertNode(node->right, x);
    return false;
}

Node *BST::findMin(Node *node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

bool BST::removeNode(Node *&node, int x) {
    if (node == nullptr) return false;
    if (x < node->data) return removeNode(node->left, x);
    if (x > node->data) return removeNode(node->right, x);

    if (node->left == nullptr && node->right == nullptr) {
        delete node;
        node = nullptr;
    } else if (node->left == nullptr) {
        Node *temp = node;
        node = node->right;
        delete temp;
    } else if (node->right == nullptr) {
        Node *temp = node;
        node = node->left;
        delete temp;
    } else {
        Node *succ = findMin(node->right);
        node->data = succ->data;
        return removeNode(node->right, succ->data);
    }
    return true;
}

void BST::inorder(Node *node) const {
    if (node == nullptr) return;
    inorder(node->left);
    cout << node->data << " ";
    inorder(node->right);
}

bool BST::search(int x) const {
    return searchNode(root, x);
}

bool BST::insert(int x) {
    return insertNode(root, x);
}

bool BST::remove(int x) {
    return removeNode(root, x);
}

void BST::printInorder() const {
    inorder(root);
}
