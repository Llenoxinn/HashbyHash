# CMSC 123 — Mock Long Exam Solutions & Grading Guide

Complete solutions, key reasoning, and common deduction traps for [hashing-long-exam.md](hashing-long-exam.md).

---

## Part 1 (50 points) — Implementation Solutions

### 1A. Sorted Chaining Insert Without Calling `search()` (15 points)
```cpp
bool HashTable::insert(int x) {
    int idx = ((x % MAX) + MAX) % MAX;
    Node *prev = nullptr;
    Node *curr = table[idx];

    while (curr != nullptr && curr->data < x) {
        prev = curr;
        curr = curr->next;
    }

    // Reject duplicate BEFORE allocating a Node (prevents memory leak!)
    if (curr != nullptr && curr->data == x) {
        return false;
    }

    Node *newNode = new Node(x);
    newNode->next = curr;
    if (prev == nullptr) {
        table[idx] = newNode; // empty bucket OR new smallest element
    } else {
        prev->next = newNode; // middle OR tail insertion
    }
    size++;
    return true;
}
```
**Grading Breakdown (15 pts):**
- Negative-safe hash `((x % MAX) + MAX) % MAX`: **2 pts**
- Single-pass `prev`/`curr` walk stopping at `curr->data >= x` (no `search()` call): **4 pts**
- Duplicate rejection before `new Node` (no leak): **3 pts**
- Correct head (`prev == nullptr`) AND middle/tail (`prev != nullptr`) pointer wiring: **4 pts**
- Updating `size++` and returning `true`/`false`: **2 pts**

*(Full runnable code & trace: [`01-sorted-chaining-hashtable.md`](../implementation/01-sorted-chaining-hashtable.md))*

---

### 1B. Direct Destructor — No Calling `remove()` (5 points)
```cpp
HashTable::~HashTable() {
    for (int i = 0; i < MAX; i++) {
        Node *curr = table[i];
        while (curr != nullptr) {
            Node *nextNode = curr->next; // save BEFORE delete!
            delete curr;
            curr = nextNode;
        }
        table[i] = nullptr;
    }
    size = 0;
}
```
**Grading Breakdown (5 pts):**
- Iterates all `0 .. MAX - 1` buckets: **1 pt**
- Saves `curr->next` before `delete curr` (no use-after-free): **2 pts**
- Sets `table[i] = nullptr` and `size = 0`, zero helper calls, $O(1)$ space: **2 pts**

---

### 1C. Two HashTables in One Shared Array (20 points)

**Class Declaration (5 points):**
```cpp
class DualHashTable {
private:
    int keys[MAX];
    int owner[MAX];  // 1 or 2 (identifies which table owns slot pos)
    int state[MAX];  // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
    int size1;
    int size2;

    int startIndex(int tableIndex, int x) {
        int base = ((x % MAX) + MAX) % MAX;
        return (tableIndex == 1) ? base : (MAX - 1 - base);
    }

    int probePos(int start, int step, int tableIndex) {
        if (tableIndex == 1) return (start + step) % MAX;
        return (start - step + MAX) % MAX;
    }
public:
    DualHashTable();
    bool insert(int tableIndex, int data);
    bool search(int tableIndex, int data);
    bool remove(int tableIndex, int data);
};
```

