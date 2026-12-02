# 03. Two Sum (LeetCode #1)

- **Difficulty:** Easy
- **Pattern:** Complement Lookup (`value -> index`)
- **Reference:** [LeetCode 1 — Two Sum](https://leetcode.com/problems/two-sum/)

---

## Problem Statement

Given an array of integers `nums` and an integer `target`, return the **indices** of the two distinct elements that add up to `target`. You may assume each input has exactly one solution, and you cannot use the same element twice.

### Examples
```text
Input:  nums = [2, 7, 11, 15], target = 9
Output: [0, 1]   (because nums[0] + nums[1] == 2 + 7 == 9)

Input:  nums = [3, 3], target = 6
Output: [0, 1]   (same value at two different indices!)

Input:  nums = [-3, 4, 3, 90], target = 0
Output: [0, 2]   (handles negative numbers)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Look for the phrase **"two numbers that add up to `target`"** (or "a pair with difference/sum equal to `K`") on an **unsorted** array where you must return **original indices**.
- Sorting would destroy the original indices (unless you copy index pairs) and still takes $O(n \log n)$.
- Hashing gives $O(n)$ in a single pass!

### Step 2: Start with Brute Force & Isolate the Bottleneck
Brute force checks every pair `(i, j)`:
```text
for i from 0 to n - 1:
    for j from 0 to i - 1:
        if nums[j] == target - nums[i]:
            return [j, i]
```
Look at that inner loop! All it is asking is:
> **"Have I already seen the number `need = target - nums[i]` at an earlier index `j`?"**

Answering "have I seen value `X`, and if so, where?" is literally the exact job of a **HashMap**!

### Step 3: Design the Key -> Value Mapping
- **What are we searching BY?** The number's value (`need = target - nums[i]`) -> **Key = `nums[i]`**.
- **What do we need BACK when we find it?** Its index -> **Value = `i`**.
- **Crucial Ordering Rule (Check FIRST, Insert SECOND):**
  Always check `seen.get(target - nums[i])` **before** calling `seen.put(nums[i], i)`.
  - Why? Suppose `nums = [3, 2, 4]` and `target = 6`. At `i = 0` (`nums[0] = 3`), `need = 6 - 3 = 3`.
    - If you inserted `3 -> 0` *first*, you would immediately match `3` with itself and wrongly return `[0, 0]`!
    - By checking *first*, `seen` is empty at `i = 0` (no match), then we insert `3 -> 0`. And if the array were `[3, 3]`, at `i = 1` we check `seen.get(3)` -> finds `0` -> returns `[0, 1]`!

### Step 4: Algorithm Blueprint
1. Create an empty HashMap `seen` (`value -> index`, returning `-1` when absent).
2. Loop `i` from `0` to `n - 1`:
   - Compute `need = target - nums[i]`.
   - Look up `match = seen.get(need)`.
   - If `match != -1`, immediately return `{match, i}`.
   - Otherwise, store `seen.put(nums[i], i)`.
3. Return empty / `{-1, -1}` if no pair exists.

---

## Step-by-Step Dry-Run Trace

### Trace 1: `nums = [3, 2, 4]`, `target = 6`
| Step (`i`) | `nums[i]` | `need = 6 - nums[i]` | `seen.get(need)` | `seen` Map After Step | Result |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 0 | `3` | `3` | `-1` (miss) | `{3: 0}` | Keep going (didn't pair `3` with itself!) |
| 1 | `2` | `4` | `-1` (miss) | `{3: 0, 2: 1}` | Keep going |
| 2 | `4` | `2` | **`1` (HIT!)** | `{3: 0, 2: 1}` | Return **`[1, 2]`** (`2 + 4 == 6`) |

### Trace 2: Duplicate Values `nums = [3, 3]`, `target = 6`
| Step (`i`) | `nums[i]` | `need = 6 - nums[i]` | `seen.get(need)` | `seen` Map After Step | Result |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 0 | `3` | `3` | `-1` (miss) | `{3: 0}` | Insert first `3` at index `0` |
| 1 | `3` | `3` | **`0` (HIT!)** | `{3: 0}` | Return **`[0, 1]`** |

### Trace 3: Negative Numbers `nums = [-3, 4, 3, 90]`, `target = 0`
| Step (`i`) | `nums[i]` | Hash `((key % 1009) + 1009) % 1009` | `need` | `seen.get(need)` | Result |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 0 | `-3` | `1006` (positive!) | `3` | `-1` | Store `-3 -> 0` at slot `1006` |
| 1 | `4` | `4` | `-4` | `-1` | Store `4 -> 1` at slot `4` |
| 2 | `3` | `3` | `-3` (slot `1006`) | **`0` (HIT!)** | Return **`[0, 2]`** |

---

## Edge Cases & Common Pitfalls

1. **Pairing an element with itself:**
   - Happens if you populate the entire map in a first pass and forget to check `match != i`, OR if you insert before looking up in a single pass. Single-pass check-then-insert eliminates this bug automatically.
2. **Duplicate numbers that form the answer (`[3, 3], target = 6`):**
   - If you built the whole map upfront, the second `3` would overwrite `3 -> 0` with `3 -> 1`, risking a bug. Single-pass check-then-insert finds `3 -> 0` before the second `3` is ever inserted!
3. **Negative numbers breaking modulo indexing:**
   - Raw `-3 % 1009` is `-3` in C++! Both implementations use `((key % cap) + cap) % cap` so `-3` safely hashes to `1006`.
4. **Why no `DELETED` tombstone is needed here:**
   - Notice `03-two-sum-array.cpp` only defines `EMPTY` and `OCCUPIED` — because Two Sum **never removes** keys from `seen`, tombstones aren't needed!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`03-two-sum.cpp`) | Pure Raw-Array C++ (`03-two-sum-array.cpp`) |
| :--- | :--- | :--- |
| **HashMap Structure** | `IndexMap` with `vector<vector<Entry>>` (`cap = 1009`) | `IndexMap` with `keys[1009]`, `vals[1009]`, `state[1009]` |
| **Return Mechanism** | Returns `vector<int>` (`{match, i}`) | Writes into output parameter `int outIdx[2]` |
| **Collision Strategy** | Separate Chaining | Linear Probing (insert-only, no tombstones required) |

---

## Time & Space Complexity

- **Time Complexity:**
  - **Average Case:** $O(n)$ — one pass over `nums`, with $O(1)$ average lookup and insert per element.
  - **Worst Case:** $O(n^2)$ if all keys collide into one bucket/cluster.
- **Space Complexity:** $O(n)$ (or fixed $O(\text{MAX})$ in the raw-array version) to store up to $n$ previously seen values.

---

## Implementations

- **Standard C++:** [03-two-sum.cpp](03-two-sum.cpp)
- **Pure Raw-Array C++:** [03-two-sum-array.cpp](03-two-sum-array.cpp)
