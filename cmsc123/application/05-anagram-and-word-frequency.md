# Part 2 — 05. K-Anagrams & Most Frequent Element (`HashMap` ADT-Only)

- **Exam Style:** Part 2 — Application (Using `HashMap` Without Any Map Iterator!)
- **Allowed ADT Operations:**
  - `HashMap`: `put(key, val)`, `get(key)`, `containsKey(key)`, `remove(key)`, `getSize()`, `isEmpty()`
- **Prompts:**
  1. **`bool areKAnagrams(string s1, string s2, int k)`** — Two strings are **K-anagrams** if they have the same length and we can change **at most `k` characters** in `s1` to make it an anagram of `s2`. Implement in $O(n)$ average time using ONLY `HashMap` ADT operations.
  2. **`int mostFrequentFirst(int arr[], int n)`** — Given a non-empty integer array `arr[]`, return the element with the **highest frequency**. If multiple elements tie for the highest frequency, return the one whose **first appearance** in `arr[]` is earliest. Implement in $O(n)$ average time using ONLY `HashMap` ADT operations (remember: `HashMap` has **NO iterator**!).

### Examples
```text
areKAnagrams("fodr", "gork", 2)   -> true   (replace 'f'->'g' and 'd'->'k': 2 <= 2)
areKAnagrams("anagram", "grammar", 3) -> true  (needs 2 changes: 'a'->'r', 'n'->'m')
areKAnagrams("anagram", "grammar", 1) -> false (needs 2 > 1)

mostFrequentFirst([3, 1, 2, 1, 3, 2]) -> 3  (all appear twice; 3 appeared earliest!)
mostFrequentFirst([4, 2, 2, 4, 4])    -> 4  (4 appears 3 times)
```

---

## How to Approach This on an Exam

### Problem 1: Why `areKAnagrams` Does NOT Need a Loop Over All Keys!
Suppose `s1 = "anagram"` (`a:3, n:1, g:1, r:1, m:1`) and `s2 = "grammar"` (`g:1, r:2, a:2, m:2`).
Because `s1` and `s2` have the **exact same length**:
- Every character of `s2` that finds an available match (`freq[ch] > 0`) cancels out 1 character of `s1`.
- Every character of `s2` that **cannot** find a match (`freq[ch] == 0`) means `s2` needs a character that `s1` doesn't have left — so we MUST perform **1 replacement** (`changesNeeded++`)!
- Total replacements needed = total unmatched characters in `s2`!
- Simply check `return changesNeeded <= k;` — **zero iteration over the `HashMap` required!**

### Problem 2: Finding the Max in a `HashMap` That Has NO Iterator!
A classic CMSC 123 Part 2 freeze-up: students think *"I filled `HashMap freq`, now how do I loop through all keys in `HashMap` to find the max?!"*
- **You DON'T loop through `HashMap` — you loop through the original input `arr[]`!**
- **Pass 1:** Fill `freq` (`val -> count`) by scanning `arr[0 .. n - 1]`.
- **Pass 2:** Scan `arr[0 .. n - 1]` again, checking `int c = freq.get(arr[i]);`.
  - Update `if (c > bestCount)` (strict **`>`**, NOT `>=`!).
  - Because Pass 2 visits elements in left-to-right order of `arr[]`, the **first** element that reaches the maximum frequency wins any tie automatically!

*(Why couldn't we just track `bestCount` in a single pass? Try `[3, 1, 1, 3]`! In a single pass, `1` hits count `2` at index `2` BEFORE `3` hits count `2` at index `3`, so a single pass would wrongly pick `1` instead of `3`, even though `3` appeared earliest at index `0`! Pass 2 scanning `arr[]` fixes that tie-breaker cleanly in $O(n)$!)*

---

## Step-by-Step Dry-Run Trace (`areKAnagrams("anagram", "grammar", 2)`)

1. Build `freq` from `s1 = "anagram"`: `{a: 3, n: 1, g: 1, r: 1, m: 1}`
2. Stream `s2 = "grammar"` (`changesNeeded = 0`):

| `i` | `s2[i]` | `freq.get(ch)` Before | Action | `changesNeeded` |
| :-: | :-: | :-: | :--- | :-: |
| 0 | `'g'` | `1 > 0` | Match! `freq['g'] = 0` | `0` |
| 1 | `'r'` | `1 > 0` | Match! `freq['r'] = 0` | `0` |
| 2 | `'a'` | `3 > 0` | Match! `freq['a'] = 2` | `0` |
| 3 | `'m'` | `1 > 0` | Match! `freq['m'] = 0` | `0` |
| 4 | `'m'` | **`0`** | No `'m'` left in `s1` -> needs replacement! | `1` |
| 5 | `'a'` | `2 > 0` | Match! `freq['a'] = 1` | `1` |
| 6 | `'r'` | **`0`** | No `'r'` left in `s1` -> needs replacement! | **`2`** |

Check `changesNeeded (2) <= k (2)` -> **`true`**!

---

## Common Exam Traps That Lose Points

1. **Forgetting `if (s1.size() != s2.size()) return false;` in `areKAnagrams`:**
   - Different-length strings can NEVER be anagrams by character replacement alone!
2. **Allowing `freq[ch]` to go negative without tracking `changesNeeded`:**
   - You only count a mismatch when `freq[ch] == 0` (or sum all positive leftovers in `s1` — which equals the exact same number!).
3. **Confusing "reaches max count first" vs "appears earliest in `arr[]`" in `mostFrequentFirst`:**
   - On `[3, 1, 1, 3]`, `1` *reaches* count 2 first, while `3` *appeared* first at index 0. Using Pass 2 over `arr[]` guarantees the earliest first appearance wins!

---

## Complexity Analysis

- **Time Complexity:** $O(n)$ average for both functions (two linear scans with $O(1)$ average `HashMap` lookups/updates); $O(n^2)$ worst case under hash collisions (or $O(n \log n)$ with Balanced BST chaining).
- **Space Complexity:** $O(n)$ for `mostFrequentFirst`; $O(\Sigma) = O(1)$ for `areKAnagrams` over fixed ASCII.

---

## Implementation

- **C++ Solution (ADT-Only):** [05-anagram-and-word-frequency.cpp](05-anagram-and-word-frequency.cpp)
