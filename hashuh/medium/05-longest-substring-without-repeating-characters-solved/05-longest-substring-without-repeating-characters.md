# 05. Longest Substring Without Repeating Characters (LeetCode #3)

- **Difficulty:** Medium
- **Pattern:** Sliding Window + Last-Seen Index HashMap (`char -> lastSeenIndex`)
- **Reference:** [LeetCode 3 — Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/)

---

## Problem Statement

Given a string `s`, find the **length of the longest contiguous substring** without any repeating characters.

### Examples
```text
Input:  s = "abcabcbb"
Output: 3   ("abc")

Input:  s = "bbbbb"
Output: 1   ("b")

Input:  s = "pwwkew"
Output: 3   ("wke" — note "pwke" is a subsequence, NOT a contiguous substring!)

Input:  s = "abba"
Output: 2   ("ab" or "ba" — classic stale-index trap!)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"longest contiguous substring with no duplicates / at most K distinct characters"**:
- **Contiguous substring** -> Sliding Window `[left .. right]`!
- **Detect duplicate inside the window in $O(1)$** -> Hash table!

### Step 2: Upgrade from HashSet Shrinking to HashMap Jumping
- **Level 1 (HashSet + `while` shrink):** Keep a HashSet of characters currently in `[left .. right]`. When `s[right]` is already in the set, shrink `left++` one character at a time while removing `s[left]` until the duplicate is gone. That visits each char up to twice ($O(n)$).
- **Level 2 (HashMap `char -> lastSeenIndex` — Instant Jump!):**
  Instead of sliding `left` one step at a time, store the **most recent index** where each character appeared!
  When `s[right]` was last seen at `prev = lastSeen[s[right]]`:
  - If `prev >= left`, then `s[prev]` is **inside** our current window `[left .. right - 1]`.
  - We can **instantly teleport `left = prev + 1`** in $O(1)$ — skipping every character before and including the old duplicate!

### Step 3: The #1 Classic Bug — Why `if (prev >= left)` Is Mandatory!
Trace `s = "abba"` WITHOUT the `prev >= left` guard:
- `right = 0 ('a')`: `lastSeen['a'] = 0`, `left = 0`, window `"a"` (len 1)
- `right = 1 ('b')`: `lastSeen['b'] = 1`, `left = 0`, window `"ab"` (len 2)
- `right = 2 ('b')`: `prev = 1 >= 0` -> `left` jumps to `1 + 1 = 2`! Window `"b"` (len 1).
- `right = 3 ('a')`: `lastSeen['a']` is STILL `0` (from BEFORE `left = 2`!)!
  - If you blindly did `left = prev + 1`, `left` would jump **BACKWARD** from `2` to `1` — pulling the duplicate `'b'` back into your window and wrongly returning `3`!
  - With **`if (prev >= left) left = prev + 1;`**, `0 >= 2` is **false**, so `left` stays at `2`! Window is `"ba"` (len `2`).

**Golden Rule of Sliding Window:** `left` must **NEVER move backward!**

### Step 4: Algorithm Blueprint
1. Initialize `lastSeen` map (all characters mapped to `-1`), `left = 0`, `best = 0`.
2. For `right = 0` to `n - 1`:
   - `ch = (unsigned char)s[right]`.
   - `prev = lastSeen.get(ch)`.
   - If `prev >= left`, teleport `left = prev + 1`.
   - Record `lastSeen.put(ch, right)`.
   - Update `best = max(best, right - left + 1)`.
3. Return `best`.

---

## Step-by-Step Dry-Run Trace

### Trace 1: `s = "pwwkew"`
| `right` | `s[right]` | `prev = lastSeen[ch]` | `prev >= left`? | New `left` | Active Window `s[left..right]` | Window Len | `best` |
| :-: | :-: | :-: | :-: | :-: | :--- | :-: | :-: |
| 0 | `'p'` | `-1` | No | `0` | `"p"` | 1 | `1` |
| 1 | `'w'` | `-1` | No | `0` | `"pw"` | 2 | `2` |
| 2 | `'w'` | `1` | **Yes (`1 >= 0`)** | **`2`** | `"w"` | 1 | `2` |
| 3 | `'k'` | `-1` | No | `2` | `"wk"` | 2 | `2` |
| 4 | `'e'` | `-1` | No | `2` | `"wke"` | **3** | **`3`** |
| 5 | `'w'` | `2` | **Yes (`2 >= 2`)** | **`3`** | `"kew"` | 3 | **`3`** |

Final Answer: **`3`**!

### Trace 2: `s = "abba"` (Stale Index Protection)
| `right` | `s[right]` | `prev` | `prev >= left`? | New `left` | Active Window | `best` |
| :-: | :-: | :-: | :-: | :-: | :--- | :-: |
| 0 | `'a'` | `-1` | No | `0` | `"a"` | `1` |
| 1 | `'b'` | `-1` | No | `0` | `"ab"` | **`2`** |
| 2 | `'b'` | `1` | **Yes (`1 >= 0`)** | `2` | `"b"` | `2` |
| 3 | `'a'` | `0` | **No (`0 < 2`, stale!)** | `2` | `"ba"` | **`2`** |

---

## Edge Cases & Common Pitfalls

1. **Letting `left` move backward on stale entries (`"abba"`):**
   - Always check `if (prev >= left)` (or `left = max(left, prev + 1)`).
2. **Empty string `""`:**
   - Loop runs 0 times -> returns `best = 0`.
3. **Spaces, digits, symbols (`"a b!a"`):**
   - LeetCode #3 allows full ASCII (letters, digits, symbols, spaces) — never assume `'a'..'z'` only! Use `(unsigned char)s[right]` with a 256-slot table or general HashMap.
4. **Updating `lastSeen` BEFORE reading `prev`:**
   - Read `prev = lastSeen.get(ch)` **first**, adjust `left`, and **then** overwrite `lastSeen.put(ch, right)`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`05-longest-substring-without-repeating-characters.cpp`) | Pure Raw-Array C++ (`05-longest-substring-without-repeating-characters-array.cpp`) |
| :--- | :--- | :--- |
| **Last-Seen Store** | Custom Separate-Chaining `LastSeenMap` (`cap = 67`) | Direct-address array `int lastSeen[256]` initialized to `-1` |
| **String Input** | `string s` | Null-terminated `char s[]` |
| **Window Update** | Exact same `prev >= left` teleport logic | Exact same `prev >= left` teleport logic |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — `right` visits every character once, doing $O(1)$ map lookup and update per step.
- **Space Complexity:** $O(1)$ for fixed ASCII (`256` slots), or $O(\min(n, \Sigma))$ for alphabet size $\Sigma$.

---

## Implementations

- **Standard C++:** [05-longest-substring-without-repeating-characters.cpp](05-longest-substring-without-repeating-characters.cpp)
- **Pure Raw-Array C++:** [05-longest-substring-without-repeating-characters-array.cpp](05-longest-substring-without-repeating-characters-array.cpp)
