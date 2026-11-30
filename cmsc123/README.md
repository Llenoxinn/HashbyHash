# CMSC 123 — Hashing Long Exam Reviewer (Implementation + Application)

This folder is built specifically for **CMSC 123 Data Structures Long Exams**, which are split into **two 50-point parts**:

| Exam Section | Weight | What the Professor Tests | Golden Rule |
| :--- | :---: | :--- | :--- |
| **Part 1: Implementation** | **50 pts** | Writing or modifying the **internals** of a Hash Table class under **twists & constraints** (e.g., *sorted chains*, *no duplicates*, *no calling other methods*, *O(1) extra space*, *no tombstones*, *2 tables in 1 array*, *rehash without re-allocating nodes*, *BST-backed buckets like `hash.cpp`*). | You **DO** access `private` members (`table[]`, `Node*`, `state[]`, `size`), and you **MUST** obey every time/space/helper-ban constraint! |
| **Part 2: Application** | **50 pts** | Solving applied problems using **ONLY the public ADT operations** listed in the exam table (often combining `HashTable` / `HashMap` with `Queue`, `Stack`, or `List`), plus **explaining time complexity** under different underlying implementations. | **NEVER** touch private internals (`table[]`, `Node*`, `hash()`). Treat the ADT as a black box and call **only** the allowed operations! |

---

## Standard CMSC 123 ADT Operations Table (Part 2 Reference)

Unless a prompt specifies otherwise, assume these black-box operations are available:

| `HashTable` (Set) | `HashMap` (Key-Value) | `Queue` | `Stack` | `List` |
| :--- | :--- | :--- | :--- | :--- |
| `insert(x)` -> `bool` | `put(k, v)` | `enqueue(x)` | `push(x)` | `push_front(x)`, `push_back(x)` |
| `remove(x)` -> `bool` | `get(k)` -> `int` | `dequeue()` | `pop()` | `pop_front()`, `pop_back()`, `erase(pos)` |
| `search(x)` -> `bool` | `containsKey(k)` -> `bool` | `front()` | `top()` | `insert(x, pos)`, `getItem(pos)` |
| `getSize()`, `isEmpty()` | `remove(k)`, `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` |

---

## Complexity Comparison Cheat Sheet (Classic Part 2 Exam Question!)

Professors love asking: *"What is the time complexity of your ADT solution if the `HashTable` was implemented using (a) Linear Probing, (b) Separate Chaining with Linked Lists, or (c) Separate Chaining with BSTs (like [`hash.cpp`](../hash.cpp))?"*

Let $n$ = number of stored keys, $m$ = table capacity (`MAX`), load factor $\alpha = n / m$:

| Operation | Linear Probing (Closed Hashing) | Separate Chaining — Linked List | Separate Chaining — Unbalanced BST (`hash.cpp`) | Separate Chaining — Balanced BST (AVL/RB) |
| :--- | :---: | :---: | :---: | :---: |
| **`search(x)` Avg** | $O(1)$ *(if $\alpha < 0.7$)* | $O(1 + \alpha)$ -> $O(1)$ | $O(1 + \log \alpha)$ -> $O(1)$ | $O(1 + \log \alpha)$ -> $O(1)$ |
| **`search(x)` Worst** | $O(n)$ *(primary clustering / full table)* | $O(n)$ *(all keys hash to 1 bucket)* | $O(n)$ *(all keys collide in sorted order -> skewed BST)* | $O(\log n)$ *(all keys collide, tree stays balanced)* |
| **`insert(x)` Avg / Worst** | $O(1)$ / $O(n)$ | $O(1)$ / $O(n)$ *(must check duplicates!)* | $O(1)$ / $O(n)$ | $O(1)$ / $O(\log n)$ |
| **`remove(x)` Avg / Worst** | $O(1)$ / $O(n)$ *(tombstone or backward shift)* | $O(1)$ / $O(n)$ | $O(1)$ / $O(n)$ | $O(1)$ / $O(\log n)$ |
| **`getSize()` / `isEmpty()`** | $O(1)$ *(tracked via `size`)* | $O(1)$ | $O(1)$ | $O(1)$ |
| **Main Weakness** | Fixed max capacity $m$; **primary clustering**; tombstones degrade search unless rehashed | Pointer overhead; long chains if $m$ is too small or hash is poor | Skewed BST if colliding keys arrive sorted (e.g., `11, 22, 33, 44`) | Higher constant factor + rotation code complexity |

> **Exam Tip:** Always state **BOTH Average Case (good hash, low load factor $\alpha = O(1)$)** AND **Worst Case (all $n$ keys collide into one bucket or one probe cluster)**, and explain *why* each happens!

