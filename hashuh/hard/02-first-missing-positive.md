# 02. First Missing Positive (LeetCode #41)

- **Difficulty:** Hard
- **Reference:** [LeetCode 41 — First Missing Positive](https://leetcode.com/problems/first-missing-positive/)

---

## Problem Statement

Given an unsorted integer array `nums`, return the smallest positive integer not present in `nums` in $O(n)$ time and $O(1)$ auxiliary space.

---

## Pattern Recognition & Intuition

- **Pigeonhole Insight:** With $n$ elements, the answer must lie in `[1, n + 1]`.
- **In-Place Array as Hash Table:** Treat `nums` itself as a hash table with hash function `h(v) = v - 1` for values in `[1, n]`. Swap `nums[i]` into `nums[nums[i] - 1]` until it sits in its home slot (or is out of range / duplicate). Then the first index `i` where `nums[i] != i + 1` gives `i + 1`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each swap places at least one element into its final home, so at most $n$ swaps occur overall.
- **Space Complexity:** $O(1)$ auxiliary space.

---

## Implementations

- **Standard C++:** [02-first-missing-positive.cpp](02-first-missing-positive.cpp)
- **Pure Raw-Array C++:** [02-first-missing-positive-array.cpp](02-first-missing-positive-array.cpp)
