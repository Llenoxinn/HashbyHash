# 06. Substring with Concatenation of All Words (LeetCode #30)

- **Difficulty:** Hard
- **Pattern:** Word-Granularity Offset Sliding Window + Word Frequency HashMap
- **Reference:** [LeetCode 30 — Substring with Concatenation of All Words](https://leetcode.com/problems/substring-with-concatenation-of-all-words/)

---

## Problem Statement

You are given a string `s` and an array of strings `words` where **every word has the exact same length `L`**.
A **concatenated substring** is a substring of `s` that contains **every word of `words` concatenated in any order** (respecting duplicate word counts, with no extra characters in between).
Return all **starting indices** of such concatenated substrings in `s`.

### Examples
```text
Input:  s = "barfoothefoobarman", words = ["foo", "bar"]
Output: [0, 9]
Explanation:
  Index 0: "barfoo" = "bar" + "foo"
  Index 9: "foobar" = "foo" + "bar"

Input:  s = "wordgoodgoodgoodbestword", words = ["word", "good", "best", "word"]
Output: []   (needs TWO "word"s and ONE "good" in a 16-char window)

Input:  s = "barfoofoobarthefoobarman", words = ["bar", "foo", "the"]
Output: [6, 9, 12]
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
1. **"Concatenation of all words in ANY order"** -> Order doesn't matter, only **word frequencies** matter -> **Word Frequency HashMap (`word -> neededCount`)**!
2. **"All words have the EXACT SAME length `L`"** -> **THIS IS THE GOLDEN CLUE!**
   It means every valid answer is simply a sequence of `W = words.size()` consecutive blocks of size `L` (total window length `W * L`).

### Step 2: Why Brute Force Re-Scans the Same Words Over and Over
Brute force tries every starting index `i = 0 .. n - W*L` and builds a fresh word-count map for all `W` blocks -> $O(n \cdot W \cdot L)$.
- Notice that checking index `0` (`[0..2], [3..5], [6..8]`) and checking index `3` (`[3..5], [6..8], [9..11]`) overlap on **almost every single word**!
- Why not slide by **one word (`+L`) at a time**, just like a character sliding window?!

### Step 3: The `L`-Offset Sliding Window Trick
If you start at `offset = 0` and step by `+L` (`0, L, 2L, 3L, ...`), you only check starting positions `0, L, 2L, ...` — you'd miss an answer starting at index `1`!
**Solution:** Run the word-stride sliding window **`L` times**, once for each starting phase **`offset = 0, 1, ..., L - 1`**:
- `offset = 0` covers positions `0, L, 2L, 3L, ...`
- `offset = 1` covers positions `1, L+1, 2L+1, ...`
- ...
- `offset = L - 1` covers positions `L-1, 2L-1, 3L-1, ...`

Every index in `s` belongs to **exactly one** offset! Inside each offset pass, maintain `left`, `right` (jumping by `L`), `window` word-count map, and `matchedWords` count:
1. Extract word `w = s[right .. right + L - 1]`.
2. **Case A — `w` is NOT in `need` (`need[w] == 0`):**
   - No valid concatenation can EVER contain `w`!
   - **Hard reset:** clear `window`, set `matchedWords = 0`, and jump `left = right + L`!
3. **Case B — `w` IS in `need`:**
   - Increment `window[w]++` and `matchedWords++`.
   - **Too many copies of `w` (`window[w] > need[w]`):**
     - Shrink `left` forward by `+L` (decrementing `window[leftWord]` and `matchedWords--`) **until `window[w] <= need[w]`**!
   - **Exact match (`matchedWords == W`):**
     - Since every word in `[left .. right + L - 1]` is valid AND no word exceeds its `need` count AND there are `W` words total, `[left .. right + L - 1]` is **guaranteed** to be an exact permutation of `words`!
     - Record `left` as an answer!

### Step 4: Algorithm Blueprint
1. Let `W = words.size()`, `L = words[0].size()`, `n = s.size()`. If `W == 0 || L == 0 || n < W * L`, return `{}`.
2. Build `need` HashMap (`word -> count`) from `words`.
3. For `offset = 0` to `L - 1`:
   - Create fresh `window` map, `left = offset`, `matchedWords = 0`.
   - For `right = offset; right + L <= n; right += L`:
     - Extract `w = s[right .. right + L - 1]`.
     - If `need.get(w) == 0`:
       - Clear `window`, `matchedWords = 0`, `left = right + L`.
     - Else:
       - `window.add(w, 1)`, `matchedWords++`.
       - While `window.get(w) > need.get(w)`:
         - `leftWord = s[left .. left + L - 1]`.
         - `window.add(leftWord, -1)`, `matchedWords--`, `left += L`.
       - If `matchedWords == W`: record `left`!
4. Return collected starting indices.

---

## Step-by-Step Dry-Run Trace

Input: `s = "barfoofoobarthefoobarman"`, `words = ["bar", "foo", "the"]`
`L = 3`, `W = 3`, `need = {"bar": 1, "foo": 1, "the": 1}`

### Trace for `offset = 0` (chunks at `0, 3, 6, 9, 12, 15, 18, 21`)
Chunks: `0:"bar"`, `3:"foo"`, `6:"foo"`, `9:"bar"`, `12:"the"`, `15:"foo"`, `18:"bar"`, `21:"man"`

| `right` | Chunk `w` | In `need`? | Action & Shrinks | `left` | `window` Counts | `matched` | Found? |
| :-: | :---: | :-: | :--- | :-: | :--- | :-: | :---: |
| `0` | `"bar"` | Yes | Add `"bar"` | `0` | `{bar:1}` | `1` | — |
| `3` | `"foo"` | Yes | Add `"foo"` | `0` | `{bar:1, foo:1}` | `2` | — |
| `6` | `"foo"` | Yes | Add `"foo"` -> `foo:2 > 1`! Shrink `"bar"`(`0`), shrink `"foo"`(`3`) -> `left=6` | `6` | `{foo:1}` | `1` | — |
| `9` | `"bar"` | Yes | Add `"bar"` | `6` | `{foo:1, bar:1}` | `2` | — |
| `12` | `"the"` | Yes | Add `"the"` -> `matched == 3`! | **`6`** | `{foo:1, bar:1, the:1}` | **`3`** | **`6`!** |
| `15` | `"foo"` | Yes | Add `"foo"` -> `foo:2 > 1`! Shrink `"foo"`(`6`) -> `left=9`, `matched == 3`! | **`9`** | `{bar:1, the:1, foo:1}` | **`3`** | **`9`!** |
| `18` | `"bar"` | Yes | Add `"bar"` -> `bar:2 > 1`! Shrink `"bar"`(`9`) -> `left=12`, `matched == 3`! | **`12`** | `{the:1, foo:1, bar:1}` | **`3`** | **`12`!** |
| `21` | `"man"` | **No** | Unknown word -> reset `window = {}`, `left = 24` | `24` | `{}` | `0` | — |

Offsets `1` and `2` yield no matches. Final Answer: **`[6, 9, 12]`**!

---

## Edge Cases & Common Pitfalls

1. **Duplicate words in `words` (e.g., `["word", "good", "best", "word"]`):**
   - You MUST use a **frequency map** (`need["word"] = 2`), never a HashSet!
2. **Only checking `offset = 0`:**
   - Fails immediately on inputs like `s = "xbarfoo"`, `words = ["foo", "bar"]` where the match starts at index `1` (`1 % 3 != 0`).
3. **Forgetting to reset `window` on an invalid word:**
   - When encountering `"man"` (not in `need`), leaving old words inside `window` corrupts counts for subsequent chunks! Always clear `window`, reset `matchedWords = 0`, and set `left = right + L`.
4. **Resetting `window` lazily vs. allocating huge tables:**
   - In the raw-array version, `clear()` simply resets `state[i] = EMPTY` across the small hash table — fast and zero dynamic allocation.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`06-substring-with-concatenation-of-all-words.cpp`) | Pure Raw-Array C++ (`06-substring-with-concatenation-of-all-words-array.cpp`) |
| :--- | :--- | :--- |
| **Word Frequency Map** | Custom Separate-Chaining `WordFreqMap` (`vector<vector<WordEntry>>`, `cap = 509`, base-131 string hash) | Custom Linear-Probing `WordFreqMap` storing fixed `char keys[MAX][WORD_MAX]` + `counts[MAX]` + `state[MAX]` |
| **Word Extraction** | `s.substr(pos, L)` | Copies `L` chars into stack `char buf[WORD_MAX]` with null terminator |
| **Offset Sliding Loop** | Identical `L`-phase sliding window with exact `while (window > need)` shrink | Identical `L`-phase sliding window |

---

## Time & Space Complexity

- **Time Complexity:** $O(n \cdot L)$ average — there are `L` offset passes; each pass touches $n / L$ chunks, and each chunk is added and removed at most once, taking $O(L)$ time to slice/hash -> $L \times (n / L) \times L = O(n \cdot L)$ (independent of `W`!).
- **Space Complexity:** $O(W \cdot L)$ for storing the `need` and `window` word-frequency HashMaps.

---

## Implementations

- **Standard C++:** [06-substring-with-concatenation-of-all-words.cpp](06-substring-with-concatenation-of-all-words.cpp)
- **Pure Raw-Array C++:** [06-substring-with-concatenation-of-all-words-array.cpp](06-substring-with-concatenation-of-all-words-array.cpp)
