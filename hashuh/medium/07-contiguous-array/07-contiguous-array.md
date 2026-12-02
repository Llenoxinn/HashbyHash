# 07. Contiguous Array (LeetCode #525)

- **Difficulty:** Medium
- **Pattern:** Prefix Balance Transformation + Earliest-Index HashMap (`balance -> firstIndex`)
- **Reference:** [LeetCode 525 — Contiguous Array](https://leetcode.com/problems/contiguous-array/)

---

## Problem Statement

Given a binary array `nums` (containing only `0`s and `1`s), return the **maximum length of a contiguous subarray** with an **equal number of `0`s and `1`s**.

### Examples
```text
Input:  nums = [0, 1]
Output: 2   ([0, 1])

Input:  nums = [0, 1, 0]
Output: 2   ([0, 1] or [1, 0])

Input:  nums = [0, 1, 1, 1, 1, 1, 0, 0, 0]
Output: 6   (subarray [1, 1, 1, 0, 0, 0] at indices 3..8)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Transformation Trick!
At first glance, *"equal number of `0`s and `1`s"* sounds like you need to track two separate counters (`zeros` and `ones`).
- **The Magic Rewrite:** Replace every **`0` with `-1`** (and keep every `1` as `+1`)!
- Now ask: **When does a subarray have an equal number of `0`s and `1`s?**
  $$\text{count}(1) == \text{count}(0) \iff \text{sum of transformed subarray} == 0!$$

You just turned an unfamiliar problem into **"Longest Subarray with Sum Equal to `0`"**!

### Step 2: Compare With `02. Subarray Sum Equals K (LC #560)`
Look how cleanly the Prefix Sum + HashMap pattern adapts depending on what the prompt asks:

| Prompt Goal | HashMap Meaning | Seed Before Loop | Update Rule When Prefix Repeats |
| :--- | :--- | :---: | :--- |
| **COUNT** subarrays with sum `K` (LC #560) | `prefixSum -> frequency` | `map[0] = 1` | Always increment `map[sum]++` |
| **LONGEST** subarray with sum `0` (LC #525) | `balance -> EARLIEST index` | **`map[0] = -1`** | **NEVER overwrite!** Keep the earliest index to maximize `i - firstIdx`! |

### Step 3: Why Same `balance` Twice Means Zero Net Change
Suppose at index `j`, the running balance is `+2`, and later at index `i`, the running balance is `+2` again!
- That means the elements strictly between `j` and `i` (`nums[j + 1 .. i]`) added up to `(+2) - (+2) = 0` — an **exact tie** between `0`s and `1`s, of length **`i - j`**!
- To make `i - j` as **large** as possible, we want `j` to be as **small (early)** as possible -> **only insert `balance -> i` the FIRST time we see `balance`!**
- And why seed `firstSeen[0] = -1`?
  If `balance` returns to `0` at index `i` (e.g., `[0, 1]` at `i = 1`), the entire prefix `nums[0 .. i]` has equal `0`s and `1`s, and its length is `i - (-1) = i + 1`!

### Step 4: Algorithm Blueprint
1. Create a HashMap `firstSeen` (`balance -> earliest index`, using sentinel `-2` for "not seen yet" since `-1` is a real stored index!).
2. Seed `firstSeen.putIfAbsent(0, -1)`.
3. Initialize `balance = 0`, `best = 0`.
4. For `i = 0` to `n - 1`:
   - `balance += (nums[i] == 1 ? 1 : -1)`.
   - `prev = firstSeen.get(balance)`.
   - If `prev != -2` (seen before!):
     - Candidate length is `i - prev`; update `best = max(best, i - prev)`.
   - Else (first time ever seeing this balance!):
     - Store `firstSeen.put(balance, i)`.
5. Return `best`.

---

## Step-by-Step Dry-Run Trace

Input: `nums = [0, 1, 1, 0, 1, 1, 1, 0]`
Start: `firstSeen = {0: -1}`, `balance = 0`, `best = 0`

| `i` | `nums[i]` | Delta | `balance` | `firstSeen[balance]` | Action | Subarray Matched | `best` |
| :-: | :-: | :-: | :-: | :-: | :--- | :--- | :-: |
| 0 | `0` | `-1` | `-1` | unseen | Record `-1 -> 0` | — | `0` |
| 1 | `1` | `+1` | `0` | **`-1`** | `len = 1 - (-1) = 2` | `[0, 1]` (`0..1`) | `2` |
| 2 | `1` | `+1` | `+1` | unseen | Record `+1 -> 2` | — | `2` |
| 3 | `0` | `-1` | `0` | **`-1`** | `len = 3 - (-1) = 4` | `[0, 1, 1, 0]` (`0..3`) | **`4`** |
| 4 | `1` | `+1` | `+1` | **`2`** | `len = 4 - 2 = 2` | `[0, 1]` (`3..4`) | `4` |
| 5 | `1` | `+1` | `+2` | unseen | Record `+2 -> 5` | — | `4` |
| 6 | `1` | `+1` | `+3` | unseen | Record `+3 -> 6` | — | `4` |
| 7 | `0` | `-1` | `+2` | **`5`** | `len = 7 - 5 = 2` | `[1, 0]` (`6..7`) | **`4`** |

Final Answer: **`4`**!

---

## Edge Cases & Common Pitfalls

1. **Using `-1` as BOTH "missing key" AND `firstSeen[0] = -1`!**
   - *Trap:* If `get(key)` returns `-1` for "not found", then looking up `balance = 0` returns `-1` and your code thinks `0` was *not found*, overwriting `firstSeen[0]` with `i`!
   - *Fix:* Use **`-2`** as the "not found" sentinel (or a separate `bool` / `state[]` check), because valid stored indices are `>= -1`!
2. **Overwriting `firstSeen[balance]` on subsequent hits:**
   - Updating `firstSeen[balance] = i` every time shrinks future lengths instead of maximizing them! Only insert on the **first** occurrence.
3. **All `0`s or all `1`s (`[0, 0, 0]` or `[1, 1, 1]`):**
   - `balance` moves monotonically (`-1, -2, -3`), never repeating -> returns `best = 0`.
4. **Negative balance keys (`-1, -2, ...`):**
   - Handled cleanly via `((key % cap) + cap) % cap` in `07-contiguous-array.cpp`, or shifted by `+n` into `[0, 2n]` in direct-address raw arrays!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`07-contiguous-array.cpp`) | Pure Raw-Array C++ (`07-contiguous-array-array.cpp`) |
| :--- | :--- | :--- |
| **Earliest-Index Map** | Custom Separate-Chaining `FirstIndexMap` (`cap = 1009`, sentinel `-2`) | Direct-address offset array `firstSeen[2 * n + 1]` where balance `b` maps directly to slot **`b + n`** (zero collisions!) |
| **Why `b + n` Works** | Balance always stays strictly inside `[-n, +n]` | Shifting by `+n` maps `[-n, +n]` onto `[0, 2n]` — a perfect $O(1)$ hash table! |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — single pass through `nums`, $O(1)$ lookup/insert per step.
- **Space Complexity:** $O(n)$ — at most $n + 1$ distinct prefix balances are recorded (or `2n + 1` in the offset array).

---

## Implementations

- **Standard C++:** [07-contiguous-array.cpp](07-contiguous-array.cpp)
- **Pure Raw-Array C++:** [07-contiguous-array-array.cpp](07-contiguous-array-array.cpp)
