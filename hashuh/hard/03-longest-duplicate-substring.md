# 03. Longest Duplicate Substring (LeetCode #1044)

- **Difficulty:** Hard
- **Reference:** [LeetCode 1044 — Longest Duplicate Substring](https://leetcode.com/problems/longest-duplicate-substring/)

---

## Problem Statement

Given a string `s`, return the longest substring of `s` that occurs at least twice (overlapping occurrences allowed), or `""` if none exists.

---

## Pattern Recognition & Intuition

1. **Monotonicity -> Binary Search on Length:** If a duplicate substring of length `L` exists, one of length `L - 1` also exists. Binary search `L` in `[1, n - 1]`.
2. **Rabin-Karp Rolling Hash:** Slide a window of length `L` across `s` in $O(n)$ by subtracting the outgoing leftmost character (`s[i - 1] * base^(L - 1)`) and shifting in the incoming rightmost character.
3. **Collision Verification:** Because two different substrings can share a hash modulo `10^9 + 7` (and `h % cap`), always verify candidate matches character-by-character before returning!

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ average (binary search $\log n$ steps $\times$ $O(n)$ rolling hash pass).
- **Space Complexity:** $O(n)$ for bucket entries.

---

## Implementations

- **Standard C++:** [03-longest-duplicate-substring.cpp](03-longest-duplicate-substring.cpp)
- **Pure Raw-Array C++:** [03-longest-duplicate-substring-array.cpp](03-longest-duplicate-substring-array.cpp)
