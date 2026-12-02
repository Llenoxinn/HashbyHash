# 07. All O`one Data Structure (LeetCode #432)

- **Difficulty:** Hard (Design Abstraction)
- **Pattern:** HashMap (`key -> bucketIdx, posInBucket`) + Doubly Linked List of Count Buckets
- **Reference:** [LeetCode 432 — All O`one Data Structure](https://leetcode.com/problems/all-oone-data-structure/)

---

## Problem Statement

Design a data structure `AllOne` to store strings' counts with the ability to return the strings with **minimum** and **maximum** counts, where **every** operation runs in **$O(1)$ average time**:
- `inc(key)`: Increments the count of string `key` by `1` (or inserts with count `1` if absent).
- `dec(key)`: Decrements the count of `key` by `1` (removes `key` if its count reaches `0`).
- `getMaxKey()`: Returns one of the keys with the maximal count (or `""` if empty).
- `getMinKey()`: Returns one of the keys with the minimal count (or `""` if empty).

### Example
```text
inc("hello")
inc("hello")
getMaxKey() -> "hello"
getMinKey() -> "hello"
inc("leet")
getMaxKey() -> "hello"   (count 2)
getMinKey() -> "leet"    (count 1)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger — "O(1) inc/dec + O(1) min AND max"
A Heap / Priority Queue gives $O(\log n)$ `inc`/`dec`, NOT $O(1)$.
Why is $O(1)$ possible here? Because `inc` and `dec` ONLY change a count by **$\pm 1$**!
- Keep a **Doubly Linked List (DLL) of Count Buckets** sorted in strictly increasing order of `count` (`HEAD <-> [cnt=1] <-> [cnt=2] <-> ... <-> TAIL`).
- Because counts only move by `+1` or `-1`, the destination bucket is ALWAYS either the **immediate neighbor** (`next` / `prev`) or a brand-new bucket inserted right next to the current bucket! No searching needed!

### Step 2: How Every Sub-Operation Stays $O(1)$
1. **HashMap (`key -> {bucketIdx, posInBucket}`):** Finds any key's bucket and exact index inside that bucket in $O(1)$.
2. **Swap-With-Last Inside Each Bucket:** When moving `key` out of `bucket[b]`, swap it with `bucket[b].keys.back()`, pop in $O(1)$, and update the swapped key's `posInBucket` in the HashMap!
3. **Bucket Unlink & Free-List Recycling:** When `bucket[b].keys` becomes empty, unlink `b` from the DLL in $O(1)$ and push `b` onto a free-list for reuse.
4. **`getMinKey()` / `getMaxKey()`:** Simply read `buckets[head.next].keys[0]` and `buckets[tail.prev].keys[0]` in $O(1)$!

---

## Step-by-Step Dry-Run Trace

1. `inc("hello")` -> create bucket `[1: {"hello"}]`, DLL: `HEAD <-> [1:{"hello"}] <-> TAIL`
2. `inc("hello")` -> create `[2]`, move `"hello"`, unlink empty `[1]`: `HEAD <-> [2:{"hello"}] <-> TAIL`
3. `inc("leet")` -> `head.next` has count `2 != 1`, insert `[1]` after `HEAD`: `HEAD <-> [1:{"leet"}] <-> [2:{"hello"}] <-> TAIL`
4. `getMaxKey()` -> `tail.prev` is `[2]` -> **`"hello"`**
5. `getMinKey()` -> `head.next` is `[1]` -> **`"leet"`**
6. `dec("leet")` -> count hits `0`, erase `"leet"` from HashMap, unlink `[1]`: `HEAD <-> [2:{"hello"}] <-> TAIL`

---

## Edge Cases & Common Pitfalls

1. **Swap-with-last index update:**
   - When removing `key` at `pos` by swapping in `lastKey`, you MUST update `lastKey`'s `posInBucket = pos` in the HashMap (unless `pos == lastIdx`)!
2. **Empty structure:**
   - `buckets[head].next == tail` means zero keys -> both `getMaxKey()` and `getMinKey()` return `""`.
3. **Unlinking empty buckets:**
   - Never leave an empty bucket in the DLL, otherwise `getMinKey()` / `getMaxKey()` would inspect an empty bucket!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`07-all-oone-data-structure.cpp`) | Pure Raw-Array C++ (`07-all-oone-data-structure-array.cpp`) |
| :--- | :--- | :--- |
| **Key HashMap** | Separate-chaining `KeyLocMap` (`key -> bucketIdx, pos`) | Linear-probing `KeyLocMap` (`EMPTY` / `OCCUPIED` / `DELETED`) |
| **Bucket Storage** | Index-based DLL `vector<CountBucket>` + swap-with-last `vector<string>` | Fixed parallel arrays + swap-with-last `int keyIds[]` |

---

## Time & Space Complexity

- **`inc`, `dec`, `getMaxKey`, `getMinKey`:** $O(1)$ average time each ($O(|key|)$ for string hashing on `inc`/`dec`).
- **Space Complexity:** $O(N)$ for $N$ distinct active keys.

---

## Implementations

- **Standard C++:** [07-all-oone-data-structure.cpp](07-all-oone-data-structure.cpp)
- **Pure Raw-Array C++:** [07-all-oone-data-structure-array.cpp](07-all-oone-data-structure-array.cpp)
