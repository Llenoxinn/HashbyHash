# 02. Subarray Sum Equals K (LeetCode #560)

- **Difficulty:** Medium
- **Pattern:** Prefix Sum + Frequency HashMap (`prefixSum -> count`)
- **Reference:** [LeetCode 560 — Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/)

---

## Problem Statement

Given an array of integers `nums` (which **may contain negative numbers and zeros**) and an integer `k`, return the **total number of contiguous subarrays** whose sum equals `k`.

### Examples
```text
Input:  nums = [1, 1, 1], k = 2
Output: 2   (subarrays [1, 1] at indices 0..1 and 1..2)

Input:  nums = [3, 4, 7, 2, -3, 1, 4, 2], k = 7
Output: 4   ([3, 4], [7], [7, 2, -3, 1], [1, 4, 2])
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger — And Know Why Sliding Window FAILS Here!
When you see *"contiguous subarray sum equals `k`"*, your first instinct might be **Sliding Window / Two Pointers**.
- **STOP and check the constraints!** Are negative numbers allowed?
  - If all numbers are **positive**, expanding the right pointer always increases the sum and shrinking the left pointer always decreases it (monotonic -> Sliding Window works).
  - If **negative numbers or zeros** exist, shrinking the left pointer might *increase* the sum, and expanding right might *decrease* it! Sliding Window **breaks completely**.
- That is your #1 trigger for **Prefix Sum + HashMap**!

### Step 2: Turn Subarray Sum into a Two-Sum Equation
Let `prefix[i]` be the sum of `nums[0 .. i]`.
Then the sum of any contiguous subarray `nums[j + 1 .. i]` is:
$$\text{sum}(j+1 \dots i) = \text{prefix}[i] - \text{prefix}[j]$$

We want this to equal `k`:
$$\text{prefix}[i] - \text{prefix}[j] = k \iff \text{prefix}[j] = \text{prefix}[i] - k$$

**Aha moment!** At each index `i`, we already know `currSum = prefix[i]`. We just need to ask:
> **"How many earlier prefixes `j < i` had sum equal to `currSum - k`?"**

Notice how this is literally **Two Sum generalized to counting frequencies**!

### Step 3: Design the HashMap & The Crucial `prefixCount[0] = 1` Seed
- **Key:** a previously seen `prefixSum`.
- **Value:** how many times that exact `prefixSum` has occurred so far (`count`).
  *(Why a count and not just a boolean? Because with negatives/zeros, the SAME prefix sum can happen at multiple earlier indices, and EVERY one of those earlier indices creates a distinct valid subarray ending at `i`!)*
- **Why MUST we initialize `prefixCount[0] = 1` before the loop?**
  Suppose `nums = [3, 4]` and `k = 7`. At `i = 1`, `currSum = 7`, so we look up `currSum - k = 7 - 7 = 0`. That subarray starts at index `0` (using the **empty prefix** before index `0`, whose sum is `0`). Without seeding `prefixCount[0] = 1`, we would miss every valid subarray that starts at index `0`!

### Step 4: Algorithm Blueprint
1. Create a frequency HashMap `prefixCount` (defaulting missing keys to `0`).
2. Seed `prefixCount.add(0, 1)`.
3. Initialize `sum = 0`, `total = 0`.
4. For each `x` in `nums`:
   - `sum += x`
   - **Query FIRST:** `total += prefixCount.get(sum - k)`
   - **Record SECOND:** `prefixCount.add(sum, 1)`
5. Return `total`.

---

## Step-by-Step Dry-Run Trace

Input: `nums = [3, 4, 7, 2, -3, 1, 4, 2]`, `k = 7`
Start: `prefixCount = {0: 1}`, `sum = 0`, `total = 0`

| `i` | `nums[i]` | `sum` | `need = sum - 7` | `prefixCount[need]` | `total` | `prefixCount` After Step | New Subarray(s) Found |
| :-: | :-: | :-: | :-: | :-: | :-: | :--- | :--- |
| 0 | `3` | `3` | `-4` | `0` | `0` | `{0:1, 3:1}` | — |
| 1 | `4` | `7` | `0` | **`1`** | `1` | `{0:1, 3:1, 7:1}` | `[3, 4]` (indices `0..1`) |
| 2 | `7` | `14` | `7` | **`1`** | `2` | `{0:1, 3:1, 7:1, 14:1}` | `[7]` (index `2..2`) |
| 3 | `2` | `16` | `9` | `0` | `2` | `{..., 16:1}` | — |
| 4 | `-3` | `13` | `6` | `0` | `2` | `{..., 13:1}` | — |
| 5 | `1` | `14` | `7` | **`1`** | `3` | `{..., 7:1, 14:2}` | `[7, 2, -3, 1]` (indices `2..5`) |
| 6 | `4` | `18` | `11` | `0` | `3` | `{..., 18:1}` | — |
| 7 | `2` | `20` | `13` | **`1`** | **`4`** | `{..., 13:1, 20:1}` | `[1, 4, 2]` (indices `5..7`) |

Final Answer: **`4`**!

---

## Edge Cases & Common Pitfalls

1. **Inserting `prefixCount[sum]++` BEFORE querying `prefixCount[sum - k]` when `k == 0`:**
   - *Trap:* If `k == 0`, then `sum - k == sum`! Updating the map first would count the **empty subarray** ending and starting at `i` itself, inflating the answer by `n`!
   - *Fix:* Always query `prefixCount.get(sum - k)` **first**, then call `prefixCount.add(sum, 1)`.
2. **Forgetting `prefixCount[0] = 1`:**
   - Every valid subarray starting at index `0` relies on `prefixCount[0]` being `1`.
3. **Using a HashSet instead of a Frequency HashMap:**
   - Fails on inputs like `nums = [0, 0, 0], k = 0` (expected `6`, HashSet would only count `3`!).
4. **Negative prefix sums with `%`:**
   - Prefix sums frequently go negative (e.g., `sum = -4`). Both solutions use `((key % cap) + cap) % cap` so negative keys hash cleanly into `[0, cap - 1]`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`02-subarray-sum-equals-k.cpp`) | Pure Raw-Array C++ (`02-subarray-sum-equals-k-array.cpp`) |
| :--- | :--- | :--- |
| **Frequency Map** | `FreqMap` with Separate Chaining (`vector<vector<FreqEntry>>`, `cap = 1009`) | `FreqMap` with Linear Probing (`keys[1009]`, `counts[1009]`, `state[1009]`) |
| **Missing Key Default** | `get(key)` returns `0` cleanly | `get(key)` returns `0` cleanly on `EMPTY` |
| **Deletion Needed?** | No (prefix counts only grow) | No (`EMPTY` and `OCCUPIED` suffice) |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average — single pass through `nums`, with one $O(1)$ lookup and one $O(1)$ increment per element.
- **Space Complexity:** $O(n)$ in the worst case when all prefix sums are distinct.

---

## Implementations

- **Standard C++:** [02-subarray-sum-equals-k.cpp](02-subarray-sum-equals-k.cpp)
- **Pure Raw-Array C++:** [02-subarray-sum-equals-k-array.cpp](02-subarray-sum-equals-k-array.cpp)
