#include<iostream>
#define MAX 11

using namespace std;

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