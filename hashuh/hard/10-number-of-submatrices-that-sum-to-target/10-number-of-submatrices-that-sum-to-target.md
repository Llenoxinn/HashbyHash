# 10. Number of Submatrices That Sum to Target (LeetCode #1074)

- **Difficulty:** Hard
- **Pattern:** 2D -> 1D Column Compression + Prefix Sum Frequency HashMap (LC #560 in 2D)
- **Reference:** [LeetCode 1074 — Number of Submatrices That Sum to Target](https://leetcode.com/problems/number-of-submatrices-that-sum-to-target/)

---

## Problem Statement

Given a `matrix` of integers and an integer `target`, return the number of **non-empty submatrices** that sum to `target`. A submatrix `(x1, y1, x2, y2)` is the set of all cells `matrix[x][y]` with `x1 <= x <= x2` and `y1 <= y <= y2`.

### Examples
```text
Input:  matrix = [[0, 1, 0], [1, 1, 1], [0, 1, 0]], target = 0
Output: 4   (the four 1x1 zero cells)

Input:  matrix = [[1, -1], [-1, 1]], target = 0
Output: 5   (two 1x2, two 2x1, and the full 2x2)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Notice this is **Subarray Sum Equals K (LC #560)** lifted from 1D to **2D**!
- Fix a top row `r1` and a bottom row `r2` (`0 <= r1 <= r2 < R`).
- Maintain a 1D array `colSum[c] = sum of matrix[r1..r2][c]`.
- Every submatrix spanning rows `[r1..r2]` and columns `[c1..c2]` now has sum equal to the **1D subarray sum `colSum[c1..c2]`**!
- Run LC #560 (`prefixSum -> count` HashMap seeded with `{0: 1}`) across `colSum[0..C-1]`!

### Step 2: Fastest Orientation Optimization
If `R = 100, C = 10`, iterating row-pairs `[r1..r2]` takes $100^2 \cdot 10 = 100{,}000$ steps, whereas iterating column-pairs `[c1..c2]` takes $10^2 \cdot 100 = 10{,}000$ steps!
Always compress along the **shorter** dimension (`min(R, C)^2 * max(R, C)`) and use a **flat open-addressing HashMap** so inner iterations stay cache-hot!

---

## Step-by-Step Dry-Run Trace (`matrix = [[1, -1], [-1, 1]]`, `target = 0`)

- **`r1 = 0, r2 = 0` (`colSum = [1, -1]`):**
  - LC #560 on `[1, -1]`, target `0` -> finds `[1, -1]` -> **`+1`** (`ans = 1`)
- **`r1 = 0, r2 = 1` (`colSum = [0, 0]`):**
  - LC #560 on `[0, 0]`, target `0` -> finds `[0]`, `[0]`, `[0, 0]` -> **`+3`** (`ans = 4`)
- **`r1 = 1, r2 = 1` (`colSum = [-1, 1]`):**
  - LC #560 on `[-1, 1]`, target `0` -> finds `[-1, 1]` -> **`+1`** (`ans = 5`)

Return **`5`**!

---

## Edge Cases & Common Pitfalls

1. **Forgetting to reset `seen` for each `(r1, r2)` band:**
   - Every `(r1, r2)` band starts a fresh 1D LC #560 scan seeded with `{0: 1}`.
2. **Negative values inside `matrix`:**
   - Normalize negative modulo keys via `((key % cap) + cap) % cap`.
3. **1x1 matrix (`[[904]]`, `target = 0`):** Returns `0`; if `[[0]]`, returns `1`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`10-number-of-submatrices-that-sum-to-target.cpp`) | Pure Raw-Array C++ (`10-number-of-submatrices-that-sum-to-target-array.cpp`) |
| :--- | :--- | :--- |
| **Chained Solution** | `numSubmatrixSumTargetHash` with `PrefixFreqMap` | Linear-probing `PrefixFreqMap` (`MAX = 503`) |
| **Fastest Orientation** | `numSubmatrixSumTargetFastest` (auto-picks shorter dimension + `FlatFreqMap`) | Row-pair compression + `colSum[MAX_C]` raw array |

---

## Time & Space Complexity

- **Time Complexity:** $O(\min(R, C)^2 \cdot \max(R, C))$ (with dimension swap) or $O(R^2 \cdot C)$.
- **Space Complexity:** $O(\max(R, C))$ for `colSum[]` and the prefix-sum HashMap.

---

## Implementations

- **Standard C++:** [10-number-of-submatrices-that-sum-to-target.cpp](10-number-of-submatrices-that-sum-to-target.cpp)
- **Pure Raw-Array C++:** [10-number-of-submatrices-that-sum-to-target-array.cpp](10-number-of-submatrices-that-sum-to-target-array.cpp)
