# 05. Group Anagrams — Pure ADT Solution (LeetCode #49)

- **Difficulty:** Medium
- **ADT Used:** `HashMap<string, int>` (`containsKey`, `get`, `put`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

`groupAnagramsADT` builds a canonical 26-letter signature string (`#c0#c1...#c25`) and uses `HashMap<string, int>` as a black box (`containsKey`, `get`, `put`) to map each signature to its `groups[]` index—working identically on both `HashMapChaining<string, int>` and `HashMapProbing<string, int>`.

---

## Code

- [05-group-anagrams.cpp](05-group-anagrams.cpp)
