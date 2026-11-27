# 02. Design HashMap (LeetCode #706)

- **Difficulty:** Easy
- **Reference:** [LeetCode 706 — Design HashMap](https://leetcode.com/problems/design-hashmap/)

---

## Problem Statement

Design a HashMap without using any built-in hash table libraries. Implement:
- `put(key, value)`: Inserts `(key, value)` or updates `value` if `key` already exists.
- `get(key)`: Returns the mapped `value`, or `-1` if `key` is not present.
- `remove(key)`: Removes the mapping for `key` if present.

---

## Pattern Recognition & Intuition

A HashMap extends a HashSet by storing `(key, value)` pairs instead of bare keys:
- **Update-on-duplicate:** Unlike a HashSet where duplicates are ignored, `put(key, value)` overwrites `val` when `key` is already in the bucket/probe chain.
- **Parallel Raw Arrays:** In C without STL, `keys[MAX]`, `vals[MAX]`, and `state[MAX]` at the same slot index keep memory flat and cache-friendly.

---

## Time & Space Complexity

- **Time Complexity:** Average $O(1)$ for `put`, `get`, and `remove`.
- **Space Complexity:** $O(\text{capacity} + n)$ for chaining; $O(\text{capacity})$ for linear probing.

---

## Implementations

- **Standard C++ (Separate Chaining):** [02-design-hashmap.cpp](02-design-hashmap.cpp)
- **Pure Raw-Array C++ (Linear Probing):** [02-design-hashmap-array.cpp](02-design-hashmap-array.cpp)
