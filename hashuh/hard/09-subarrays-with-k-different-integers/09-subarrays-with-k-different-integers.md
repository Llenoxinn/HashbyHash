# 09. Subarrays with K Different Integers (LeetCode #992)

- **Difficulty:** Hard
- **Pattern:** Sliding Window + Frequency HashMap (`atMost(k) - atMost(k - 1)` vs. 1-Pass 3-Pointer Window)
- **Reference:** [LeetCode 992 — Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return the number of **good subarrays** of `nums` — contiguous subarrays where the number of **different integers** is **exactly `k`**.

### Examples
```text
Input:  nums = [1, 2, 1, 2, 3], k = 2
Output: 7
Explanation: Subarrays with exactly 2 distinct integers:
  [1,2], [2,1], [1,2], [2,3], [1,2,1], [2,1,2], [1,2,1,2]

Input:  nums = [1, 2, 1, 3, 4], k = 3
Output: 3   ([1,2,1,3], [2,1,3], [1,3,4])
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Why does standard 2-pointer sliding window break on **"exactly `k` distinct"**?
- When expanding `right`, a subarray can have *too many* distinct values (monotone), OR when shrinking `left`, moving `left` by 1 might keep `distinct == k`! You don't know whether to advance `left` or `right`.
- **Classic Trick:**
  $$\text{exactly}(k) = \text{atMost}(k) - \text{atMost}(k - 1)$$
  Counting subarrays with **at most `k` distinct** is strictly monotone: for each `right`, shrink `left` until `distinct <= k`, then add `(right - left + 1)`!

### Step 2: 2-Pass `atMost` vs. Fastest 1-Pass 3-Pointer Window
| Approach | Passes | Time | Space | How It Works |
| :--- | :---: | :---: | :---: | :--- |
| **`atMost(k) - atMost(k - 1)` (`subarraysWithKDistinctHash`)** | 2 | $O(n)$ | $O(n)$ | Simple, zero tricky invariants |
| **Fastest 1-Pass 3-Pointer (`subarraysWithKDistinctFastest`)** | **1** | **$O(n)$** | **$O(n)$** | Maintain `[leftFar .. right]` (minimal `leftFar` keeping `distinct <= k`) AND `leftNear` (rightmost start inside it with `distinct == k`). Every `left` in `[leftFar .. leftNear]` forms a valid subarray ending at `right` -> add **`leftNear - leftFar + 1`**! |

### Step 3: How the 1-Pass 3-Pointer Invariant Works
Maintain `leftFar = 0`, `leftNear = 0`, `distinct = 0`, and `freq`:
1. Add `nums[right]` to `freq`: if `freq` became `1`, `distinct++`.
2. If `distinct > k`:
   - Drop `nums[leftNear]` (`freq` becomes `0`, `distinct--`), advance `leftNear++`, and snap **`leftFar = leftNear`**!
3. While `freq[nums[leftNear]] > 1`:
   - Decrement `freq[nums[leftNear]]` and advance `leftNear++` (shrink to minimal window with `k` distinct values!).
4. If `distinct == k`:
   - Add **`leftNear - leftFar + 1`** to `ans`!

---

## Step-by-Step Dry-Run Trace (`nums = [1, 2, 1, 2, 3]`, `k = 2`)

### 1-Pass 3-Pointer Trace
| `right` | `nums[r]` | `leftFar` | `leftNear` | Window `[leftNear..r]` | `distinct` | `added = leftNear - leftFar + 1` | `ans` |
| :-: | :---: | :-: | :-: | :--- | :-: | :---: | :-: |
| `0` | `1` | `0` | `0` | `[1]` | `1` | `0` | `0` |
| `1` | `2` | `0` | `0` | `[1, 2]` | `2` | `0 - 0 + 1 = 1` | `1` |
| `2` | `1` | `0` | `1` | `[2, 1]` | `2` | `1 - 0 + 1 = 2` | `3` |
| `3` | `2` | `0` | `2` | `[1, 2]` | `2` | `2 - 0 + 1 = 3` | `6` |
| `4` | `3` | `3` | `3` | `[2, 3]` | `2` | `3 - 3 + 1 = 1` | **`7`** |

---

## Edge Cases & Common Pitfalls

1. **Duplicate elements inside the window (`[1, 2, 1]`):**
   - `leftNear` advances past redundant copies so `[leftNear .. right]` is ALWAYS the *shortest* window with `k` distinct elements, while `leftFar` marks the *longest* start!
2. **`k == 0`:**
   - Return `0` immediately (`atMost(0)` has 0 non-empty subarrays).

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`09-subarrays-with-k-different-integers.cpp`) | Pure Raw-Array C++ (`09-subarrays-with-k-different-integers-array.cpp`) |
| :--- | :--- | :--- |
| **HashMap** | Separate-chaining `IntFreqMap` (`cap = 1009`) | Linear-probing `IntFreqMap` (`MAX = 1009`) |
| **Algorithms** | Both `atMost` (2-pass) and 3-pointer (1-pass fastest) | Both `atMost` (2-pass) and 3-pointer (1-pass fastest) |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each pointer (`leftFar`, `leftNear`, `right`) moves monotonically at most $n$ steps.
- **Space Complexity:** $O(n)$ (or $O(k)$ distinct keys inside the window).

---

## Implementations

- **Standard C++:** [09-subarrays-with-k-different-integers.cpp](09-subarrays-with-k-different-integers.cpp)
- **Pure Raw-Array C++:** [09-subarrays-with-k-different-integers-array.cpp](09-subarrays-with-k-different-integers-array.cpp)
