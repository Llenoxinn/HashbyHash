# 01. LRU Cache (LeetCode #146)

- **Difficulty:** Hard (Design Abstraction)
- **Pattern:** HashMap + Doubly Linked List (`key -> nodeIndex`)
- **Reference:** [LeetCode 146 — LRU Cache](https://leetcode.com/problems/lru-cache/)

---

## Problem Statement

Design a **Least Recently Used (LRU) Cache** with a fixed positive `capacity` supporting two $O(1)$ operations:
- `get(key)`: Return the value of `key` if present (and mark it as **most recently used**), otherwise return `-1`.
- `put(key, value)`: Update the value if `key` already exists (and mark it as **most recently used**); otherwise insert `(key, value)`. If the cache is already at `capacity`, **evict the least recently used key** before inserting.

### Example (`capacity = 2`)
```text
put(1, 1)  -> cache: [1:1]
put(2, 2)  -> cache: [2:2, 1:1]         (left = most recent, right = least recent)
get(1)     -> returns 1; cache: [1:1, 2:2]
put(3, 3)  -> evicts key 2! cache: [3:3, 1:1]
get(2)     -> returns -1
put(4, 4)  -> evicts key 1! cache: [4:4, 3:3]
get(1)     -> returns -1
get(3)     -> returns 3
get(4)     -> returns 4
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger — "O(1) Lookup + O(1) Ordering & Eviction"
Break down the required operations just like a systems architect:

| Requirement | HashMap alone | Doubly Linked List alone | **HashMap + Doubly Linked List** |
| :--- | :---: | :---: | :---: |
| Look up `key` | **$O(1)$** | $O(n)$ | **$O(1)$** |
| Move any accessed node to the front (MRU) | $O(n)$ | **$O(1)$** *(if you have its location!)* | **$O(1)$** |
| Evict the least recent node (LRU) | $O(n)$ | **$O(1)$** (`tail->prev`) | **$O(1)$** |

**Aha moment!**
- Keep all cache entries in a **Doubly Linked List** ordered from **Most Recently Used** (right after dummy `head`) to **Least Recently Used** (right before dummy `tail`).
- Keep a **HashMap (`key -> nodeIndex`)** so you can jump straight to any node in $O(1)$ without scanning the list!

### Step 2: Why Dummy `head` and `tail` + Index-Based Nodes Are So Clean
1. **Dummy `head` (index `0`) and Dummy `tail` (index `1`):**
   - Initially `nextIdx[head] = tail` and `prevIdx[tail] = head`.
   - Because every real node ALWAYS sits strictly between two valid nodes, `unlink(idx)` and `insertFront(idx)` have **zero null-pointer `if` checks**!
     ```cpp
     void unlink(int idx) {
         int p = prevIdx[idx];
         int n = nextIdx[idx];
         nextIdx[p] = n;
         prevIdx[n] = p;
     }
     void insertFront(int idx) {
         int first = nextIdx[head];
         nextIdx[idx] = first;
         prevIdx[idx] = head;
         prevIdx[first] = idx;
         nextIdx[head] = idx;
     }
     ```
2. **Parallel Arrays (`keys[]`, `vals[]`, `prevIdx[]`, `nextIdx[]`) instead of `Node*`:**
   - Avoids raw pointer bugs, manual `new`/`delete` leaks, and works identically in both `std::vector` and pure raw-array C++!
3. **Why each DLL node MUST store BOTH `key` and `val`:**
   - When evicting `lru = prevIdx[tail]`, we have to remove that evicted key from the HashMap (`mapErase(keys[lru])`). If the node didn't remember its own `keys[lru]`, we wouldn't know which key to delete from the HashMap!

### Step 3: Node Recycling Trick on Eviction
When `count == capacity` during `put(key, value)`:
- Grab `lru = prevIdx[tail]`.
- `unlink(lru)` and `mapErase(keys[lru])`.
- **Reuse the exact same node index `lru`** by overwriting `keys[lru] = key` and `vals[lru] = value`, then `insertFront(lru)` and `mapPut(key, lru)`!
- You never leak node slots even after millions of evictions!

### Step 4: Algorithm Blueprint
- **`get(key)`**:
  1. `idx = mapGet(key)`. If `idx == -1`, return `-1`.
  2. `unlink(idx)` -> `insertFront(idx)` (promote to MRU).
  3. Return `vals[idx]`.
- **`put(key, value)`**:
  1. `idx = mapGet(key)`.
  2. If `idx != -1`: update `vals[idx] = value`, `unlink(idx)`, `insertFront(idx)`, return.
  3. If `count == capacity`:
     - `lru = prevIdx[tail]`, `unlink(lru)`, `mapErase(keys[lru])`.
     - Reuse slot `lru` for `(key, value)`, `insertFront(lru)`, `mapPut(key, lru)`, return.
  4. Otherwise allocate a new node `newIdx`, store `(key, value)`, `insertFront(newIdx)`, `mapPut(key, newIdx)`, `count++`.

---

## Step-by-Step Dry-Run Trace (`capacity = 2`)

List direction: `HEAD <-> [Most Recent] <-> ... <-> [Least Recent] <-> TAIL`

| Step | Operation | Map Lookup | List Order After Step | HashMap (`key -> nodeIdx`) | Output |
| :---: | :--- | :---: | :--- | :--- | :---: |
| 1 | `put(1, 1)` | Miss (`count=0<2`) | `HEAD <-> (n2: 1=1) <-> TAIL` | `{1: n2}` | — |
| 2 | `put(2, 2)` | Miss (`count=1<2`) | `HEAD <-> (n3: 2=2) <-> (n2: 1=1) <-> TAIL` | `{1: n2, 2: n3}` | — |
| 3 | `get(1)` | Hit (`n2`) | `HEAD <-> (n2: 1=1) <-> (n3: 2=2) <-> TAIL` | `{1: n2, 2: n3}` | **`1`** |
| 4 | `put(3, 3)` | Miss (`count=2==cap`) | Evict `lru = n3 (key 2)`, reuse `n3`: `HEAD <-> (n3: 3=3) <-> (n2: 1=1) <-> TAIL` | `{1: n2, 3: n3}` | — |
| 5 | `get(2)` | Miss (`-1`) | unchanged | `{1: n2, 3: n3}` | **`-1`** |
| 6 | `put(4, 4)` | Miss (`count=2==cap`) | Evict `lru = n2 (key 1)`, reuse `n2`: `HEAD <-> (n2: 4=4) <-> (n3: 3=3) <-> TAIL` | `{3: n3, 4: n2}` | — |
| 7 | `get(3)` | Hit (`n3`) | `HEAD <-> (n3: 3=3) <-> (n2: 4=4) <-> TAIL` | `{3: n3, 4: n2}` | **`3`** |

---

## Edge Cases & Common Pitfalls

1. **Forgetting to promote on `put` of an EXISTING key:**
   - Calling `put(1, 99)` when key `1` already exists MUST both update `vals[idx]` **and** move `idx` to the front (MRU), and must **not** increment `count` or trigger eviction!
2. **Forgetting to erase the evicted key from the HashMap:**
   - If you unlink `lru` from the list without calling `mapErase(keys[lru])`, future `get(oldKey)` calls will return the newly overwritten value of another key!
3. **`capacity == 1`:**
   - Works cleanly because dummy `head` and `tail` surround the single node, so `lru = prevIdx[tail]` is always valid and `unlink` + `insertFront` never sees null pointers.
4. **Singly linked list won't work:**
   - Moving an arbitrary middle node `idx` to the front in $O(1)$ requires updating `prevIdx[idx]`'s `next` pointer — impossible in $O(1)$ without a **doubly** linked list!

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`01-lru-cache.cpp`) | Pure Raw-Array C++ (`01-lru-cache-array.cpp`) |
| :--- | :--- | :--- |
| **Node Pool** | Dynamic `vector<int>` arrays (`keys`, `vals`, `prevIdx`, `nextIdx`) | Fixed `int[MAX]` parallel arrays + `nextAlloc` cursor |
| **Key -> Node Map** | Separate Chaining (`vector<vector<MapSlot>>`, `bucketCap = 769`) | Linear Probing (`mapKeys`, `mapNode`, `mapState` with `DELETED` tombstones) |
| **Memory Recycling** | Reuses evicted `lru` index on full capacity | Same — reuses evicted `lru` index so `nextAlloc` never exceeds `capacity + 2` |

---

## Time & Space Complexity

- **Time Complexity:** Average $O(1)$ for both `get(key)` and `put(key, value)` (one HashMap lookup/update + fixed 4-pointer list relinking).
- **Space Complexity:** $O(\text{capacity})$ for the active DLL nodes plus HashMap entries.

---

## Implementations

- **Standard C++:** [01-lru-cache.cpp](01-lru-cache.cpp)
- **Pure Raw-Array C++:** [01-lru-cache-array.cpp](01-lru-cache-array.cpp)
