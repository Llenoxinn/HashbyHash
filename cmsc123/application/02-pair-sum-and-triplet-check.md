# Part 2 — 02. Pair Sum & Counting Unique Pairs (ADT-Only)

- **Exam Style:** Part 2 — Application (Using ONLY `HashTable` Set ADT — no `HashMap`!)
- **Allowed ADT Operations:**
  - `HashTable`: `insert(x)`, `search(x)`, `remove(x)`, `getSize()`, `isEmpty()`
- **Prompts:**
  1. `bool hasPairWithSum(int arr[], int n, int target)` — Return `true` if there exist two distinct indices `i != j` such that `arr[i] + arr[j] == target`. Run in $O(n)$ average time.
  2. `int countUniquePairs(int arr[], int n, int target)` — Return the number of **unique unordered value pairs `{a, b}`** from distinct indices in `arr[]` such that `a + b == target`.
     - Example: `arr = [1, 5, 1, 5, 3, 3, 2]`, `target = 6` -> unique pairs are `{1, 5}` and `{3, 3}` -> returns **`2`**!
     - Edge Case: `arr = [3, 1, 5]`, `target = 6` -> `{1, 5}` ONLY (`3` only appears once, so `{3, 3}` is NOT valid!) -> returns **`1`**!

---

## How to Approach This on an Exam

### Function 1: `hasPairWithSum` (Check FIRST, Insert SECOND!)
For each element `x = arr[i]`:
1. Compute `int need = target - x;`.
2. **Query `seen.search(need)` FIRST.** If `true`, return `true` immediately!
3. **Then** call `seen.insert(x);`.

Why check before inserting? Because if `arr = [3, 1]` and `target = 6`, inserting `3` first would make `seen.search(6 - 3)` match `3` with **itself**!

### Function 2: `countUniquePairs` Using TWO `HashTable` Sets (`seen` + `usedLow`)
How do you deduplicate pairs `{a, b}` when you are ONLY given a `HashTable` of single integers (not pairs!)?
- **Key Math Insight:** Given a fixed `target`, once you know the **smaller number `low = min(a, b)`**, the larger number `high = target - low` is **100% uniquely determined**!
- Therefore, two pairs `{a1, b1}` and `{a2, b2}` summing to `target` are identical **if and only if** `min(a1, b1) == min(a2, b2)`!
- Maintain TWO `HashTable` instances:
  1. `seen`: elements encountered at earlier indices `0 .. i - 1`.
  2. `usedLow`: the smaller element `min(x, need)` of every unique valid pair discovered so far.
- At each `arr[i]`:
  - `int need = target - arr[i];`
  - If `seen.search(need)`:
    - `int low = (arr[i] < need) ? arr[i] : need;`
    - `usedLow.insert(low);` *(automatically ignores duplicate pairs!)*
  - `seen.insert(arr[i]);`
- At the end, simply **`return usedLow.getSize();`**!

Look how cleanly that handles `{3, 3}`:
- First `3` arrives: `seen.search(3)` is `false` -> inserts `3` into `seen` (does NOT count `{3, 3}`!).
- Second `3` arrives: `seen.search(3)` is **`true`** -> inserts `low = 3` into `usedLow`!
- Third `3` arrives: `usedLow.insert(3)` ignores duplicate `3` -> still counted **only once**!

---

## Step-by-Step Dry-Run Trace (`arr = [1, 5, 1, 5, 3, 3, 2]`, `target = 6`)

| `i` | `x` | `need = 6 - x` | `seen.search(need)` | `low = min(x, need)` | `seen` After | `usedLow` After |
| :-: | :-: | :-: | :---: | :-: | :--- | :--- |
| 0 | `1` | `5` | `false` | — | `{1}` | `{}` |
| 1 | `5` | `1` | **`true`** | `1` | `{1, 5}` | **`{1}`** (pair `{1, 5}`) |
| 2 | `1` | `5` | **`true`** | `1` (dup!) | `{1, 5}` | `{1}` (unchanged) |
| 3 | `5` | `1` | **`true`** | `1` (dup!) | `{1, 5}` | `{1}` (unchanged) |
| 4 | `3` | `3` | `false` | — | `{1, 5, 3}` | `{1}` |
| 5 | `3` | `3` | **`true`** | `3` | `{1, 5, 3}` | **`{1, 3}`** (pair `{3, 3}`) |
| 6 | `2` | `4` | `false` | — | `{1, 5, 3, 2}` | `{1, 3}` |

Final Answer: `usedLow.getSize()` = **`2`**!

---

## Common Exam Traps That Lose Points

1. **Inserting all elements into `seen` in Pass 1 and scanning in Pass 2:**
   - Fails on `arr = [3, 1]`, `target = 6` (matches `3` with itself!), AND double-counts `{1, 5}` and `{5, 1}` unless you carefully divide by 2 (which breaks when `{3, 3}` is only counted once!). Single-pass + `usedLow` avoids EVERY single one of those bugs!
2. **Storing `arr[i]` instead of `min(arr[i], need)` in `usedLow`:**
   - For `[1, 5, 1]`, at `i = 1` (`x = 5`) you'd insert `5`, and at `i = 2` (`x = 1`) you'd insert `1` — counting `{1, 5}` **twice**! Taking `min(x, need)` canonicalizes both orders to `1`.

---

## Complexity Analysis

- **Time Complexity:**
  - **Average Case:** $O(n)$ (one pass, at most 3 $O(1)$ `HashTable` operations per element).
  - **Worst Case:** $O(n^2)$ under Linear Probing, Linked-List Chaining, or Unbalanced BST Chaining if all keys collide; $O(n \log n)$ under Balanced BST Chaining.
- **Space Complexity:** $O(n)$ for the two `HashTable` instances.

---

## Implementation

- **C++ Solution (ADT-Only):** [02-pair-sum-and-triplet-check.cpp](02-pair-sum-and-triplet-check.cpp)
