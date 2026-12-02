# 09. 4Sum II (LeetCode #454)

- **Difficulty:** Medium
- **Pattern:** Meet-in-the-Middle Pair-Sum Frequency HashMap (`a + b -> count`)
- **Reference:** [LeetCode 454 — 4Sum II](https://leetcode.com/problems/4sum-ii/)

---

## Problem Statement

Given four integer arrays `nums1`, `nums2`, `nums3`, and `nums4` all of length `n`, return the number of tuples `(i, j, k, l)` such that:
- `0 <= i, j, k, l < n`
- `nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0`

### Examples
```text
Input:  nums1 = [1, 2], nums2 = [-2, -1], nums3 = [-1, 2], nums4 = [0, 2]
Output: 2
Explanation:
  (0, 0, 0, 1) -> 1 + (-2) + (-1) + 2 = 0
  (1, 1, 0, 0) -> 2 + (-1) + (-1) + 0 = 0

Input:  nums1 = [0], nums2 = [0], nums3 = [0], nums4 = [0]
Output: 1
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks to count **4-tuples summing to 0 across 4 independent arrays**:
- Brute force checks every `(i, j, k, l)` in $O(n^4)$ — impossible for `n = 200` ($200^4 = 1.6 \times 10^9$!).
- Rewrite `a + b + c + d == 0` as:
  $$a + b = -(c + d)$$
- Now split the 4 arrays into **two halves**: `(nums1, nums2)` and `(nums3, nums4)`!

### Step 2: Hash Table vs. Fastest Flat Open-Addressing HashMap
| Approach | Idea | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Brute Force** | 4 nested loops | $O(n^4)$ | $O(1)$ | TLE for $n \ge 50$ |
| **3-Array + HashSet** | Store `nums4` in map, 3 nested loops | $O(n^3)$ | $O(n)$ | Still $8 \times 10^6$ for $n = 200$ |
| **Chained Meet-in-the-Middle (`fourSumCountHash`)** | Store `a + b -> count` in chained HashMap, query `-(c + d)` | $O(n^2)$ | $O(n^2)$ | Turns $1.6 \times 10^9$ ops into $8 \times 10^4$! |
| **Fastest (`fourSumCountFastest`)** | **Flat Open-Addressing HashMap** (linear probing, prime table size) | **$O(n^2)$** | **$O(n^2)$** | Zero heap node allocations, cache-friendly sequential probing |

### Step 3: Algorithm Blueprint
1. Build a `PairSumFreqMap` (`sum -> count`).
2. Loop `a` in `nums1` and `b` in `nums2`: increment `map[a + b]`.
3. Initialize `total = 0`.
4. Loop `c` in `nums3` and `d` in `nums4`: add `map.get(-(c + d))` to `total`.
5. Return `total`.

---

## Step-by-Step Dry-Run Trace

`nums1 = [1, 2]`, `nums2 = [-2, -1]`, `nums3 = [-1, 2]`, `nums4 = [0, 2]`

1. **Precompute `a + b` into HashMap:**
   - `1 + (-2) = -1` -> `{-1: 1}`
   - `1 + (-1) = 0` -> `{-1: 1, 0: 1}`
   - `2 + (-2) = 0` -> `{-1: 1, 0: 2}`
   - `2 + (-1) = 1` -> `{-1: 1, 0: 2, 1: 1}`
2. **Query `-(c + d)`:**
   | `c` | `d` | `-(c + d)` | `map.get(target)` | `total` |
   | :---: | :---: | :---: | :---: | :---: |
   | `-1` | `0` | `1` | `1` | `1` |
   | `-1` | `2` | `-1` | `1` | `2` |
   | `2` | `0` | `-2` | `0` | `2` |
   | `2` | `2` | `-4` | `0` | **`2`** |

---

## Edge Cases & Common Pitfalls

1. **Negative sums & integer modulo in C++:**
   - `a + b` can be negative; always normalize hash with `((key % cap) + cap) % cap` (and cast to `long long` if `a + b` approaches `INT_MAX` — note problem constraints say `[-2^28, 2^28]`).
2. **Capacity sizing in open addressing:**
   - With up to $n^2$ distinct sums (e.g., $n = 20 \implies 400$ pairs), choose a prime capacity `>= 2 * maxPairs` so the load factor stays $\le 0.5$ and probe chains stay tiny!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`09-4sum-ii.cpp`) | Pure Raw-Array C++ (`09-4sum-ii-array.cpp`) |
| :--- | :--- | :--- |
| **Chained Solution** | Separate-chaining `SumFreqMap` (`cap = 4099`) | — |
| **Fastest Open-Addressing** | Flat linear-probing `FlatSumMap` (`cap = 8191`) | Flat linear-probing `SumFreqMap` (`MAX = 4099`) |

---

## Time & Space Complexity

- **Time Complexity:** $O(n^2)$ average — two $O(n^2)$ double loops.
- **Space Complexity:** $O(n^2)$ to store up to $n^2$ distinct pair sums.

---

## Implementations

- **Standard C++:** [09-4sum-ii.cpp](09-4sum-ii.cpp)
- **Pure Raw-Array C++:** [09-4sum-ii-array.cpp](09-4sum-ii-array.cpp)
