# 15. Time Based Key-Value Store (LeetCode #981)

- **Difficulty:** Medium (Design Abstraction)
- **Pattern:** HashMap (`key -> sorted (timestamp, val) timeline`) + Binary Search
- **Reference:** [LeetCode 981 — Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/)

---

## Problem Statement

Design a time-based key-value data structure `TimeMap` that stores multiple values for the same key at different timestamps and retrieves the key's value at a given timestamp:
- `set(key, value, timestamp)`: Stores `key` with `value` at `timestamp` (timestamps for `set` are strictly increasing).
- `get(key, timestamp)`: Returns the value with the largest `timestamp_prev <= timestamp`, or `""` if none exists.

### Example
```text
set("foo", "bar", 1)
get("foo", 1)  -> "bar"
get("foo", 3)  -> "bar"   (largest timestamp <= 3 is 1)
set("foo", "bar2", 4)
get("foo", 4)  -> "bar2"
get("foo", 5)  -> "bar2"
get("foo", 0)  -> ""      (no timestamp <= 0)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a design problem asks to **query the latest version at or before `timestamp` per `key`**:
- First route by `key` in **$O(1)$** using a **HashMap** (`key -> timeline`).
- Since `set` calls arrive with **strictly increasing timestamps**, each key's timeline array is **automatically sorted** without needing a balanced BST!
- On `get(key, timestamp)`, run **upper-bound Binary Search** on that key's timeline to find the rightmost entry with `t <= timestamp` in **$O(\log m)$**!

### Step 2: HashMap + Linear Scan vs. Fastest Binary Search
| Approach | `set` | `get` | Notes |
| :--- | :---: | :---: | :--- |
| **HashMap + Reverse Linear Scan** | $O(1)$ | $O(m)$ | Slow when a single key has $10^5$ updates |
| **Fastest (`HashMap + Binary Search`)** | **$O(1)$** | **$O(\log m)$** | Appends in $O(1)$ amortized, binary-searches sorted timestamps, plus early check `if (t >= back.ts) return back.val`! |

### Step 3: Fast-Path Optimization
In real workloads (and LeetCode tests), many `get` queries ask for `timestamp >= latestTimestamp` or `timestamp < earliestTimestamp`:
- If `timestamp < timeline[0].ts`: return `""` immediately in $O(1)$!
- If `timestamp >= timeline.back().ts`: return `timeline.back().val` immediately in $O(1)$!
- Otherwise binary search `[0 .. size - 1]`.

---

## Step-by-Step Dry-Run Trace

1. `set("foo", "bar", 1)` -> `map["foo"] = [(1, "bar")]`
2. `set("foo", "bar2", 4)` -> `map["foo"] = [(1, "bar"), (4, "bar2")]`
3. `set("foo", "bar3", 10)` -> `map["foo"] = [(1, "bar"), (4, "bar2"), (10, "bar3")]`
4. `get("foo", 6)`:
   - `lo = 0, hi = 2`, `mid = 1` (`ts = 4 <= 6`) -> `ans = 1 ("bar2")`, `lo = 2`
   - `lo = 2, hi = 2`, `mid = 2` (`ts = 10 > 6`) -> `hi = 1`
   - Loop ends -> returns **`"bar2"`**!

---

## Edge Cases & Common Pitfalls

1. **Key does not exist yet (`get("unknown", 5)`):** Must return `""`.
2. **Query timestamp smaller than ALL recorded timestamps (`get("foo", 0)`):** Must return `""`.
3. **Hashing strings safely:** Polynomial rolling hash `h = (h * 131 + ch) % cap`, plus exact key comparison (`entry.key == key`) inside buckets.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`15-time-based-key-value-store.cpp`) | Pure Raw-Array C++ (`15-time-based-key-value-store-array.cpp`) |
| :--- | :--- | :--- |
| **HashMap** | Separate-chaining `buckets` (`key -> vector<TimeVal>`) | Linear-probing key table (`MAX_KEYS = 257`) + flat `TimeVal` arrays per slot |
| **Lookup** | Binary search + $O(1)$ boundary fast-path | Binary search + $O(1)$ boundary fast-path on raw arrays |

---

## Time & Space Complexity

- **`set`:** $O(|key|)$ average time ($O(1)$ hash + append).
- **`get`:** $O(|key| + \log m)$ average time, where $m$ is the number of entries for `key` ($O(|key|)$ on boundary fast-paths).
- **Space:** $O(N)$ across all stored `(key, value, timestamp)` entries.

---

## Implementations

- **Standard C++:** [15-time-based-key-value-store.cpp](15-time-based-key-value-store.cpp)
- **Pure Raw-Array C++:** [15-time-based-key-value-store-array.cpp](15-time-based-key-value-store-array.cpp)