---

## Part 1: Implementation Drills (Twists & Constraints)

| # | Problem & Professor Twist | Guide & Trace | C++ Code |
| :---: | :--- | :--- | :--- |
| 01 | **Sorted Singly-LL Chaining** — sorted buckets, no duplicates, `insert` without calling `search`, direct `~HashTable()` without calling `remove` ($O(1)$ space) | [Guide](implementation/01-sorted-chaining-hashtable.md) | [Code](implementation/01-sorted-chaining-hashtable.cpp) |
| 02 | **Linear Probing: Tombstone vs. Backward-Shift Deletion** — delete in closed hashing *without* tombstones by shifting displaced elements back | [Guide](implementation/02-linear-probing-tombstone-vs-shift.md) | [Code](implementation/02-linear-probing-tombstone-vs-shift.cpp) |
| 03 | **Quadratic Probing & Double Hashing** — fixing primary clustering with `(h + i^2) % MAX` and `(h1 + i * h2) % MAX` | [Guide](implementation/03-quadratic-and-double-hashing.md) | [Code](implementation/03-quadratic-and-double-hashing.cpp) |
| 04 | **Dynamic Rehashing Without Re-Allocating Nodes** — auto-resize to next prime when $\alpha > 0.7$ by relinking existing `Node*` directly (no `new`/`delete`, no calling `insert()`) | [Guide](implementation/04-dynamic-rehash-table.md) | [Code](implementation/04-dynamic-rehash-table.cpp) |
| 05 | **Two HashTables in One Shared Array** — inspired by Exam 1C (2 queues in 1 DLL): host `tableIndex = 1` and `2` in one backing array in $O(1)$ avg time | [Guide](implementation/05-dual-hashtable-single-array.md) | [Code](implementation/05-dual-hashtable-single-array.cpp) |
| 06 | **BST-Chained HashTable Extensions (`hash.cpp` Style)** — direct iterative `~BST()` without calling `remove()`, `countRange(lo, hi)`, `longestBucket()`, `mergeFrom()` | [Guide](implementation/06-bst-chaining-extensions.md) | [Code](implementation/06-bst-chaining-extensions.cpp) |

---

## Part 2: Application Drills (ADT-Only + Complexity Analysis)

| # | Problem & Allowed ADTs | Guide & Analysis | C++ Code |
| :---: | :--- | :--- | :--- |
| 01 | **Deduplicate While Preserving Order** (`HashTable` + `Queue`/`List`) | [Guide](application/01-deduplicate-preserve-order.md) | [Code](application/01-deduplicate-preserve-order.cpp) |
| 02 | **Pair Sum & Unique Pair Counting** (`HashTable` ADT only) | [Guide](application/02-pair-sum-and-triplet-check.md) | [Code](application/02-pair-sum-and-triplet-check.cpp) |
| 03 | **Set Operations: `isSubset`, `setDifference`, `isDisjoint`** (`HashTable` ADT + full LP vs LL vs BST complexity breakdown) | [Guide](application/03-array-subset-and-disjoint.md) | [Code](application/03-array-subset-and-disjoint.cpp) |
| 04 | **First Non-Repeating Character in a Stream** (`Queue` + `HashMap` ADTs) | [Guide](application/04-first-non-repeating-stream.md) | [Code](application/04-first-non-repeating-stream.cpp) |
| 05 | **K-Anagrams & Most Frequent Element** (`HashMap` + `List` ADTs) | [Guide](application/05-anagram-and-word-frequency.md) | [Code](application/05-anagram-and-word-frequency.cpp) |
| 06 | **Implementation-Dependent Complexity Showdown** (Exam 2C-style problem + written complexity proofs for LP vs LL-Chain vs BST-Chain) | [Guide](application/06-complexity-comparison-analysis.md) | [Code](application/06-complexity-comparison-analysis.cpp) |

---

## Full 100-Point Mock Long Exam

Practice under timed exam conditions (90–120 minutes) before peeking at the answer key:
- **Question Sheet (50 pts Implementation + 50 pts Application):** [hashing-long-exam.md](mock-exam/hashing-long-exam.md)
- **Full Answer Key, Traces & Grading Breakdown:** [hashing-long-exam-solutions.md](mock-exam/hashing-long-exam-solutions.md)

---

## Compiling & Running Any File

```powershell
g++ -std=c++17 -Wall -Wextra cmsc123/implementation/01-sorted-chaining-hashtable.cpp -o test.exe
.\test.exe
```
