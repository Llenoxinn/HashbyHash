# 03. Longest Consecutive Sequence (LeetCode #128)

- **Difficulty:** Medium
- **Pattern:** HashSet Sequence-Start Boundary Check
- **Reference:** [LeetCode 128 — Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/)

---

## Problem Statement

Given an **unsorted** array of integers `nums`, return the length of the longest sequence of consecutive integers (e.g., `1, 2, 3, 4`). The elements do **not** need to be adjacent in `nums`. Your algorithm must run in **$O(n)$ time**.

### Examples
```text
Input:  nums = [100, 4, 200, 1, 3, 2]
Output: 4   (longest consecutive sequence is [1, 2, 3, 4])

Input:  nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]
Output: 9   (sequence [0, 1, 2, 3, 4, 5, 6, 7, 8], ignoring duplicate 0)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
The problem asks for **consecutive values** in an **unsorted** array, AND explicitly demands **$O(n)$ time**!
- Sorting would make consecutive values adjacent, **but** sorting takes $O(n \log n)$ — too slow!
- To beat $O(n \log n)$, you need $O(1)$ lookups for *"does `x + 1` exist in the array?"* -> **HashSet**!

### Step 2: Why Naive HashSet Expansion Is Still $O(n^2)$
Suppose you insert all elements into a `HashSet`, then for every `x` in `nums`, you loop `while (set.contains(x + len)) len++`.
- On `[10, 9, 8, 7, 6, 5, 4, 3, 2, 1]`:
  - From `1`, you walk `1 -> 2 -> ... -> 10` (10 steps).
  - From `2`, you walk `2 -> 3 -> ... -> 10` (9 steps).
  - From `3`, you walk `3 -> ... -> 10` (8 steps)...
  - Total work: $10 + 9 + \dots + 1 = O(n^2)$!

### Step 3: The "Sequence Start" Breakthrough
Ask yourself: **Should we EVER start counting from `3` when `2` is also in the set?**
**NO!** Any sequence containing `3` is strictly shorter than the sequence starting at `2` (or `1`).

Therefore, **ONLY start the `while` loop when `x` is the true left boundary of a streak:**
```cpp
if (!set.contains(x - 1)) {
    // x has NO left neighbor -> x MUST be the start of a consecutive run!
    int len = 1;
    while (set.contains(x + len)) {
        len++;
    }
    best = max(best, len);
}
```

**Why is this guaranteed $O(n)$ even though there is a `while` loop inside a `for` loop?**
Every unique element in the array is:
1. Checked once in the outer loop (`contains(x - 1)`), and
2. Visited **at most once** by the inner `while` loop (only when expanding from its unique sequence start!).
So across the *entire* algorithm, the inner `while` loop executes at most $n$ total times!

### Step 4: Algorithm Blueprint
1. Insert every number from `nums` into a `HashSet` (this automatically deduplicates).
2. Initialize `best = 0`.
3. Loop over `x` in `nums` (or better yet, unique elements):
   - If `!set.contains(x - 1)`:
     - Start `len = 1`.
     - While `set.contains(x + len)`: `len++`.
     - Update `best = max(best, len)`.
4. Return `best`.

---

## Step-by-Step Dry-Run Trace

Input: `nums = [100, 4, 200, 1, 3, 2]`
After Pass 1: `set = {100, 4, 200, 1, 3, 2}`

| Step (`i`) | `x = nums[i]` | Is `x - 1` in `set`? | Sequence Start? | Inner `while` Expansion | `len` | `best` |
| :---: | :---: | :---: | :---: | :--- | :---: | :---: |
| 0 | `100` | `99` -> No | **Yes** | Check `101` (miss) | `1` | `1` |
| 1 | `4` | `3` -> Yes | Skip! | *(skipped — `4` is mid-sequence)* | — | `1` |
| 2 | `200` | `199` -> No | **Yes** | Check `201` (miss) | `1` | `1` |
| 3 | `1` | `0` -> No | **Yes** | `2` (hit) -> `3` (hit) -> `4` (hit) -> `5` (miss) | **`4`** | **`4`** |
| 4 | `3` | `2` -> Yes | Skip! | *(skipped)* | — | `4` |
| 5 | `2` | `1` -> Yes | Skip! | *(skipped)* | — | `4` |

Final Answer: **`4`** (from streak `[1, 2, 3, 4]`)!
Notice that even though there were 6 elements, the inner `while` loop only did **6 total checks** across the whole run!

---

## Edge Cases & Common Pitfalls

1. **Duplicate sequence starts in `nums` (e.g., `[0, 0, 0, 1, 2, 3]`):**
   - If `0` appears $k$ times and you loop over `nums` (rather than the deduplicated set), `0` triggers the `while` loop $k$ times! For massive duplicate-heavy inputs, iterating over the **unique keys inside the HashSet** (or checking each unique key once) prevents worst-case $O(n^2)$ on `[1, 1, 1, ..., 1, 2, 3, ..., m]`.
2. **Empty array `[]`:**
   - Must return `0` (not `1`), so initialize `best = 0`.
3. **Negative numbers (e.g., `[-2, -1, 0, 1]`):**
   - Consecutive sequences cross zero naturally (`-2 -> -1 -> 0 -> 1`, length `4`), as long as `hash(key)` handles negatives with `((key % cap) + cap) % cap`.
4. **Assuming "consecutive" means "contiguous in the original array":**
   - In `[100, 4, 200, 1, 3, 2]`, `1, 2, 3, 4` are scattered — order in the input array does not matter.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`03-longest-consecutive-sequence.cpp`) | Pure Raw-Array C++ (`03-longest-consecutive-sequence-array.cpp`) |
| :--- | :--- | :--- |
| **HashSet Type** | `IntSet` via Separate Chaining (`cap = 1009`) | `IntSet` via Linear Probing (`keys[1009]`, `state[1009]`) |
| **Duplicate Handling** | `insert()` ignores existing keys in bucket | `insert()` ignores existing keys along probe chain |
| **Lookup Speed** | Average $O(1)$ per `contains(x - 1)` / `contains(x + len)` | Average $O(1)$ cache-friendly flat array probe |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ average (amortized) — each unique number is inserted once and expanded across at most once from its sequence start.
- **Space Complexity:** $O(n)$ to store all unique elements in the HashSet.

---

## Implementations

- **Standard C++:** [03-longest-consecutive-sequence.cpp](03-longest-consecutive-sequence.cpp)
- **Pure Raw-Array C++:** [03-longest-consecutive-sequence-array.cpp](03-longest-consecutive-sequence-array.cpp)
