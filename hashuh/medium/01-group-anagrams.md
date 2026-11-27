# 01. Group Anagrams (LeetCode #49)

- **Difficulty:** Medium
- **Reference:** [LeetCode 49 — Group Anagrams](https://leetcode.com/problems/group-anagrams/)

---

## Problem Statement

Given an array of lowercase strings `strs`, group the anagrams together in any order.

---

## Pattern Recognition & Intuition

Two strings are anagrams if and only if they have the exact same **canonical signature**:
- Either sort the characters (`O(K log K)` per word), or
- Count the 26 letter frequencies `a-z` (`O(K)` per word) and hash that 26-element signature into a HashMap storing `signature -> groupIndex`.

---

## Time & Space Complexity

- **Time Complexity:** $O(N \cdot K)$ where $N$ is the number of strings and $K$ is the max word length.
- **Space Complexity:** $O(N \cdot K)$ for the grouped strings and signatures.

---

## Implementations

- **Standard C++:** [01-group-anagrams.cpp](01-group-anagrams.cpp)
- **Pure Raw-Array C++:** [01-group-anagrams-array.cpp](01-group-anagrams-array.cpp)
