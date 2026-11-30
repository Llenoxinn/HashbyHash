# Part 1 — 04. Dynamic Rehashing Without Re-Allocating Nodes

- **Exam Style:** Part 1 — Implementation (Memory-Efficient Pointer-Transfer Rehash!)
- **Twists & Constraints:**
  1. The hash table stores a dynamic bucket array `Node **table` of length `capacity` (initially prime `5`).
  2. Whenever inserting pushes the load factor $\alpha = \text{size} / \text{capacity} > 0.7$, trigger **`rehash()`**.
  3. **`rehash()` must:**
     - Grow `capacity` to the **smallest prime $\ge 2 \times \text{oldCap}$**.
     - **NOT call `insert()`**.
     - **Reuse the existing `Node*` objects directly** (ZERO `new Node` and ZERO `delete Node` calls!) by detaching each node from the old bucket and prepending it onto its new bucket!
     - Free only the old bucket pointer array (`delete[] oldTable`).

---

## How to Approach This on an Exam

### Why `rehash()` Matters
In separate chaining, average lookup is $O(1 + \alpha)$ where $\alpha = n / \text{capacity}$.
If `capacity` stays fixed at `5` while you insert `5,000` keys, every chain grows to length `1,000` and your hash table degrades into slow linked lists!
Rehashing whenever $\alpha > 0.7$ keeps every chain length $\le 0.7$ on average, guaranteeing **amortized $O(1)$** insertion!

### Step-by-Step Pointer Transfer Blueprint (`rehash()`)
1. Save `int oldCap = capacity;` and `Node **oldTable = table;`.
2. Compute `int newCap = nextPrime(oldCap * 2);`.
3. Allocate ONLY the new bucket pointer array:
   ```cpp
   Node **newTable = new Node*[newCap];
   for (int i = 0; i < newCap; i++) newTable[i] = nullptr;
   ```
4. **CRITICAL ORDER:** Update `capacity = newCap;` and `table = newTable;` (or hash explicitly mod `newCap`!) so `hash(curr->data)` computes indices modulo **`newCap`**, NOT `oldCap`!
5. Walk every bucket `i = 0 .. oldCap - 1`:
   ```cpp
   Node *curr = oldTable[i];
   while (curr != nullptr) {
       Node *nextNode = curr->next;    // 1. Save rest of old chain FIRST!
       int newIdx = hash(curr->data);  // 2. Recompute bucket under newCap
       curr->next = newTable[newIdx];  // 3. Prepend existing Node* to new bucket
       newTable[newIdx] = curr;
       curr = nextNode;                // 4. Advance along old chain
   }
   ```
6. Release ONLY the old pointer array: `delete[] oldTable;`!
   *(Notice `size` does NOT change because we moved the exact same `size` nodes!)*

---

## Step-by-Step Dry-Run Trace (`oldCap = 5` -> `newCap = 11`)

Insert `10, 15, 20, 7` into `capacity = 5`:
- After 3 keys (`10, 15, 20`): all hash to bucket `0` (`% 5 == 0`), `size = 3`, $\alpha = 3/5 = 0.6 \le 0.7$.
- Insert `7`: `7 % 5 = 2`, `size = 4`, $\alpha = 4/5 = 0.8 > 0.7$ -> **triggers `rehash()`!**
- `nextPrime(5 * 2 = 10) = 11`.

| Old Bucket (`% 5`) | Node `curr->data` | Old Pointer Address | New Bucket (`% 11`) | New Bucket Chain After Move |
| :---: | :---: | :---: | :---: | :--- |
| `0` | `20` | `0xA1` | `20 % 11 = 9` | `newTable[9]: 20 (0xA1)` |
| `0` | `15` | `0xA2` | `15 % 11 = 4` | `newTable[4]: 15 (0xA2)` |
| `0` | `10` | `0xA3` | `10 % 11 = 10` | `newTable[10]: 10 (0xA3)` |
| `2` | `7` | `0xA4` | `7 % 11 = 7` | `newTable[7]: 7 (0xA4)` |

Look at that:
- All 3 keys that used to collide at bucket `0` (`10, 15, 20`) are now **completely spread out** across buckets `10`, `4`, and `9`!
- Zero `Node` allocations or deallocations occurred — exact same heap addresses `0xA1..0xA4`!

---

## Common Exam Traps That Lose Points

1. **Forgetting to save `Node *nextNode = curr->next` before rewriting `curr->next = newTable[newIdx]`:**
   - Overwriting `curr->next` immediately loses the entire remainder of the old chain (memory leak + missing keys)!
2. **Hashing with `oldCap` instead of `newCap`:**
   - If you call `hash(curr->data)` *before* updating `capacity = newCap`, every node stays crammed into indices `0 .. oldCap - 1` and future `search()` calls (which hash mod `newCap`) fail to find them!
3. **Accidentally doubling `size` during `rehash()`:**
   - If someone naively called `insert()`, or incremented `size++` while moving nodes, `size` would double! `rehash()` leaves `size` untouched.
4. **Calling `delete oldTable` instead of `delete[] oldTable`:**
   - `oldTable` was allocated with `new Node*[oldCap]`, so it MUST be freed with `delete[] oldTable`.
5. **Floating-point precision check for load factor:**
   - Writing `size * 10 > capacity * 7` is exact integer arithmetic for `size / capacity > 0.7` (no floating-point rounding bugs!).

---

## Complexity Analysis

- **Single `rehash()` call:** $O(n + \text{oldCap} + \text{newCap}) = O(n + \text{newCap})$ time; $O(1)$ extra node allocations.
- **Amortized `insert(x)`:** Because `capacity` at least **doubles** every rehash, the total rehashing work across $n$ insertions forms a geometric series ($n + n/2 + n/4 + \dots < 2n$), giving **$O(1)$ amortized time per insertion**!

---

## Implementation

- **C++ Solution:** [04-dynamic-rehash-table.cpp](04-dynamic-rehash-table.cpp)
