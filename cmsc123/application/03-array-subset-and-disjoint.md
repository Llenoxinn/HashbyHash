# Part 2 — 03. Set Operations: `isSubset`, `isDisjoint` & `setDifference` (ADT-Only)

- **Exam Style:** Part 2 — Application (Pure `HashTable` ADT Operations + Full Complexity Analysis)
- **Allowed ADT Operations:**
  - `HashTable`: `insert(x)`, `search(x)`, `remove(x)`, `getSize()`, `isEmpty()`
- **Prompts:**
  Given two unsorted integer arrays `A` (length `n`) and `B` (length `m`), implement using **ONLY `HashTable` public ADT operations** in $O(n + m)$ average time:
  1. `bool isSubset(int A[], int n, int B[], int m)` — Returns `true` if every element of `A` appears in `B` ($A \subseteq B$, treating sets of unique values).
  2. `bool isDisjoint(int A[], int n, int B[], int m)` — Returns `true` if `A` and `B` share **zero** common elements ($A \cap B = \emptyset$).
  3. `int setDifference(int A[], int n, int B[], int m, int out[])` — Writes all **unique** elements that are in `A` **but NOT in `B`** ($A \setminus B$) into `out[]`, returning the output count.

---

## How to Approach This on an Exam

### Key Pattern: "Index One Array in a `HashTable`, Stream the Other!"
Whenever a prompt compares **two unsorted collections `A` and `B`**, ask:
> **Which array should I load into the `HashTable`, and which one should I scan against it?**

1. **`isSubset(A, B)`** ($A \subseteq B$):
   - Load **`B`** into `HashTable setB`.
   - Scan every `x` in **`A`**: if `!setB.search(x)` -> early-exit `return false;`!
   - If loop finishes -> `return true;`!
2. **`isDisjoint(A, B)`** ($A \cap B = \emptyset$):
   - **Space optimization:** Load the **smaller** array into `HashTable ht` (so space is $O(\min(n, m))$!), then scan the larger array: if `ht.search(x)` -> early-exit `return false;`!
3. **`setDifference(A, B)`** ($A \setminus B$, unique elements only!):
   - Load **`B`** into `HashTable inB`.
   - Maintain a second `HashTable emitted` (or even simpler — **insert emitted elements straight into `inB`**! Once `x` from `A` is emitted to `out[]`, calling `inB.insert(x)` guarantees a duplicate `x` later in `A` will be skipped!).
   - Look how clean that single-table trick is:
     ```cpp
     for (int i = 0; i < n; i++) {
         if (!inB.search(A[i])) {
             out[outLen++] = A[i];
             inB.insert(A[i]); // prevents emitting duplicate A[i] twice!
         }
     }
     ```

---

## Step-by-Step Dry-Run Trace (`setDifference`)

`A = [5, 2, 8, 2, 9, 5]`, `B = [8, 1, 9]`

1. Load `B` into `inB`: `inB = {8, 1, 9}`
2. Stream `A`:

| `i` | `A[i]` | `inB.search(A[i])` | Action | `inB` After | `out[]` After |
| :-: | :-: | :---: | :--- | :--- | :--- |
| 0 | `5` | `false` | Emit `5`, insert `5` into `inB` | `{8, 1, 9, 5}` | `[5]` |
| 1 | `2` | `false` | Emit `2`, insert `2` into `inB` | `{8, 1, 9, 5, 2}` | `[5, 2]` |
| 2 | `8` | `true` | Skip (in `B`) | unchanged | `[5, 2]` |
| 3 | `2` | **`true`** | Skip (already emitted!) | unchanged | `[5, 2]` |
| 4 | `9` | `true` | Skip (in `B`) | unchanged | `[5, 2]` |
| 5 | `5` | **`true`** | Skip (already emitted!) | unchanged | `[5, 2]` |

Result: **`[5, 2]`** (length `2`) — exact $A \setminus B$, zero duplicates, ONLY ONE `HashTable`!

---

## Common Exam Traps That Lose Points

1. **Loading the WRONG array in `isSubset(A, B)`:**
   - Loading `A` and scanning `B` doesn't immediately tell you if all of `A` was covered unless you also track `A`'s unique size and call `setA.remove(B[j])` until `setA.isEmpty()`. Loading `B` and checking `setB.search(A[i])` is simpler and early-exits on the very first missing element!
2. **Forgetting duplicates inside `A` during `setDifference(A, B)`:**
   - Without `inB.insert(A[i])` (or a second `emitted` set), `A = [5, 5], B = [1]` wrongly emits `[5, 5]` instead of `[5]`.
3. **Confusing set subset vs. multiset (bag) subset:**
   - If the prompt asks for *multiset* subset (e.g., `[2, 2]` is NOT a multiset subset of `[2, 3]`), you need a **`HashMap` frequency counter** (`freq[x]--`), not just a `HashTable` set! Always read whether duplicates count!

---

## Complexity Analysis (Exam 2C Style)

For `isSubset` / `setDifference` ($m$ inserts of `B` + $n$ searches of `A`):

| Underlying `HashTable` Implementation | Average Case | Worst Case | Space |
| :--- | :---: | :---: | :---: |
| **Linear Probing** | **$O(n + m)$** | $O(m^2 + n \cdot m)$ | $O(m)$ |
| **Linked-List Chaining** | **$O(n + m)$** | $O(m^2 + n \cdot m)$ | $O(m)$ |
| **Unbalanced BST Chaining (`hash.cpp`)** | **$O(n + m)$** | $O(m^2 + n \cdot m)$ | $O(m)$ |
| **Balanced BST Chaining (AVL/RB)** | **$O(n + m)$** | **$O((n + m) \log m)$** | $O(m)$ |

*(For `isDisjoint`, hashing the smaller array gives $O(\min(n, m))$ space instead of $O(m)$!)*

---

## Implementation

- **C++ Solution (ADT-Only):** [03-array-subset-and-disjoint.cpp](03-array-subset-and-disjoint.cpp)
