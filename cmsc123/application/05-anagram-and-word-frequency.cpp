#include <cassert>
#include <iostream>
#include <string>
#define MAX 1009
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

// ===== PROVIDED BLACK-BOX ADT (DO NOT ACCESS PRIVATE MEMBERS IN SOLUTION) =====
class HashMap {
private:
    int keys[MAX];
    int vals[MAX];
    int state[MAX];
    int size;

    int hash(int k) {
        return ((k % MAX) + MAX) % MAX;
    }

public:
    HashMap() {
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
        int firstDeleted = -1;
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == k) {
                    vals[pos] = v;
                    return;
                }
            } else if (state[pos] == DELETED) {
                if (firstDeleted == -1) firstDeleted = pos;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                keys[target] = k;
                vals[target] = v;
                state[target] = OCCUPIED;
                size++;
                return;
            }
        }
    }

    bool remove(int k) {
        int idx = hash(k);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && keys[pos] == k) {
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

// ===== EXAM SOLUTIONS (STRICTLY PUBLIC HashMap ADT OPERATIONS ONLY) =====
bool areKAnagrams(string s1, string s2, int k) {
    if (s1.size() != s2.size()) return false;

    HashMap freq;
    for (int i = 0; i < (int)s1.size(); i++) {
        int key = (unsigned char)s1[i];
        int cur = freq.containsKey(key) ? freq.get(key) : 0;
        freq.put(key, cur + 1);
    }

    int changesNeeded = 0;
    for (int i = 0; i < (int)s2.size(); i++) {
        int key = (unsigned char)s2[i];
        if (freq.containsKey(key) && freq.get(key) > 0) {
            freq.put(key, freq.get(key) - 1);
        } else {
            changesNeeded++;
        }
    }
    return changesNeeded <= k;
}

// Tie-breaker: returns the max-frequency value whose FIRST appearance in arr[] is earliest
int mostFrequentFirst(int arr[], int n) {
    HashMap freq;
    for (int i = 0; i < n; i++) {
        int cur = freq.containsKey(arr[i]) ? freq.get(arr[i]) : 0;
        freq.put(arr[i], cur + 1);
    }

    int bestVal = arr[0];
    int bestCount = 0;
    for (int i = 0; i < n; i++) {
        int c = freq.get(arr[i]);
        if (c > bestCount) {
            bestCount = c;
            bestVal = arr[i];
        }
    }
    return bestVal;
}

int main() {
    assert(areKAnagrams("fodr", "gork", 2) == true);
    assert(areKAnagrams("fodr", "gork", 1) == false);
    assert(areKAnagrams("anagram", "grammar", 2) == true);
    assert(areKAnagrams("anagram", "grammar", 1) == false);
    assert(areKAnagrams("abc", "ab", 5) == false);

    // Classic tie-breaker test: 1 reaches count 2 before 3, but 3 appeared earlier at index 0!
    int a1[] = {3, 1, 1, 3};
    assert(mostFrequentFirst(a1, 4) == 3);

    int a2[] = {4, 2, 2, 4, 4};
    assert(mostFrequentFirst(a2, 5) == 4);

    int a3[] = {-5, 9, -5, 9, 9};
    assert(mostFrequentFirst(a3, 5) == 9);

    cout << "05-anagram-and-word-frequency passed all assertions!\n";
    return 0;
}
