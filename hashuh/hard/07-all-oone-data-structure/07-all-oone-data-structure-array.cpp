#include <iostream>
#define MAX_MAP 257
#define MAX_BUCKETS 128
#define MAX_KEYS_PER_BUCKET 64
#define MAX_STR 32
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2
using namespace std;

bool sameStr(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

void copyStr(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0' && i < MAX_STR - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

class KeyLocMap {
private:
    char keys[MAX_MAP][MAX_STR];
    int bucketIdx[MAX_MAP];
    int posIdx[MAX_MAP];
    int state[MAX_MAP];

    int hash(char key[]) {
        long long h = 0;
        for (int i = 0; key[i] != '\0'; i++) {
            h = (h * 131 + (unsigned char)key[i]) % MAX_MAP;
        }
        return (int)h;
    }

public:
    KeyLocMap() {
        for (int i = 0; i < MAX_MAP; i++) {
            keys[i][0] = '\0';
            bucketIdx[i] = -1;
            posIdx[i] = -1;
            state[i] = EMPTY;
        }
    }

    bool find(char key[], int& outBucket, int& outPos) {
        int idx = hash(key);
        for (int step = 0; step < MAX_MAP; step++) {
            int pos = (idx + step) % MAX_MAP;
            if (state[pos] == EMPTY) return false;
            if (state[pos] == OCCUPIED && sameStr(keys[pos], key)) {
                outBucket = bucketIdx[pos];
                outPos = posIdx[pos];
                return true;
            }
        }
        return false;
    }

    void put(char key[], int bIdx, int pIdx) {
        int idx = hash(key);
        int firstDel = -1;
        for (int step = 0; step < MAX_MAP; step++) {
            int pos = (idx + step) % MAX_MAP;
            if (state[pos] == OCCUPIED && sameStr(keys[pos], key)) {
                bucketIdx[pos] = bIdx;
                posIdx[pos] = pIdx;
                return;
            }
            if (state[pos] == DELETED && firstDel == -1) firstDel = pos;
            if (state[pos] == EMPTY) {
                int target = (firstDel != -1) ? firstDel : pos;
                copyStr(keys[target], key);
                bucketIdx[target] = bIdx;
                posIdx[target] = pIdx;
                state[target] = OCCUPIED;
                return;
            }
        }
        if (firstDel != -1) {
            copyStr(keys[firstDel], key);
            bucketIdx[firstDel] = bIdx;
            posIdx[firstDel] = pIdx;
            state[firstDel] = OCCUPIED;
        }
    }

    void erase(char key[]) {
        int idx = hash(key);
        for (int step = 0; step < MAX_MAP; step++) {
            int pos = (idx + step) % MAX_MAP;
            if (state[pos] == EMPTY) return;
            if (state[pos] == OCCUPIED && sameStr(keys[pos], key)) {
                state[pos] = DELETED;
                return;
            }
        }
    }
};

class AllOne {
private:
    int head;
    int tail;
    int nodeCount;
    int freeStack[MAX_BUCKETS];
    int freeTop;

    int bCount[MAX_BUCKETS];
    int bPrev[MAX_BUCKETS];
    int bNext[MAX_BUCKETS];
    char bKeys[MAX_BUCKETS][MAX_KEYS_PER_BUCKET][MAX_STR];
    int bLen[MAX_BUCKETS];

    KeyLocMap keyMap;

    int allocBucket(int cnt) {
        int idx = (freeTop > 0) ? freeStack[--freeTop] : nodeCount++;
        bCount[idx] = cnt;
        bPrev[idx] = -1;
        bNext[idx] = -1;
        bLen[idx] = 0;
        return idx;
    }

    void insertAfter(int anchor, int newIdx) {
        int nxt = bNext[anchor];
        bPrev[newIdx] = anchor;
        bNext[newIdx] = nxt;
        bNext[anchor] = newIdx;
        bPrev[nxt] = newIdx;
    }

    void removeBucketIfEmpty(int b) {
        if (bLen[b] > 0) return;
        int p = bPrev[b];
        int n = bNext[b];
        bNext[p] = n;
        bPrev[n] = p;
        freeStack[freeTop++] = b;
    }

    void removeKeyFromBucket(int b, int pos) {
        int last = bLen[b] - 1;
        if (pos != last) {
            copyStr(bKeys[b][pos], bKeys[b][last]);
            keyMap.put(bKeys[b][pos], b, pos);
        }
        bLen[b]--;
    }

    void addKeyToBucket(char key[], int b) {
        int pos = bLen[b]++;
        copyStr(bKeys[b][pos], key);
        keyMap.put(key, b, pos);
    }

public:
    AllOne() {
        head = 0;
        tail = 1;
        nodeCount = 2;
        freeTop = 0;

        bCount[head] = 0;
        bPrev[head] = -1;
        bNext[head] = tail;
        bLen[head] = 0;

        bCount[tail] = 2000000000;
        bPrev[tail] = head;
        bNext[tail] = -1;
        bLen[tail] = 0;
    }

    void inc(char key[]) {
        int b = -1, pos = -1;
        if (!keyMap.find(key, b, pos)) {
            int first = bNext[head];
            int target = first;
            if (first == tail || bCount[first] != 1) {
                target = allocBucket(1);
                insertAfter(head, target);
            }
            addKeyToBucket(key, target);
            return;
        }
        int newCnt = bCount[b] + 1;
        int nxt = bNext[b];
        int target = nxt;
        if (nxt == tail || bCount[nxt] != newCnt) {
            target = allocBucket(newCnt);
            insertAfter(b, target);
        }
        removeKeyFromBucket(b, pos);
        addKeyToBucket(key, target);
        removeBucketIfEmpty(b);
    }

    void dec(char key[]) {
        int b = -1, pos = -1;
        if (!keyMap.find(key, b, pos)) return;

        int newCnt = bCount[b] - 1;
        removeKeyFromBucket(b, pos);
        if (newCnt == 0) {
            keyMap.erase(key);
        } else {
            int prv = bPrev[b];
            int target = prv;
            if (prv == head || bCount[prv] != newCnt) {
                target = allocBucket(newCnt);
                insertAfter(prv, target);
            }
            addKeyToBucket(key, target);
        }
        removeBucketIfEmpty(b);
    }

    void getMaxKey(char out[]) {
        int b = bPrev[tail];
        if (b == head) {
            out[0] = '\0';
            return;
        }
        copyStr(out, bKeys[b][0]);
    }

    void getMinKey(char out[]) {
        int b = bNext[head];
        if (b == tail) {
            out[0] = '\0';
            return;
        }
        copyStr(out, bKeys[b][0]);
    }
};

int main() {
    AllOne ao;
    char kHello[] = "hello", kLeet[] = "leet";
    char mx[MAX_STR], mn[MAX_STR];

    ao.inc(kHello);
    ao.inc(kHello);
    ao.getMaxKey(mx); ao.getMinKey(mn);
    cout << "max: " << mx << ", min: " << mn << "\n";

    ao.inc(kLeet);
    ao.getMaxKey(mx); ao.getMinKey(mn);
    cout << "max: " << mx << ", min: " << mn << "\n";

    ao.inc(kLeet);
    ao.inc(kLeet);
    ao.getMaxKey(mx); ao.getMinKey(mn);
    cout << "max: " << mx << ", min: " << mn << "\n";

    ao.dec(kLeet);
    ao.dec(kLeet);
    ao.getMaxKey(mx); ao.getMinKey(mn);
    cout << "max: " << mx << ", min: " << mn << "\n";

    return 0;
}
