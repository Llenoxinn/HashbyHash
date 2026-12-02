# 05. Valid Anagram (LeetCode #242)

- **Difficulty:** Easy
- **Pattern:** Direct-Address Frequency Table / Character Frequency HashMap
- **Reference:** [LeetCode 242 — Valid Anagram](https://leetcode.com/problems/valid-anagram/)

---

## Problem Statement

Given two strings `s` and `t`, return `true` if `t` is an **anagram** of `s` (uses the exact same characters with the exact same frequencies, in any order), and `false` otherwise.

### Examples
```text
Input:  s = "anagram", t = "nagaram"
Output: true

Input:  s = "rat", t = "car"
Output: false

Input:  s = "aacc", t = "ccac"
Output: false   (same unique letters, different counts!)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks whether two strings/arrays are **rearrangements (permutations)** of each other:
- Order does NOT matter — only the **frequency (count)** of each character matters!
- Immediately reject length mismatches upfront: if `s.length != t.length`, return `false` in $O(1)$.

### Step 2: Compare Sorting vs. Frequency Hashing
- **Sorting both strings:** $O(n \log n)$ time — works, but overkill because we never needed alphabetical order!
- **Frequency Counting (Hash Table):** Count occurrences in `s`, then cancel them out with `t` in **$O(n)$ time**!

### Step 3: Direct-Address Array vs. General HashMap
1. **When keys are small & bounded (`'a'..'z'`, only 26 values):**
   - `int freq[26]` with index `ch - 'a'` is a **perfect collision-free hash table**!
   - One-pass balance trick: for each index `i`, increment `freq[s[i] - 'a']++` and decrement `freq[t[i] - 'a']--`. At the end, every entry must be `0`!
2. **When keys are general (ASCII / Unicode / arbitrary tokens — follow-up interview question!):**
   - You can't allocate a fixed 26-slot array for Unicode! Use a **HashMap (`char/int -> count`)** with modulo hashing and separate chaining (shown in `05-valid-anagram.cpp`).

### Step 4: Algorithm Blueprint
1. Check lengths: if `len(s) != len(t)`, return `false`.
2. Count character frequencies of `s` (`+1` per character).
3. Subtract character frequencies of `t` (`-1` per character).
   - **Early exit:** if subtracting any character drops its count below `0`, return `false` immediately (`t` has more of that character than `s`!).
4. Verify all remaining counts are `0` (guaranteed if lengths matched and no count dropped below `0`!). Return `true`.

---

## Step-by-Step Dry-Run Trace

### Trace 1: `s = "anagram"`, `t = "nagaram"` (`len = 7`, Single-Pass `+1 / -1` Balance)
| `i` | `s[i]` (`+1`) | `t[i]` (`-1`) | Non-Zero Entries in `freq[]` After Step |
| :-: | :-: | :-: | :--- |
| 0 | `'a'` | `'n'` | `{a: +1, n: -1}` |
| 1 | `'n'` | `'a'` | `{}` (all zero!) |
| 2 | `'a'` | `'g'` | `{a: +1, g: -1}` |
| 3 | `'g'` | `'a'` | `{}` (all zero!) |
| 4 | `'r'` | `'r'` | `{}` |
| 5 | `'a'` | `'a'` | `{}` |
| 6 | `'m'` | `'m'` | `{}` |

All 26 buckets equal `0` -> return **`true`**!

### Trace 2: `s = "aacc"`, `t = "ccac"` (`len = 4`)
| `i` | `s[i]` (`+1`) | `t[i]` (`-1`) | Non-Zero Entries in `freq[]` After Step |
| :-: | :-: | :-: | :--- |
| 0 | `'a'` | `'c'` | `{a: +1, c: -1}` |
| 1 | `'a'` | `'c'` | `{a: +2, c: -2}` |
| 2 | `'c'` | `'a'` | `{a: +1, c: -1}` |
| 3 | `'c'` | `'c'` | `{a: +1, c: -1}` |

`freq['a' - 'a'] = 1 != 0` -> return **`false`**!

---

## Edge Cases & Common Pitfalls

1. **Forgetting the length check:**
   - If you only decrement counts for `t` and check `count < 0`, then `s = "abc"`, `t = "ab"` wouldn't go negative unless you check `len(s) == len(t)` first!
2. **Checking only set membership instead of frequencies:**
   - `s = "aacc"` and `t = "ccac"` have the exact same unique characters `{'a', 'c'}` — a HashSet fails; you MUST track counts!
3. **Empty strings (`s = ""`, `t = ""`):**
   - Equal length `0`, all counts stay `0` -> returns `true`.
4. **Unicode / mixed-case follow-up:**
   - Interviewers almost always ask: *"What if the inputs contain Unicode characters?"* Answer: switch from `freq[26]` to a HashMap (`codePoint -> count`) so space scales with distinct characters $O(k)$ instead of alphabet size.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`05-valid-anagram.cpp`) | Pure Raw-Array C++ (`05-valid-anagram-array.cpp`) |
| :--- | :--- | :--- |
| **Table Type** | Custom Separate-Chaining `CharFreqMap` (`cap = 67`, works for any char/ASCII) | Direct-Address Perfect Hash Array `int freq[26]` |
| **String Input** | `string s, string t` | Null-terminated `char s[], char t[]` |
| **Verification** | Increment for `s`, decrement for `t` with early exit on `< 0` | Single simultaneous `+1`/`-1` pass + 26-slot zero check |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ where $n$ is the length of the strings.
- **Space Complexity:** $O(1)$ for fixed 26-letter lowercase alphabet (or $O(k)$ for $k$ distinct characters in a general HashMap).

---

## Implementations

- **Standard C++:** [05-valid-anagram.cpp](05-valid-anagram.cpp)
- **Pure Raw-Array C++:** [05-valid-anagram-array.cpp](05-valid-anagram-array.cpp)
