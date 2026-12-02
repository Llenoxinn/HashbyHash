# 11. Missing Number (LeetCode #268)

- **Difficulty:** Easy *(Solved on LeetCode: `Acetylsphae`)*
- **Pattern:** HashSet Membership vs. XOR / Gauss Sum ($O(1)$ space)
- **Reference:** [LeetCode 268 — Missing Number](https://leetcode.com/problems/missing-number/)

---

## Problem Statement

Given an array `nums` containing `n` distinct numbers in the range `[0, n]`, return the **only number** in the range `[0, n]` that is missing from `nums`.

### Examples
```text
Input:  nums = [3, 0, 1]
Output: 2   (range is [0, 1, 2, 3], 2 is missing)

Input:  nums = [0, 1]
Output: 2   (range is [0, 1, 2], 2 is missing)

Input:  nums = [9, 6, 4, 2, 3, 5, 7, 0, 1]
Output: 8
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"distinct integers in `[0, n]` with one missing"**:
- **Hash Table trigger:** Insert everything into a `HashSet`, then check `0, 1, ..., n` for the first value not present.
- **Fastest $O(1)$-space trigger:** Since the full set `[0..n]` is known mathematically, **XOR cancellation** or **Gauss Sum** cancels every present element in $O(n)$ time and $O(1)$ space!

### Step 2: Hash Table vs. Fastest Optimal Solution
| Approach | Idea | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Sorting** | Sort and find first `nums[i] != i` | $O(n \log n)$ | $O(1)$ | Overkill |
| **HashSet (`missingNumberHash`)** | Insert all `nums[i]`, then probe `0..n` | $O(n)$ | $O(n)$ | Works even for arbitrary missing-range problems |
| **Fastest (`missingNumberFastest`)** | **XOR (`ans ^= i ^ nums[i]`)** starting with `ans = n` | **$O(n)$** | **$O(1)$** | Overflow-proof (unlike Gauss sum on huge `n`) and single-pass! |

### Step 3: Why XOR Beats Even Gauss Sum
- Gauss sum computes `n * (n + 1) / 2 - sum(nums)`, which can overflow `32-bit int` when `n` is large unless widened to `long long`.
- **XOR (`a ^ a == 0` and `a ^ 0 == a`):**
  Every index `0..n-1` plus `n` is XORed with every element of `nums`. Every present number cancels with its matching index, leaving **only the missing number**!

---

## Step-by-Step Dry-Run Trace (`nums = [3, 0, 1]`, `n = 3`)

### XOR Trace (Start with `ans = n = 3`)
| Step (`i`) | `nums[i]` | `ans ^= i ^ nums[i]` | `ans` After | Meaning |
| :---: | :---: | :--- | :---: | :--- |
| Init | — | `ans = 3` | `3` | Include `n = 3` in the full `[0..n]` pool |
| `0` | `3` | `3 ^ (0 ^ 3)` -> `3`s cancel! | `0` | `0 ^ 3 ^ 3 == 0` |
| `1` | `0` | `0 ^ (1 ^ 0)` -> `0`s cancel! | `1` | `0 ^ 1 ^ 0 == 1` |
| `2` | `1` | `1 ^ (2 ^ 1)` -> `1`s cancel! | **`2`** | `1 ^ 2 ^ 1 == 2` -> Answer **`2`**! |

---

## Edge Cases & Common Pitfalls

1. **Missing `n` itself (`nums = [0, 1]`, `n = 2`):**
   - Initializing `ans = n` ensures `n` is included in the XOR pool; if `0..n-1` all cancel out, `ans` stays `n = 2`.
2. **Missing `0` (`nums = [1, 2]`, `n = 2`):**
   - `ans = 2`, then `i=0: 2^0^1 = 3`, `i=1: 3^1^2 = 0` -> returns `0`.
3. **Integer overflow with Gauss formula:**
   - If using `n * (n + 1) / 2`, always cast to `long long`. XOR avoids overflow completely.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`11-missing-number.cpp`) | Pure Raw-Array C++ (`11-missing-number-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Separate-chaining `IntSet` (`cap = 1009`) | Linear-probing `IntSet` (`MAX = 1009`) |
| **Fastest Solution** | Single-pass XOR cancellation ($O(n)$ time, $O(1)$ space) | Single-pass XOR cancellation on raw `int nums[]` |

---

## Time & Space Complexity

- **HashSet Approach:** $O(n)$ average time, $O(n)$ space.
- **Fastest (XOR) Approach:** $O(n)$ time, $O(1)$ space.

---

## Implementations

- **Standard C++:** [11-missing-number.cpp](11-missing-number.cpp)
- **Pure Raw-Array C++:** [11-missing-number-array.cpp](11-missing-number-array.cpp)
