# 13. Continuous Subarray Sum (LeetCode #523)

- **Difficulty:** Medium
- **Pattern:** Prefix Remainder -> Earliest Index HashMap (`rem -> firstIdx`, seeded `{0: -1}`)
- **Reference:** [LeetCode 523 — Continuous Subarray Sum](https://leetcode.com/problems/continuous-subarray-sum/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return `true` if `nums` has a **good subarray** — a contiguous subarray of **length at least 2** whose sum is a multiple of `k` (note: `0` is always a multiple of `k`).

### Examples
```text
Input:  nums = [23, 2, 4, 6, 7], k = 6
Output: true   ([2, 4] has length 2 and sum 6)

Input:  nums = [23, 2, 6, 4, 7], k = 6
Output: true   ([23, 2, 6, 4, 7] has sum 42 = 7 * 6)

Input:  nums = [23, 2, 6, 4, 7], k = 13
Output: false
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Notice the **two constraints** together:
1. Subarray sum is a **multiple of `k`** -> `prefixSum[i] % k == prefixSum[j] % k`.
2. Subarray length is **at least `2`** -> `i - j >= 2`!

Just like **Contiguous Array (LC #525)**, whenever we check if a distance `i - prev` meets a minimum length, we store the **EARLIEST index** (`putIfAbsent`) for each remainder and **NEVER overwrite it**!

### Step 2: HashMap vs. Fastest Direct-Modulo / Pigeonhole Optimization
| Approach | Idea | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Brute Force** | Check every pair `(i, j)` with `j - i >= 1` | $O(n^2)$ | $O(1)$ | TLE for $n = 10^5$ |
| **Earliest-Remainder HashMap (`checkSubarraySumHash`)** | Store `rem -> firstIdx`, seeded `{0: -1}` | **$O(n)$** | **$O(\min(n, k))$** | Handles huge `k` (up to $2^{31}-1$!) cleanly |
| **Fastest (`checkSubarraySumFastest`)** | Open-addressing `RemIndexMap` + **Pigeonhole/adjacent-zero check** (`0, 0` or `rem` collision) | **$O(n)$** | **$O(\min(n, k))$** | Zero heap node allocations, early exit on first valid pair |

### Step 3: Why `putIfAbsent` Matters
Suppose `nums = [23, 2, 4, 6, 7]`, `k = 6`:
- At `i = 0`: `rem = 23 % 6 = 5` -> store `5 -> 0`.
- At `i = 1`: `rem = (5 + 2) % 6 = 1` -> store `1 -> 1`.
- At `i = 2`: `rem = (1 + 4) % 6 = 5` -> `5` already mapped to `0`, and `2 - 0 == 2 >= 2` -> **return `true`!**

If we ever overwrote `5 -> 0` with a later index, we could miss a valid length `>= 2` subarray!

---

## Step-by-Step Dry-Run Trace (`nums = [23, 2, 4, 6, 7]`, `k = 6`)

Seed `firstSeen = {0: -1}`.

| `i` | `nums[i]` | `rem = (rem + nums[i]) % 6` | `firstSeen.get(rem)` | `i - prev >= 2`? | `firstSeen` After |
| :-: | :---: | :---: | :---: | :---: | :--- |
| `0` | `23` | `5` | `-2` (miss) | — | `{0:-1, 5:0}` |
| `1` | `2` | `1` | `-2` (miss) | — | `{0:-1, 5:0, 1:1}` |
| `2` | `4` | `5` | **`0` (HIT!)** | `2 - 0 = 2 >= 2` -> **YES!** | **Return `true`** |

---

## Edge Cases & Common Pitfalls

1. **Sentinel value `-2` instead of `-1` for "absent":**
   - Because `0` is seeded at index `-1`, `get(rem)` MUST return `-2` (NOT `-1`!) when a key is missing!
2. **Consecutive zeros (`nums = [0, 0]`, `k = 1` or `k = 99999`):**
   - `i = 0`: `rem = 0`, `prev = -1`, `0 - (-1) = 1 < 2` -> skip (don't overwrite `0 -> -1`!).
   - `i = 1`: `rem = 0`, `prev = -1`, `1 - (-1) = 2 >= 2` -> **returns `true`**!
3. **Single element divisible by `k` (`nums = [6]`, `k = 6`):**
   - `i = 0`: `0 - (-1) = 1 < 2` -> does NOT falsely return `true`!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`13-continuous-subarray-sum.cpp`) | Pure Raw-Array C++ (`13-continuous-subarray-sum-array.cpp`) |
| :--- | :--- | :--- |
| **Chained Map** | `RemIndexMap` (`cap = 1009`) with `-2` sentinel | — |
| **Fastest Open-Addressing** | Flat linear-probing `FlatRemIndexMap` | Linear-probing `RemIndexMap` (`MAX = 1009`) |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average — single pass with early exit.
- **Space Complexity:** $O(\min(n, k))$ — at most `k` distinct remainders exist modulo `k`.

---

## Implementations

- **Standard C++:** [13-continuous-subarray-sum.cpp](13-continuous-subarray-sum.cpp)
- **Pure Raw-Array C++:** [13-continuous-subarray-sum-array.cpp](13-continuous-subarray-sum-array.cpp)
