# Part 2 — 06. Implementation-Dependent Complexity Showdown (Exam 2C Style!)

- **Exam Style:** Part 2 — Application + Full Complexity Explanation (directly modeled on **Exam 2C**!)
- **Allowed ADT Operations:**
  - `List`: `push_front(x)`, `push_back(x)`, `pop_front()`, `pop_back()`, `getItem(pos)`, `getSize()`, `isEmpty()`
  - `HashTable`: `insert(x)`, `search(x)`, `remove(x)`, `getSize()`, `isEmpty()`
- **Prompt:**
  > 1. Write `bool hasAllUnique(List& l)` (preserving `l`'s original contents and order!) using ONLY `List` and `HashTable` ADT operations.
  > 2. **Explain in full:** What is the time complexity of your solution depending on:
  >    - Whether `List` is implemented using a **Dynamic Array / Vector** vs. a **Linked List**?
  >    - Whether `HashTable` is implemented using **(a) Linear Probing**, **(b) Linked-List Chaining**, **(c) Unbalanced BST Chaining (`hash.cpp`)**, or **(d) Balanced BST Chaining**?

---

## The #1 CMSC 123 Exam 2C Trap: `getItem(i)` vs. `pop_front()` / `push_back()`!

Compare two ways students write `hasAllUnique(List& l)`:

### Approach A (Naive — Calls `l.getItem(i)` Inside a Loop)
```cpp
bool hasAllUnique_Naive(List& l) {
    HashTable seen;
    int n = l.getSize();
    for (int i = 0; i < n; i++) {
        int x = l.getItem(i); // <--- LOOK HERE!
        if (seen.search(x)) return false;
        seen.insert(x);
    }
    return true;
}
```
- On an **Array / Vector**: `getItem(i)` is **$O(1)$** -> loop overhead is $O(n)$.
- On a **Linked List**: `getItem(i)` walks `i` pointers from `head` (**$O(i)$**)!
  $$\sum_{i=0}^{n-1} i = \frac{n(n-1)}{2} = \mathbf{O(n^2)}$$
  **EVEN IF the `HashTable` runs in perfect $O(1)$ per operation, calling `getItem(i)` inside a loop ruins your entire solution to $O(n^2)$ on a Linked List!**

### Approach B (Optimal for Linked List — Rotate With `getItem(0)` + `pop_front()` + `push_back()`!)
Wait — what if `l` is an **Array**? On an array, `pop_front()` shifts all $n - 1$ elements left (**$O(n)$ per call** -> $O(n^2)$ total!).
Look at the trade-off table you should write on an exam:

| Traversal Method Using `List` ADT | Array / Vector `List` | Doubly-Linked List (with `head` & `tail`) |
| :--- | :---: | :---: |
| `for (i = 0..n-1) l.getItem(i)` | **$O(n)$** (`getItem(i)` is $O(1)$) | **$O(n^2)$** (`getItem(i)` is $O(i)$!) |
| Rotate `n` times: `x = getItem(0); pop_front(); push_back(x);` | **$O(n^2)$** (`pop_front()` shifts $O(n)$!) | **$O(n)$** (`getItem(0)`, `pop_front`, `push_back` are all $O(1)$!) |
| Pop from BACK onto a temp `Stack`, then restore via `push_back()` | **$O(n)$** (`pop_back()` & `push_back()` are $O(1)$!) | **$O(n)$** (with `tail` pointer, `pop_back()` & `push_back()` are $O(1)$!) |

**WHOA!! Look at Row 3 (Pop-from-back using a `Stack` + `HashTable`)!**
Wait: if `List` has `getItem(l.getSize() - 1)` — on a *singly* linked list without tail prev, `pop_back()` is $O(n)$, whereas on a **Vector** `pop_back()` is $O(1)$ and on a **DLL** `pop_back()` is $O(1)$!
That's WHY the professor asks *"Explain in full for each underlying implementation!"* — there is NO hidden magic: you must analyze **the cost of EVERY ADT call you actually invoked inside your loop**, multiply by the number of iterations, and sum them up!

---

## Full Model Written Answer (Template You Can Reuse on Your Exam!)

Suppose we write **Approach A (`getItem(i)` + `HashTable`)**, calling:
- `l.getSize()` once ($O(1)$ assuming `size` is maintained)
- `l.getItem(i)` up to $n$ times
- `seen.search(x)` and `seen.insert(x)` up to $n$ times

### Step 1: Cost of the `List` ADT Operations
- **Array / `std::vector`:** `getItem(i)` is direct index access $O(1)$, so $n$ calls cost **$O(n)$**.
- **Linked List:** `getItem(i)` traverses from `head` to index `i` in $O(i)$ time, so $n$ calls cost $\sum_{i=0}^{n-1} O(i) = \mathbf{O(n^2)}$.

### Step 2: Cost of the `HashTable` ADT Operations (Across $n$ Calls)
Let $m$ = table capacity, $\alpha = n / m$:
1. **Linear Probing:**
   - *Average Case ($\alpha < 0.7$, uniform hash):* $O(1)$ per `search`/`insert` -> **$O(n)$ total**.
   - *Worst Case (all keys collide into one primary cluster):* $i$-th insert probes $O(i)$ slots -> **$O(n^2)$ total**.
2. **Separate Chaining — Linked List:**
   - *Average Case ($\alpha = O(1)$):* $O(1 + \alpha) = O(1)$ per op -> **$O(n)$ total**.
   - *Worst Case (all $n$ keys hash to one bucket):* chain length grows $0, 1, \dots, n - 1$ -> **$O(n^2)$ total**.
3. **Separate Chaining — Unbalanced BST (`hash.cpp`):**
   - *Average Case ($\alpha = O(1)$):* $O(1 + \log \alpha) = O(1)$ per op -> **$O(n)$ total**.
   - *Worst Case (all $n$ keys hash to one bucket AND arrive in sorted order, e.g., `11, 22, 33, ...`):* BST degenerates into a skewed chain of height $n$ -> **$O(n^2)$ total**.
4. **Separate Chaining — Balanced BST (AVL / Red-Black Tree):**
   - *Average Case:* **$O(n)$ total**.
   - *Worst Case (all $n$ keys hash to one bucket):* tree height stays $O(\log n)$, so $n$ operations cost **$O(n \log n)$ total**.

### Step 3: Combined Total Time Complexity (`List` Cost + `HashTable` Cost)

| `List` Impl \ `HashTable` Impl | Linear Probing (Avg / Worst) | LL Chaining (Avg / Worst) | Unbalanced BST (Avg / Worst) | Balanced BST (Avg / Worst) |
| :--- | :---: | :---: | :---: | :---: |
| **Array / Vector (`getItem(i)` = $O(1)$)** | **$O(n)$** / $O(n^2)$ | **$O(n)$** / $O(n^2)$ | **$O(n)$** / $O(n^2)$ | **$O(n)$** / **$O(n \log n)$** |
| **Linked List (`getItem(i)` = $O(i)$)** | $O(n^2)$ / $O(n^2)$ | $O(n^2)$ / $O(n^2)$ | $O(n^2)$ / $O(n^2)$ | $O(n^2)$ / $O(n^2)$ |

*(And if we instead use the **DLL `pop_front`/`push_back` rotation**, Linked List drops to **$O(n)$ average**, while Array becomes $O(n^2)$ because `pop_front()` shifts elements!)*

---

## Implementation (Demonstrates Both Traversal Variants + Assertions)

- **C++ Solution:** [06-complexity-comparison-analysis.cpp](06-complexity-comparison-analysis.cpp)
