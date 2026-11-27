# 04. Insert Delete GetRandom O(1) (LeetCode #380)

- **Difficulty:** Medium
- **Reference:** [LeetCode 380 — Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/)

---

## Problem Statement

Design a data structure supporting `insert(val)`, `remove(val)`, and `getRandom()` all in average $O(1)$ time.

---

## Pattern Recognition & Intuition

- **Why a Hash Table alone isn't enough:** `getRandom()` needs uniform $O(1)$ indexing over active items, which hash buckets with collisions/empty slots don't give directly.
- **Why an Array alone isn't enough:** `remove(val)` would need $O(n)$ linear search and $O(n)$ shifting.
- **Combined Abstraction (`HashMap + Array`):** Store elements densely in an array `vals`, and maintain `map[val] = index`. On `remove(val)`, **swap `vals[idx]` with `vals.back()`**, update `map[lastVal] = idx`, and shrink `vals` in $O(1)$!

---

## Time & Space Complexity

- **Time Complexity:** Average $O(1)$ for `insert`, `remove`, and `getRandom`.
- **Space Complexity:** $O(n)$.

---

## Implementations

- **Standard C++:** [04-insert-delete-getrandom-o1.cpp](04-insert-delete-getrandom-o1.cpp)
- **Pure Raw-Array C++:** [04-insert-delete-getrandom-o1-array.cpp](04-insert-delete-getrandom-o1-array.cpp)
