# 08. Valid Sudoku (LeetCode #36)

- **Difficulty:** Medium
- **Pattern:** Multi-Constraint Composite Key Hashing (Row, Column & 3×3 Sub-Box Sets)
- **Reference:** [LeetCode 36 — Valid Sudoku](https://leetcode.com/problems/valid-sudoku/)

---

## Problem Statement

Determine if a `9 × 9` Sudoku board is **valid**. Only the filled cells (`'1'`–`'9'`) need to be validated according to three rules (empty cells are `'.'`):
1. Each **row** must contain the digits `1-9` without repetition.
2. Each **column** must contain the digits `1-9` without repetition.
3. Each of the nine **`3 × 3` sub-boxes** must contain the digits `1-9` without repetition.

*(Note: A valid board does NOT have to be solvable — you only validate that no rule is currently broken!)*

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a grid/matrix problem says **"no duplicate value in any row, column, or sub-region"**, you can validate **all three constraints in a single pass** over the 81 cells by tracking what has been seen in:
- Row `r` (`0 .. 8`)
- Column `c` (`0 .. 8`)
- 3×3 Box `box` (`0 .. 8`)

### Step 2: The 3×3 Sub-Box Index Formula (Memorize This!)
How do you map cell `(r, c)` to its unique sub-box ID `0 .. 8`?
```cpp
int box = (r / 3) * 3 + (c / 3);
```
Verify visually:
```text
      c: 0 1 2 | 3 4 5 | 6 7 8
r=0..2:  box 0 | box 1 | box 2   (r/3 = 0 -> 0*3 + c/3)
r=3..5:  box 3 | box 4 | box 5   (r/3 = 1 -> 1*3 + c/3)
r=6..8:  box 6 | box 7 | box 8   (r/3 = 2 -> 2*3 + c/3)
```
For example, `(r = 4, c = 7)` -> `(4 / 3) * 3 + (7 / 3) = 1 * 3 + 2 = 5` (middle-right box)!

### Step 3: Two Clean Ways to Hash All Three Constraints
1. **Single Composite-Key HashSet** (`08-valid-sudoku.cpp`):
   Pack `(constraintType, groupIndex, digit)` into **one unique integer key** without string allocation:
   - Row key: `0 * 100 + r * 10 + d` (range `0..89`)
   - Col key: `1 * 100 + c * 10 + d` (range `100..189`)
   - Box key: `2 * 100 + box * 10 + d` (range `200..289`)
   Because the three ranges never overlap, ONE `HashSet` tracks all 3 rules simultaneously!
   *(This composite-key technique generalizes to ANY multi-dimensional uniqueness check where dimensions are large or sparse, like Queens on an $N \times N$ board!)*

2. **Direct-Address 2D Boolean Arrays** (`08-valid-sudoku-array.cpp`):
   Because `r`, `c`, `box`, and `digit` (`0..8`) are tiny fixed integers, `rowSeen[9][9]`, `colSeen[9][9]`, and `boxSeen[9][9]` act as three collision-free direct-address hash tables!

### Step 4: Algorithm Blueprint
1. Initialize your seen tracker (Composite `HashSet` OR `rowSeen[9][9]`, `colSeen[9][9]`, `boxSeen[9][9]`).
2. Loop `r = 0 .. 8`, `c = 0 .. 8`:
   - If `board[r][c] == '.'`, skip.
   - `d = board[r][c] - '1'` (0-indexed digit `0..8`).
   - `box = (r / 3) * 3 + (c / 3)`.
   - Check if `d` was already seen in row `r`, column `c`, OR box `box`:
     - If any of the 3 already exists -> return **`false`** immediately!
   - Mark `d` as seen in row `r`, column `c`, and box `box`.
3. If all 81 cells pass -> return **`true`**.

---

## Step-by-Step Dry-Run Trace (Catching a Sub-Box Duplicate)

Suppose the top-left `3 × 3` box contains:
- `(0, 0) = '8'`
- `(0, 1) = '3'`
- `(1, 0) = '6'`
- `(2, 2) = '8'` *(different row, different column, SAME box `0`!)*

| Cell `(r, c)` | Digit `'1'..'9'` (`d`) | `box = (r/3)*3 + (c/3)` | Row Key (`0_r_d`) | Col Key (`1_c_d`) | Box Key (`2_box_d`) | Conflict? |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `(0, 0)` | `'8'` (`7`) | `0` | `007` (new) | `107` (new) | `207` (new) | OK |
| `(0, 1)` | `'3'` (`2`) | `0` | `002` (new) | `112` (new) | `202` (new) | OK |
| `(1, 0)` | `'6'` (`5`) | `0` | `015` (new) | `105` (new) | `205` (new) | OK |
| `(2, 2)` | `'8'` (`7`) | `0` | `027` (new) | `127` (new) | **`207` (DUPLICATE!)** | **Return `false`!** |

---

## Edge Cases & Common Pitfalls

1. **Forgetting to skip empty cells `'.'`:**
   - Evaluating `'.' - '1'` gives `-3` -> instant out-of-bounds crash if you don't check `if (board[r][c] == '.') continue;` first!
2. **Wrong sub-box formula (`r / 3 + c / 3`):**
   - *Trap:* `r / 3 + c / 3` gives `1` for BOTH `(0, 3)` (top-middle) AND `(3, 0)` (middle-left), causing false duplicate errors!
   - *Fix:* Always multiply the block row by 3: **`(r / 3) * 3 + (c / 3)`**.
3. **Confusing "valid" with "solvable":**
   - You do NOT need backtracking/DFS! Just validate the existing digits in a single $O(1)$ (81-cell) pass.
4. **Digit indexing off-by-one:**
   - Characters are `'1'..'9'` (not `'0'..'8'`), so subtract `'1'` (not `'0'`) when indexing into a `[9]` array.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`08-valid-sudoku.cpp`) | Pure Raw-Array C++ (`08-valid-sudoku-array.cpp`) |
| :--- | :--- | :--- |
| **Seen Tracker** | Single custom Separate-Chaining `KeySet` (`cap = 311`) with composite integer keys `tag*100 + group*10 + d` | Three direct-address `int[9][9]` matrices (`rowSeen`, `colSeen`, `boxSeen`) |
| **Generality** | Teaches composite-key packing (scales to huge sparse boards!) | Zero hash overhead, fastest possible for fixed 9×9 |
| **Board Type** | `vector<vector<char>>& board` | `char board[9][9]` |

---

## Time & Space Complexity

- **Time Complexity:** $O(1)$ for standard 9×9 Sudoku (81 cells $\times$ 3 constant-time checks = at most 243 operations); more generally $O(N^2)$ for an $N \times N$ board.
- **Space Complexity:** $O(1)$ (at most $3 \times 81 = 243$ entries); more generally $O(N^2)$.

---

## Implementations

- **Standard C++:** [08-valid-sudoku.cpp](08-valid-sudoku.cpp)
- **Pure Raw-Array C++:** [08-valid-sudoku-array.cpp](08-valid-sudoku-array.cpp)
