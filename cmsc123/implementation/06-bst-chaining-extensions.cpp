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
    int nodeCount;

public:
    BST() {
        root = nullptr;
        nodeCount = 0;
    }

    // Constraint: Direct O(k) time, O(1) space destructor — NO calling remove() and NO stack/recursion!
    ~BST() {
        while (root != nullptr) {
            if (root->left != nullptr) {
                // Right-rotate left child up to flatten into a right-only spine
                Node *leftChild = root->left;
                root->left = leftChild->right;
                leftChild->right = root;
                root = leftChild;
            } else {
                Node *oldRoot = root;
                root = root->right;
                delete oldRoot;
            }
        }
        nodeCount = 0;
    }

    bool isEmpty() {
        return root == nullptr;
    }

    int getCount() {
        return nodeCount;
    }

    bool search(int x) {
        Node *curr = root;
        while (curr != nullptr) {
            if (x == curr->data) return true;
            if (x < curr->data) curr = curr->left;
            else curr = curr->right;
        }
        return false;
    }

    bool insert(int x) {
        Node *parent = nullptr;
        Node *curr = root;
        while (curr != nullptr) {
            if (x == curr->data) return false;
            parent = curr;
            if (x < curr->data) curr = curr->left;
            else curr = curr->right;
        }

        Node *newNode = new Node(x);
        if (parent == nullptr) {
            root = newNode;
        } else if (x < parent->data) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        nodeCount++;
        return true;
    }

    // Walks ONLY the left spine: O(height) time, O(1) space
    int findMin() {
        Node *curr = root;
        while (curr->left != nullptr) {
            curr = curr->left;
        }
        return curr->data;
    }

    // Iterative pruned range count: skips subtrees guaranteed outside [lo, hi]
    int countInRange(int lo, int hi) {
        if (root == nullptr || lo > hi) return 0;
        int total = 0;
        stack<Node *> s;
        s.push(root);

        while (!s.empty()) {
            Node *curr = s.top();
            s.pop();

            if (curr->data >= lo && curr->data <= hi) {
                total++;
            }
            if (curr->left != nullptr && curr->data > lo) {
                s.push(curr->left);
            }
            if (curr->right != nullptr && curr->data < hi) {
                s.push(curr->right);
            }
        }
        return total;
    }
};

class HashTable {
private:
    BST *table[MAX];
    int size;

    int hash(int x) {
        return ((x % MAX) + MAX) % MAX;
    }

public:
    HashTable() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            table[i] = new BST();
        }
    }

    ~HashTable() {
        for (int i = 0; i < MAX; i++) {
            delete table[i];
            table[i] = nullptr;
        }
        size = 0;
    }

    bool insert(int x) {
        int idx = hash(x);
        if (table[idx]->insert(x)) {
            size++;
            return true;
        }
        return false;
    }

    bool search(int x) {
        return table[hash(x)]->search(x);
    }

    int getSize() {
        return size;
    }

    // Exam Twist: find global minimum across all buckets using each BST's left spine
    bool findMin(int& outMin) {
        bool found = false;
        int best = 0;
        for (int i = 0; i < MAX; i++) {
            if (!table[i]->isEmpty()) {
                int bucketMin = table[i]->findMin();
                if (!found || bucketMin < best) {
                    best = bucketMin;
                    found = true;
                }
            }
        }
        if (found) outMin = best;
        return found;
    }

    // Exam Twist: count keys in [lo, hi] across all BST buckets with pruning
    int countInRange(int lo, int hi) {
        int total = 0;
        for (int i = 0; i < MAX; i++) {
            total += table[i]->countInRange(lo, hi);
        }
        return total;
    }

    // Exam Twist: diagnose worst-case collision bucket length in O(MAX)
    int maxBucketSize() {
        int best = 0;
        for (int i = 0; i < MAX; i++) {
            int c = table[i]->getCount();
            if (c > best) best = c;
        }
        return best;
    }
};

int main() {
    HashTable ht;
    int minVal = 0;
    assert(ht.findMin(minVal) == false);

    // Same dataset as hash.cpp!
    int values[] = {39, 14, 54, 31, 30, 44, 6, 20, 112, 87, 62, 518, 77, 25, 36, 3, 47, -8};
    int n = (int)(sizeof(values) / sizeof(values[0]));
    for (int i = 0; i < n; i++) {
        assert(ht.insert(values[i]) == true);
    }

    assert(ht.findMin(minVal) == true);
    assert(minVal == -8);

    // Keys in [20, 50]: 20, 25, 30, 31, 36, 39, 44, 47 -> 8 keys
    assert(ht.countInRange(20, 50) == 8);
    assert(ht.countInRange(-10, 10) == 3); // -8, 3, 6
    assert(ht.countInRange(600, 700) == 0);

    // Bucket 3 holds {14, 25, 36, 3, 47, -8} -> 6 items (largest bucket!)
    assert(ht.maxBucketSize() == 6);

    cout << "06-bst-chaining-extensions passed all assertions! min=" << minVal
         << ", range[20..50]=" << ht.countInRange(20, 50)
         << ", maxBucket=" << ht.maxBucketSize() << "\n";
    return 0;
}
