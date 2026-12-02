# 10. Find All Anagrams in a String (LeetCode #438)

- **Difficulty:** Medium
- **Pattern:** Fixed-Size Sliding Window + `matches` Counter (`O(n)` without 26-array scans)
- **Reference:** [LeetCode 438 — Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/)

---

## Problem Statement

Given two strings `s` and `p`, return an array of all the start indices of `p`'s **anagrams** in `s`. You may return the answer in any order.

### Examples
```text
Input:  s = "cbaebabacd", p = "abc"
Output: [0, 6]
Explanation:
  Index 0: "cba" is an anagram of "abc".
  Index 6: "bac" is an anagram of "abc".

Input:  s = "abab", p = "ab"
Output: [0, 1, 2]
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"find all substrings of fixed length `|p|` that are anagrams / permutations of `p`"**:
- An anagram only depends on **character frequencies**!
- Because the window length `m = p.length()` is **fixed**, as we slide 1 character right, only **2 characters** change (`s[right]` enters, `s[left]` leaves).

### Step 2: HashMap vs. Fastest `matches == 26` Incremental Sliding Window
| Approach | Idea | Time | Space | Why It Matters |
| :--- | :--- | :---: | :---: | :--- |
| **Brute Force** | Extract every substring of length `m`, check anagram | $O(n \cdot m)$ | $O(1)$ | Re-counts overlapping characters from scratch |
| **HashMap Window (`findAnagramsHash`)** | Custom `CharFreqMap` for `need` and `window`, track `formed == required` | $O(n)$ | $O(k)$ | Works for any charset (ASCII/Unicode) |
| **Fastest (`findAnagramsFastest`)** | Direct `sCount[26]` + `pCount[26]` + **`matches`** counter (`0..26`) | **$O(n)$** | **$O(1)$** | Truly $O(1)$ per slide — doesn't even loop 26 times per step! |

### Step 3: How the `matches` Counter Works
Before sliding:
- Fill `pCount[26]` and `sCount[26]` for the first `m` characters.
- Count how many of the 26 letters currently satisfy `sCount[c] == pCount[c]` -> store in `matches`.
On each slide (`right` from `m` to `n - 1`):
1. If `matches == 26`, record `left = right - m`.
2. Add `in = s[right] - 'a'`:
   - `sCount[in]++`
   - If `sCount[in] == pCount[in]` -> `matches++`.
   - Else if `sCount[in] == pCount[in] + 1` -> `matches--` (it just broke a match!).
3. Remove `out = s[right - m] - 'a'`:
   - `sCount[out]--`
   - If `sCount[out] == pCount[out]` -> `matches++`.
   - Else if `sCount[out] == pCount[out] - 1` -> `matches--`.
4. After the loop, check `if (matches == 26)` for the final window `[n - m .. n - 1]`.

---

## Step-by-Step Dry-Run Trace (`s = "cbaebabacd"`, `p = "abc"`)

`pCount`: `a=1, b=1, c=1`, all other `23` letters `= 0`.

| Window | Substring | `sCount` (`a,b,c`) | `matches` | Output Recorded |
| :---: | :--- | :---: | :---: | :--- |
| `[0..2]` | `"cba"` | `1, 1, 1` | **`26`** | **`0`** |
| `[1..3]` | `"bae"` | `1, 1, 0 (+e)` | `24` | — |
| `[2..4]` | `"aeb"` | `1, 1, 0 (+e)` | `24` | — |
| `[3..5]` | `"eba"` | `1, 1, 0 (+e)` | `24` | — |
| `[4..6]` | `"bab"` | `1, 2, 0` | `24` | — |
| `[5..7]` | `"aba"` | `2, 1, 0` | `24` | — |
| `[6..8]` | `"bac"` | `1, 1, 1` | **`26`** | **`6`** |
| `[7..9]` | `"acd"` | `1, 0, 1 (+d)` | `23` | — |

Result: **`[0, 6]`**!

---

## Edge Cases & Common Pitfalls

1. **`s.size() < p.size()`:**
   - Immediately return `{}` so initial `m`-character fill never goes out of bounds.
2. **Updating `matches` when `in == out`:**
   - Because we update `sCount[in]` first (adjusting `matches`), then `sCount[out]` second (adjusting `matches`), even if `in == out` both transitions cancel cleanly!
3. **Forgetting the last window:**
   - Checking `matches == 26` before sliding covers windows `0 .. n - m - 1`, so check one last time after the loop for `n - m`!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`10-find-all-anagrams-in-a-string.cpp`) | Pure Raw-Array C++ (`10-find-all-anagrams-in-a-string-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Two custom `CharFreqMap` tables + `formed == required` | Direct `sCount[26]`, `pCount[26]` + `matches` counter |
| **Output** | `vector<int>` | `int out[]`, returns count `outLen` |

---

## Time & Space Complexity

- **Time Complexity:** $O(|s| + |p|)$ — truly $O(1)$ per character step in the `matches` version!
- **Space Complexity:** $O(1)$ for fixed 26-letter alphabet (excluding output array).

---

## Implementations

- **Standard C++:** [10-find-all-anagrams-in-a-string.cpp](10-find-all-anagrams-in-a-string.cpp)
- **Pure Raw-Array C++:** [10-find-all-anagrams-in-a-string-array.cpp](10-find-all-anagrams-in-a-string-array.cpp)
