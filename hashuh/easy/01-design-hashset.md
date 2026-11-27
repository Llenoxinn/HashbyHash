# 01. Design HashSet (LeetCode #705)

- **Difficulty:** Easy
- **Reference:** [LeetCode 705 — Design HashSet](https://leetcode.com/problems/design-hashset/)

---

## Problem Statement

Design a HashSet without using any built-in hash table libraries. Implement:
- `add(key)`: Inserts `key` into the HashSet.
- `contains(key)`: Returns `true` if `key` exists in the HashSet, `false` otherwise.
- `remove(key)`: Removes `key` from the HashSet if present.

---

## Pattern Recognition & Intuition

### Open Hashing vs. Closed Hashing
1. **Open Hashing (Separate Chaining):** Each array bucket stores a small list (or BST) of keys that share the same `key % cap`. Collisions append to that bucket; deletions swap-pop or unlink from the bucket.
2. **Closed Hashing (Linear Probing):** All keys live inside one flat array. On collision, probe `(idx + step) % MAX` until finding `EMPTY` or `DELETED`.

### Why Tombstones (`DELETED`) Matter in Linear Probing
If `remove(10)` overwrote slot `10` with `EMPTY`, a future `contains(1019)` (which collided at slot `10` and spilled to slot `11`) would hit `EMPTY` at slot `10` and wrongly return `false`! Marking slot `10` as `DELETED` tells lookups to **keep probing** while letting future insertions **reuse** that slot.

---

## Step-by-Step Trace (Linear Probing, `MAX = 1009`)

1. `add(10)` -> `10 % 1009 = 10` (slot 10 `EMPTY` -> store `10`, mark `OCCUPIED`).
2. `add(1019)` -> `1019 % 1009 = 10` (`OCCUPIED` by `10` -> probe slot `11` -> store `1019`).
3. `remove(10)` -> slot `10` becomes `DELETED` (tombstone).
4. `contains(1019)` -> checks slot `10` (`DELETED`, keep probing), checks slot `11` (`1019` found -> `true`).

---

## Time & Space Complexity

- **Time Complexity:** Average $O(1)$ per operation (worst-case $O(n)$ if all keys collide).
- **Space Complexity:** $O(\text{capacity} + n)$ for chaining; $O(\text{capacity})$ for linear probing.

---

## Implementations

- **Standard C++ (Separate Chaining):** [01-design-hashset.cpp](01-design-hashset.cpp)
- **Pure Raw-Array C++ (Linear Probing):** [01-design-hashset-array.cpp](01-design-hashset-array.cpp)
