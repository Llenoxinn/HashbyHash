# Part 2 — 01. Deduplicate While Preserving Order (ADT-Only)

- **Exam Style:** Part 2 — Application (Multi-ADT Combination: `HashTable` + `Queue`)
- **Allowed ADT Operations:**
  - `HashTable`: `insert(x)`, `search(x)`, `remove(x)`, `getSize()`, `isEmpty()`
  - `Queue`: `enqueue(x)`, `dequeue()`, `front()`, `getSize()`, `isEmpty()`
- **Prompt:**
  > Given a `Queue q` of integers (which may contain duplicates and negative numbers), write a function `void removeDuplicates(Queue& q)` that removes all duplicate elements from `q` **while preserving the exact order of first appearance**.
  > You may ONLY use `Queue` and `HashTable` public ADT operations. Your solution should run in **$O(n)$ average time**.

### Example
```text
Input Queue (front -> rear):   [4, 2, 7, 2, 4, 9, 7, 1]
Output Queue (front -> rear):  [4, 2, 7, 9, 1]
```

---

## How to Approach This on an Exam

### Step 1: Respect the Black-Box Boundary
You are **NOT** allowed to iterate over `HashTable::table[]` (and even if you could, hash tables do **NOT** preserve insertion order!).
Instead, assign each ADT the job it excels at:
- **`Queue`** preserves **FIFO arrival order**!
- **`HashTable`** answers **"have I already seen `x`?"** in $O(1)$ average time!

### Step 2: The Fixed-Count Rotation Trick (Zero Second Queue Needed!)
Notice you don't even need a second `Queue`!
1. Save `int n = q.getSize();` **before** looping (critical — because `q` changes size as you dequeue/re-enqueue!).
2. Create an empty `HashTable seen`.
3. Loop **exactly `n` times**:
   - `int x = q.front(); q.dequeue();`
   - If `!seen.search(x)` (or simply `if (seen.insert(x))` since `insert` returns `true` only for new keys!):
     - Keep `x`: `q.enqueue(x);`
   - Else:
     - Drop `x` (do NOT re-enqueue it!).

After `n` iterations, every original element has been rotated through the front once, duplicates were dropped, and every first occurrence sits in its **exact original FIFO order**!

---

## Step-by-Step Dry-Run Trace

Input `q = [4, 2, 7, 2, 4, 9]` (`n = 6` saved upfront)

| Iter | `x = front()` | `seen.insert(x)` | Action on `q` | `seen` After | `q` After (`front -> rear`) |
| :-: | :-: | :---: | :--- | :--- | :--- |
| 1 | `4` | `true` (new) | Re-enqueue `4` | `{4}` | `[2, 7, 2, 4, 9, 4]` |
| 2 | `2` | `true` (new) | Re-enqueue `2` | `{4, 2}` | `[7, 2, 4, 9, 4, 2]` |
| 3 | `7` | `true` (new) | Re-enqueue `7` | `{4, 2, 7}` | `[2, 4, 9, 4, 2, 7]` |
| 4 | `2` | **`false` (dup!)** | Drop `2` | `{4, 2, 7}` | `[4, 9, 4, 2, 7]` |
| 5 | `4` | **`false` (dup!)** | Drop `4` | `{4, 2, 7}` | `[9, 4, 2, 7]` |
| 6 | `9` | `true` (new) | Re-enqueue `9` | `{4, 2, 7, 9}` | **`[4, 2, 7, 9]`** |

Exact original order preserved!

---

## Common Exam Traps That Lose Points

1. **Looping `while (!q.isEmpty())` instead of `for (int i = 0; i < n; i++)`:**
   - Because you re-enqueue unique elements back into `q`, `q` NEVER becomes empty -> **infinite loop!** Always snapshot `int n = q.getSize();` first!
2. **Checking `seen.search(x)` AND calling `seen.insert(x)` separately vs. using `if (seen.insert(x))`:**
   - Both are $O(1)$ average, though if your exam ADT specifies `void insert(int x)` (instead of `bool insert(int x)`), write `if (!seen.search(x)) { seen.insert(x); q.enqueue(x); }` so it works with EITHER return type!
3. **Iterating through the `HashTable` to rebuild `q`:**
   - Fails both because `HashTable` has no index-order traversal AND because hashing scrambles the original order!

---

## Complexity Analysis (Exam 2C Style)

Let $n$ = initial size of `q`, $k \le n$ = number of unique elements. The loop performs $n$ `front`/`dequeue` calls, $k$ `enqueue` calls ($O(1)$ each), and $n$ `HashTable` `search`/`insert` calls:

| Underlying `HashTable` Implementation | Average Case | Worst Case | Explanation |
| :--- | :---: | :---: | :--- |
| **Linear Probing** | **$O(n)$** | $O(n^2)$ | Avg $O(1)$ probe per item; worst-case cluster of length $O(k)$ per probe. |
| **Linked-List Chaining** | **$O(n)$** | $O(n^2)$ | Avg $O(1 + \alpha)$; worst-case all $k$ unique items collide into 1 chain. |
| **Unbalanced BST Chaining (`hash.cpp`)** | **$O(n)$** | $O(n^2)$ | Avg $O(1 + \log \alpha)$; worst-case colliding keys arrive sorted -> skewed BST of height $k$. |
| **Balanced BST Chaining (AVL/RB)** | **$O(n)$** | **$O(n \log k)$** | Even if all keys hash to 1 bucket, each lookup/insert is bounded by $O(\log k)$. |

- **Extra Space:** $O(k) = O(n)$ for the `HashTable seen` (and $O(1)$ extra queue space thanks to in-place rotation!).

---

## Implementation

- **C++ Solution (ADT-Only):** [01-deduplicate-preserve-order.cpp](01-deduplicate-preserve-order.cpp)