**Constructor + `insert` / `search` / `remove` (5 pts each = 15 points):**
```cpp
DualHashTable::DualHashTable() {
    size1 = 0;
    size2 = 0;
    for (int i = 0; i < MAX; i++) {
        keys[i] = 0;
        owner[i] = 0;
        state[i] = 0; // EMPTY
    }
}

bool DualHashTable::insert(int tableIndex, int data) {
    if (tableIndex != 1 && tableIndex != 2) return false;
    if (size1 + size2 == MAX) return false;

    int start = startIndex(tableIndex, data);
    int firstDeleted = -1;

    for (int step = 0; step < MAX; step++) {
        int pos = probePos(start, step, tableIndex);
        if (state[pos] == 1) { // OCCUPIED
            if (owner[pos] == tableIndex && keys[pos] == data) return false;
        } else if (state[pos] == 2) { // DELETED
            if (firstDeleted == -1) firstDeleted = pos;
        } else { // EMPTY
            int target = (firstDeleted != -1) ? firstDeleted : pos;
            keys[target] = data;
            owner[target] = tableIndex;
            state[target] = 1;
            if (tableIndex == 1) size1++; else size2++;
            return true;
        }
    }

    if (firstDeleted != -1) {
        keys[firstDeleted] = data;
        owner[firstDeleted] = tableIndex;
        state[firstDeleted] = 1;
        if (tableIndex == 1) size1++; else size2++;
        return true;
    }
    return false;
}

bool DualHashTable::search(int tableIndex, int data) {
    if (tableIndex != 1 && tableIndex != 2) return false;
    int start = startIndex(tableIndex, data);
    for (int step = 0; step < MAX; step++) {
        int pos = probePos(start, step, tableIndex);
        if (state[pos] == 0) return false;
        if (state[pos] == 1 && owner[pos] == tableIndex && keys[pos] == data) return true;
    }
    return false;
}

bool DualHashTable::remove(int tableIndex, int data) {
    if (tableIndex != 1 && tableIndex != 2) return false;
    int start = startIndex(tableIndex, data);
    for (int step = 0; step < MAX; step++) {
        int pos = probePos(start, step, tableIndex);
        if (state[pos] == 0) return false;
        if (state[pos] == 1 && owner[pos] == tableIndex && keys[pos] == data) {
            state[pos] = 2; // DELETED tombstone
            owner[pos] = 0;
            if (tableIndex == 1) size1--; else size2--;
            return true;
        }
    }
    return false;
}
```
*(Full runnable code & trace: [`05-dual-hashtable-single-array.md`](../implementation/05-dual-hashtable-single-array.md))*

---

### 1D. Zero-Allocation Pointer-Transfer `rehash()` (10 points)
```cpp
void HashTable::rehash() {
    int oldCap = capacity;
    Node **oldTable = table;

    int newCap = nextPrime(oldCap * 2);
    Node **newTable = new Node*[newCap];
    for (int i = 0; i < newCap; i++) {
        newTable[i] = nullptr;
    }

    // MUST update capacity & table BEFORE recomputing hashes!
    capacity = newCap;
    table = newTable;

    for (int i = 0; i < oldCap; i++) {
        Node *curr = oldTable[i];
        while (curr != nullptr) {
            Node *nextNode = curr->next;              // 1. preserve rest of chain
            int newIdx = ((curr->data % capacity) + capacity) % capacity;
            curr->next = table[newIdx];               // 2. relink existing Node* directly
            table[newIdx] = curr;
            curr = nextNode;                          // 3. advance
        }
    }

    delete[] oldTable; // free ONLY the old bucket array (NOT the moved nodes!)
}
```
**Key Traps Checked:**
- Updating `capacity` before hashing; saving `curr->next` before relinking; NOT changing `size`; using `delete[] oldTable` (not `delete`).

*(Full runnable code & trace: [`04-dynamic-rehash-table.md`](../implementation/04-dynamic-rehash-table.md))*

---

## Part 2 (50 points) — Application Solutions

### 2A. Keep Only Strictly Unique Elements in Order (15 points)
**Key Insight:** Unlike simple deduplication (which keeps the *first* copy of a duplicate), here you don't know if `4` will repeat later until you have scanned the **entire** queue!
So do **2 fixed-count passes** of `n = q.getSize()` rotations:
- **Pass 1:** Rotate all `n` items through `q` (preserving `q` completely!), counting frequencies in `HashMap freq`.
- **Pass 2:** Rotate all `n` items again; re-enqueue `x` **ONLY if `freq.get(x) == 1`**!

```cpp
void keepStrictlyUnique(Queue& q) {
    HashMap freq;
    int n = q.getSize();

    // Pass 1: count frequency of every element while restoring q's exact order
    for (int i = 0; i < n; i++) {
        int x = q.front();
        q.dequeue();
        int cur = freq.containsKey(x) ? freq.get(x) : 0;
        freq.put(x, cur + 1);
        q.enqueue(x);
    }

    // Pass 2: keep ONLY elements whose total count == 1
    for (int i = 0; i < n; i++) {
        int x = q.front();
        q.dequeue();
        if (freq.get(x) == 1) {
            q.enqueue(x);
        }
    }
}
```
- **Complexity:** $2n$ queue operations + $2n$ `HashMap` lookups/updates = **$O(n)$ average time**, $O(n)$ space!

---

