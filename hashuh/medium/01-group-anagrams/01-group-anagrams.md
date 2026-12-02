# 01. Group Anagrams (LeetCode #49)

- **Difficulty:** Medium
- **Pattern:** Canonical Signature Grouping (`signature -> groupIndex`)
- **Reference:** [LeetCode 49 — Group Anagrams](https://leetcode.com/problems/group-anagrams/)

---

## Problem Statement

Given an array of lowercase English strings `strs`, group the **anagrams** together. You can return the groups in any order. Two strings are anagrams if one can be formed by rearranging all characters of the other.

### Example
```text
Input:  strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
Output: [["eat", "tea", "ate"], ["tan", "nat"], ["bat"]]
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"Group items that are equivalent under some transformation"** (*group anagrams*, *group shifted strings*, *find duplicate subtrees*), think **Canonical Signature + HashMap**:
> Convert every messy input into a **single standardized fingerprint (canonical key)** such that two inputs are equivalent **if and only if** their fingerprints are identical!

### Step 2: Start with Brute Force & Isolate the Bottleneck
Brute force compares each word against every existing group's representative (checking if they are anagrams in $O(K)$ time), which takes $O(N^2 \cdot K)$ when there are $N$ distinct groups.
- **Bottleneck:** Searching through all existing groups one-by-one to find a match.
- **Fix:** Hash the word's **canonical signature** so finding its group takes $O(1)$ average time!

### Step 3: Choose the Best Canonical Signature
How do you make `"eat"`, `"tea"`, and `"ate"` produce the exact same key?

| Signature Method | Key for `"eat"` & `"tea"` | Time per Word (length $K$) | Notes |
| :--- | :--- | :---: | :--- |
| **Option A: Sort Characters** | `"aet"` | $O(K \log K)$ | Simple, works for any charset |
| **Option B: 26-Letter Frequency Count** | `"#1#0#0#0#1...#1..."` (or `int counts[26]`) | **$O(K)$** | Optimal for lowercase `'a'..'z'`! |

- **Why the `#` delimiter in `01-group-anagrams.cpp` matters:**
  Suppose word A has 1 `'a'` and 12 `'b'`s, while word B has 11 `'a'`s and 2 `'b'`s. Without delimiters, both concatenate to `"112..."` — a false match! Putting `#` between counts produces `"#1#12#..."` vs `"#11#2#..."`, which are 100% unambiguous.
- **What goes into the HashMap?**
  - **Key:** the canonical signature (`string sig` in Standard C++, or `int counts[26]` in Raw-Array C++).
  - **Value:** `groupIdx` — the index inside `groups[]` where words matching this signature are collected.

### Step 4: Algorithm Blueprint
1. Create a HashMap `table` mapping `signature -> groupIdx`, and an empty list `groups`.
2. For each word `w` in `strs`:
   - Build its 26-letter frequency signature `sig`.
   - Compute `idx = hash(sig)` using a polynomial rolling hash (`h = (h * 131 + val) % cap`).
   - Look up `sig` in `table`:
     - **Hit:** retrieve `foundGroup`.
     - **Miss:** allocate a new empty group `foundGroup = groups.size()`, insert `(sig, foundGroup)` into `table`.
   - Append `w` to `groups[foundGroup]`.
3. Return `groups`.

---

## Step-by-Step Dry-Run Trace

Input: `strs = ["eat", "tea", "tan", "ate", "nat", "bat"]`

| Step (`i`) | Word | Non-Zero Frequency Counts | Canonical Key (shortened) | In HashMap? | Assigned Group | `groups` State After Step |
| :---: | :--- | :--- | :--- | :---: | :---: | :--- |
| 0 | `"eat"` | `a:1, e:1, t:1` | `sig(a1,e1,t1)` | Miss -> create `0` | `0` | `[["eat"]]` |
| 1 | `"tea"` | `a:1, e:1, t:1` | `sig(a1,e1,t1)` | **Hit -> `0`** | `0` | `[["eat", "tea"]]` |
| 2 | `"tan"` | `a:1, n:1, t:1` | `sig(a1,n1,t1)` | Miss -> create `1` | `1` | `[["eat", "tea"], ["tan"]]` |
| 3 | `"ate"` | `a:1, e:1, t:1` | `sig(a1,e1,t1)` | **Hit -> `0`** | `0` | `[["eat", "tea", "ate"], ["tan"]]` |
| 4 | `"nat"` | `a:1, n:1, t:1` | `sig(a1,n1,t1)` | **Hit -> `1`** | `1` | `[["eat", "tea", "ate"], ["tan", "nat"]]` |
| 5 | `"bat"` | `a:1, b:1, t:1` | `sig(a1,b1,t1)` | Miss -> create `2` | `2` | `[["eat", "tea", "ate"], ["tan", "nat"], ["bat"]]` |

---

## Edge Cases & Common Pitfalls

1. **Missing delimiter when serializing frequency counts:**
   - As shown above, `"1" + "12"` collides with `"11" + "2"`. Always separate counts with `#` (or compare the raw `int[26]` arrays directly like in `01-group-anagrams-array.cpp`).
2. **Trusting hash equality alone without verifying the full signature:**
   - Two different 26-count signatures can share `hash % 1009`. Both implementations **always verify** `table[idx][j].key == sig` or `sameCounts(sigTable[pos], counts)` before reusing a group!
3. **Empty strings `""` or repeated identical words (`["", ""]`):**
   - `""` has all-zero counts (`#0#0...#0`), which is a completely valid canonical key; both `""` strings cleanly land in the same group.
4. **String hashing overflow:**
   - Using `long long h = (h * 131 + ...) % cap` prevents signed 32-bit integer overflow when multiplying by `131`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`01-group-anagrams.cpp`) | Pure Raw-Array C++ (`01-group-anagrams-array.cpp`) |
| :--- | :--- | :--- |
| **Signature Representation** | Delimited `string` (`"#1#0#0..."`) | Raw `int counts[26]` stored inside `sigTable[MAX][26]` |
| **Equality Check** | `table[idx][j].key == sig` | `sameCounts(sigTable[pos], counts)` loop over 26 letters |
| **Collision Strategy** | Separate Chaining (`vector<vector<GroupBucket>>`) | Linear Probing (`sigTable`, `groupIdAtSlot`, `state`) |
| **Output Storage** | `vector<vector<string>> groups` | `groups[MAX_WORDS][MAX_WORDS]` storing original word indices |

---

## Time & Space Complexity

- **Time Complexity:** $O(N \cdot (K + 26)) = O(N \cdot K)$ average, where $N$ is the number of words and $K$ is the maximum word length. Building the count array takes $O(K)$, and hashing/comparing the fixed 26-letter signature takes $O(26) = O(1)$.
- **Space Complexity:** $O(N \cdot K)$ to store all grouped words and their signatures.

---

## Implementations

- **Standard C++:** [01-group-anagrams.cpp](01-group-anagrams.cpp)
- **Pure Raw-Array C++:** [01-group-anagrams-array.cpp](01-group-anagrams-array.cpp)
