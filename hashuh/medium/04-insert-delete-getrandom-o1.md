# 04. Insert Delete GetRandom O(1) (LeetCode #380)

- **Difficulty:** Medium
- **Pattern:** HashMap + Dynamic Array Abstraction (Swap-With-Last Removal)
- **Reference:** [LeetCode 380 — Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/)

---

## Problem Statement

Implement the `RandomizedSet` class where **every operation runs in average $O(1)$ time**:
- `insert(val)`: Inserts `val` if not present. Returns `true` if inserted, `false` if already present.
- `remove(val)`: Removes `val` if present. Returns `true` if removed, `false` if not present.
- `getRandom()`: Returns a uniformly random element from the current set (guaranteed at least one element exists when called).

### Example
```text
insert(1)     -> true   (set = {1})
remove(2)     -> false  (2 not present)
insert(2)     -> true   (set = {1, 2})
getRandom()   -> 1 or 2 with equal 50% probability
remove(1)     -> true   (set = {2})
insert(2)     -> false  (2 already present)
getRandom()   -> 2
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger — "Design a Structure Where No Single DS Can Do Everything in $O(1)$"
Make a quick capability scorecard for the three required operations:

| Operation | Array / Vector alone | HashSet alone | **HashMap + Array Combined!** |
| :--- | :---: | :---: | :---: |
| `insert(val)` (no duplicates) | $O(n)$ (check dup) | **$O(1)$** | **$O(1)$** |
| `remove(val)` | $O(n)$ (find + shift) | **$O(1)$** | **$O(1)$** |
| `getRandom()` (uniform) | **$O(1)$** (`arr[rand() % n]`) | $O(n)$ (sparse buckets) | **$O(1)$** |

**Aha moment!** Neither structure can do all three alone — so **pair them together**:
1. A **dense array `vals[]`** holds the actual elements tightly packed at indices `0 .. size - 1` -> instant $O(1)$ `getRandom()` via `vals[rand() % size]`!
2. A **HashMap (`val -> index in vals[]`)** tells us instantly whether `val` exists AND its exact slot `idx` in `vals[]`!

### Step 2: Solve the Remaining Bottleneck — $O(1)$ Array Deletion
Wait: even if the HashMap gives us `idx` in $O(1)$, deleting `vals[idx]` from the middle of an array normally shifts all elements to the right — that's $O(n)$!
- **Key Observation:** Does `RandomizedSet` care about the *order* of elements inside `vals[]`? **NO!**
- **The Swap-With-Last Trick:**
  1. Grab `lastVal = vals[size - 1]`.
  2. Overwrite the hole: `vals[idx] = lastVal`.
  3. Update `lastVal`'s new location in the HashMap: `map[lastVal] = idx`.
  4. Shrink the array (`pop_back()` / `size--`) and erase `val` from the HashMap!

All 4 steps are $O(1)$, and `vals[]` stays 100% gap-free!

### Step 3: Subtle Edge Case in Swap-With-Last!
What if the element you are removing (`val`) **IS** the last element (`idx == size - 1`)?
- Then `lastVal == val`!
- If you called `eraseKey(val)` *first* and then blindly ran `putIndex(lastVal, idx)`, you would **re-insert the deleted element** back into the HashMap!
- **Safe order (used in both solutions):**
  1. Copy `lastVal` into `vals[idx]` and shrink `vals`.
  2. Update `putIndex(lastVal, idx)` **only if `idx < vals.size()`** (or update `lastVal` *before* calling `eraseKey(val)`).
  3. Call `eraseKey(val)`.

### Step 4: Algorithm Blueprint
- **`insert(val)`**:
  1. If `map.findIndex(val) != -1`, return `false`.
  2. Append `val` to `vals` at index `newIdx = size`.
  3. Store `map.putIndex(val, newIdx)`.
  4. Return `true`.
- **`remove(val)`**:
  1. `idx = map.findIndex(val)`. If `idx == -1`, return `false`.
  2. `lastVal = vals.back()`.
  3. `vals[idx] = lastVal`; shrink `vals`.
  4. If `idx < vals.size()`, update `map.putIndex(lastVal, idx)`.
  5. `map.eraseKey(val)`. Return `true`.
- **`getRandom()`**:
  1. Return `vals[rand() % vals.size()]`.

---

## Step-by-Step Dry-Run Trace

Operations: `insert(10)`, `insert(20)`, `insert(30)`, `remove(10)`, `getRandom()`, `remove(30)`

| Step | Operation | `vals[]` Before | Action Details | `vals[]` After | HashMap (`val -> idx`) After | Return |
| :---: | :--- | :--- | :--- | :--- | :--- | :---: |
| 1 | `insert(10)` | `[]` | Not in map; append at `0` | `[10]` | `{10: 0}` | `true` |
| 2 | `insert(20)` | `[10]` | Not in map; append at `1` | `[10, 20]` | `{10: 0, 20: 1}` | `true` |
| 3 | `insert(30)` | `[10, 20]` | Not in map; append at `2` | `[10, 20, 30]` | `{10: 0, 20: 1, 30: 2}` | `true` |
| 4 | `remove(10)` | `[10, 20, 30]` | `idx = 0`, `lastVal = 30`. Overwrite `vals[0] = 30`, pop back, set `map[30] = 0`, erase `10` | `[30, 20]` | `{30: 0, 20: 1}` | `true` |
| 5 | `getRandom()` | `[30, 20]` | Pick `rand() % 2` -> uniform 50/50 | `[30, 20]` | `{30: 0, 20: 1}` | `30` or `20` |
| 6 | `remove(30)` | `[30, 20]` | `idx = 0`, `lastVal = 20`. Overwrite `vals[0] = 20`, pop back, set `map[20] = 0`, erase `30` | `[20]` | `{20: 0}` | `true` |

Now trace deleting the **only/last** element `remove(20)`:
- `idx = 0`, `lastVal = 20`. `vals[0] = 20`, `vals.pop_back()` -> `vals` is now `[]` (`size = 0`).
- Check `if (idx < vals.size())` -> `0 < 0` is **false** -> skips `putIndex(20, 0)`!
- `eraseKey(20)` -> HashMap is `{}`! Zero zombie entries!

---

## Edge Cases & Common Pitfalls

1. **Removing the last element (or the only element in the set):**
   - Failing to guard `putIndex(lastVal, idx)` vs `eraseKey(val)` causes the removed key to survive inside the HashMap!
2. **Forgetting tombstones (`DELETED`) in the raw-array HashMap:**
   - Because `RandomizedSet` supports `remove()`, `04-insert-delete-getrandom-o1-array.cpp` MUST use 3 states (`EMPTY`, `OCCUPIED`, `DELETED`) in its linear-probing index map so probing chains aren't broken after removals.
3. **Inserting a value that was previously removed:**
   - Works seamlessly because `eraseKey` cleared it from the HashMap and `insert` appends it fresh to `vals[]`.
4. **Negative values:**
   - Handled safely via `((key % cap) + cap) % cap`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`04-insert-delete-getrandom-o1.cpp`) | Pure Raw-Array C++ (`04-insert-delete-getrandom-o1-array.cpp`) |
| :--- | :--- | :--- |
| **Dense Element List** | `vector<int> vals` | `int vals[MAX]` + `int count` |
| **Index HashMap** | Separate Chaining (`vector<vector<Slot>>`, `cap = 769`) | Linear Probing (`mapKeys`, `mapIdx`, `mapState` with `DELETED` tombstones) |
| **Swap-With-Last** | `vals[idx] = vals.back(); vals.pop_back();` | `vals[idx] = vals[count - 1]; count--;` |

---

## Time & Space Complexity

- **Time Complexity:** Average $O(1)$ for `insert`, `remove`, and `getRandom`.
- **Space Complexity:** $O(n)$ for storing the $n$ active elements in `vals[]` and their `val -> idx` entries in the HashMap.

---

## Implementations

- **Standard C++:** [04-insert-delete-getrandom-o1.cpp](04-insert-delete-getrandom-o1.cpp)
- **Pure Raw-Array C++:** [04-insert-delete-getrandom-o1-array.cpp](04-insert-delete-getrandom-o1-array.cpp)
