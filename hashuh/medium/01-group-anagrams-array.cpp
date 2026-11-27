#include <iostream>
#define MAX 1009
#define MAX_WORDS 100
#define WORD_LEN 32
#define EMPTY 0
#define OCCUPIED 1
using namespace std;

void buildCounts(char word[], int counts[]) {
    for (int i = 0; i < 26; i++) counts[i] = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        counts[word[i] - 'a']++;
    }
}

bool sameCounts(int a[], int b[]) {
    for (int i = 0; i < 26; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

int hashCounts(int counts[]) {
    long long h = 0;
    for (int i = 0; i < 26; i++) {
        h = (h * 131 + counts[i] + 1) % MAX;
    }
    return (int)h;
}

int main() {
    char words[6][WORD_LEN] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    int n = 6;

    int sigTable[MAX][26];
    int groupIdAtSlot[MAX];
    int state[MAX];
    for (int i = 0; i < MAX; i++) {
        state[i] = EMPTY;
        groupIdAtSlot[i] = -1;
    }

    int groups[MAX_WORDS][MAX_WORDS];
    int groupSizes[MAX_WORDS];
    int numGroups = 0;

    for (int i = 0; i < n; i++) {
        int counts[26];
        buildCounts(words[i], counts);
        int idx = hashCounts(counts);
        int targetGroup = -1;

        for (int step = 0; step < MAX; step++) {
            int pos = (idx + step) % MAX;
            if (state[pos] == EMPTY) {
                targetGroup = numGroups;
                numGroups++;
                groupSizes[targetGroup] = 0;
                for (int c = 0; c < 26; c++) sigTable[pos][c] = counts[c];
                groupIdAtSlot[pos] = targetGroup;
                state[pos] = OCCUPIED;
                break;
            }
            if (state[pos] == OCCUPIED && sameCounts(sigTable[pos], counts)) {
                targetGroup = groupIdAtSlot[pos];
                break;
            }
        }

        groups[targetGroup][groupSizes[targetGroup]] = i;
        groupSizes[targetGroup]++;
    }

    for (int g = 0; g < numGroups; g++) {
        cout << "[";
        for (int j = 0; j < groupSizes[g]; j++) {
            cout << words[groups[g][j]];
            if (j + 1 < groupSizes[g]) cout << ", ";
        }
        cout << "]\n";
    }

    return 0;
}
