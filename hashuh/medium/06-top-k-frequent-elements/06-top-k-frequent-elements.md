# 06. Top K Frequent Elements (LeetCode #347)

- **Difficulty:** Medium
- **Pattern:** Frequency HashMap + Bucket Sort by Frequency ($O(n)$!)
- **Reference:** [LeetCode 347 — Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)

---

## Problem Statement

Given an integer array `nums` of length `n` and an integer `k`, return the **`k` most frequent elements**. You may return the answer in any order.
**Follow-up goal:** Beat $O(n \log n)$ time!

### Examples
```text
Input:  nums = [1, 1, 1, 2, 2, 3], k = 2
Output: [1, 2]

Input:  nums = [1], k = 1
Output: [1]

Input:  nums = [4, -1, -1, 2, -1, 2, 3], k = 2
Output: [-1, 2]
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever you see **"Top K most frequent"** AND **"better than $O(n \log n)$"**:
1. Step 1 is ALWAYS counting frequencies with a **HashMap (`value -> count`)** in $O(n)$.
2. Step 2 is selecting the top `k` keys by their count. Look at the 3 ways to do Step 2:

| Step 2 Strategy | Time Complexity | Space Complexity | Why / When? |
| :--- | :---: | :---: | :--- |
| Sort all unique `(val, count)` pairs | $O(n \log n)$ | $O(n)$ | Too slow for follow-up |
| Min-Heap of size `k` | $O(n \log k)$ | $O(n)$ | Great when `k` is tiny |
| **Bucket Sort by Frequency (`buckets[freq]`)** | **$O(n)$** | $O(n)$ | **Optimal!** Exploits the fact that `1 <= freq <= n`! |

### Step 2: The Bucket-Sort Insight — Why Frequency Is Bounded!
Even if the *values* in `nums` range from $-10^9$ to $+10^9$, **what is the maximum possible FREQUENCY of any element in an array of length `n`?**
At most **`n`**! (If every single element is identical, its count is `n`.)

That means we can flip the map inside out into a **direct-address array of buckets indexed by frequency `0 .. n`**:
- `freqBuckets[f]` holds a list of all distinct numbers that appeared **exactly `f` times**!
- Example for `[1, 1, 1, 2, 2, 3]` (`n = 6`):
  - `freqBuckets[1] = [3]`
  - `freqBuckets[2] = [2]`
  - `freqBuckets[3] = [1]`
  - `freqBuckets[4..6] = []`

### Step 3: Sweep Backwards from `f = n` Down to `1`
Walk `f` from `n` down to `1` and collect elements from `freqBuckets[f]` until you have `k` elements!
- Because every distinct element sits in **exactly one** bucket, the total number of items visited across all buckets is at most `n` -> strictly **$O(n)$ time!**

### Step 4: Algorithm Blueprint
1. Pass 1 — Build `FreqMap` (`val -> count`) by scanning `nums` once.
2. Pass 2 — Create `freqBuckets` of size `n + 1`. For every unique `(val, count)` entry in `FreqMap`, push `val` into `freqBuckets[count]`.
3. Pass 3 — Loop `f = n` down to `1`:
   - For each `val` in `freqBuckets[f]`:
     - Append `val` to `result`.
     - If `result.size() == k`, stop and return `result`!

---

## Step-by-Step Dry-Run Trace

Input: `nums = [4, -1, -1, 2, -1, 2, 3]` (`n = 7`), `k = 2`

### Pass 1: Frequency HashMap
| Element | `freqMap` After Update |
| :---: | :--- |
| `4` | `{4: 1}` |
| `-1` | `{4: 1, -1: 1}` |
| `-1` | `{4: 1, -1: 2}` |
| `2` | `{4: 1, -1: 2, 2: 1}` |
| `-1` | `{4: 1, -1: 3, 2: 1}` |
| `2` | `{4: 1, -1: 3, 2: 2}` |
| `3` | `{4: 1, -1: 3, 2: 2, 3: 1}` |

### Pass 2: Inverted Frequency Buckets (`size = n + 1 = 8`)
| Bucket Index (`freq`) | Elements With This Exact Frequency |
| :---: | :--- |
| `0` | `[]` |
| `1` | `[4, 3]` |
| `2` | `[2]` |
| `3` | `[-1]` |
| `4 .. 7` | `[]` |

### Pass 3: Collect From Highest Frequency Downward (`k = 2`)
| `f` | `freqBuckets[f]` | `result` After Step | Stop (`len == 2`)? |
| :-: | :--- | :--- | :---: |
| `7..4` | `[]` | `[]` | No |
| `3` | `[-1]` | `[-1]` | No (`1 < 2`) |
| `2` | `[2]` | `[-1, 2]` | **YES (`2 == 2`) -> Return `[-1, 2]`!** |

---

## Edge Cases & Common Pitfalls

1. **Allocating `freqBuckets` of size `n` instead of `n + 1`:**
   - *Trap:* When `nums = [7, 7, 7]` (`n = 3`), frequency of `7` is `3` -> accessing `freqBuckets[3]` crashes with out-of-bounds if the array only has indices `0 .. n - 1`!
   - *Fix:* Always size the bucket array to **`n + 1`** (`0 .. n`).
2. **Multiple distinct numbers sharing the same frequency (ties):**
   - E.g., `nums = [4, 3, -1, -1]`: BOTH `4` and `3` have frequency `1`. That's why each `freqBuckets[f]` must hold a **list** of elements, never a single `int`!
3. **Forgetting to stop inner loop right when `result.size() == k`:**
   - If `freqBuckets[f]` has 3 items and you only need 1 more to reach `k`, break out immediately so you return exactly `k` elements!
4. **Negative numbers in `nums`:**
   - The HashMap keys can be negative (like `-1`), while the **frequencies** (`1 .. n`) are always non-negative! Use `((key % cap) + cap) % cap` in `FreqMap`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`06-top-k-frequent-elements.cpp`) | Pure Raw-Array C++ (`06-top-k-frequent-elements-array.cpp`) |
| :--- | :--- | :--- |
| **Frequency Map** | Separate Chaining `FreqMap` (`cap = 1009`) | Linear Probing `FreqMap` (`keys[1009]`, `counts[1009]`, `state[1009]`) |
| **Frequency Buckets** | `vector<vector<int>> freqBuckets(n + 1)` | Compact index-based bucket lists (`headByFreq[MAX_N + 1]`, `nodeVal[]`, `nextNode[]`) — zero 2D array waste! |
| **Output** | Returns `vector<int>` | Writes top `k` into `out[]` and returns `outLen` |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average — $O(n)$ to count frequencies, $O(n)$ to drop unique elements into `freqBuckets`, and $O(n)$ to scan `f = n .. 1` once.
- **Space Complexity:** $O(n)$ for the frequency HashMap and the `n + 1` frequency buckets.

---

## Implementations

- **Standard C++:** [06-top-k-frequent-elements.cpp](06-top-k-frequent-elements.cpp)
- **Pure Raw-Array C++:** [06-top-k-frequent-elements-array.cpp](06-top-k-frequent-elements-array.cpp)
