# 08. Max Points on a Line (LeetCode #149)

- **Difficulty:** Hard
- **Pattern:** Anchor Point + Normalized GCD Slope HashMap (`(dy, dx) -> count`)
- **Reference:** [LeetCode 149 — Max Points on a Line](https://leetcode.com/problems/max-points-on-a-line/)

---

## Problem Statement

Given an array of `points` where `points[i] = [xi, yi]` represents a point on the 2D X-Y plane, return the **maximum number of points** that lie on the same straight line.

### Examples
```text
Input:  points = [[1, 1], [2, 2], [3, 3]]
Output: 3

Input:  points = [[1, 1], [3, 2], [5, 3], [4, 1], [2, 3], [1, 4]]
Output: 4   (points [1, 4], [2, 3], [3, 2], [4, 1])
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a geometry prompt asks **"max collinear points"**:
- Brute force checks every triple `(i, j, k)` with cross products in $O(n^3)$.
- Fix an anchor point `i`. Two other points `j` and `k` are collinear with `i` **if and only if** the vectors `(j - i)` and `(k - i)` have the **exact same normalized slope**!
- Counting identical slopes from anchor `i` turns the inner search into **$O(1)$ per point** with a **HashMap** -> **$O(n^2)$ total**!

### Step 2: Why Floating-Point Slopes Fail (and How GCD Fixes It)
Using `double slope = (double)dy / dx` fails on huge close coordinates (e.g. `94911151/94911150` vs `94911152/94911151`) and crashes on vertical lines (`dx == 0`).
Instead, normalize `(dy, dx)` to a **canonical integer pair**:
1. If `dx == 0`: canonical slope is `(1, 0)` (vertical).
2. If `dy == 0`: canonical slope is `(0, 1)` (horizontal).
3. Otherwise: divide both by `g = gcd(|dy|, |dx|)`; if `dx < 0`, negate both `(dy, dx)` so `dx > 0` always!

### Step 3: Fastest Pruning & Packed 64-Bit Slope Key
- **Anchor symmetry (`j > i`):** You only need to check `j` from `i + 1` to `n - 1` (plus `if (n - i <= best) break;` early exit!).
- **64-bit packed key:** Since `dy, dx` fit in 32-bit signed ints, pack `((long long)dy << 32) ^ (unsigned int)dx` into a single `long long` hash key — zero string allocations!

---

## Step-by-Step Dry-Run Trace (`points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]`)

- **Anchor `i = 0` `(1, 1)`:**
  - `j = 1 (3, 2)`: `dy=1, dx=2` -> `(1, 2): 1`
  - `j = 2 (5, 3)`: `dy=2, dx=4` -> reduced `(1, 2): 2` (total on line = `2 + 1 = 3`)
  - ...
- **Anchor `i = 1` `(3, 2)`:**
  - `j = 3 (4, 1)`: `dy=-1, dx=1` -> `(-1, 1): 1`
  - `j = 4 (2, 3)`: `dy=1, dx=-1` -> normalize `dx > 0` -> `(-1, 1): 2`
  - `j = 5 (1, 4)`: `dy=2, dx=-2` -> reduced `(-1, 1): 3` -> total `3 + 1 =` **`4`**!

---

## Edge Cases & Common Pitfalls

1. **`n <= 2`:** Any 1 or 2 points are trivially collinear -> return `n`.
2. **Vertical and horizontal lines:** Must handle `dx == 0` and `dy == 0` cleanly without dividing by `0`.
3. **Sign canonicalization:** `(-1, 2)` and `(1, -2)` represent the SAME line! Enforcing `dx > 0` makes both become `(-1, 2)`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`08-max-points-on-a-line.cpp`) | Pure Raw-Array C++ (`08-max-points-on-a-line-array.cpp`) |
| :--- | :--- | :--- |
| **Slope Key** | `(dy, dx)` struct + packed 64-bit key `SlopeMap` | Parallel `(dy, dx)` linear-probing `SlopeMap` (`MAX = 503`) |
| **Pruning** | `j > i` + `if (n - i <= best) break;` | `j > i` + `if (n - i <= best) break;` |

---

## Time & Space Complexity

- **Time Complexity:** $O(n^2)$ — for each anchor `i`, we process `n - 1 - i` points with $O(1)$ average HashMap updates.
- **Space Complexity:** $O(n)$ — the per-anchor `SlopeMap` holds at most `n - 1` slopes and is reset per anchor.

---

## Implementations

- **Standard C++:** [08-max-points-on-a-line.cpp](08-max-points-on-a-line.cpp)
- **Pure Raw-Array C++:** [08-max-points-on-a-line-array.cpp](08-max-points-on-a-line-array.cpp)
