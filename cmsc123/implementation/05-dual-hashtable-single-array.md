# Part 1 — 05. Two HashTables in One Shared Array

- **Exam Style:** Part 1 — Implementation (modeled directly on CMSC 123 Exam 1C: *2 Queues in 1 Doubly-Linked List*!)
- **Prompt & Constraints:**
  > Implement a `DualHashTable` class that keeps **2 independent HashTables** inside **ONE shared backing array** of size `MAX`. Complete the class declaration and implement:
  > - `bool insert(int tableIndex, int data)`
  > - `bool search(int tableIndex, int data)`
  > - `bool remove(int tableIndex, int data)`
  > - `int getSize(int tableIndex)`
  >
  > **Constraints:**
  > 1. `tableIndex = 1` operates on HashTable 1; `tableIndex = 2` operates on HashTable 2.
  > 2. **Both tables may contain the exact same key independently** (e.g., `42` can exist in Table 1 without existing in Table 2, and removing `42` from Table 1 must NOT affect Table 2).
  > 3. **Space Sharing:** Do NOT hard-cap each table at `MAX / 2`! As long as `size1 + size2 < MAX`, either table must be able to insert (e.g., Table 1 can hold 1 item and Table 2 can hold `MAX - 1` items).
  > 4. All operations must run in **$O(1)$ average time**.

---

## How to Approach This on an Exam

### Step 1: Compare the Two Design Choices (Explain Why Choice B Wins!)
1. **Naive Fixed-Half Partition** (`[0 .. MAX/2 - 1]` for Table 1, `[MAX/2 .. MAX - 1]` for Table 2):
   - *Fails Constraint 3!* If Table 1 is empty and Table 2 tries to insert `MAX / 2 + 1` elements, it overflows even though half the array is completely empty!
2. **Unified Shared Probing Array with `owner[MAX]` Tag + Opposite Probing Directions:**
   - Store parallel arrays: `keys[MAX]`, `owner[MAX]` (`1` or `2`), `state[MAX]` (`EMPTY`, `OCCUPIED`, `DELETED`), plus `size1` and `size2`.
   - **Composite identity:** A stored entry matches a query `(tableIndex, x)` **if and only if**:
     ```cpp
     state[pos] == OCCUPIED && owner[pos] == tableIndex && keys[pos] == x
     ```
   - **Opposite-Direction Probing (Reduces Cross-Table Clustering!):**
     - Table 1 starts at `h1(x) = ((x % MAX) + MAX) % MAX` and probes **forward** (`+1`: `(idx + step) % MAX`).
     - Table 2 starts at `h2(x) = (MAX - 1) - (((x % MAX) + MAX) % MAX)` and probes **backward** (`-1`: `(idx - step + MAX) % MAX`).
   - Because both tables share the full `[0 .. MAX - 1]` array and stop only at `EMPTY` (skipping `DELETED` and skipping slots owned by the other table), `size1 + size2` can reach up to `MAX` seamlessly!

### Step 2: Unified Helper `probePos(int start, int step, int tableIndex)`
Instead of duplicating every method twice (`if (tableIndex == 1) ... else ...`), extract a 3-line helper:
```cpp
int startIndex(int tableIndex, int x) {
    int base = ((x % MAX) + MAX) % MAX;
    return (tableIndex == 1) ? base : (MAX - 1 - base);
}

int probePos(int start, int step, int tableIndex) {
    if (tableIndex == 1) return (start + step) % MAX;
    return (start - step + MAX) % MAX;
}
```
Now `insert`, `search`, and `remove` each take ONE clean loop for both tables — impossible to introduce copy-paste bugs between Table 1 and Table 2 during a timed exam!

---

## Step-by-Step Dry-Run Trace (`MAX = 11`)

Operations: `insert(1, 5)`, `insert(2, 5)`, `insert(1, 16)`, `remove(1, 5)`, `search(2, 5)`, `search(1, 16)`

| Op | `tableIndex` | Start Index | Probe Sequence | Action & Slot Written | `size1 / size2` |
| :--- | :-: | :-: | :--- | :--- | :---: |
| `insert(1, 5)` | 1 | `5 % 11 = 5` | `5 (EMPTY)` | Slot `5` = `(key=5, owner=1)` | `1 / 0` |
| `insert(2, 5)` | 2 | `10 - 5 = 5` | `5 (OCC, owner=1 != 2)` -> `4 (EMPTY)` | Collides with T1 at 5; probes `-1` to slot `4` = `(key=5, owner=2)` | `1 / 1` |
| `insert(1, 16)` | 1 | `16 % 11 = 5` | `5 (OCC: 5, T1)` -> `6 (EMPTY)` | Probes `+1` to slot `6` = `(key=16, owner=1)` | `2 / 1` |
| `remove(1, 5)` | 1 | `5` | `5 (OCC: 5, owner=1 match!)` | Slot `5` becomes `DELETED` | `1 / 1` |
| `search(2, 5)` | 2 | `5` | `5 (DEL)` -> `4 (OCC: 5, owner=2!)` | Skips tombstone at `5`, finds `(5, T2)` at `4` -> **`true`** | `1 / 1` |
| `search(1, 16)` | 1 | `5` | `5 (DEL)` -> `6 (OCC: 16, owner=1!)` | Skips tombstone at `5`, finds `(16, T1)` at `6` -> **`true`** | `1 / 1` |

---

## Common Exam Traps That Lose Points

1. **Forgetting to validate `tableIndex != 1 && tableIndex != 2`:**
   - Guard invalid `tableIndex` arguments cleanly (return `false` / `0`).
2. **Matching `keys[pos] == x` without checking `owner[pos] == tableIndex`:**
   - If you forget `owner[pos] == tableIndex`, then `insert(2, 5)` sees slot `5` (which belongs to Table 1!) and falsely rejects `5` as a duplicate!
3. **Negative index wrap-around when probing backward (`(start - step) % MAX`):**
   - In C++, `(2 - 5) % 11 == -3` -> segfault! Always add `+ MAX`: **`(start - step + MAX) % MAX`** (valid since `0 <= step < MAX`).
4. **Hard-splitting at `MAX / 2`:**
   - Fails whenever one table grows larger than half the shared array.

---

## Complexity Analysis

- **`insert` / `search` / `remove`:** $O(1)$ average time (when combined load factor `(size1 + size2) / MAX < 0.7`), $O(\text{MAX})$ worst case.
- **`getSize(tableIndex)`:** $O(1)$.
- **Space:** $O(\text{MAX})$ shared cleanly across both tables.

---

## Implementation

- **C++ Solution:** [05-dual-hashtable-single-array.cpp](05-dual-hashtable-single-array.cpp)
