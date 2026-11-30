# 02. First Missing Positive (LeetCode #41)

- **Difficulty:** Hard
- **Pattern:** In-Place Array-as-Hash-Table (Cyclic Index Placement)
- **Reference:** [LeetCode 41 — First Missing Positive](https://leetcode.com/problems/first-missing-positive/)

---

## Problem Statement

Given an **unsorted** integer array `nums` of length `n` (may contain negatives, zeros, duplicates, and huge integers), return the **smallest positive integer** (`>= 1`) that is missing from `nums`.

**Hard Constraint:** Must run in **$O(n)$ time** and **$O(1)$ auxiliary space**!

### Examples
```text
Input:  nums = [1, 2, 0]
Output: 3

Input:  nums = [3, 4, -1, 1]
Output: 2

Input:  nums = [7, 8, 9, 11, 12]
Output: 1
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger — "$O(n)$ Time + $O(1)$ Space on an Unsorted Array"
Normally, finding the smallest missing positive is trivial with a HashSet:
- Put all elements in a `HashSet`, then check `1, 2, 3, ...` until one is missing -> $O(n)$ time, **$O(n)$ space**.
- Wait: the problem **forbids $O(n)$ extra space**! How can we get $O(1)$ hash lookups *without* allocating a separate HashSet?

### Step 2: The Pigeonhole Principle Bound
Suppose `nums` has length $n$. What are the ONLY possible values the answer can be?
- Even in the most "packed" case (`nums = [1, 2, 3, ..., n]`), the first missing positive is `n + 1`.
- If ANY number in `[1, n]` is missing, the answer is in `[1, n]`.
- Therefore, **every number `<= 0` or `> n` is completely irrelevant** to the answer! We only care about values `v` in the range **`[1, n]`**.

### Step 3: Turn `nums` ITSELF Into a Perfect Hash Table!
Look at the range of numbers we care about (`1 .. n`) and the indices we already own (`0 .. n - 1`):
- Define the perfect hash function:
  $$h(v) = v - 1$$
  - Value `1` belongs at index `0`
  - Value `2` belongs at index `1`
  - ...
  - Value `v` belongs at index `v - 1`

While scanning `i = 0 .. n - 1`, if `nums[i]` is in `[1, n]` and isn't already at its home index `nums[i] - 1` (and its home doesn't already hold a duplicate of `nums[i]`), **swap `nums[i]` straight into its home slot `nums[nums[i] - 1]`!**
Keep swapping at the *same* `i` (`while` loop!) because the new value that just landed at `nums[i]` might ALSO need to be sent home!

After this single rearrangement pass:
- Every value `v` in `[1, n]` that existed in `nums` is now sitting at `nums[v - 1]`.
- Scan `i = 0 .. n - 1`: the **very first index** where `nums[i] != i + 1` means `i + 1` was never in `nums` -> return `i + 1`!
- If every slot matches (`[1, 2, ..., n]`), return `n + 1`!

### Step 4: Why Is a `while` Inside a `for` Still Strictly $O(n)$?
Every single swap puts `nums[i]` into its **final, permanent home** `nums[target]` where `nums[target] == target + 1`.
Once a slot holds its correct value, it is **never swapped out again** (the condition `nums[nums[i] - 1] != nums[i]` prevents it).
Since there are only $n$ slots, at most **$n$ swaps can happen across the entire algorithm**!

### Step 5: Algorithm Blueprint
1. For `i = 0` to `n - 1`:
   - While `nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i]`:
     - `target = nums[i] - 1`
     - `swap(nums[i], nums[target])`
2. For `i = 0` to `n - 1`:
   - If `nums[i] != i + 1`, return `i + 1`.
3. Return `n + 1`.

---

## Step-by-Step Dry-Run Trace

Input: `nums = [3, 4, -1, 1]` (`n = 4`, valid range `[1, 4]`)

### Pass 1: Cyclic Index Placement
| `i` | `nums` Before | Check `nums[i]` | Target `nums[i] - 1` | Action | `nums` After |
| :-: | :--- | :---: | :---: | :--- | :--- |
| 0 | `[3, 4, -1, 1]` | `3` in `[1,4]`, `nums[2] = -1 != 3` | `2` | Swap `idx 0` & `idx 2` | `[-1, 4, 3, 1]` |
| 0 | `[-1, 4, 3, 1]` | `-1` out of range | — | Stop `while` for `i=0` | `[-1, 4, 3, 1]` |
| 1 | `[-1, 4, 3, 1]` | `4` in `[1,4]`, `nums[3] = 1 != 4` | `3` | Swap `idx 1` & `idx 3` | `[-1, 1, 3, 4]` |
| 1 | `[-1, 1, 3, 4]` | `1` in `[1,4]`, `nums[0] = -1 != 1` | `0` | Swap `idx 1` & `idx 0` | `[1, -1, 3, 4]` |
| 1 | `[1, -1, 3, 4]` | `-1` out of range | — | Stop `while` for `i=1` | `[1, -1, 3, 4]` |
| 2 | `[1, -1, 3, 4]` | `3` -> `nums[2] == 3` already home! | `2` | Stop `while` for `i=2` | `[1, -1, 3, 4]` |
| 3 | `[1, -1, 3, 4]` | `4` -> `nums[3] == 4` already home! | `3` | Stop `while` for `i=3` | `[1, -1, 3, 4]` |

### Pass 2: Find First Mismatch
- `i = 0`: `nums[0] == 1 == 0 + 1` (OK)
- `i = 1`: `nums[1] == -1 != 1 + 1 (2)` -> **Return `2`!**

---

## Edge Cases & Common Pitfalls

1. **INFINITE LOOP on Duplicates (`nums = [1, 1]`):**
   - *Trap:* Writing `while (nums[i] >= 1 && nums[i] <= n && nums[i] != i + 1)`!
   - When `i = 1`, `nums[1] == 1 != 2`, so it swaps `nums[1]` with `nums[0]` (which is ALSO `1`) forever!
   - *Fix:* Always check **`nums[nums[i] - 1] != nums[i]`** — it checks whether the *destination* already holds `nums[i]`, preventing duplicate swaps AND automatically stopping when `nums[i]` is already at `i + 1`!
2. **Using `if` instead of `while`:**
   - On `[3, 4, -1, 1]` at `i = 1`, swapping `4` to index `3` brings `1` back to index `1`. An `if` would move on to `i = 2` and leave `1` stranded at index `1`! The `while` loop immediately chains `1` to index `0`.
3. **All `[1..n]` present (`[1, 2, 3]`):**
   - Pass 2 finds no mismatch -> must return `n + 1` (`4`).
4. **All numbers negative or `> n` (`[7, 8, 9]`):**
   - Zero swaps happen; Pass 2 immediately sees `nums[0] != 1` and returns `1`.
5. **Evaluating `nums[nums[i] - 1]` BEFORE bounds checking:**
   - Always check `nums[i] >= 1 && nums[i] <= n` **first** (C++ short-circuiting prevents out-of-bounds array reads).

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`02-first-missing-positive.cpp`) | Pure Raw-Array C++ (`02-first-missing-positive-array.cpp`) |
| :--- | :--- | :--- |
| **Input Type** | `vector<int>& nums` (mutated in-place) | `int nums[], int n` (mutated in-place) |
| **Extra Memory** | Literally $O(1)$ (only `n`, `i`, `target`, `temp`) | Literally $O(1)$ (zero auxiliary arrays!) |
| **Core Loop** | Identical cyclic swap + linear scan | Identical cyclic swap + linear scan |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ worst-case (not even amortized average — deterministic $O(n)$! At most $n$ swaps across all `while` iterations + $n$ checks in Pass 2).
- **Space Complexity:** $O(1)$ auxiliary space.

---

## Implementations

- **Standard C++:** [02-first-missing-positive.cpp](02-first-missing-positive.cpp)
- **Pure Raw-Array C++:** [02-first-missing-positive-array.cpp](02-first-missing-positive-array.cpp)
