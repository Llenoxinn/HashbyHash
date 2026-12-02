# 13. Contains Duplicate II (LeetCode #219)

- **Difficulty:** Easy
- **Pattern:** Last-Seen Index HashMap vs. Bounded Sliding-Window HashSet
- **Reference:** [LeetCode 219 — Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return `true` if there are two **distinct indices** `i` and `j` in the array such that `nums[i] == nums[j]` and `abs(i - j) <= k`.

### Examples
```text
Input:  nums = [1, 2, 3, 1], k = 3
Output: true   (indices 0 and 3: |0 - 3| = 3 <= 3)

Input:  nums = [1, 0, 1, 1], k = 1
Output: true   (indices 2 and 3: |2 - 3| = 1 <= 1)

Input:  nums = [1, 2, 3, 1, 2, 3], k = 2
Output: false
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"duplicate elements within distance `k`"** (or "nearby duplicate"):
- You don't just need to know *if* `x` appeared before — you need to know either **where it last appeared** (`HashMap: val -> lastIdx`) OR keep a **sliding window of the last `k` elements** (`HashSet` of size `<= k`)!

### Step 2: HashMap vs. Fastest Bounded Sliding-Window HashSet
| Approach | Data Structure | Time | Space | Why It Shines |
| :--- | :--- | :---: | :---: | :--- |
| **Last-Index HashMap (`containsNearbyDuplicateHash`)** | `LastIndexMap` (`val -> lastIdx`) | $O(n)$ | $O(n)$ | Zero deletions; simply overwrite `lastIdx` with `i` |
| **Fastest Space-Bounded (`containsNearbyDuplicateFastest`)** | Sliding-window `IntSet` (evicts `nums[i - k - 1]`) | **$O(n)$** | **$O(\min(n, k))$** | Keeps hash table load tiny when `k << n`, faster cache behavior! |

### Step 3: Algorithm Blueprint
**Method A (Last-Index HashMap):**
1. For `i` from `0` to `n - 1`:
   - Check `prev = lastSeen.get(nums[i])`.
   - If `prev != -1` and `i - prev <= k`, return `true`.
   - Store `lastSeen.put(nums[i], i)`.
2. Return `false`.

**Method B (Fastest — Sliding-Window HashSet of capacity `k`):**
1. If `k <= 0`, return `false`.
2. For `i` from `0` to `n - 1`:
   - If `i > k`, remove `nums[i - k - 1]` from the window `HashSet` (using `DELETED` tombstones in linear probing!).
   - Try inserting `nums[i]` into the `HashSet`: if it is **already present**, return `true`!
3. Return `false`.

---

## Step-by-Step Dry-Run Trace (`nums = [1, 2, 3, 1, 2, 3]`, `k = 2`)

### Sliding-Window HashSet Trace (`k = 2`)
| Step (`i`) | Evict (`i > 2`) | `nums[i]` | Already in Window? | Window Set After Step |
| :---: | :---: | :---: | :---: | :--- |
| 0 | — | `1` | No | `{1}` |
| 1 | — | `2` | No | `{1, 2}` |
| 2 | — | `3` | No | `{1, 2, 3}` |
| 3 | `nums[0] = 1` | `1` | No (just evicted!) | `{2, 3, 1}` |
| 4 | `nums[1] = 2` | `2` | No | `{3, 1, 2}` |
| 5 | `nums[2] = 3` | `3` | No | `{1, 2, 3}` |

No hit -> return **`false`**!

---

## Edge Cases & Common Pitfalls

1. **`k == 0`:**
   - Two *distinct* indices cannot satisfy `|i - j| <= 0`, so always return `false`.
2. **Linear probing deletion requires `DELETED` tombstones:**
   - In `13-contains-duplicate-ii-array.cpp`, removing `nums[i - k - 1]` from the sliding-window `IntSet` MUST mark the slot `DELETED` (not `EMPTY`), otherwise probe chains break!
3. **Why Method A overwrites `lastIdx` unconditionally:**
   - If an earlier index `p1` was too far (`i - p1 > k`), then for any *future* index `j > i`, `i` is strictly closer to `j` than `p1`! So keeping only the **latest** index is always optimal.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`13-contains-duplicate-ii.cpp`) | Pure Raw-Array C++ (`13-contains-duplicate-ii-array.cpp`) |
| :--- | :--- | :--- |
| **HashMap Solution** | Separate-chaining `LastIndexMap` (`val -> lastIdx`) | Linear-probing `LastIndexMap` (`MAX = 2003`) |
| **Fastest Sliding Set** | Separate-chaining `WindowSet` with swap-pop removal | Linear-probing `WindowSet` with `EMPTY`/`OCCUPIED`/`DELETED` tombstones |

---

## Time & Space Complexity

- **Last-Index HashMap:** $O(n)$ average time, $O(n)$ space.
- **Sliding-Window HashSet (Fastest Space):** $O(n)$ average time, $O(\min(n, k))$ space.

---

## Implementations

- **Standard C++:** [13-contains-duplicate-ii.cpp](13-contains-duplicate-ii.cpp)
- **Pure Raw-Array C++:** [13-contains-duplicate-ii-array.cpp](13-contains-duplicate-ii-array.cpp)
