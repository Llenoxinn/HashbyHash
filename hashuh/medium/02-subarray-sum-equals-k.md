# 02. Subarray Sum Equals K (LeetCode #560)

- **Difficulty:** Medium
- **Reference:** [LeetCode 560 — Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/)

---

## Problem Statement

Given an integer array `nums` (which may contain negatives and zeros) and an integer `k`, return the total number of contiguous subarrays whose sum equals `k`.

---

## Pattern Recognition & Intuition

Because `nums` can contain **negative numbers**, a sliding window does not work. Instead, use **Prefix Sum + Frequency HashMap**:
- A subarray `(j + 1 .. i)` sums to `k` iff `prefix[i] - prefix[j] == k`, i.e., `prefix[j] == prefix[i] - k`.
- Seed the map with `prefixCount[0] = 1` (representing the empty prefix before index `0`).
- At each index `i`, add `prefixCount[sum - k]` to the answer, then increment `prefixCount[sum]`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average.
- **Space Complexity:** $O(n)$ for the prefix frequency map.

---

## Implementations

- **Standard C++:** [02-subarray-sum-equals-k.cpp](02-subarray-sum-equals-k.cpp)
- **Pure Raw-Array C++:** [02-subarray-sum-equals-k-array.cpp](02-subarray-sum-equals-k-array.cpp)
