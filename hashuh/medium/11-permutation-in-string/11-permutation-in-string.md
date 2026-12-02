# 11. Permutation in String (LeetCode #567)

- **Difficulty:** Medium
- **Pattern:** Fixed Sliding Window + `matches` Counter (`O(n)` early exit)
- **Reference:** [LeetCode 567 — Permutation in String](https://leetcode.com/problems/permutation-in-string/)

---

## Problem Statement

Given two strings `s1` and `s2`, return `true` if `s2` contains a **permutation** of `s1` as a contiguous substring, or `false` otherwise.

### Examples
```text
Input:  s1 = "ab", s2 = "eidbaooo"
Output: true   (s2 contains "ba")

Input:  s1 = "ab", s2 = "eidboaoo"
Output: false
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
"Does `s2` contain a **permutation** of `s1`?" is identical to asking: **"Does `s2` contain at least one anagram of `s1`?"**
- Unlike LC #438 where we collect *all* start indices, here we can **return `true` immediately** on the very first match!

### Step 2: HashMap vs. Fastest `matches == 26` Fixed Sliding Window
| Approach | Idea | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **HashMap Window (`checkInclusionHash`)** | Custom `CharFreqMap` for `need` and `window`, track `formed == required` | $O(|s_2|)$ | $O(k)$ | Works on general charsets |
| **Fastest (`checkInclusionFastest`)** | Direct `c1[26]` + `c2[26]` + `matches` counter with early `return true` | **$O(|s_2|)$** | **$O(1)$** | $O(1)$ per step, zero heap allocation, stops at first match |

---

## Step-by-Step Dry-Run Trace (`s1 = "ab"`, `s2 = "eidbaooo"`)

`c1`: `a=1, b=1`, rest `0`.

| Window | Substring | `c2` highlights | `matches` | Action |
| :---: | :--- | :--- | :---: | :--- |
| `[0..1]` | `"ei"` | `e:1, i:1` | `22` | Slide |
| `[1..2]` | `"id"` | `i:1, d:1` | `22` | Slide |
| `[2..3]` | `"db"` | `d:1, b:1` | `24` | Slide |
| `[3..4]` | `"ba"` | `b:1, a:1` | **`26`** | **Return `true` immediately!** (Doesn't even scan `"ooo"`!) |

---

## Edge Cases & Common Pitfalls

1. **`s1.size() > s2.size()`:** Return `false` upfront.
2. **Last window `[n - m .. n - 1]`:** Check `if (matches == 26) return true;` both inside the loop and once at the end!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`11-permutation-in-string.cpp`) | Pure Raw-Array C++ (`11-permutation-in-string-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Custom `CharFreqMap` + `formed == required` | Direct `c1[26]`, `c2[26]` + `matches` counter |
| **Early Exit** | Returns `true` on first valid window | Returns `true` on first valid window |

---

## Time & Space Complexity

- **Time Complexity:** $O(|s_1| + |s_2|)$.
- **Space Complexity:** $O(1)$ for fixed 26-letter lowercase alphabet.

---

## Implementations

- **Standard C++:** [11-permutation-in-string.cpp](11-permutation-in-string.cpp)
- **Pure Raw-Array C++:** [11-permutation-in-string-array.cpp](11-permutation-in-string-array.cpp)
