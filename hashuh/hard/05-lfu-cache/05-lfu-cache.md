# 05. LFU Cache (LeetCode #460)

- **Difficulty:** Hard (Multi-Layer Design Abstraction)
- **Pattern:** HashMap + Per-Frequency Doubly Linked Lists (`key -> nodeIdx` + `freq -> DLL` + `minFreq`)
- **Reference:** [LeetCode 460 — LFU Cache](https://leetcode.com/problems/lfu-cache/)

---

## Problem Statement

Design a **Least Frequently Used (LFU) Cache** with a fixed `capacity` supporting two **$O(1)$ average-time** operations:
- `get(key)`: Return the value of `key` if present (and increment its **use frequency** by `1`, marking it most recently used among keys with that new frequency); otherwise return `-1`.
- `put(key, value)`:
  - If `key` exists, update its value and increment its use frequency by `1`.
  - If `key` is new and the cache is full (`count == capacity`), **evict the Least Frequently Used key**. If multiple keys tie for the lowest frequency, **evict the Least Recently Used (LRU) among those tied keys**!
  - Insert `(key, value)` with initial frequency `1`.

### Example (`capacity = 2`)
```text
put(1, 1)  -> {1:(val=1, freq=1)}
put(2, 2)  -> {2:(2, f=1), 1:(1, f=1)}
get(1)     -> returns 1; freq(1) becomes 2!
put(3, 3)  -> full! minFreq=1 -> evicts key 2! cache: {1:(1, f=2), 3:(3, f=1)}
get(2)     -> returns -1
get(3)     -> returns 3; freq(3) becomes 2! (key 3 is now MORE recent than key 1 at freq=2)
put(4, 4)  -> full! minFreq=2, tie between {3, 1} -> evicts LRU key 1!
get(1)     -> returns -1
get(3)     -> returns 3
get(4)     -> returns 4
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger — "LRU Cache + Frequency Tiering in $O(1)$"
Start from what you already mastered in **01. LRU Cache (LC #146)**:
- In **LRU Cache**, one HashMap (`key -> node`) points into **one** Doubly Linked List ordered by recency.
- In **LFU Cache**, eviction has **TWO priorities**:
  1. Primary key: **lowest `freq`** (`minFreq`).
  2. Tie-breaker: **least recently used** inside that `minFreq` group!

### Step 2: Why a Heap Won't Cut It — And the Per-Frequency DLL Breakthrough
- A min-heap keyed by `(freq, timestamp)` gives $O(\log n)$ `get` and `put` — too slow for the $O(1)$ requirement!
- **Key Observation:** Every `get` or `put` on an existing key changes its frequency by **exactly `+1`** (`f -> f + 1`), and every newly inserted key starts at **`freq = 1`**!
- Therefore, replace the single DLL with **one mini LRU Doubly Linked List per frequency bucket `f`**:
  - `freqHead[f]` = **Most Recently Used** node with frequency `f`.
  - `freqTail[f]` = **Least Recently Used** node with frequency `f` -> **instant $O(1)$ eviction victim when `f == minFreq`!**
  - Track a single integer **`minFreq`**:
    - Whenever a new key is inserted -> its frequency is `1`, so **`minFreq = 1`**.
    - Whenever a node at `oldF` is promoted to `oldF + 1` -> if `oldF == minFreq` AND bucket `oldF` just became **empty** (`freqSize[oldF] == 0`), then **`minFreq` becomes `oldF + 1`**!
    - You NEVER need to search for the next minimum frequency!

### Step 3: Visualize the Architecture
```text
keyMap (HashMap):   key 1 -> nodeIdx 0,   key 3 -> nodeIdx 1

Frequency Buckets (each is a mini LRU Doubly Linked List):
  freq = 1:  HEAD [ empty ] TAIL
  freq = 2:  HEAD [ node 1 (key=3) ] <-> [ node 0 (key=1) ] TAIL  <-- minFreq = 2
                                                 ^
                                                 |
                                    Eviction victim (LRU at minFreq)!
```

### Step 4: Algorithm Blueprint
- **Helper `touch(idx)`** (promote an existing node from `oldF` to `oldF + 1`):
  1. `oldF = freqs[idx]`.
  2. `unlinkFromFreq(idx, oldF)`.
  3. If `oldF == minFreq && freqSize[oldF] == 0`, set `minFreq = oldF + 1`.
  4. `freqs[idx] = oldF + 1`; `pushFrontFreq(idx, oldF + 1)`.
- **`get(key)`**:
  1. If `capacity == 0`, return `-1`.
  2. `idx = mapGet(key)`. If `idx == -1`, return `-1`.
  3. Call `touch(idx)` and return `vals[idx]`.
- **`put(key, value)`**:
  1. If `capacity == 0`, return.
  2. `idx = mapGet(key)`. If `idx != -1`:
     - Update `vals[idx] = value`, call `touch(idx)`, return.
  3. If `count == capacity`:
     - Evict `victim = freqTail[minFreq]`.
     - `unlinkFromFreq(victim, minFreq)` and `mapErase(keys[victim])`.
     - **Recycle `victim`:** overwrite `keys[victim] = key`, `vals[victim] = value`, `freqs[victim] = 1`.
     - `pushFrontFreq(victim, 1)`, `mapPut(key, victim)`, **`minFreq = 1`**, return.
  4. Else allocate `newIdx`, set `(key, value, freq=1)`, `pushFrontFreq(newIdx, 1)`, `mapPut(key, newIdx)`, `minFreq = 1`, `count++`.

---

## Step-by-Step Dry-Run Trace (`capacity = 2`)

| Step | Op | `minFreq` Before | Action | Freq Buckets After (`MRU -> LRU`) | `minFreq` After | Output |
| :---: | :--- | :---: | :--- | :--- | :---: | :---: |
| 1 | `put(1, 1)` | `0` | Insert `k=1` at `f=1` | `f1: [1]` | `1` | — |
| 2 | `put(2, 2)` | `1` | Insert `k=2` at front of `f=1` | `f1: [2, 1]` | `1` | — |
| 3 | `get(1)` | `1` | Promote `k=1` (`f1 -> f2`); `f1` still has `[2]` | `f1: [2]`, `f2: [1]` | `1` | **`1`** |
| 4 | `put(3, 3)` | `1` | Full! Evict tail of `f1` (`k=2`), insert `k=3` at `f1` | `f1: [3]`, `f2: [1]` | `1` | — |
| 5 | `get(2)` | `1` | Not in map | unchanged | `1` | **`-1`** |
| 6 | `get(3)` | `1` | Promote `k=3` (`f1 -> f2`); **`f1` now empty -> `minFreq++`!** | `f1: []`, `f2: [3, 1]` | **`2`** | **`3`** |
| 7 | `put(4, 4)` | `2` | Full! Evict tail of `f2` (**LRU `k=1`**), insert `k=4` at `f1` | `f1: [4]`, `f2: [3]` | **`1`** | — |
| 8 | `get(1)` | `1` | Evicted! | unchanged | `1` | **`-1`** |
| 9 | `get(3)` | `1` | Promote `k=3` (`f2 -> f3`) | `f1: [4]`, `f3: [3]` | `1` | **`3`** |
| 10 | `get(4)` | `1` | Promote `k=4` (`f1 -> f2`); `f1` empty -> `minFreq=2` | `f2: [4]`, `f3: [3]` | `2` | **`4`** |

---

## Edge Cases & Common Pitfalls

1. **`capacity == 0`:**
   - LeetCode #460 explicitly tests `LFUCache(0)`! Without `if (capacity == 0) return;` at the top of `put()`, eviction will try to access `freqTail[0] = -1` and crash!
2. **Updating `minFreq` on `put` of an EXISTING key:**
   - Updating an existing key calls `touch(idx)` (promoting it from `oldF` to `oldF + 1`), NOT resetting `minFreq = 1`! Only inserting a **brand-new** key resets `minFreq = 1`.
3. **Forgetting to check `oldF == minFreq` before incrementing `minFreq`:**
   - Suppose `f1 = [4]` (`minFreq = 1`) and `f2 = [3]`. Calling `get(3)` empties `f2`, but `minFreq` MUST stay `1` because `oldF (2) != minFreq (1)`!
4. **Evicting BEFORE setting `minFreq = 1`:**
   - When full, ALWAYS read `victim = freqTail[minFreq]` **first** (using the old `minFreq`, e.g., `2`), unlink & erase `victim`, and ONLY THEN insert the new key into `f = 1` and set `minFreq = 1`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`05-lfu-cache.cpp`) | Pure Raw-Array C++ (`05-lfu-cache-array.cpp`) |
| :--- | :--- | :--- |
| **Node Storage** | Dynamic `vector<int>` parallel arrays (`keys`, `vals`, `freqs`, `prevIdx`, `nextIdx`) | Fixed `int[MAX_NODES]` parallel arrays + `nextAlloc` cursor |
| **Frequency DLLs** | Dynamic `vector<int>` (`freqHead`, `freqTail`, `freqSize`) grown on demand | Fixed `int[MAX_FREQ]` (`freqHead`, `freqTail`, `freqSize`) |
| **Key -> Node Map** | Separate Chaining (`vector<vector<KeySlot>>`, `bucketCap = 769`) | Linear Probing (`mapKeys`, `mapNode`, `mapState` with `DELETED` tombstones) |

---

## Time & Space Complexity

- **Time Complexity:** Average $O(1)$ for both `get(key)` and `put(key, value)` (one HashMap lookup/update + $O(1)$ DLL unlink/push + $O(1)$ `minFreq` update).
- **Space Complexity:** $O(\text{capacity})$ for active nodes and HashMap entries (plus $O(\text{maxFreq})$ bucket headers).

---

## Implementations

- **Standard C++:** [05-lfu-cache.cpp](05-lfu-cache.cpp)
- **Pure Raw-Array C++:** [05-lfu-cache-array.cpp](05-lfu-cache-array.cpp)