### 2B. Count Missing Integers in a Range (10 points)
```cpp
int countMissingInRange(int arr[], int n, int low, int high) {
    if (low > high) return 0;

    HashTable present;
    for (int i = 0; i < n; i++) {
        if (arr[i] >= low && arr[i] <= high) {
            present.insert(arr[i]); // optional range filter saves table space!
        }
    }

    int missing = 0;
    for (int v = low; v <= high; v++) {
        if (!present.search(v)) {
            missing++;
        }
    }
    return missing;
}
```
*(Even slicker $O(n)$ shortcut using `getSize()`! Once you filter `arr[i] >= low && arr[i] <= high` into `HashTable present` — which rejects duplicates — the number of distinct range values present is literally `present.getSize()`, so the answer is simply **`(high - low + 1) - present.getSize()`** in **$O(n)$ time** without even looping `low .. high`! Both answers earn full credit!)*

---

### 2C. `isSubset(List& a, List& b)` + Full Complexity Analysis (10 points)

**Code (5 points):**
```cpp
bool isSubset(List& a, List& b) {
    HashTable setB;
    int m = b.getSize();
    int n = a.getSize();

    for (int j = 0; j < m; j++) {
        setB.insert(b.getItem(j));
    }
    for (int i = 0; i < n; i++) {
        if (!setB.search(a.getItem(i))) {
            return false;
        }
    }
    return true;
}
```

**Written Complexity Analysis (5 points — state BOTH `List` cost and `HashTable` cost!):**
1. **Effect of `List` Implementation (`getItem(i)` inside both loops):**
   - **Array / Vector:** `getItem(k)` is **$O(1)$** random access -> total `List` traversal cost is **$O(n + m)$**.
   - **Linked List:** `getItem(k)` walks from `head` in **$O(k)$** time -> `b` loop costs $\sum_{j=0}^{m-1} O(j) = O(m^2)$ and `a` loop costs $O(n^2)$ -> total `List` traversal cost is **$O(n^2 + m^2)$**, dominating the entire runtime even when `HashTable` is $O(1)$! *(Note: rotating with `getItem(0)` + `pop_front()` + `push_back()` fixes Linked List to $O(n + m)$, at the cost of making Array $O(n^2 + m^2)$!)*
2. **Effect of `HashTable` Implementation ($m$ inserts + up to $n$ searches, assuming Array/Vector `List`):**
   - **(a) Linear Probing:**
     - *Average Case ($\alpha < 0.7$):* $O(1)$ per `insert`/`search` -> **$O(n + m)$**.
     - *Worst Case (severe primary clustering / all keys collide):* $O(m)$ per op -> **$O(m^2 + n \cdot m)$**.
   - **(b) Separate Chaining — Linked Lists:**
     - *Average Case ($\alpha = m / \text{MAX} = O(1)$):* $O(1 + \alpha) = O(1)$ per op -> **$O(n + m)$**.
     - *Worst Case (all $m$ elements of `b` hash to 1 bucket):* chain length is $m$, so $m$ inserts cost $O(m^2)$ and $n$ searches cost $O(n \cdot m)$ -> **$O(m^2 + n \cdot m)$**.
   - **(c) Separate Chaining — Unbalanced BSTs (`hash.cpp`):**
     - *Average Case:* $O(1 + \log \alpha) = O(1)$ per op -> **$O(n + m)$**.
     - *Worst Case (all $m$ keys of `b` hash to 1 bucket AND arrive in sorted order):* BST degenerates into a linked list of height $m$ -> **$O(m^2 + n \cdot m)$**. *(If balanced AVL/RB BSTs were used instead, worst case improves to $O((n + m) \log m)$!)*

---

### 2D. Capitol Broadcast — First Non-Repeating Tribute Code (15 points)
```cpp
string firstUniqueStream(string stream) {
    HashMap freq;
    Queue candidates;
    string out = "";

    for (int i = 0; i < (int)stream.size(); i++) {
        char ch = stream[i];
        int key = (unsigned char)ch;
        int newCount = (freq.containsKey(key) ? freq.get(key) : 0) + 1;
        freq.put(key, newCount);

        if (newCount == 1) {
            candidates.enqueue(key);
        }

        while (!candidates.isEmpty() && freq.get(candidates.front()) > 1) {
            candidates.dequeue();
        }

        if (candidates.isEmpty()) {
            out += '#';
        } else {
            out += (char)candidates.front();
        }
    }
    return out;
}
```
**Why it runs in $O(n)$ average time:**
- Each character is enqueued **at most once** (`newCount == 1`) and dequeued **at most once** inside the `while` loop, so total queue operations across the entire stream are $\le 2n$.
- Each `HashMap` lookup/update takes $O(1)$ average time -> **$O(n)$ average time total**!

*(Full runnable code & trace: [`04-first-non-repeating-stream.md`](../application/04-first-non-repeating-stream.md))*
