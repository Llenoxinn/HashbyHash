#include<iostream>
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
public:
    HashTable();
    ~HashTable();
    bool search(int);
    bool insert(int);
    bool remove(int);
};

int main() {

    return 0;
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

bool HashTable::search(int x) {
    int idx=x%MAX;
    return table[idx].search(x);
}

bool HashTable::insert(int x) {
    int idx=x%MAX;
    size++;
    return table[idx].insert(x);
}

bool HashTable::remove(int x) {
    int idx=x%MAX;
    size--;
    return table[idx].remove(x);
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
