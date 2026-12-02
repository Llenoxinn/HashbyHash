# 02. Contains Duplicate II — Pure ADT Solution (LeetCode #219)

- **Difficulty:** Easy
- **ADT Used:** `HashTable` (`insert`, `remove`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

`containsNearbyDuplicateADT` treats `SetADT` as a pure mathematical set of the last `k` items:
- `window.remove(nums[i - k - 1])` evicts the element leaving the window (even tombstones in `HashTableProbing` are handled completely inside the ADT!).
- `if (!window.insert(nums[i])) return true;` detects duplicates in one call (`insert` returns `false` when already present).

---

## Code

- [02-contains-duplicate-ii.cpp](02-contains-duplicate-ii.cpp)
