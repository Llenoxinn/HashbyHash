# CMSC 123 — Mock Long Exam: Hashing & Hash Tables (100 Points)

- **Suggested Time:** 90 – 120 minutes (closed notes, pen & paper or blank editor)
- **Instructions:** Read **every** constraint carefully. Violating an explicit constraint (e.g., calling a banned helper method, exceeding the time/space bound, or touching private members in Part 2) will incur heavy deductions.
- **Answer Key:** [hashing-long-exam-solutions.md](hashing-long-exam-solutions.md) *(try solving on your own first!)*

---

## 1. (50 points) Implementation

### A. Sorted Chaining Insert Without Duplicate Search (15 points)
`bool HashTable::insert(int x)` — Inserts `x` into a Separate Chaining `HashTable` where each bucket `Node *table[MAX]` is a **singly-linked list** (`struct Node { int data; Node *next; };`) and the class also maintains `int size`.
- Every bucket's linked list must always remain **sorted in strictly ascending order**, and **duplicates must NOT be inserted** (return `false` if `x` is already present, `true` otherwise).
- Handle negative integers safely (`hash(int x)` maps into `[0, MAX - 1]`).
- **Constraints:** You are **NOT allowed to call `search(x)`**. Solution must run in $O(1 + \alpha)$ average time ($O(n)$ worst case) and consume **$O(1)$ extra space** only. Do NOT leak memory if `x` is a duplicate.

---

### B. Direct Destructor (5 points)
`HashTable::~HashTable()` — Implement the destructor for the Separate Chaining `HashTable` above (`Node *table[MAX]`, `int size`).
- **Constraints:** Must run in **$O(n + \text{MAX})$ time** and use **$O(1)$ extra space**. You are **NOT allowed to call `remove()` or any other member function**. Implement it directly here.

---

### C. Two HashTables in One Shared Array (20 points)
Implement a closed-hashing variant `DualHashTable` in which **2 independent HashTables** are kept inside **ONE shared flat array** of capacity `MAX`. Complete the class declaration (**5 points**) below and implement the constructor plus the three core operations:

```cpp
class DualHashTable {
private:
    // add necessary data members to solve the problem
public:
    DualHashTable();
    bool insert(int tableIndex, int data);  // 5 points
    bool search(int tableIndex, int data);  // 5 points
    bool remove(int tableIndex, int data);  // 5 points
};
```

- For all operations, accept a `tableIndex` parameter (`1` for the first HashTable, `2` for the second HashTable).
- Both tables may independently store the **same integer key** without interfering with each other (removing `x` from Table 1 must NOT remove `x` from Table 2).
- **Space sharing:** Do NOT hard-partition the array into two fixed `MAX / 2` halves — as long as `size1 + size2 < MAX`, either table must be able to insert.
- All operations must run in **$O(1)$ average time** and handle collisions & deletions properly.

---

### D. Zero-Allocation Pointer-Transfer Rehash (10 points)
Suppose a dynamic Separate Chaining `HashTable` stores `Node **table`, `int capacity`, and `int size`. Implement **`void HashTable::rehash()`** (called whenever load factor exceeds `0.7`), which doubles the capacity to the smallest prime $\ge 2 \times \text{capacity}$ (assume a helper `int nextPrime(int start)` is already available).
- **Constraints:** You are **NOT allowed to call `insert()`**, and you must **NOT call `new Node` or `delete Node`** — transfer every existing `Node*` directly into the newly allocated bucket array, then free only the old pointer array.

---

## 2. (50 points) Application

Given the operations available below for the `HashTable`, `HashMap`, `Queue`, `Stack`, and `List` ADTs, implement the following functions. You may use one or more of these ADTs (or a combination) in your solutions. **Assume all ADTs have `getSize()` and `isEmpty()` operations, and you may ONLY call the public operations listed below** (do NOT access private fields!).

| `HashTable` | `HashMap` | `Queue` | `Stack` | `List` |
| :--- | :--- | :--- | :--- | :--- |
| `insert(x)` | `put(k, v)` | `enqueue(x)` | `push(x)` | `insert(x, pos)`, `push_front(x)`, `push_back(x)` |
| `remove(x)` | `get(k)` | `dequeue()` | `pop()` | `erase(pos)`, `pop_front()`, `pop_back()` |
| `search(x)` | `containsKey(k)` | `front()` | `top()` | `getItem(pos)` |
| `getSize()`, `isEmpty()` | `remove(k)`, `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` |

---

### A. Keep Only Strictly Unique Elements in Order (15 points)
Write a function `void keepStrictlyUnique(Queue& q)` that modifies `q` so that **every value that appears MORE THAN ONCE in `q` is completely removed** (all occurrences dropped!), while keeping all values that appeared **exactly once** in their **exact original FIFO order**.
- Example:
  - Given `q = [4, 2, 7, 2, 4, 9, 5, 4]` (front -> rear)
  - Modified `q = [7, 9, 5]` (both `4`s and both `2`s are completely removed!)
- **Constraint:** Must run in **$O(n)$ average time** using ONLY public ADT operations from the table above.

---

### B. Count Missing Integers in a Range (10 points)
Write a function `int countMissingInRange(int arr[], int n, int low, int high)` that returns how many integers in the inclusive range `[low, high]` do **NOT** appear anywhere in the unsorted integer array `arr[]` (which may contain duplicates and values outside `[low, high]`).
- Example: `arr = [10, 12, 11, 15, 11, -3]`, `low = 10`, `high = 15` -> missing `{13, 14}` -> returns **`2`**.
- **Constraint:** Must run in **$O(n + (\text{high} - \text{low}))$ average time** using ONLY `HashTable` ADT operations.

---

### C. Subset Check + Full Implementation Complexity Analysis (10 points)
Implement `bool isSubset(List& a, List& b)` — determines whether every element in `a` is present in `b` (preserving both lists unmodified).
- **Written Analysis (5 of 10 points!):** What is the time complexity (**both Average Case AND Worst Case**) of your solution if:
  1. `List` is implemented using an **Array / Vector** vs. a **Linked List**?
  2. `HashTable` is implemented using **(a) Linear Probing**, **(b) Separate Chaining with Linked Lists**, and **(c) Separate Chaining with Unbalanced BSTs (like `hash.cpp`)**?
  **Explain in full.**

---

### D. Capitol Broadcast — First Non-Repeating Tribute Code (15 points)
During the Hunger Games broadcast, Panem transmits a continuous stream of tribute district codes represented by a string `stream` of characters arriving one at a time. To keep track of unrepeated signals, the Capitol wants to know, **immediately after each character arrives**, the **earliest character in the stream so far that has appeared only ONCE** (or `'#'` if all characters seen so far have already repeated).

Create a function `string firstUniqueStream(string stream)` that returns a string of the same length containing the answer after each arriving character.
- Example: `"aabcbd"` -> `"a#bbcc"`.
- **Constraint:** Use ONLY public ADT operations from the table above. Your solution must run in **$O(n)$ average time**.
