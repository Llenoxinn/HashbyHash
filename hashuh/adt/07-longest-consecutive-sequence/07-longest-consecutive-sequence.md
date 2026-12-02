# 07. Longest Consecutive Sequence — Pure ADT Solution (LeetCode #128)

- **Difficulty:** Medium
- **ADT Used:** `HashTable` (`insert`, `search`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

`longestConsecutiveADT` inserts every number into `SetADT`, then for each number `x` only walks forward (`search(x + 1)`, `search(x + 2)`, ...) when `!set.search(x - 1)` (sequence start). Zero knowledge of how `search` or `insert` is implemented!

---

## Code

- [07-longest-consecutive-sequence.cpp](07-longest-consecutive-sequence.cpp)
