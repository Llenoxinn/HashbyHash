# 02. Design HashMap (LeetCode #706)

- **Difficulty:** Easy
- **Pattern:** Direct Hash Table Design (Key-Value Mapping)
- **Reference:** [LeetCode 706 — Design HashMap](https://leetcode.com/problems/design-hashmap/)

---

## Problem Statement

Design a **HashMap** without using any built-in hash table libraries. Implement:
- `put(key, value)`: Inserts a `(key, value)` pair. If `key` already exists, **updates** its mapped `value`.
- `get(key)`: Returns the value mapped to `key`, or `-1` if `key` is not in the map.
- `remove(key)`: Removes `key` and its mapped value if present.

### Example
```text
put(1, 100)    -> {1: 100}
put(2, 200)    -> {1: 100, 2: 200}
get(1)         -> 100
get(3)         -> -1
put(2, 250)    -> {1: 100, 2: 250}  (overwrites existing value)
get(2)         -> 250
remove(2)      -> {1: 100}
get(2)         -> -1
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Just like **Design HashSet**, you need average $O(1)$ lookup, insert, and delete — except now each **unique key** carries an associated **payload (`value`)** that can be queried and overwritten.

### Step 2: How a HashMap Differs from a HashSet
Only two small design upgrades separate a HashMap from a HashSet:
1. **Payload Storage:**
   - In Separate Chaining: instead of `vector<vector<int>>`, store `vector<vector<Pair>>` where `struct Pair { int key; int val; };`.
   - In Linear Probing (Raw Arrays): store three **parallel arrays** indexed by the same slot `pos`:
     - `keys[pos]` — the key
     - `vals[pos]` — its mapped value
     - `state[pos]` — `EMPTY (0)`, `OCCUPIED (1)`, or `DELETED (2)`
2. **Update-on-Duplicate Semantics:**
   - In a HashSet, finding an existing `key` in `add()` means "do nothing."
   - In a HashMap, finding an existing `key` in `put(key, value)` means **"overwrite `vals[pos] = value` and return."**

### Step 3: Key Design Rule — Hash ONLY the Key, Never the Value
A classic beginner mistake is hashing `(key, value)` together. Remember: `get(key)` and `remove(key)` only receive `key`! Therefore, slot placement MUST depend strictly on `hash(key) = ((key % cap) + cap) % cap`.

### Step 4: Algorithm Blueprint
- **`put(key, value)`**:
  1. Compute `idx = hash(key)`.
  2. Search the bucket (chaining) or probe sequence until `EMPTY` (linear probing), recording `firstDeleted` if seen.
  3. If `key` is found -> update its `val = value` and return.
  4. Otherwise -> insert `(key, value)` at the end of the bucket, or at `firstDeleted` (else the `EMPTY` slot) and set `state = OCCUPIED`.
- **`get(key)`**:
  1. Compute `idx = hash(key)`.
  2. Scan the bucket / probe sequence (skipping `DELETED`, stopping at `EMPTY`).
  3. If `key` matches -> return `val`; otherwise return `-1`.
- **`remove(key)`**:
  1. Locate `key` via `hash(key)`.
  2. Chaining: swap with bucket's last element and `pop_back()`.
  3. Linear Probing: set `state[pos] = DELETED` (tombstone preserves reachability of colliding keys).

---

## Step-by-Step Dry-Run Trace (Linear Probing, `MAX = 1009`)

Operations from `02-design-hashmap-array.cpp`:
`put(5, 50)`, `put(1014, 75)`, `put(5, 55)`, `get(1014)`, `remove(5)`, `get(5)`, `get(1014)`
*(Notice `5 % 1009 == 5` and `1014 % 1009 == 5` — collision at slot `5`!)*

| Step | Operation | Home `idx` | Probe Path | Slot 5 | Slot 6 | Return / Effect |
| :---: | :--- | :---: | :--- | :---: | :---: | :--- |
| 1 | `put(5, 50)` | 5 | `5 (EMPTY)` | `5 -> 50 (OCC)` | `EMPTY` | Inserted `(5, 50)` at slot `5` |
| 2 | `put(1014, 75)` | 5 | `5 (OCC:5)` -> `6 (EMPTY)` | `5 -> 50 (OCC)` | `1014 -> 75 (OCC)` | Collided at 5, placed at slot `6` |
| 3 | `put(5, 55)` | 5 | `5 (OCC:5 match!)` | `5 -> 55 (OCC)` | `1014 -> 75 (OCC)` | Updated value of key `5` in-place |
| 4 | `get(1014)` | 5 | `5 (key=5)` -> `6 (key=1014!)` | `5 -> 55 (OCC)` | `1014 -> 75 (OCC)` | Returns **`75`** |
| 5 | `remove(5)` | 5 | `5 (OCC:5 match!)` | `DELETED` | `1014 -> 75 (OCC)` | Marked slot `5` as tombstone |
| 6 | `get(5)` | 5 | `5 (DEL)` -> `6 (1014)` -> `7 (EMPTY)` | `DELETED` | `1014 -> 75 (OCC)` | Hit `EMPTY` -> returns **`-1`** |
| 7 | `get(1014)` | 5 | `5 (DEL)` -> `6 (key=1014!)` | `DELETED` | `1014 -> 75 (OCC)` | Skipped tombstone -> returns **`75`** |

---

## Edge Cases & Common Pitfalls

1. **Storing `-1` as a sentinel inside `vals[]` instead of a separate `state[]` array:**
   - *Trap:* What if a user legitimately calls `put(7, -1)` or `put(7, 0)`? If you used `vals[i] == -1` to mean "empty," you couldn't distinguish "key missing" from "key mapped to -1" (nor distinguish `EMPTY` from `DELETED`).
   - *Fix:* Always maintain an explicit `state[MAX]` array (`EMPTY`, `OCCUPIED`, `DELETED`).
2. **Creating duplicate entries on update after a deletion:**
   - If slot `5` is `DELETED` and slot `6` holds `(1014, 75)`, calling `put(1014, 99)` MUST scan past slot `5` to find `1014` at slot `6` and update it there — otherwise you'd end up with two different values for `1014`!
3. **Forgetting to update BOTH `keys[target]` and `vals[target]` when reusing a `DELETED` slot:**
   - Stale values from the deleted entry would leak if you forgot to overwrite `vals[target]`.
4. **Negative keys:**
   - Always normalize with `((key % cap) + cap) % cap`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`02-design-hashmap.cpp`) | Pure Raw-Array C++ (`02-design-hashmap-array.cpp`) |
| :--- | :--- | :--- |
| **Bucket Structure** | `vector<vector<Pair>>` (`cap = 769`) | Three parallel arrays: `keys[1009]`, `vals[1009]`, `state[1009]` |
| **Collision Handling** | Separate Chaining | Linear Probing with `DELETED` tombstones |
| **Value Update** | Linear scan inside `buckets[idx]`, overwrite `.val` | Linear probe until key match, overwrite `vals[pos]` |
| **When to Prefer** | Unpredictable number of keys, frequent deletions | Strict no-STL / low-memory / cache-sensitive setups |

---

## Time & Space Complexity

- **Time Complexity:**
  - **Average Case:** $O(1)$ for `put`, `get`, and `remove`.
  - **Worst Case:** $O(n)$ when all keys collide into one bucket or probe cluster.
- **Space Complexity:**
  - Separate Chaining: $O(\text{cap} + n)$.
  - Linear Probing: $O(\text{MAX})$.

---

## Implementations

- **Standard C++ (Separate Chaining):** [02-design-hashmap.cpp](02-design-hashmap.cpp)
- **Pure Raw-Array C++ (Linear Probing):** [02-design-hashmap-array.cpp](02-design-hashmap-array.cpp)
