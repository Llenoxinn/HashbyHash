# Hashuh ADT — Black-Box ADT LeetCode Solutions

This subfolder puts **Abstract Data Type (ADT) separation** front and center: every LeetCode function here is written **once** as a black-box consumer of a fixed public contract—and runs identically on **both** **Separate Chaining** (`HashTableChaining` / `HashMapChaining`) and **Linear Probing with Rehashing** (`HashTableProbing` / `HashMapProbing`) from [`hash_adt.hpp`](hash_adt.hpp).

---

## Standard Public ADT Contracts

| `HashTable` (Set ADT) | `HashMap<K, V>` (Map ADT) |
| :--- | :--- |
| `insert(int x)` -> `bool` | `put(K key, V val)` -> `void` |
| `remove(int x)` -> `bool` | `get(K key)` -> `V` |
| `search(int x)` -> `bool` | `containsKey(K key)` -> `bool` |
| `getSize()` -> `int` | `remove(K key)` -> `bool` |
| `isEmpty()` -> `bool` | `getSize()` -> `int`, `isEmpty()` -> `bool` |

*(Matches the Part 2 black-box ADT rules in [`cmsc123/`](../../cmsc123/README.md): solution functions never touch buckets, probe arrays, `state[]`, or hash functions.)*

---

## ADT Problem Index (8)

| # | Problem | Guide | C++ Code | ADT Operations Used |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Two Sum (LC #1) | [Guide](01-two-sum/01-two-sum.md) | [Code](01-two-sum/01-two-sum.cpp) | `HashMap`: `containsKey`, `get`, `put` |
| 02 | Contains Duplicate II (LC #219) | [Guide](02-contains-duplicate-ii/02-contains-duplicate-ii.md) | [Code](02-contains-duplicate-ii/02-contains-duplicate-ii.cpp) | `HashTable`: `insert`, `remove` |
| 03 | Happy Number (LC #202) | [Guide](03-happy-number/03-happy-number.md) | [Code](03-happy-number/03-happy-number.cpp) | `HashTable`: `search`, `insert` |
| 04 | Intersection of Two Arrays (LC #349) | [Guide](04-intersection-of-two-arrays/04-intersection-of-two-arrays.md) | [Code](04-intersection-of-two-arrays/04-intersection-of-two-arrays.cpp) | `HashTable`: `insert`, `remove`, `isEmpty` |
| 05 | Group Anagrams (LC #49) | [Guide](05-group-anagrams/05-group-anagrams.md) | [Code](05-group-anagrams/05-group-anagrams.cpp) | `HashMap<string, int>`: `containsKey`, `get`, `put` |
| 06 | Subarray Sum Equals K (LC #560) *(Acetylsphae)* | [Guide](06-subarray-sum-equals-k/06-subarray-sum-equals-k.md) | [Code](06-subarray-sum-equals-k/06-subarray-sum-equals-k.cpp) | `HashMap<int, int>`: `containsKey`, `get`, `put` |
| 07 | Longest Consecutive Sequence (LC #128) | [Guide](07-longest-consecutive-sequence/07-longest-consecutive-sequence.md) | [Code](07-longest-consecutive-sequence/07-longest-consecutive-sequence.cpp) | `HashTable`: `insert`, `search` |
| 08 | Subarrays with K Different Integers (LC #992) | [Guide](08-subarrays-with-k-different-integers/08-subarrays-with-k-different-integers.md) | [Code](08-subarrays-with-k-different-integers/08-subarrays-with-k-different-integers.cpp) | `HashMap<int, int>`: `containsKey`, `get`, `put`, `remove`, `getSize` |

---

## Compiling & Running Any ADT Solution

```powershell
g++ -std=c++17 -Wall -Wextra hashuh/adt/01-two-sum/01-two-sum.cpp -o adt_twosum.exe
.\adt_twosum.exe
```
