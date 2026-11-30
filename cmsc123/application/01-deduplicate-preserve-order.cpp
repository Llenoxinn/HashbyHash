#include <cassert>
#include <iostream>
#define MAX 1009
#define QMAX 256
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// ===== PROVIDED BLACK-BOX ADTs (DO NOT ACCESS PRIVATE MEMBERS IN SOLUTION) =====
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
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == x) return false;
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = x;
                state[target] = OCCUPIED;
                size++;
                return true;
            }
        }
        return false;
    }

    bool remove(int x) {
        int idx = hash(x);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == x) {
                state[pos] = DELETED;
                size--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
};

class Queue {
private:
    int data[QMAX];
    int head;
    int tail;
    int count;

public:
    Queue() {
        head = 0;
        tail = 0;
        count = 0;
    }

    void enqueue(int x) {
        data[tail] = x;
        tail = (tail + 1) % QMAX;
        count++;
    }

    void dequeue() {
        if (count == 0) return;
        head = (head + 1) % QMAX;
        count--;
    }

    int front() { return data[head]; }
    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

// ===== EXAM SOLUTION (STRICTLY PUBLIC ADT OPERATIONS ONLY) =====
void removeDuplicates(Queue& q) {
    HashTable seen;
    int n = q.getSize();

    for (int i = 0; i < n; i++) {
        int x = q.front();
        q.dequeue();
        if (!seen.search(x)) {
            seen.insert(x);
            q.enqueue(x);
        }
    }
}

int main() {
    Queue q;
    int input[] = {4, 2, 7, 2, 4, 9, 7, 1, -3, -3};
    int n = (int)(sizeof(input) / sizeof(input[0]));
    for (int i = 0; i < n; i++) q.enqueue(input[i]);

    removeDuplicates(q);

    int expected[] = {4, 2, 7, 9, 1, -3};
    int expLen = (int)(sizeof(expected) / sizeof(expected[0]));
    assert(q.getSize() == expLen);
    for (int i = 0; i < expLen; i++) {
        assert(q.front() == expected[i]);
        q.dequeue();
    }
    assert(q.isEmpty());

    cout << "01-deduplicate-preserve-order passed all assertions!\n";
    return 0;
}
