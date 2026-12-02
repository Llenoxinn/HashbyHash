# 08. Intersection of Two Arrays (LeetCode #349)

- **Difficulty:** Easy
- **Pattern:** HashSet Membership + Consume-on-Match Deduplication
- **Reference:** [LeetCode 349 — Intersection of Two Arrays](https://leetcode.com/problems/intersection-of-two-arrays/)

---

## Problem Statement

Given two integer arrays `nums1` and `nums2`, return an array of their **intersection**. Each element in the result must be **unique**, and you may return the result in **any order**.

### Examples
```text
Input:  nums1 = [1, 2, 2, 1], nums2 = [2, 2]
Output: [2]

Input:  nums1 = [4, 9, 5], nums2 = [9, 4, 9, 8, 4]
Output: [9, 4]   (or [4, 9])
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks for:
- *"Common elements between two unsorted arrays"*
- *"Each element in the output must be unique"*

Think **HashSet**! Instead of checking every element of `nums2` against every element of `nums1` in $O(n \cdot m)$ (or sorting both in $O(n \log n + m \log m)$), convert `nums1` into a **HashSet** so every lookup from `nums2` takes $O(1)$ average time!

### Step 2: How to Guarantee Unique Output Without Building a Second HashSet!
Suppose `nums1 = [4, 9, 5]` and `nums2 = [9, 4, 9, 8, 4]`.
After putting `nums1` into `set1 = {4, 9, 5}`:
- Naive approach: create a **second** HashSet `resultSet` so when `9` appears twice in `nums2`, you don't emit `[9, 4, 9, 4]`.
- **Cleaner Single-Set Trick (`erase-on-match`):**
  When scanning `x` in `nums2`:
  - If `set1.contains(x)` is `true`:
    1. Append `x` to `result`.
    2. **Immediately `set1.remove(x)`!**
  - Now when the second `9` shows up in `nums2`, `set1.contains(9)` is **`false`**! You get deduplication for free with only ONE HashSet!

### Step 3: Optimize Space by Hashing the Smaller Array
If `nums1` has 1,000,000 elements and `nums2` has 5 elements, build the HashSet from the **smaller** array so extra memory is $O(\min(n, m))$ instead of $O(\max(n, m))$.

### Step 4: Algorithm Blueprint
1. Insert all elements of `nums1` into `IntSet s`.
2. Initialize an empty `result` list.
3. For each `x` in `nums2`:
   - If `s.removeIfPresent(x)` returns `true`:
     - Append `x` to `result`.
4. Return `result`.

*(Notice how combining `contains` + `remove` into `bool removeIfPresent(int key)` hashes and probes each element of `nums2` only **once** instead of twice!)*

---

## Step-by-Step Dry-Run Trace

Input: `nums1 = [4, 9, 5]`, `nums2 = [9, 4, 9, 8, 4]`

### Pass 1: Build HashSet from `nums1`
- Insert `4` -> `s = {4}`
- Insert `9` -> `s = {4, 9}`
- Insert `5` -> `s = {4, 9, 5}`

### Pass 2: Scan `nums2` with `removeIfPresent(x)`
| Step (`i`) | `x = nums2[i]` | Found in `s`? | Action on `s` | `result` After Step |
| :---: | :---: | :---: | :--- | :--- |
| 0 | `9` | **Yes** | Remove `9` -> `s = {4, 5}` | `[9]` |
| 1 | `4` | **Yes** | Remove `4` -> `s = {5}` | `[9, 4]` |
| 2 | `9` | No *(already removed!)* | None | `[9, 4]` |
| 3 | `8` | No | None | `[9, 4]` |
| 4 | `4` | No *(already removed!)* | None | `[9, 4]` |

Final Output: **`[9, 4]`**!

---

## Edge Cases & Common Pitfalls

1. **Forgetting `DELETED` tombstones in Linear Probing when using `removeIfPresent`:**
   - *Trap:* In `08-intersection-of-two-arrays-array.cpp`, we call `removeIfPresent(x)`! If removing a key set `state[pos] = EMPTY` instead of `DELETED`, any colliding key sitting further down the probe chain would become **unreachable** and missed from the intersection!
   - *Fix:* Always mark removed slots as `DELETED` (tombstone) in open addressing!
2. **Emitting duplicates when `nums2` has repeats:**
   - Forgetting to remove matched keys (or deduplicate) turns `[4, 9, 5] ∩ [9, 4, 9, 8, 4]` into `[9, 4, 9, 4]` instead of `[9, 4]`.
3. **Disjoint arrays (`[1, 2]` and `[3, 4]`):**
   - Nothing matches -> returns empty array `[]`.
4. **Negative numbers or `0`:**
   - Handled cleanly by `((key % cap) + cap) % cap` and explicit `state[]` flags (never using `0` as an empty sentinel).

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`08-intersection-of-two-arrays.cpp`) | Pure Raw-Array C++ (`08-intersection-of-two-arrays-array.cpp`) |
| :--- | :--- | :--- |
| **HashSet Type** | Separate Chaining (`vector<vector<int>>`, `cap = 1009`) | Linear Probing (`keys[1009]`, `state[1009]` with `EMPTY/OCCUPIED/DELETED`) |
| **Consume-on-Match** | Swap-with-back + `pop_back()` inside bucket | Mark `state[pos] = DELETED` tombstone |
| **Output Mechanism** | Returns `vector<int>` | Writes into `out[]` and returns `outLen` |

---

## Time & Space Complexity

- **Time Complexity:** $O(n + m)$ average — $O(n)$ to build the HashSet from `nums1` plus $O(m)$ to probe and consume matches from `nums2`.
- **Space Complexity:** $O(n)$ for the HashSet (or $O(\min(n, m))$ if hashing the shorter array), plus output storage.

---

## Implementations

- **Standard C++:** [08-intersection-of-two-arrays.cpp](08-intersection-of-two-arrays.cpp)
- **Pure Raw-Array C++:** [08-intersection-of-two-arrays-array.cpp](08-intersection-of-two-arrays-array.cpp)
