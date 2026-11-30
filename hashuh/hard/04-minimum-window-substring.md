# 04. Minimum Window Substring (LeetCode #76)

- **Difficulty:** Hard
- **Pattern:** Two-Frequency-Map Sliding Window (`formed == required` Invariant)
- **Reference:** [LeetCode 76 — Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)

---

## Problem Statement

Given two strings `s` and `t`, return the **minimum-length contiguous substring** of `s` such that **every character in `t` (including duplicates)** is included in the substring. If no such substring exists, return `""`.

### Examples
```text
Input:  s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"

Input:  s = "a", t = "a"
Output: "a"

Input:  s = "a", t = "aa"
Output: ""   (t needs TWO 'a's, but s only has one!)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"shortest/minimum contiguous substring containing all required characters (with frequencies)"**:
- **Contiguous substring** -> Sliding Window `[left .. right]` (expand `right` until valid, then shrink `left` as tight as possible while staying valid!).
- **Need to verify whether all character counts of `t` are satisfied in $O(1)$ per step** -> Two Frequency Maps (`need` and `window`) + a **`formed == required`** counter!

### Step 2: Why Comparing Both Maps Every Step Is Too Slow — And How `formed == required` Fixes It
Suppose `t = "AABC"`:
- `need = {'A': 2, 'B': 1, 'C': 1}` -> there are **`required = 3` distinct characters** whose quotas we must satisfy.
- Instead of looping over all 128 ASCII letters after every pointer move to check `window[c] >= need[c]`, maintain ONE integer **`formed`** = *"how many distinct characters in `t` currently have `window[c] >= need[c]`?"*
  - **When expanding `right` with `ch = s[right]`:**
    - `window[ch]++`
    - If `need[ch] > 0 && window[ch] == need[ch]` -> **`formed++`!**
      *(Notice `==`, NOT `>=`! If `need['A'] == 2`, we increment `formed` ONCE when `window['A']` reaches `2` — NOT again when a 3rd `'A'` enters!)*
  - **When shrinking `left` with `out = s[left]`:**
    - If `need[out] > 0 && window[out] == need[out]` -> **`formed--`!** (about to drop below quota!)
    - `window[out]--`, `left++`.

The instant **`formed == required`**, our window `[left .. right]` is guaranteed **100% valid** in $O(1)$ time!

### Step 3: The Expand-Then-Shrink Dance
1. **Expand `right`** forward to find a valid window (`formed == required`).
2. **While `formed == required`:**
   - Record `[left, right]` if `right - left + 1 < bestLen`.
   - **Shrink `left`** to shed useless characters (or extra duplicates) and squeeze out the tightest possible valid window!
3. Once shrinking breaks `formed < required`, resume expanding `right`!

Because `left` and `right` each only move forward from `0` to `|s| - 1`, every character enters once and leaves at most once -> strictly **$O(|s| + |t|)$ time!**

### Step 4: Algorithm Blueprint
1. If `|t| == 0 || |s| < |t|`, return `""`.
2. Build `need` frequency map from `t`, counting `required` = number of **distinct** characters in `t`.
3. Initialize `window` map, `formed = 0`, `left = 0`, `bestLen = INT_MAX` (`n + 1`), `bestStart = 0`.
4. For `right = 0` to `|s| - 1`:
   - `ch = s[right]`; `window[ch]++`.
   - If `need[ch] > 0 && window[ch] == need[ch]` -> `formed++`.
   - While `formed == required`:
     - If `right - left + 1 < bestLen`: update `bestLen = right - left + 1`, `bestStart = left`.
     - `out = s[left]`; if `need[out] > 0 && window[out] == need[out]` -> `formed--`.
     - `window[out]--`; `left++`.
5. If `bestLen > |s|`, return `""`; otherwise return `s.substr(bestStart, bestLen)`.

---

## Step-by-Step Dry-Run Trace

Input: `s = "ADOBECODEBANC"`, `t = "ABC"`
`need = {A:1, B:1, C:1}`, `required = 3`

| Phase | `left..right` | Substring | Key Counts (`A,B,C`) | `formed / req` | Action | `best` |
| :--- | :---: | :--- | :---: | :---: | :--- | :--- |
| Expand `r=0..5` | `0..5` | `"ADOBEC"` | `1, 1, 1` | **`3 / 3`** | First valid window! Save len `6` | `"ADOBEC"` |
| Shrink `l=0->1` | `1..5` | `"DOBEC"` | `0, 1, 1` | `2 / 3` | Lost `'A'`, stop shrinking | `"ADOBEC"` |
| Expand `r=6..10` | `1..10` | `"DOBECODEBA"` | `1, 2, 1` | **`3 / 3`** | Regained `'A'`! Len `10` | `"ADOBEC"` |
| Shrink `l=1..5` | `5..10` | `"CODEBA"` | `1, 1, 1` | **`3 / 3`** | Dropped `D,O,B(extra),E`, still valid! Len `6` | `"ADOBEC"` |
| Shrink `l=5->6` | `6..10` | `"ODEBA"` | `1, 1, 0` | `2 / 3` | Lost `'C'`, stop shrinking | `"ADOBEC"` |
| Expand `r=11..12` | `6..12` | `"ODEBANC"` | `1, 1, 1` | **`3 / 3`** | Regained `'C'`! Len `7` | `"ADOBEC"` |
| Shrink `l=6..9` | **`9..12`** | **`"BANC"`** | `1, 1, 1` | **`3 / 3`** | Dropped `O,D,E` -> **new best len `4`!** | **`"BANC"`** |
| Shrink `l=9->10` | `10..12` | `"ANC"` | `1, 0, 1` | `2 / 3` | Lost `'B'`, `right` finished -> Done! | **`"BANC"`** |

Final Output: **`"BANC"`**!

---

## Edge Cases & Common Pitfalls

1. **Setting `required = t.size()` instead of the number of *DISTINCT* characters in `t`:**
   - *Trap:* If `t = "AA"`, `t.size()` is `2`, but `window['A'] == need['A']` only triggers **once** (when `window['A']` hits `2`), so `formed` only ever reaches `1` and never matches `2`!
   - *Fix:* Increment `required` ONLY when inserting a character into `need` for the **first time** (`need[ch]` transitions `0 -> 1`).
2. **Using `>=` instead of `==` when updating `formed`:**
   - If `t = "ABC"` and `s = "AAAB"`, using `>=` would increment `formed` 3 times on `'A'` alone and falsely claim `formed == 3` without ever seeing `'C'`!
3. **Uppercase AND lowercase letters:**
   - `'A'` and `'a'` are distinct ASCII characters! Always index full ASCII (`0..255` or a general HashMap), NEVER `ch - 'a'`.
4. **No valid window exists (`s = "a"`, `t = "aa"`):**
   - `bestLen` stays `n + 1` -> explicitly check and return `""`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`04-minimum-window-substring.cpp`) | Pure Raw-Array C++ (`04-minimum-window-substring-array.cpp`) |
| :--- | :--- | :--- |
| **Frequency Tables** | Custom Separate-Chaining `CharCountMap` (`cap = 131`) for `need` and `window` | Direct-address `int need[256]`, `int window[256]` (zero collisions!) |
| **String Output** | `s.substr(bestStart, bestLen)` | Copies `s[bestStart .. bestStart + bestLen - 1]` into `char out[]` |
| **Sliding Window Logic** | Identical `formed == required` invariant | Identical `formed == required` invariant |

---

## Time & Space Complexity

- **Time Complexity:** $O(|s| + |t|)$ — $O(|t|)$ to build `need`, plus `right` and `left` each traverse `s` at most once ($2|s|$ total steps, $O(1)$ work per step).
- **Space Complexity:** $O(1)$ for fixed ASCII (`256` entries), or $O(|\Sigma|)$ for alphabet size $\Sigma$.

---

## Implementations

- **Standard C++:** [04-minimum-window-substring.cpp](04-minimum-window-substring.cpp)
- **Pure Raw-Array C++:** [04-minimum-window-substring-array.cpp](04-minimum-window-substring-array.cpp)
