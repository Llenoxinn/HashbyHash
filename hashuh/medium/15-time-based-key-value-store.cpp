#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct TimeVal {
    int ts;
    string val;
};

struct KeyTimeline {
    string key;
    vector<TimeVal> history;
};

// Custom Separate-Chaining TimeMap (HashMap + Binary Search)
class TimeMap {
private:
    int cap;
    vector<vector<KeyTimeline>> buckets;

    int hash(string key) {
        long long h = 0;
        for (int i = 0; i < (int)key.size(); i++) {
            h = (h * 131 + (unsigned char)key[i]) % cap;
        }
        return (int)h;
    }

public:
    TimeMap() {
        cap = 1009;
        buckets.resize(cap);
    }

    void set(string key, string value, int timestamp) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                TimeVal tv;
                tv.ts = timestamp;
                tv.val = value;
                buckets[b][i].history.push_back(tv);
                return;
            }
        }
        KeyTimeline kt;
        kt.key = key;
        TimeVal tv;
        tv.ts = timestamp;
        tv.val = value;
        kt.history.push_back(tv);
        buckets[b].push_back(kt);
    }

    string get(string key, int timestamp) {
        int b = hash(key);
        for (int i = 0; i < (int)buckets[b].size(); i++) {
            if (buckets[b][i].key == key) {
                vector<TimeVal>& hist = buckets[b][i].history;
                int n = (int)hist.size();
                if (n == 0 || timestamp < hist[0].ts) return "";
                if (timestamp >= hist[n - 1].ts) return hist[n - 1].val;

                int lo = 0;
                int hi = n - 1;
                int ans = -1;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (hist[mid].ts <= timestamp) {
                        ans = mid;
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                return (ans == -1) ? "" : hist[ans].val;
            }
        }
        return "";
    }
};

int main() {
    TimeMap tm;
    tm.set("foo", "bar", 1);
    cout << "get(foo, 1): " << tm.get("foo", 1) << "\n";
    cout << "get(foo, 3): " << tm.get("foo", 3) << "\n";
    tm.set("foo", "bar2", 4);
    cout << "get(foo, 4): " << tm.get("foo", 4) << "\n";
    cout << "get(foo, 5): " << tm.get("foo", 5) << "\n";
    cout << "get(foo, 0): \"" << tm.get("foo", 0) << "\"\n";

    tm.set("foo", "bar3", 10);
    cout << "get(foo, 6): " << tm.get("foo", 6) << "\n";
    cout << "get(missing, 1): \"" << tm.get("missing", 1) << "\"\n";
    return 0;
}
