# 08. Subarrays with K Different Integers — Pure ADT Solution (LeetCode #992)

- **Difficulty:** Hard
- **ADT Used:** `HashMap<int, int>` (`containsKey`, `get`, `put`, `remove`, `getSize`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

Because `HashMap` tracks its own `getSize()` and supports `remove(k)`, `atMostKADT` doesn't even need a separate `distinct` counter variable—`freq.getSize()` **is** the number of distinct integers currently in the window!
- Expanding `right`: `int c = freq.containsKey(x) ? freq.get(x) : 0; freq.put(x, c + 1);`
- Shrinking `left`: while `freq.getSize() > k`, decrement `freq.get(y)`; if it hits `0`, call `freq.remove(y)` so `freq.getSize()` drops by 1!

---

## Code

- [08-subarrays-with-k-different-integers.cpp](08-subarrays-with-k-different-integers.cpp)
