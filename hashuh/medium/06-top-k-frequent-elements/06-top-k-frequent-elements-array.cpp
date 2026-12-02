#include <iostream>
#define MAX 1009
#define MAX_N 500
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

class FreqMap {
private:
    int keys[MAX];
    int counts[MAX];
    int state[MAX];

    int hash(int key) {
        return ((key % MAX) + MAX) % MAX;
    }

public:
    FreqMap() {
        for (int i = 0; i < MAX; i++) {
            keys[i] = 0;
            counts[i] = 0;
            state[i] = EMPTY;
        }
    }

    void increment(int key) {
        int idx = hash(key);
        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == OCCUPIED) {
                if (keys[pos] == key) {
                    counts[pos]++;
                    return;
                }
            } else {
                keys[pos] = key;
                counts[pos] = 1;
                state[pos] = OCCUPIED;
                return;
            }
        }
    }

    int buildBuckets(int headByFreq[], int nodeVal[], int nextNode[]) {
        int usedNodes = 0;
        for (int i = 0; i < MAX; i++) {
            if (state[i] == OCCUPIED) {
                int freq = counts[i];
                nodeVal[usedNodes] = keys[i];
                nextNode[usedNodes] = headByFreq[freq];
                headByFreq[freq] = usedNodes;
                usedNodes++;
            }
        }
        return usedNodes;
    }
};

int topKFrequent(int nums[], int n, int k, int out[]) {
    FreqMap freqMap;
    for (int i = 0; i < n; i++) {
        freqMap.increment(nums[i]);
    }

    int headByFreq[MAX_N + 1];
    int nodeVal[MAX_N];
    int nextNode[MAX_N];
    for (int f = 0; f <= n; f++) headByFreq[f] = -1;

    freqMap.buildBuckets(headByFreq, nodeVal, nextNode);

    int outLen = 0;
    for (int f = n; f >= 1 && outLen < k; f--) {
        int cur = headByFreq[f];
        while (cur != -1 && outLen < k) {
            out[outLen] = nodeVal[cur];
            outLen++;
            cur = nextNode[cur];
        }
    }
    return outLen;
}

void printArr(int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    int out[MAX_N];

    int t1[] = {1, 1, 1, 2, 2, 3};
    int len1 = topKFrequent(t1, 6, 2, out);
    cout << "Test 1 (k=2): ";
    printArr(out, len1);

    int t2[] = {4, -1, -1, 2, -1, 2, 3};
    int len2 = topKFrequent(t2, 7, 2, out);
    cout << "Test 2 (k=2): ";
    printArr(out, len2);

    int t3[] = {7, 7, 7};
    int len3 = topKFrequent(t3, 3, 1, out);
    cout << "Test 3 (k=1): ";
    printArr(out, len3);

    return 0;
}
