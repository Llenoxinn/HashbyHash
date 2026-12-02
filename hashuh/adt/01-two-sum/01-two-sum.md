# 01. Two Sum — Pure ADT Solution (LeetCode #1)

- **Difficulty:** Easy
- **ADT Used:** `HashMap<int, int>` (`containsKey`, `get`, `put`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

The `twoSumADT` function knows **nothing** about buckets, linked lists, probe arrays, or modulo hashing. It accepts any `MapADT` implementing the standard contract:
- `containsKey(k)`
- `get(k)`
- `put(k, v)`

Running `twoSumADT<HashMapChaining<int, int>>` and `twoSumADT<HashMapProbing<int, int>>` executes the **exact same function** on two completely different hash table implementations!

---

## Code

- [01-two-sum.cpp](01-two-sum.cpp)
