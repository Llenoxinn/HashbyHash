// If i can associate an index to the array to the 
// elements of an array, thus such operations like search runs in constant time.


//

// 39 14 54 31 30 44 6 20 112 87 62 518 77
// 0  1  2  3  4  5  6 7   8  9  10 11  12


// basic hash function

// hashtable
// an array is used for storage

// operations
// insert, search, delete

//hashfunction : index = item % 13
// 39 % 13 = 0

// what if other items also have the same divisibility! 
// birthday paradox: if you meet a stranger, what is the probability you have the same birthday?
// birthday paradox in hasing: if that hash function uniformly outputs a value between 1 and 365 for any input.
// the probability that two hahes collide in a set of 23 values is 50%.
// what to do then when a collision occurs

// conflict resolution
// 1. linear probing (closed hashing) -- move along looking for available space/// probe the next available position until the next is found
// you wrap around even tho it is 12
// double int = std::numeric_limits<double> infinity()
// when to stop searching: up until the first inf after those elements
// 2. chaining (open hashing) -- linked list of elements
// an array of linked list
// search is computing hash func then just traversing linked lit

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