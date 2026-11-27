# 03. Two Sum (LeetCode #1)

- **Difficulty:** Easy
- **Reference:** [LeetCode 1 — Two Sum](https://leetcode.com/problems/two-sum/)

---

## Problem Statement

Given an array of integers `nums` and an integer `target`, return indices of the two numbers such that they add up to `target`.

---

## Pattern Recognition & Intuition

- **Brute Force:** Check all pairs `(i, j)` in $O(n^2)$.
- **HashMap Complement Pattern:** For each `nums[i]`, we need `need = target - nums[i]`. Instead of scanning backward in $O(n)$, look up `need` in a HashMap (`value -> index`) in $O(1)$ average time, then insert `nums[i] -> i` *after* checking so an element is never paired with itself.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average.
- **Space Complexity:** $O(n)$ for the HashMap.

---

## Implementations

- **Standard C++:** [03-two-sum.cpp](03-two-sum.cpp)
- **Pure Raw-Array C++:** [03-two-sum-array.cpp](03-two-sum-array.cpp)
