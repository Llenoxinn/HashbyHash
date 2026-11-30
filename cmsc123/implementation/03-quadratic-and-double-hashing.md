# Part 1 — 03. Quadratic Probing & Double Hashing

- **Exam Style:** Part 1 — Implementation + Theory / Tracing (Fixing Clustering in Closed Hashing!)
- **Twists & Constraints:**
  1. **Quadratic Probing:** Probe `(h(x) + i * i) % MAX` for `i = 0, 1, ..., MAX - 1`. Must handle tombstones (`DELETED`) without inserting duplicates and without infinite looping if a slot cannot be reached.
  2. **Double Hashing:** Primary hash `h1(x) = ((x % MAX) + MAX) % MAX` and secondary step `h2(x) = PRIME2 - (absVal % PRIME2)` (guaranteed `1 <= h2(x) <= PRIME2 < MAX`, NEVER `0`!). Probe `(h1(x) + i * h2(x)) % MAX`.

---

## How to Approach This on an Exam

### Why Linear Probing Isn't Enough — Know the 2 Clustering Terms!
1. **Primary Clustering (Linear Probing):**
   - Keys with *different* home indices pile into one giant contiguous block (`+1, +2, +3, ...`), and bigger blocks attract even more collisions (snowball effect).
2. **Secondary Clustering (Quadratic Probing):**
   - Jumping by `+i^2` (`+0, +1, +4, +9, ...`) breaks up adjacent blocks (eliminates **primary clustering**), BUT two keys that share the *exact same* initial hash `h(x)` still follow the **exact same** probe sequence (`h+1, h+4, h+9...`).
   - **Critical Exam Fact:** When `MAX` is prime and load factor $\alpha < 0.5$ (table is at least half empty), Quadratic Probing is mathematically **guaranteed** to find an empty slot within the first `(MAX + 1) / 2` probes! Once $\alpha > 0.5$, it can fail to visit all slots even if empty slots exist!
3. **Eliminating Both (Double Hashing):**
   - Each key gets its **own step size** `step = h2(x)`! Two keys with the same `h1(x)` take completely different strides!
   - **Two Golden Rules for `h2(x)` (Memorize for Theory Questions!):**
     1. `h2(x)` must **NEVER return `0`** (otherwise `(h1 + i * 0) % MAX` probes the exact same slot forever!).
     2. `gcd(h2(x), MAX) == 1` (automatically true if `MAX` is prime and `1 <= h2(x) < MAX`!) so the probe sequence visits **every single slot** `0 .. MAX - 1` before repeating!
   - Textbook formula for `MAX = 11`: choose `PRIME2 = 7` -> **`h2(x) = 7 - (abs(x) % 7)`** (always in `[1, 7]`).

---

## Step-by-Step Probe Trace (`MAX = 11`, `PRIME2 = 7`)

Insert keys `14, 25, 36, 47` — **all four collide at `h1 = 3`** (`% 11 == 3`):

### 1. Quadratic Probing: `pos = (h1 + i * i) % 11`
| Key | `h1 = k % 11` | `i=0 (+0)` | `i=1 (+1)` | `i=2 (+4)` | `i=3 (+9)` | Final Slot |
| :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| `14` | `3` | `3` (EMPTY) | — | — | — | **Slot `3`** |
| `25` | `3` | `3` (14) | `4` (EMPTY) | — | — | **Slot `4`** |
| `36` | `3` | `3` (14) | `4` (25) | `7` (EMPTY) | — | **Slot `7`** |
| `47` | `3` | `3` (14) | `4` (25) | `7` (36) | `(3+9)%11 = 1` (EMPTY) | **Slot `1`** |

Notice how `47` still had to walk over `3 -> 4 -> 7` (secondary clustering!), though it didn't create a contiguous run at `3, 4, 5, 6`.

### 2. Double Hashing: `h2 = 7 - (k % 7)`, `pos = (h1 + i * h2) % 11`
| Key | `h1` | `h2 = 7 - (k % 7)` | `i=0` | `i=1` | Final Slot |
| :-: | :-: | :-: | :-: | :-: | :-: |
| `14` | `3` | `7 - 0 = 7` | `3` (EMPTY) | — | **Slot `3`** |
| `25` | `3` | `7 - 4 = 3` | `3` (14) | `(3 + 3) % 11 = 6` (EMPTY) | **Slot `6`** |
| `36` | `3` | `7 - 1 = 6` | `3` (14) | `(3 + 6) % 11 = 9` (EMPTY) | **Slot `9`** |
| `47` | `3` | `7 - 5 = 2` | `3` (14) | `(3 + 2) % 11 = 5` (EMPTY) | **Slot `5`** |

**BOOM!** `25`, `36`, and `47` each collided ONLY ONCE at slot `3` and immediately landed in completely separate slots (`6`, `9`, `5`) — **zero secondary clustering!**

---

## Common Exam Traps That Lose Points

1. **Writing `h2(x) = x % 7` instead of `7 - (x % 7)`:**
   - When `x = 14`, `14 % 7 == 0` -> step size is `0` -> **infinite loop or stuck at slot 3 forever!**
2. **Negative `x` in `h2(x)`:**
   - Normalize `x` with `((x % PRIME2) + PRIME2) % PRIME2` so `h2(x)` is always strictly inside `[1, PRIME2]`, even for negative keys!
3. **Integer overflow on `i * i` in Quadratic Probing:**
   - Use `(idx + (long long)i * i) % MAX` if `MAX` is large.
4. **Assuming Quadratic Probing visits all `MAX` slots:**
   - It only visits `(MAX + 1) / 2` distinct slots (quadratic residues mod `MAX`)! Always cap `i < MAX` (or rehash when $\alpha > 0.5$) and return `false` if no slot is available.

---

## Implementation

- **C++ Solution (Both Quadratic Probing & Double Hashing):** [03-quadratic-and-double-hashing.cpp](03-quadratic-and-double-hashing.cpp)
