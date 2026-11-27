# 03. Longest Consecutive Sequence (LeetCode #128)

- **Difficulty:** Medium
- **Reference:** [LeetCode 128 — Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/)

---

## Problem Statement

Given an unsorted array of integers `nums`, return the length of the longest consecutive elements sequence in $O(n)$ time.

---

## Pattern Recognition & Intuition

Insert all numbers into a `HashSet`. For any number `x`, **only** count upward (`x + 1`, `x + 2`, ...) when `x - 1` is **not** in the set. That ensures each consecutive run is traversed only once from its minimum element, keeping total work $O(n)$ average.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average.
- **Space Complexity:** $O(n)$ for the HashSet.

---

## Implementations

- **Standard C++:** [03-longest-consecutive-sequence.cpp](03-longest-consecutive-sequence.cpp)
- **Pure Raw-Array C++:** [03-longest-consecutive-sequence-array.cpp](03-longest-consecutive-sequence-array.cpp)
