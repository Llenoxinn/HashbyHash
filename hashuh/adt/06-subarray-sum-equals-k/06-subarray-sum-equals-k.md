# 06. Subarray Sum Equals K — Pure ADT Solution (LeetCode #560)

- **Difficulty:** Medium *(Solved on LeetCode: `Acetylsphae`)*
- **ADT Used:** `HashMap<int, int>` (`containsKey`, `get`, `put`)
- **Shared Header:** [`hash_adt.hpp`](../hash_adt.hpp)

---

## ADT-Only Principle

Notice how prefix-sum counting does **not** need a special `increment()` method inside the hash table! Using only the standard `MapADT` contract:
```cpp
if (seen.containsKey(sum - k)) ans += seen.get(sum - k);
int cur = seen.containsKey(sum) ? seen.get(sum) : 0;
seen.put(sum, cur + 1);
```
Both `HashMapChaining<int, int>` and `HashMapProbing<int, int>` run the exact same code!

---

## Code

- [06-subarray-sum-equals-k.cpp](06-subarray-sum-equals-k.cpp)
