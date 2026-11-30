# Part 1 — 01. Sorted Chaining HashTable (No Duplicates + Direct Destructor)

- **Exam Style:** Part 1 — Implementation (modeled directly on CMSC 123 Exam 1A & 1B!)
- **Twists & Constraints:**
  1. Each bucket `table[i]` is a **singly-linked list kept in strictly ascending (sorted) order**.
  2. **`bool insert(int x)`**: Inserts `x` into its bucket's sorted position and **rejects duplicates** (`return false`). **NOT allowed to call `search(x)`** (must do duplicate detection + sorted insertion in a **single pass** with $O(1)$ extra space!).
  3. **`bool search(int x)`**: Must **early-exit** as soon as `curr->data > x` (exploiting sorted bucket order!).
  4. **`~HashTable()`**: Must free every node in every bucket in $O(n + m)$ time and $O(1)$ space — **NOT allowed to call `remove()` or any other member function!**

---

## How to Approach This on an Exam

### Twist 1: Single-Pass Sorted Insert Without Calling `search()`
Why does the professor ban calling `search(x)` before inserting? Because scanning the bucket twice wastes traversals, AND they want to see that you can handle all 4 pointer cases in ONE traversal using a **`prev` / `curr` pointer pair**!

Walk through bucket `idx = hash(x)`:
1. Start with `Node *prev = nullptr; Node *curr = table[idx];`.
2. Advance while `curr != nullptr && curr->data < x`:
   ```cpp
   prev = curr;
   curr = curr->next;
   ```
3. **Stop condition check — 3 outcomes!**
   - **Duplicate found (`curr != nullptr && curr->data == x`):** Immediately `return false;` (allocate ZERO memory!).
   - **Insert at bucket head (`prev == nullptr`):** Happens when the bucket is empty OR `x < table[idx]->data`!
     ```cpp
     newNode->next = table[idx];
     table[idx] = newNode;
     ```
   - **Insert in the middle or at tail (`prev != nullptr`):** `prev->data < x`, and either `curr == nullptr` (tail) or `x < curr->data` (middle)!
     ```cpp
     newNode->next = curr;
     prev->next = newNode;
     ```
4. Increment `size++` and `return true;`.

### Twist 2: Early-Exit `search(int x)`
In an *unsorted* chain, a failed search must walk to `nullptr`.
In a **sorted** chain, the moment `curr->data > x`, every remaining node is strictly larger than `x` -> **stop early and return `false`!**
- Average unsuccessful search cost drops by **half**!

### Twist 3: Direct Destructor `~HashTable()` (No Calling `remove()`!)
Just like Exam 1B (`list::~list()` without calling `pop_front()`):
- Loop over every bucket `i = 0 .. MAX - 1`.
- Walk `Node *curr = table[i]`, saving `Node *nextNode = curr->next;` **BEFORE** `delete curr;`!
- Set `table[i] = nullptr;` and `size = 0;`.
- Uses only 2 local pointers (`curr`, `nextNode`) -> **$O(1)$ extra space**, **$O(n + m)$ time**!

---

## Step-by-Step Trace (`MAX = 11`, Bucket 3)

Keys hashing to bucket `3`: `36` (`36%11=3`), `14` (`14%11=3`), `25` (`25%11=3`), `14` (dup!), `3` (`3%11=3`)

| Op | `idx` | `prev` / `curr` Stop Point | Case Hit | Bucket `[3]` After | `size` | Return |
| :--- | :-: | :--- | :--- | :--- | :-: | :-: |
| `insert(36)` | 3 | `prev=null, curr=null` | Empty head | `36 -> null` | 1 | `true` |
| `insert(14)` | 3 | `prev=null, curr=36` | Insert at head (`14 < 36`) | `14 -> 36 -> null` | 2 | `true` |
| `insert(25)` | 3 | `prev=14, curr=36` | Middle (`14 < 25 < 36`) | `14 -> 25 -> 36 -> null` | 3 | `true` |
| `insert(14)` | 3 | `prev=null, curr=14` | **Duplicate (`curr->data == 14`)** | `14 -> 25 -> 36 -> null` | 3 | `false` |
| `insert(3)` | 3 | `prev=null, curr=14` | New head (`3 < 14`) | `3 -> 14 -> 25 -> 36 -> null` | 4 | `true` |
| `search(20)` | 3 | Visits `3`, `14`, stops at `25 > 20` | **Early exit!** (never visits `36`) | unchanged | 4 | `false` |

---

## Common Exam Traps That Lose Points

1. **Allocating `new Node(x)` BEFORE checking for duplicates:**
   - If `x` is a duplicate and you return `false`, you just created a **memory leak**! Always check `if (curr != nullptr && curr->data == x) return false;` BEFORE calling `new Node(x)`.
2. **Reading `curr->next` AFTER `delete curr` in `~HashTable()`:**
   - Classic use-after-free bug! Always store `Node *nextNode = curr->next;` first, then `delete curr; curr = nextNode;`.
3. **Forgetting negative-safe modulo `((x % MAX) + MAX) % MAX`:**
   - If the professor's test inserts `-8`, raw `-8 % 11 == -8` segfaults `table[-8]`!
4. **Calling `remove()` inside `~HashTable()` when explicitly forbidden:**
   - Instant zero on that item even if it compiles — always read the constraint line twice!

---

## Complexity Analysis

- **`insert(x)` / `search(x)` / `remove(x)`:**
  - Average: $O(1 + \alpha)$ where $\alpha = n / \text{MAX}$.
  - Worst Case: $O(n)$ when all $n$ keys hash to the same bucket.
  - Extra Space: $O(1)$ (iterative, fixed local pointers).
- **`~HashTable()`:** $O(n + \text{MAX})$ time, $O(1)$ extra space.

---

## Implementation

- **C++ Solution:** [01-sorted-chaining-hashtable.cpp](01-sorted-chaining-hashtable.cpp)
