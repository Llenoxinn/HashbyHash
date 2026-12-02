# 14. Word Pattern (LeetCode #290)

- **Difficulty:** Easy
- **Pattern:** Bijective Two-Way Mapping vs. Last-Seen Position Index Trick
- **Reference:** [LeetCode 290 — Word Pattern](https://leetcode.com/problems/word-pattern/)

---

## Problem Statement

Given a `pattern` and a string `s`, return `true` if `s` follows the **same pattern**. Here, *follow* means a **full bijection** (one-to-one and onto mapping) between a letter in `pattern` and a non-empty word in `s` separated by single spaces.

### Examples
```text
Input:  pattern = "abba", s = "dog cat cat dog"
Output: true

Input:  pattern = "abba", s = "dog cat cat fish"
Output: false

Input:  pattern = "aaaa", s = "dog cat cat dog"
Output: false

Input:  pattern = "abba", s = "dog dog dog dog"
Output: false   ('a' and 'b' cannot both map to "dog"!)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Notice this is **Isomorphic Strings (LC #205)** upgraded from characters to **whole words**:
- Every letter `p` must map to **at most one** word `w`, AND every word `w` must map to **at most one** letter `p`!

### Step 2: Hash Table vs. Fastest Optimal Solution
| Approach | Idea | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Two-Way Bijection Maps (`wordPatternHash`)** | Maintain `charToWord` + `wordToChar` HashMaps | $O(N)$ | $O(N)$ | Crystal-clear bijection check |
| **Fastest (`wordPatternFastest`)** | **Last-Seen Position Index** (`lastChar[26]` + `wordLastIdx` map) — compare `lastChar[p - 'a'] == lastWordIdx[w]` using `i + 1`! | **$O(N)$** | **$O(N)$** | Only ONE HashMap (`word -> int`) instead of storing strings in two maps; streams `s` inline without pre-allocating a `vector<string>`! |

### Step 3: Why Last-Seen Position Index (`i + 1`) Works
If `pattern[i]` was last seen at step `k` and `word[i]` was ALSO last seen at step `k` (or both are unseen, `0`), then they represent the exact same bijection class! Using `i + 1` reserves `0` as "never seen".

---

## Step-by-Step Dry-Run Trace (`pattern = "abba"`, `s = "dog dog dog dog"`)

| Step (`i`) | `p = pattern[i]` | `w = word[i]` | `lastChar[p]` | `lastWord[w]` | Equal? | Update to `i + 1` |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- |
| 0 | `'a'` | `"dog"` | `0` | `0` | Yes | `lastChar['a']=1, lastWord["dog"]=1` |
| 1 | `'b'` | `"dog"` | `0` | `1` | **No (`0 != 1`)** | Return **`false`** immediately! |

---

## Edge Cases & Common Pitfalls

1. **Number of words != `pattern.length()`:**
   - E.g. `pattern = "aba"`, `s = "dog cat"` or `pattern = "a"`, `s = "dog cat"`. Must verify exact word count match!
2. **One-directional map bug:**
   - Only mapping `char -> word` fails on `pattern = "abba", s = "dog dog dog dog"` because `'a' -> "dog"` and `'b' -> "dog"` both succeed in one direction!
3. **Comparing string tokens without full equality check after hash:**
   - Always verify `entry.word == w` on bucket lookup to prevent hash collision false positives.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`14-word-pattern.cpp`) | Pure Raw-Array C++ (`14-word-pattern-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Two-way `CharToWord` + `WordToChar` maps | Two-way `charToWord[26]` + linear-probing `WordToCharMap` |
| **Fastest Solution** | Single-pass inline word scan + `lastChar[26]` + `WordLastPosMap` | Single-pass inline `char[]` scan + `lastChar[26]` + `WordLastPosMap` |

---

## Time & Space Complexity

- **Time Complexity:** $O(N)$ where $N$ is the length of `s` (single linear pass over characters).
- **Space Complexity:** $O(W)$ for storing unique words seen.

---

## Implementations

- **Standard C++:** [14-word-pattern.cpp](14-word-pattern.cpp)
- **Pure Raw-Array C++:** [14-word-pattern-array.cpp](14-word-pattern-array.cpp)
