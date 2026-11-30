# Part 1 — 02. Linear Probing: Tombstone Deletion vs. Backward-Shift Deletion

- **Exam Style:** Part 1 — Implementation (Closed Hashing Deletion Twists!)
- **Twists & Constraints:**
  1. **Variant A (Tombstone Probing):** Maintain `EMPTY`, `OCCUPIED`, `DELETED` states. On `insert(x)`, **reuse the first `DELETED` slot** encountered ONLY AFTER confirming `x` is not a duplicate further down the probe chain.
  2. **Variant B (Professor Twist — NO Tombstones Allowed!):** Implement `remove(int x)` in a Linear Probing table that ONLY has `bool occupied[MAX]` (no `DELETED` state!). You must preserve the reachability of every remaining key — including keys that **wrapped around** from index `MAX - 1` back to `0`!

---

## How to Approach This on an Exam

### Why Simple Deletion Breaks Linear Probing
Suppose `MAX = 11`, and we insert `10`, `21`, `32` (all hash to slot `10`):
- Slot `10`: `10` (home `10`)
- Slot `0`: `21` (home `10`, wrapped around!)
- Slot `1`: `32` (home `10`, wrapped around!)

If `remove(10)` merely sets `occupied[10] = false`, then `search(21)` starts at slot `10`, immediately sees an empty slot, and **wrongly returns `false`**!

### Solution A: Tombstones (`DELETED`)
Mark slot `10` as `DELETED`:
- `search` skips `DELETED`, stops only at `EMPTY`.
- `insert` remembers `firstDeleted`, scans to `EMPTY` (or duplicate), then inserts at `firstDeleted` if one was seen.
- **Downside:** Heavy delete/insert workloads clog the array with `DELETED` tombstones, slowing failed searches to $O(\text{MAX})$ until you rehash!

### Solution B: Backward-Shift Deletion (No Tombstones!)
Instead of leaving a tombstone at the deleted slot `hole`, **pull a displaced key backward** into `hole` to repair the cluster!
Walk `curr = (hole + 1) % MAX` forward through the contiguous occupied cluster until you hit an empty slot:
- For `keys[curr]`, compute its true home `home = hash(keys[curr])`.
- **The Exam-Proof Cyclic Distance Rule:**
  Define circular forward distance from `a` to `b`:
  ```cpp
  int dist(int a, int b) {
      return (b - a + MAX) % MAX;
  }
  ```
  Ask one question: **Is `hole` strictly closer to `home` than `curr` is?**
  ```cpp
  if (dist(home, hole) < dist(home, curr)) {
      keys[hole] = keys[curr]; // pull keys[curr] closer to its home!
      hole = curr;             // the empty hole has now shifted to curr!
  }
  ```
- Why does this ONE condition handle **both normal AND wrap-around cases** automatically?
  - If `keys[curr]` belongs at `home`, its valid probe path is `home -> ... -> curr`.
  - `hole` lies on that probe path **if and only if** moving from `home` reaches `hole` *before* reaching `curr` (`dist(home, hole) < dist(home, curr)`)!
  - If `keys[curr]` has `home == curr` (already sitting at its own home), `dist(curr, curr) == 0`, which is NEVER greater than `dist(curr, hole)` -> so we **never** pull an element away from its home!
- When `curr` finally hits an empty slot (`!occupied[curr]`), simply mark `occupied[hole] = false`!

---

## Step-by-Step Dry-Run Trace (Backward-Shift With Wrap-Around, `MAX = 11`)

Table before `remove(10)`:
- Slot `10`: `10` (home `10`)
- Slot `0`: `0` (home `0` — already home!)
- Slot `1`: `21` (home `10`, displaced past slot `0`!)
- Slot `2`: `11` (home `0`, displaced past slot `1`!)
- Slot `3`: `EMPTY`

Now call **`remove(10)`**:
1. Found `10` at slot `10` -> set `hole = 10`.
2. Scan forward with `curr = (hole + 1) % 11`:

| Step | `hole` | `curr` | `keys[curr]` | `home` | `dist(home, hole)` | `dist(home, curr)` | Pull into `hole`? | Slots `[10, 0, 1, 2]` After |
| :-: | :-: | :-: | :-: | :-: | :-: | :-: | :---: | :--- |
| 1 | `10` | `0` | `0` | `0` | `10` | `0` | No (`10 < 0` false — `0` is home!) | `[HOLE, 0, 21, 11]` |
| 2 | `10` | `1` | `21` | `10` | `0` | `2` | **YES (`0 < 2`)!** Move `21` -> `10`, `hole = 1` | `[21, 0, HOLE, 11]` |
| 3 | `1` | `2` | `11` | `0` | `1` | `2` | **YES (`1 < 2`)!** Move `11` -> `1`, `hole = 2` | `[21, 0, 11, HOLE]` |
| 4 | `2` | `3` | `EMPTY` | — | — | — | Stop! Set `occupied[2] = false` | `[21, 0, 11, EMPTY]` |

Verify every remaining key after `remove(10)`:
- `search(21)`: home `10` -> found immediately at `10`!
- `search(0)`: home `0` -> found immediately at `0`!
- `search(11)`: home `0` (`0`) -> probes `1` (`11`) -> found!
- Zero tombstones left behind!

---

## Common Exam Traps That Lose Points

1. **Moving EVERY element in the cluster back by 1 slot:**
   - *Trap:* Shifting `keys[0] = 0` into slot `10` would place key `0` (home `0`) BEFORE its home slot, making `search(0)` fail completely! You MUST only shift keys whose `home` precedes `hole` cyclically.
2. **Writing non-wrapping inequalities (`home <= hole && hole < curr`):**
   - Breaks the moment a cluster wraps past `MAX - 1` back to `0`! Using `dist(home, hole) < dist(home, curr)` with `(b - a + MAX) % MAX` never gets wrap-around wrong.
3. **Forgetting to stop when the table is 100% full:**
   - Always cap probe loops to `step < MAX` so a full table never infinite-loops.

---

## Complexity Analysis

| Operation | Tombstone Probing (Avg / Worst) | Backward-Shift Probing (Avg / Worst) |
| :--- | :---: | :---: |
| `insert(x)` | $O(1)$ / $O(n)$ | $O(1)$ / $O(n)$ |
| `search(x)` | $O(1)$ / $O(\text{MAX})$ *(tombstones lengthen failed searches!)* | $O(1)$ / $O(n)$ *(no tombstone pollution!)* |
| `remove(x)` | $O(1)$ / $O(n)$ | $O(1)$ / $O(n)$ *(scans only the rest of the local cluster)* |
| Extra Space | $O(1)$ per operation | $O(1)$ per operation |

---

## Implementation

- **C++ Solution (Both Variants + Stress Assertions):** [02-linear-probing-tombstone-vs-shift.cpp](02-linear-probing-tombstone-vs-shift.cpp)
