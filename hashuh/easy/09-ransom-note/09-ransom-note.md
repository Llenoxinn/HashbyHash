# 09. Ransom Note (LeetCode #383)

- **Difficulty:** Easy *(Solved on LeetCode: `Acetylsphae`)*
- **Pattern:** Character Frequency HashMap vs. Direct-Address Array
- **Reference:** [LeetCode 383 — Ransom Note](https://leetcode.com/problems/ransom-note/)

---

## Problem Statement

Given two strings `ransomNote` and `magazine`, return `true` if `ransomNote` can be constructed by using the letters from `magazine`, and `false` otherwise. Each letter in `magazine` can only be used **once** in `ransomNote`.

### Examples
```text
Input:  ransomNote = "a", magazine = "b"
Output: false

Input:  ransomNote = "aa", magazine = "ab"
Output: false   (magazine only has one 'a')

Input:  ransomNote = "aa", magazine = "aab"
Output: true
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks: **"Can string A be built from characters in string B (each used at most once)?"**:
- Order does NOT matter — only character **supply (`magazine`) >= demand (`ransomNote`)** matters!
- Quick length prune: if `ransomNote.length > magazine.length`, it is impossible -> return `false` immediately.

### Step 2: Start with Brute Force & Isolate the Bottleneck
Brute force scans `magazine` for every character in `ransomNote` and marks matched characters as used (`'*'`). That takes $O(n \cdot m)$ time.
- **Bottleneck:** Repeatedly scanning `magazine` linearly to find an unused copy of `ch`.
- **Fix:** Pre-count every character in `magazine` once in $O(m)$ using a **frequency table**, then check each character of `ransomNote` in $O(1)$!

### Step 3: Hash Table vs. Fastest Optimal Solution
| Approach | Data Structure | Time | Space | When to Use |
| :--- | :--- | :---: | :---: | :--- |
| **HashMap (`canConstructHash`)** | Separate-chaining `CharFreqMap` (`char -> count`) | $O(n + m)$ | $O(k)$ ($k$ unique chars) | General ASCII / Unicode alphabets |
| **Fastest (`canConstructFastest`)** | Direct-address `int freq[26]` | **$O(n + m)$** | **$O(1)$** (26 ints) | Lowercase `'a'..'z'` — zero hashing overhead, cache-resident |

### Step 4: Algorithm Blueprint
1. If `ransomNote.size() > magazine.size()`, return `false`.
2. Count each character `ch` in `magazine`: `freq[ch]++`.
3. For each character `ch` in `ransomNote`:
   - Decrement `freq[ch]--`.
   - If the updated count is `< 0`, return `false` immediately!
4. Return `true`.

---

## Step-by-Step Dry-Run Trace

Input: `ransomNote = "aa"`, `magazine = "aab"`

1. **Build supply from `magazine`:**
   - `'a'` -> `{a: 1}`
   - `'a'` -> `{a: 2}`
   - `'b'` -> `{a: 2, b: 1}`
2. **Consume demand from `ransomNote`:**
   | Step | `ransomNote[i]` | `freq` Before | `freq` After | `< 0`? | Action |
   | :---: | :---: | :---: | :---: | :---: | :--- |
   | 0 | `'a'` | `2` | `1` | No | Continue |
   | 1 | `'a'` | `1` | `0` | No | Continue |
3. All characters satisfied -> return **`true`**.

---

## Edge Cases & Common Pitfalls

1. **Length early-exit (`n > m`):** Prevents unnecessary work when `ransomNote` is longer than `magazine`.
2. **Using a HashSet instead of a HashMap:** `"aa"` from `"ab"` fails! You MUST count frequencies, not just presence.
3. **Empty `ransomNote` (`""`):** Always `true`, even if `magazine` is also empty.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`09-ransom-note.cpp`) | Pure Raw-Array C++ (`09-ransom-note-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Custom `CharFreqMap` with separate chaining (`cap = 67`) | Linear-probing `CharFreqMap` (`MAX = 67`) |
| **Fastest Solution** | Direct-address `int freq[26]` | Direct-address `int freq[26]` on C-strings `char[]` |

---

## Time & Space Complexity

- **Time Complexity:** $O(n + m)$ where $n = |\text{ransomNote}|$ and $m = |\text{magazine}|$.
- **Space Complexity:** $O(1)$ for fixed 26 lowercase letters (or $O(k)$ for $k$ distinct characters in the general HashMap).

---

## Implementations

- **Standard C++:** [09-ransom-note.cpp](09-ransom-note.cpp)
- **Pure Raw-Array C++:** [09-ransom-note-array.cpp](09-ransom-note-array.cpp)
