#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct MapPair {
    int key;
    int val;
};

// Custom Separate-Chaining HashMap for character mapping
class CharMap {
private:
    int cap;
    vector<vector<MapPair>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    CharMap() {
        cap = 67;
        buckets.resize(cap);
    }

    int get(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) return buckets[idx][i].val;
        }
        return -1;
    }

    void put(int key, int val) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i].key == key) {
                buckets[idx][i].val = val;
                return;
            }
        }
        MapPair p;
        p.key = key;
        p.val = val;
        buckets[idx].push_back(p);
    }
};

bool isIsomorphic(string s, string t) {
    if (s.size() != t.size()) return false;

    CharMap sToT;
    CharMap tToS;

    for (int i = 0; i < (int)s.size(); i++) {
        int a = (unsigned char)s[i];
        int b = (unsigned char)t[i];

        int mappedB = sToT.get(a);
        int mappedA = tToS.get(b);

        if ((mappedB != -1 && mappedB != b) || (mappedA != -1 && mappedA != a)) {
            return false;
        }
        sToT.put(a, b);
        tToS.put(b, a);
    }
    return true;
}

int main() {
    cout << "egg vs add: " << (isIsomorphic("egg", "add") ? "true" : "false") << "\n";
    cout << "foo vs bar: " << (isIsomorphic("foo", "bar") ? "true" : "false") << "\n";
    cout << "paper vs title: " << (isIsomorphic("paper", "title") ? "true" : "false") << "\n";
    cout << "badc vs baba: " << (isIsomorphic("badc", "baba") ? "true" : "false") << "\n";
    return 0;
}
