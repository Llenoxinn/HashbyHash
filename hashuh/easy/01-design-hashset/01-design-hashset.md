# 01. Design HashSet (LeetCode #705)

- **Difficulty:** Easy
- **Pattern:** Direct Hash Table Design (Separate Chaining vs. Linear Probing)
- **Reference:** [LeetCode 705 — Design HashSet](https://leetcode.com/problems/design-hashset/)

---

## Problem Statement

Design a **HashSet** without using any built-in hash table libraries. Implement:
- `add(key)`: Inserts `key` into the HashSet (if already present, do nothing — sets store unique keys).
- `contains(key)`: Returns `true` if `key` exists in the HashSet, `false` otherwise.
- `remove(key)`: Removes `key` from the HashSet if present (if absent, do nothing).

### Example
```text
add(1)         -> {1}
add(2)         -> {1, 2}
contains(1)    -> true
contains(3)    -> false
add(2)         -> {1, 2}  (duplicate ignored)
contains(2)    -> true
remove(2)      -> {1}
contains(2)    -> false
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"Design a HashSet/HashMap without built-in libraries"** or **"Support add / remove / contains in average $O(1)$"**, you are building the hash table engine itself:
1. A **hash function** that maps any integer key into a fixed array index `[0, cap - 1]`.
2. A **collision-resolution strategy** for when two distinct keys hash to the same index.

### Step 2: Why a Direct-Index Array Fails
You *could* allocate `bool present[1000001]` and index directly with `present[key]`.
- **Bottleneck:** If keys can be negative or range up to $10^9$, a direct array wastes gigabytes of RAM or crashes completely.
- **Fix:** Shrink the key space into a modest **prime capacity** `cap` (like `769` or `1009`) using modulo:
  ```cpp
  int hash(int key) {
      return ((key % cap) + cap) % cap; // safe even when key < 0
  }
  ```
  Why a **prime** capacity? Prime sizes break up regular patterns in keys (e.g., keys that are all multiples of 2, 4, or 10) so they spread evenly instead of piling into the same few buckets.

### Step 3: Pick a Collision-Resolution Strategy
When two keys land on the same index (e.g., `1 % 769 == 1` and `770 % 769 == 1`), you have two textbook options:

1. **Open Hashing (Separate Chaining)** — used in `01-design-hashset.cpp`:
   - Each slot `buckets[idx]` holds a dynamic list (`vector<int>`) of all keys that hashed to `idx`.
   - `add(key)`: Scan `buckets[idx]`. If `key` isn't there, `push_back(key)`.
   - `contains(key)`: Scan `buckets[idx]` for `key`.
   - `remove(key)`: Find `key` in `buckets[idx]`, overwrite it with `buckets[idx].back()`, and `pop_back()` for $O(1)$ removal within the bucket (order inside a bucket doesn't matter!).

2. **Closed Hashing (Linear Probing)** — used in `01-design-hashset-array.cpp`:
   - Every key lives inside one flat array `keys[MAX]`, paired with `state[MAX]` where each slot is `EMPTY (0)`, `OCCUPIED (1)`, or `DELETED (2)`.
   - On collision at `idx`, walk forward circularly: `pos = (idx + step) % MAX`.
   - **Critical Rule — Tombstones (`DELETED`):**
     Suppose `10` and `1019` both hash to slot `10` (`MAX = 1009`). `10` goes into slot `10`, and `1019` probes to slot `11`.
     Now we call `remove(10)`. If we reset slot `10` to `EMPTY`, then a later `contains(1019)` checks slot `10`, sees `EMPTY`, assumes `1019` was never inserted, and **wrongly returns `false`!**
     Instead, mark slot `10` as `DELETED` (a tombstone):
     - **`contains` / `remove`**: Skip over `DELETED` slots and keep probing; only stop early on `EMPTY`.
     - **`add`**: Remember the `firstDeleted` slot seen along the probe chain, **keep probing until `EMPTY`** (to guarantee `key` isn't already further down the chain!), then insert into `firstDeleted` if found, otherwise into the `EMPTY` slot.

### Step 4: Algorithm Blueprint (Linear Probing)
1. Compute `idx = ((key % MAX) + MAX) % MAX`.
2. **`add(key)`**:
   - Track `firstDeleted = -1`.
   - For `step = 0 .. MAX - 1`, `pos = (idx + step) % MAX`:
     - If `state[pos] == OCCUPIED` and `keys[pos] == key` -> already present, return.
     - If `state[pos] == DELETED` and `firstDeleted == -1` -> save `firstDeleted = pos`.
     - If `state[pos] == EMPTY` -> write `key` at `(firstDeleted != -1 ? firstDeleted : pos)` and mark `OCCUPIED`, then return.
3. **`contains(key)`**:
   - Probe `(idx + step) % MAX`:
     - Hit `EMPTY` -> return `false`.
     - Hit `OCCUPIED` with `keys[pos] == key` -> return `true`.
     - Hit `DELETED` -> keep going!
4. **`remove(key)`**:
   - Probe like `contains`; if found, set `state[pos] = DELETED`.

---

## Step-by-Step Dry-Run Trace

### Trace A: Linear Probing (`MAX = 1009`)
Operations: `add(10)`, `add(1019)`, `add(2028)`, `remove(10)`, `contains(2028)`, `add(3037)`
*(Notice `10 % 1009 = 10`, `1019 % 1009 = 10`, `2028 % 1009 = 10`, `3037 % 1009 = 10` — a 4-way collision!)*

| Step | Operation | Home `idx` | Probe Sequence | Slot 10 | Slot 11 | Slot 12 | Result / Action |
| :---: | :--- | :---: | :--- | :---: | :---: | :---: | :--- |
| 1 | `add(10)` | 10 | `10 (EMPTY)` | `10 (OCC)` | `EMPTY` | `EMPTY` | Placed at slot `10` |
| 2 | `add(1019)` | 10 | `10 (OCC:10)` -> `11 (EMPTY)` | `10 (OCC)` | `1019 (OCC)` | `EMPTY` | Collision at 10; placed at `11` |
| 3 | `add(2028)` | 10 | `10 (OCC)` -> `11 (OCC)` -> `12 (EMPTY)` | `10 (OCC)` | `1019 (OCC)` | `2028 (OCC)` | Placed at `12` |
| 4 | `remove(10)` | 10 | `10 (OCC:10)` | `DELETED` | `1019 (OCC)` | `2028 (OCC)` | Marked slot `10` as tombstone |
| 5 | `contains(2028)` | 10 | `10 (DEL)` -> `11 (1019)` -> `12 (2028!)` | `DELETED` | `1019 (OCC)` | `2028 (OCC)` | Skipped `DELETED`, returned **`true`** |
| 6 | `add(3037)` | 10 | `10 (DEL, save=10)` -> `11` -> `12` -> `13 (EMPTY)` | `3037 (OCC)` | `1019 (OCC)` | `2028 (OCC)` | Verified not duplicate, reused slot `10`! |

### Trace B: Separate Chaining (`cap = 769`)
| Step | Operation | Bucket `key % 769` | `buckets[1]` | `buckets[2]` | Notes |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 1 | `add(1)` | 1 | `[1]` | `[]` | Inserted |
| 2 | `add(2)` | 2 | `[1]` | `[2]` | Inserted |
| 3 | `add(770)` | 1 | `[1, 770]` | `[2]` | Collides with `1`, appended to bucket `1` |
| 4 | `remove(1)` | 1 | `[770]` | `[2]` | Swapped `1` with back (`770`) and popped |
| 5 | `contains(770)` | 1 | `[770]` | `[2]` | Found `770` -> **`true`** |

---

## Edge Cases & Common Pitfalls

1. **Inserting immediately at the first `DELETED` slot in `add()`:**
   - *Trap:* Suppose slot `10` is `DELETED` and slot `11` holds `1019`. If `add(1019)` immediately writes `1019` into slot `10` without probing to `EMPTY`, you now have **two copies of `1019`** in the table!
   - *Fix:* Always save `firstDeleted`, continue scanning until `EMPTY` (or finding a duplicate), and only write to `firstDeleted` once you confirm the key isn't already present.
2. **Negative keys with C++ `%`:**
   - In C++, `-5 % 1009 == -5`, which causes out-of-bounds array access! Always write `((key % cap) + cap) % cap`.
3. **Table completely full of `OCCUPIED` and `DELETED` slots:**
   - Bound your probe loop to `step < MAX` (never `while (state[pos] != EMPTY)`) so an almost-full table full of tombstones never infinite-loops.
4. **Removing a key that doesn't exist:**
   - Should silently do nothing without corrupting other entries.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`01-design-hashset.cpp`) | Pure Raw-Array C++ (`01-design-hashset-array.cpp`) |
| :--- | :--- | :--- |
| **Collision Strategy** | Separate Chaining (`vector<vector<int>>`) | Linear Probing (`int keys[MAX]`, `int state[MAX]`) |
| **Capacity** | `cap = 769` (buckets can grow beyond 769 total keys) | `MAX = 1009` (hard ceiling of 1009 keys) |
| **Deletion** | Swap-with-last + `pop_back()` inside bucket | Mark slot as `DELETED` tombstone |
| **Memory Layout** | Pointer-chasing across bucket vectors | Single contiguous flat arrays (cache-friendly) |

---

## Time & Space Complexity

- **Time Complexity:**
  - **Average Case:** $O(1)$ per `add`, `remove`, and `contains` when load factor $\alpha = n / \text{cap}$ stays low.
  - **Worst Case:** $O(n)$ if all $n$ keys collide into the same bucket or form one giant probe cluster.
- **Space Complexity:**
  - Separate Chaining: $O(\text{cap} + n)$ for bucket headers plus stored keys.
  - Linear Probing: $O(\text{MAX})$ fixed array storage.

---

## Implementations

- **Standard C++ (Separate Chaining):** [01-design-hashset.cpp](01-design-hashset.cpp)
- **Pure Raw-Array C++ (Linear Probing):** [01-design-hashset-array.cpp](01-design-hashset-array.cpp)
