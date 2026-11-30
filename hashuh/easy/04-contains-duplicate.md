# 04. Contains Duplicate (LeetCode #217)

- **Difficulty:** Easy
- **Pattern:** HashSet Membership / Early-Exit Duplicate Detection
- **Reference:** [LeetCode 217 — Contains Duplicate](https://leetcode.com/problems/contains-duplicate/)

---

## Problem Statement

Given an integer array `nums`, return `true` if **any** value appears at least twice in the array, and return `false` if every element is distinct.

### Examples
```text
Input:  nums = [1, 2, 3, 1]
Output: true

Input:  nums = [1, 2, 3, 4]
Output: false

Input:  nums = [-5, 0, 7, -5]
Output: true
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks:
- *"Does any element appear more than once?"*
- *"Have we seen this value before?"*
- *"Are all items unique?"*

You don't need counts or indices — you only need a **yes/no membership check**, which means a **HashSet**!

### Step 2: Compare the 3 Standard Approaches
| Approach | Idea | Time | Extra Space | Trade-off |
| :--- | :--- | :---: | :---: | :--- |
| **Brute Force** | Compare every pair `(i, j)` | $O(n^2)$ | $O(1)$ | Too slow for large $n$ |
| **Sorting** | Sort array, check adjacent `nums[i] == nums[i-1]` | $O(n \log n)$ | $O(1)$ or $O(\log n)$ | Modifies input array; slower than $O(n)$ |
| **HashSet** | Insert each element into `seen`; stop on duplicate | **$O(n)$ avg** | $O(n)$ | Fastest time; preserves input; early-exits immediately! |

### Step 3: Design the Single-Operation `insert(key)` Helper
Instead of calling `seen.contains(x)` and then `seen.add(x)` (which hashes and scans the bucket/probe chain **twice**), combine both into a single `bool insert(int key)`:
- Hash `key` once.
- If `key` is already there -> return `false` (duplicate detected!).
- Otherwise insert `key` and return `true`.

This cuts hash work in half and makes the main loop a clean 3-liner!

### Step 4: Algorithm Blueprint
1. Initialize an empty `SeenSet`.
2. For each `x` in `nums`:
   - If `!seen.insert(x)` -> return `true` immediately (early exit).
3. If the loop finishes without any collision match, return `false`.

---

## Step-by-Step Dry-Run Trace

### Trace 1: `nums = [1, 2, 3, 1]`
| Step (`i`) | `nums[i]` | Slot (`((x % 1009) + 1009) % 1009`) | Already in `seen`? | `seen` After Step | Action |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 0 | `1` | `1` | No | `{1}` | `insert(1)` -> `true` |
| 1 | `2` | `2` | No | `{1, 2}` | `insert(2)` -> `true` |
| 2 | `3` | `3` | No | `{1, 2, 3}` | `insert(3)` -> `true` |
| 3 | `1` | `1` | **Yes!** | `{1, 2, 3}` | `insert(1)` -> `false` => return **`true`** |

### Trace 2: `nums = [-5, 0, 7, -5]` (Raw Array Linear Probing, `MAX = 1009`)
| Step (`i`) | `nums[i]` | `hash(x)` | Slot Check | `seen` Slots Occupied | Action |
| :---: | :---: | :---: | :--- | :--- | :--- |
| 0 | `-5` | `1004` | `state[1004] == EMPTY` | `{1004: -5}` | Inserted |
| 1 | `0` | `0` | `state[0] == EMPTY` | `{1004: -5, 0: 0}` | Inserted |
| 2 | `7` | `7` | `state[7] == EMPTY` | `{1004: -5, 0: 0, 7: 7}` | Inserted |
| 3 | `-5` | `1004` | `state[1004] == OCCUPIED && keys[1004] == -5` | unchanged | Duplicate found -> return **`true`** |

---

## Edge Cases & Common Pitfalls

1. **Empty array or single element (`[]` or `[42]`):**
   - Loop runs 0 or 1 time without finding a duplicate -> returns `false`.
2. **Hash collision vs. actual duplicate:**
   - Two different numbers like `1` and `1010` hash to the same slot (`1 % 1009 == 1010 % 1009 == 1`), so **never** assume a non-empty slot means a duplicate! Always compare `keys[pos] == key`.
3. **Negative integers:**
   - Use `((key % cap) + cap) % cap` so negative inputs don't produce negative array indices.
4. **No deletions needed:**
   - Because elements are only inserted and never removed, the raw-array `SeenSet` only needs `EMPTY` and `OCCUPIED` states.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`04-contains-duplicate.cpp`) | Pure Raw-Array C++ (`04-contains-duplicate-array.cpp`) |
| :--- | :--- | :--- |
| **Backing Storage** | `vector<vector<int>> buckets` (`cap = 1009`) | `int keys[1009]`, `int state[1009]` |
| **Duplicate Check** | Scans `buckets[idx]` for `key` | Linearly probes `(idx + step) % MAX` until `EMPTY` or match |
| **Early Exit** | Returns `true` on the first duplicate encountered | Same — stops scanning `nums` immediately |

---

## Time & Space Complexity

- **Time Complexity:**
  - **Average Case:** $O(n)$ — each element is inserted once in $O(1)$ average time; often finishes even faster via early exit.
  - **Worst Case:** $O(n^2)$ if all keys collide into the same bucket/cluster.
- **Space Complexity:** $O(n)$ in the worst case (when all elements are distinct and stored in the set).

---

## Implementations

- **Standard C++:** [04-contains-duplicate.cpp](04-contains-duplicate.cpp)
- **Pure Raw-Array C++:** [04-contains-duplicate-array.cpp](04-contains-duplicate-array.cpp)
