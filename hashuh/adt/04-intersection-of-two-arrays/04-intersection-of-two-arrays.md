# 04. Intersection of Two Arrays — Pure ADT Solution (LeetCode #349)

- **Difficulty:** Easy
- **ADT Used:** `HashTable` (`insert`, `remove`, `isEmpty`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

`intersectionADT` inserts `nums1` into `SetADT`, then consumes matches via `remove(x)` (returning `true` only the first time `x` is matched!) and stops early via `isEmpty()`. Zero internal bucket or state access.

---

## Code

- [04-intersection-of-two-arrays.cpp](04-intersection-of-two-arrays.cpp)
