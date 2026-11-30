# 03. Longest Duplicate Substring (LeetCode #1044)

- **Difficulty:** Hard
- **Pattern:** Binary Search on Answer + Rabin-Karp Polynomial Rolling Hash
- **Reference:** [LeetCode 1044 — Longest Duplicate Substring](https://leetcode.com/problems/longest-duplicate-substring/)

---

## Problem Statement

Given a string `s`, consider all **duplicated substrings** — contiguous substrings of `s` that occur **2 or more times** (occurrences **may overlap**, e.g., `"ana"` appears at indices `1` and `3` in `"banana"`). Return any duplicated substring with the **longest possible length**, or `""` if none exists.

### Examples
```text
Input:  s = "banana"
Output: "ana"   (occurs at indices 1..3 and 3..5 — overlapping!)

Input:  s = "abcd"
Output: ""      (all characters unique)

Input:  s = "mississippi"
Output: "issi"  (occurs at indices 1..4 and 4..7)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the TWO Triggers Combined
1. **"Longest length `L` satisfying a yes/no condition" -> Binary Search on Length `L`!**
   - Notice monotonicity: if `s` has a duplicate substring of length `5`, it *automatically* has duplicate substrings of lengths `4, 3, 2, 1` (just chop off characters).
   - Conversely, if NO duplicate of length `4` exists, no duplicate of length `5, 6, ...` can exist either!
   - So instead of testing every length `1 .. n-1` ($O(n)$ guesses), binary search `L` in `[1, n - 1]` in just **$O(\log n)$ guesses**!

2. **"Check if ANY two substrings of fixed length `L` are identical in $O(n)$" -> Rabin-Karp Rolling Hash!**
   - Naive check: slicing every length-`L` substring and hashing it from scratch takes $O(L)$ per position = $O(n \cdot L)$ per guess -> $O(n^2 \log n)$ overall (TLE!).
   - Rolling hash updates the window's hash in **$O(1)$** as the window slides by 1 character!

### Step 2: How Polynomial Rolling Hash Works (Base-131 Arithmetic)
Think of a substring of length `L` as an $L$-digit number in base $B = 131$ modulo a large prime $M = 10^9 + 7$:
$$H(s[0 \dots L-1]) = \left(s[0] \cdot B^{L-1} + s[1] \cdot B^{L-2} + \dots + s[L-1] \cdot B^0\right) \bmod M$$

Now slide the window 1 step right from `s[i-1 .. i+L-2]` to `s[i .. i+L-1]`:
1. **Drop the leftmost digit:** subtract `leftOut = (s[i - 1] * B^(L - 1)) % M`.
   *(Add `+ M` before `% M` so the result never goes negative!)*
2. **Shift all remaining digits left:** multiply by `B`.
3. **Add the new rightmost digit:** `+ s[i + L - 1]`, then `% M`.

```cpp
long long leftOut = ((unsigned char)s[i - 1] * power) % mod;
h = (h - leftOut + mod) % mod;
h = (h * base + (unsigned char)s[i + len - 1]) % mod;
```
Look at that: **3 arithmetic lines**, $O(1)$ time regardless of whether `L = 3` or `L = 50,000`!

### Step 3: Store Starting Indices in a Hash Table & Verify Collisions!
As we slide across `s`:
- Map rolling hash `h` into a hash table bucket `b = h % cap`, storing **starting indices `i`** (not full copies of the substrings — saves massive memory!).
- When bucket `b` already contains previous starting index(es) `prev`, **ALWAYS verify character-by-character** via `sameSubstring(s, prev, i, len)`!
  - Why? Two completely different substrings can collide modulo $10^9 + 7$ (or modulo `cap = 1009`) — known as a **spurious hit**. Verifying eliminates false positives 100%!

### Step 4: Algorithm Blueprint
1. Binary search `low = 1`, `high = n - 1`, tracking `bestStart = 0`, `bestLen = 0`.
2. At `mid = low + (high - low) / 2`, call `start = findDuplicateOfLen(s, mid)`:
   - Precompute `power = base^(mid - 1) % mod` and initial window hash `h` for `s[0 .. mid - 1]`.
   - Insert start index `0` into hash table under `h`.
   - Slide `i = 1 .. n - mid`:
     - Update rolling hash `h` in $O(1)$.
     - Check existing start indices in `h`'s bucket/probe chain using `sameSubstring(s, prev, i, mid)`.
     - On true match -> return `i` immediately!
     - Otherwise store `i` in the hash table.
   - Return `-1` if no duplicate of length `mid` exists.
3. If `start != -1`: save `bestStart = start`, `bestLen = mid`, and search longer (`low = mid + 1`).
4. Else: search shorter (`high = mid - 1`).
5. Return `s.substr(bestStart, bestLen)`.

---

## Step-by-Step Dry-Run Trace

Input: `s = "banana"` (`n = 6`, indices `0:b, 1:a, 2:n, 3:a, 4:n, 5:a`)

### Binary Search Iterations (`low = 1, high = 5`)
| BS Step | `low..high` | `mid` | Windows Scanned (Length `mid`) | Duplicate Found? | Action | `best` |
| :---: | :---: | :---: | :--- | :---: | :--- | :--- |
| 1 | `1..5` | **`3`** | `0:"ban"`, `1:"ana"`, `2:"nan"`, **`3:"ana"`** | **Yes! `prev=1, i=3`** | Save `(3, len=3)`, try longer (`low = 4`) | `"ana"` |
| 2 | `4..5` | **`4`** | `0:"bana"`, `1:"anan"`, `2:"nana"` | No (`-1`) | Too long (`high = 3`) | `"ana"` |
| 3 | `4..3` | — | Loop ends (`low > high`) | — | Return `s.substr(3, 3)` | **`"ana"`** |

### Inside `findDuplicateOfLen("banana", 3)` (Rolling Hash Window Slide)
| Window Start `i` | Substring | Outgoing Char | Incoming Char | Bucket Lookup | Verified Match? |
| :---: | :---: | :---: | :---: | :--- | :---: |
| `0` | `"ban"` | — (initial) | — | Store start `0` | — |
| `1` | `"ana"` | `'b'` | `'a'` | Miss -> store start `1` | — |
| `2` | `"nan"` | `'a'` | `'n'` | Miss -> store start `2` | — |
| `3` | `"ana"` | `'n'` | `'a'` | **Same hash as `start = 1`!** | `sameSubstring("banana", 1, 3, 3)` -> **`true`! Return `3`** |

---

## Edge Cases & Common Pitfalls

1. **Negative remainder during rolling subtraction:**
   - `(h - leftOut) % mod` can be negative in C++! Always write `(h - leftOut + mod) % mod`.
2. **Skipping collision verification (`sameSubstring`):**
   - Because `h % 1009` only has 1009 buckets, unrelated substrings WILL land in the same bucket! Without verifying `sameSubstring(s, prev, i, len)`, you'll return bogus duplicates.
3. **32-bit `int` overflow:**
   - `h * 131` exceeds $2^{31} - 1$ immediately when `mod = 10^9 + 7`. Always use `long long` for `h`, `power`, `base`, `mod`, and `leftOut`.
4. **No duplicate exists (`s = "abcd"`):**
   - `bestLen` stays `0`, so `s.substr(0, 0)` cleanly returns `""`.
5. **All identical characters (`s = "aaaaa"`):**
   - Longest duplicate is `"aaaa"` (length `n - 1 = 4`, at indices `0` and `1`), which is why `high` starts at `n - 1` (never `n`).

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`03-longest-duplicate-substring.cpp`) | Pure Raw-Array C++ (`03-longest-duplicate-substring-array.cpp`) |
| :--- | :--- | :--- |
| **String Input** | `string s` | Null-terminated `char s[]` + `char out[]` buffer |
| **Hash Table** | Separate Chaining (`vector<vector<int>> buckets`, `cap = 1009`) | Linear Probing (`slotHash[MAX]`, `slotStart[MAX]`, `slotState[MAX]`) storing full 64-bit `slotHash` so probing skips non-matching hashes fast before calling `sameSubstring` |
| **Rolling Hash Formula** | Base `131`, mod `10^9 + 7`, `long long` arithmetic | Identical base `131`, mod `10^9 + 7`, `long long` arithmetic |

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ average — binary search runs $O(\log n)$ times, and each rolling-hash check scans `s` in $O(n)$ average time.
- **Space Complexity:** $O(n)$ to store up to $n - L + 1$ window start indices in the hash table (or $O(\text{MAX})$ fixed in the raw-array version).

---

## Implementations

- **Standard C++:** [03-longest-duplicate-substring.cpp](03-longest-duplicate-substring.cpp)
- **Pure Raw-Array C++:** [03-longest-duplicate-substring-array.cpp](03-longest-duplicate-substring-array.cpp)
