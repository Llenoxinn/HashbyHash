# 12. Subarray Sums Divisible by K (LeetCode #974)

- **Difficulty:** Medium
- **Pattern:** Prefix Sum Modulo (`((sum % k) + k) % k -> count`)
- **Reference:** [LeetCode 974 — Subarray Sums Divisible by K](https://leetcode.com/problems/subarray-sums-divisible-by-k/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return the number of non-empty **subarrays** whose sum is divisible by `k`.

### Examples
```text
Input:  nums = [4, 5, 0, -2, -3, 1], k = 5
Output: 7
Explanation: There are 7 subarrays with sum divisible by k = 5:
  [4, 5, 0, -2, -3, 1], [5], [5, 0], [5, 0, -2, -3], [0], [0, -2, -3], [-2, -3]

Input:  nums = [5], k = 9
Output: 0
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks to **count subarrays whose sum is divisible by `k`** (with negative numbers allowed!):
- By modular arithmetic, a subarray `nums[l..r]` has sum divisible by `k` **if and only if**:
  $$(P[r] - P[l - 1]) \equiv 0 \pmod k \iff P[r] \bmod k == P[l - 1] \bmod k$$
- Seed the remainder frequency table with `{0: 1}` (the empty prefix has remainder `0`)!

### Step 2: HashMap vs. Fastest Direct-Address Remainder Array
| Approach | Data Structure | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Brute Force** | Check all $O(n^2)$ subarrays | $O(n^2)$ | $O(1)$ | TLE for $n = 3 \times 10^4$ |
| **Custom HashMap (`subarraysDivByKHash`)** | Separate-chaining `RemFreqMap` (`rem -> count`) | $O(n)$ | $O(\min(n, k))$ | Great when `k` is huge (e.g. $k = 10^9$) |
| **Fastest (`subarraysDivByKFastest`)** | Direct-address `int remCount[k]` (`vector<int>(k, 0)`) | **$O(n)$** | **$O(k)$** | Zero hash collisions, single array indexing per element! |

### Step 3: Critical Negative Modulo Normalization
In C++, `-2 % 5 == -2`, whereas `(5 - 2) = 3`!
Always compute:
```cpp
rem = ((rem + nums[i]) % k + k) % k;
```
That guarantees `0 <= rem < k` for ALL negative and positive numbers!

---

## Step-by-Step Dry-Run Trace (`nums = [4, 5, 0, -2, -3, 1]`, `k = 5`)

Seed `remCount = {0: 1}`.

| `i` | `nums[i]` | Prefix `rem` (mod 5) | Prior `remCount[rem]` | `ans += prior` | `remCount` After |
| :-: | :---: | :---: | :---: | :---: | :--- |
| `0` | `4` | `(0 + 4) % 5 = 4` | `0` | `0` | `{0:1, 4:1}` |
| `1` | `5` | `(4 + 5) % 5 = 4` | **`1`** | `1` | `{0:1, 4:2}` |
| `2` | `0` | `(4 + 0) % 5 = 4` | **`2`** | `3` | `{0:1, 4:3}` |
| `3` | `-2` | `((4 - 2) % 5 + 5) % 5 = 2` | `0` | `3` | `{0:1, 4:3, 2:1}` |
| `4` | `-3` | `((2 - 3) % 5 + 5) % 5 = 4` | **`3`** | `6` | `{0:1, 4:4, 2:1}` |
| `5` | `1` | `(4 + 1) % 5 = 0` | **`1`** | **`7`** | `{0:2, 4:4, 2:1}` |

Return **`7`**!

---

## Edge Cases & Common Pitfalls

1. **Negative remainders in C++:**
   - Without `+ k` and `% k`, `-2` and `3` would land in different buckets (`-2` vs `3`) even though `3 - (-2) = 5` IS divisible by `5`!
2. **Forgetting to seed `remCount[0] = 1`:**
   - Any prefix starting at index `0` whose total sum is divisible by `k` needs `0` already counted once.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`12-subarray-sums-divisible-by-k.cpp`) | Pure Raw-Array C++ (`12-subarray-sums-divisible-by-k-array.cpp`) |
| :--- | :--- | :--- |
| **HashMap Solution** | Separate-chaining `RemFreqMap` (`cap = 1009`) | Linear-probing `RemFreqMap` (`MAX = 1009`) |
| **Fastest Solution** | Direct-address `vector<int> remCount(k, 0)` | Direct-address raw array `remCount[MAX]` |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ single pass.
- **Space Complexity:** $O(\min(n, k))$ with HashMap, or $O(k)$ with direct-address remainder table.

---

## Implementations

- **Standard C++:** [12-subarray-sums-divisible-by-k.cpp](12-subarray-sums-divisible-by-k.cpp)
- **Pure Raw-Array C++:** [12-subarray-sums-divisible-by-k-array.cpp](12-subarray-sums-divisible-by-k-array.cpp)
