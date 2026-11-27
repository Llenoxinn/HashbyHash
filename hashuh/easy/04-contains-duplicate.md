# 04. Contains Duplicate (LeetCode #217)

- **Difficulty:** Easy
- **Reference:** [LeetCode 217 — Contains Duplicate](https://leetcode.com/problems/contains-duplicate/)

---

## Problem Statement

Given an integer array `nums`, return `true` if any value appears at least twice in the array, and `false` if every element is distinct.

---

## Pattern Recognition & Intuition

- **Sorting approach:** $O(n \log n)$ time, $O(1)$ space.
- **HashSet membership:** Insert elements one by one into a `HashSet`. If `insert(x)` returns `false` (already present), immediately return `true` in $O(n)$ average time.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average.
- **Space Complexity:** $O(n)$ for the HashSet.

---

## Implementations

- **Standard C++:** [04-contains-duplicate.cpp](04-contains-duplicate.cpp)
- **Pure Raw-Array C++:** [04-contains-duplicate-array.cpp](04-contains-duplicate-array.cpp)
