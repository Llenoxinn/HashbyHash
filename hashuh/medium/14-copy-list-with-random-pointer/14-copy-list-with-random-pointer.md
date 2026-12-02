# 14. Copy List with Random Pointer (LeetCode #138)

- **Difficulty:** Medium
- **Pattern:** Node-to-Clone HashMap (`oldNode -> newNode`) vs. $O(1)$-Space Node Interweaving
- **Reference:** [LeetCode 138 — Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/)

---

## Problem Statement

A linked list of length `n` is given where each node contains an additional `random` pointer (or index), which could point to **any node in the list** or `null` (`-1`). Construct a **deep copy** of the list.

### Example
```text
Input:  head = [[7, null], [13, 0], [11, 4], [10, 2], [1, 0]]
Output: Deep copy with identical values, next links, and random links pointing ONLY to copied nodes.
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Why can't you copy a linked list with `random` pointers in one simple forward pass?
- Because `node[1].random` might point forward to `node[4]` **before `node[4]`'s clone has been created**, or point backward to `node[0]`!
- **HashMap trigger:** Store `oldNode -> clonedNode` so in Pass 2 you can wire `clone.next = map[old.next]` and `clone.random = map[old.random]` in $O(1)$!

### Step 2: HashMap vs. Fastest $O(1)$ Extra-Space Interweaving
| Approach | Idea | Time | Extra Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **HashMap (`copyRandomListHash`)** | Pass 1: create clones & map `old -> clone`. Pass 2: wire `next` & `random` via map. | $O(n)$ | $O(n)$ | Doesn't mutate original list even temporarily |
| **Fastest (`copyRandomListFastest`)** | **3-Pass Interweaving** (`A -> A' -> B -> B'`), then `A'.random = A.random.next`, then split! | **$O(n)$** | **$O(1)$** | Optimal extra space; `A.next` acts as the implicit HashMap! |

### Step 3: How the 3-Pass Interweaving Trick Works
1. **Pass 1 (Interleave clones):** For each original node `cur`, insert clone `copy` right after `cur`:
   `A -> A' -> B -> B' -> C -> C' -> null`
2. **Pass 2 (Wire `random`):** Now `copy` of any node `X` is simply `X.next`!
   So if `cur.random != null`, set `cur.next.random = cur.random.next`.
3. **Pass 3 (Unweave / Restore):** Separate the original list `A -> B -> C` and the cloned list `A' -> B' -> C'`.

---

## Step-by-Step Dry-Run Trace (`7 -> 13 -> 11`, `13.rand = 7`, `11.rand = 13`)

1. **Pass 1 (Interleave):**
   `[7] -> [7'] -> [13] -> [13'] -> [11] -> [11'] -> null`
2. **Pass 2 (Random Pointers):**
   - `7.rand = null` -> `7'.rand = null`
   - `13.rand = 7` -> `13'.rand = 7.next = 7'`
   - `11.rand = 13` -> `11'.rand = 13.next = 13'`
3. **Pass 3 (Separate):**
   - Original restored: `[7] -> [13] -> [11]`
   - Cloned output: `[7'] -> [13'] -> [11']` with `13'.rand = 7'`, `11'.rand = 13'`!

---

## Edge Cases & Common Pitfalls

1. **Empty list (`head == -1`):** Immediately return `-1` / empty list.
2. **`random == null` (`-1`):** Always guard `if (cur.random != -1)` before reading `.next`!
3. **Forgetting to restore the original list in Pass 3:** Leaving `A -> A'` mutated breaks the caller's list.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`14-copy-list-with-random-pointer.cpp`) | Pure Raw-Array C++ (`14-copy-list-with-random-pointer-array.cpp`) |
| :--- | :--- | :--- |
| **List Representation** | Index-based `RandNode` vector (`-1` = null, zero `Node*` params) | Parallel raw arrays `val[]`, `nextIdx[]`, `randIdx[]` |
| **HashMap Solution** | Separate-chaining `NodeIdMap` (`oldId -> newId`) | Linear-probing `NodeIdMap` (`MAX = 1009`) |
| **Fastest Solution** | $O(1)$-space 3-pass interweaving | $O(1)$-space 3-pass interweaving on raw arrays |

---

## Time & Space Complexity

- **HashMap Approach:** $O(n)$ time, $O(n)$ extra space.
- **Fastest (Interweaving) Approach:** $O(n)$ time, $O(1)$ extra space (beyond the output nodes).

---

## Implementations

- **Standard C++:** [14-copy-list-with-random-pointer.cpp](14-copy-list-with-random-pointer.cpp)
- **Pure Raw-Array C++:** [14-copy-list-with-random-pointer-array.cpp](14-copy-list-with-random-pointer-array.cpp)
