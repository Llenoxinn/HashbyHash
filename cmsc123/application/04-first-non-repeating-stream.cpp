#include <cassert>
#include <iostream>
#include <string>
#define MAX 131
#define QMAX 512
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

// ===== PROVIDED BLACK-BOX ADTs (DO NOT ACCESS PRIVATE MEMBERS IN SOLUTION) =====
class CharHashMap {
private:
    int keys[MAX];
    int vals[MAX];
    int state[MAX];
    int size;

    int hash(int k) {
        return ((k % MAX) + MAX) % MAX;
    }

public:
    CharHashMap() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            vals[i] = 0;
            state[i] = EMPTY;
        }
    }

    bool containsKey(int k) {
        int idx = hash(k);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == k) return true;
        }
        return false;
    }

    int get(int k) {
        int idx = hash(k);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return 0;
            if (state[pos] == OCCUPIED && keys[pos] == k) return vals[pos];
        }
        return 0;
    }

    void put(int k, int v) {
        int idx = hash(k);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == k) {
                    vals[pos] = v;
                    return;
                }
            } else {
                keys[pos] = k;
                vals[pos] = v;
                state[pos] = OCCUPIED;
                size++;
                return;
            }
        }
    }

    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
};

class CharQueue {
private:
    char data[QMAX];
    int head;
    int tail;
    int count;

public:
    CharQueue() {
        head = 0;
        tail = 0;
        count = 0;
    }

    void enqueue(char ch) {
        data[tail] = ch;
        tail = (tail + 1) % QMAX;
        count++;
    }

    void dequeue() {
        if (count == 0) return;
        head = (head + 1) % QMAX;
        count--;
    }

    char front() { return data[head]; }
    int getSize() { return count; }
    bool isEmpty() { return count == 0; }
};

// ===== EXAM SOLUTION (STRICTLY PUBLIC Queue & HashMap ADT OPERATIONS ONLY) =====
string firstNonRepeatingStream(string stream) {
    CharHashMap freq;
    CharQueue candidates;
    string result = "";

    for (int i = 0; i < (int)stream.size(); i++) {
        char ch = stream[i];
        int key = (unsigned char)ch;
        int newCount = (freq.containsKey(key) ? freq.get(key) : 0) + 1;
        freq.put(key, newCount);

        if (newCount == 1) {
            candidates.enqueue(ch);
        }

        while (!candidates.isEmpty() && freq.get((unsigned char)candidates.front()) > 1) {
            candidates.dequeue();
        }

        if (candidates.isEmpty()) {
            result += '#';
        } else {
            result += candidates.front();
        }
    }

    return result;
}

int main() {
    assert(firstNonRepeatingStream("aabcbd") == "a#bbcc");
    assert(firstNonRepeatingStream("aabbcc") == "a#b#c#");
    assert(firstNonRepeatingStream("abac") == "aabb");
    assert(firstNonRepeatingStream("abcba") == "aaaac");
    assert(firstNonRepeatingStream("") == "");

    cout << "04-first-non-repeating-stream passed all assertions!\n";
    return 0;
}
