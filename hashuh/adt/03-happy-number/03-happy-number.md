# 03. Happy Number — Pure ADT Solution (LeetCode #202)

- **Difficulty:** Easy
- **ADT Used:** `HashTable` (`search`, `insert`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

`isHappyADT` checks cycle membership purely through `seen.search(n)` and `seen.insert(n)` (or `while (n != 1 && seen.insert(n))`), completely decoupled from whether `seen` uses chaining or probing.

---

## Code

- [03-happy-number.cpp](03-happy-number.cpp)
