# 07. Happy Number (LeetCode #202)

- **Difficulty:** Easy
- **Pattern:** HashSet Cycle Detection (Visited State Tracking)
- **Reference:** [LeetCode 202 — Happy Number](https://leetcode.com/problems/happy-number/)

---

## Problem Statement

Write an algorithm to determine if a positive integer `n` is a **happy number**:
1. Replace the number by the **sum of the squares of its digits**.
2. Repeat the process until either:
   - The number reaches **`1`** (in which case it stays at `1` forever -> return **`true`**), OR
   - It loops **endlessly in a cycle** that never includes `1` -> return **`false`**.

### Examples
```text
Input:  n = 19
Output: true
Explanation:
  1^2 + 9^2 = 82
  8^2 + 2^2 = 68
  6^2 + 8^2 = 100
  1^2 + 0^2 + 0^2 = 1  -> HAPPY!

Input:  n = 2
Output: false
Explanation:
  2 -> 4 -> 16 -> 37 -> 58 -> 89 -> 145 -> 42 -> 20 -> 4 (cycle!)
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt says **"repeat a deterministic transformation until you hit target `X` or loop forever"**:
- Every state `n` produces **exactly one** next state `next(n)`.
- Could `n` grow to infinity? Let's check!
  - Even for a 10-digit number like `2,147,483,647` (max 32-bit `int`), the maximum sum of squared digits is $10 \times 9^2 = 810$.
  - Every number with 4+ digits **strictly shrinks** after a single step!
  - So every trajectory is trapped inside a finite set of numbers (`1 .. 810`). By the Pigeonhole Principle, it MUST either reach `1` or **revisit a previously seen number** (entering a cycle)!

### Step 2: Turn "Did I Enter a Cycle?" Into a HashSet Question
How do you know you've entered an infinite loop?
> **"If the current number `n` is ALREADY in my `seen` HashSet, I am guaranteed to repeat the exact same path forever -> return `false`!"**

### Step 3: Write the Helper `sumOfSquares(n)` Cleanly
Extract digits from right to left using `% 10` and `/ 10`:
```cpp
int sumOfSquares(int n) {
    int total = 0;
    while (n > 0) {
        int d = n % 10;
        total += d * d;
        n /= 10;
    }
    return total;
}
```
Notice how cleanly this separates **state transition** (`sumOfSquares`) from **cycle detection** (`SeenSet`).

### Step 4: Algorithm Blueprint
1. Create an empty HashSet `seen`.
2. While `n != 1`:
   - If `!seen.insert(n)` -> we already visited `n` -> **cycle detected**, return `false`!
   - Update `n = sumOfSquares(n)`.
3. Loop exited because `n == 1` -> return `true`.

*(Bonus insight: You can also detect cycles in $O(1)$ space using Floyd's slow/fast pointers — `slow = next(slow)`, `fast = next(next(fast))` — but the HashSet approach is the universal pattern for detecting cycles in ANY state machine, graph, or simulation!)*

---

## Step-by-Step Dry-Run Trace

### Trace 1: `n = 19` (Happy!)
| Step | Current `n` | In `seen`? | `seen` After Insert | Digit-Square Computation | Next `n` |
| :---: | :---: | :---: | :--- | :--- | :---: |
| 1 | `19` | No | `{19}` | `1^2 + 9^2 = 1 + 81` | `82` |
| 2 | `82` | No | `{19, 82}` | `8^2 + 2^2 = 64 + 4` | `68` |
| 3 | `68` | No | `{19, 82, 68}` | `6^2 + 8^2 = 36 + 64` | `100` |
| 4 | `100` | No | `{19, 82, 68, 100}` | `1^2 + 0^2 + 0^2` | **`1`** |

`n == 1` -> loop ends -> return **`true`**!

### Trace 2: `n = 2` (Unhappy — Enters Cycle!)
| Step | Current `n` | In `seen`? | Next `n` |
| :---: | :---: | :---: | :---: |
| 1 | `2` | No | `4` |
| 2 | `4` | No | `16` |
| 3 | `16` | No | `1 + 36 = 37` |
| 4 | `37` | No | `9 + 49 = 58` |
| 5 | `58` | No | `25 + 64 = 89` |
| 6 | `89` | No | `64 + 81 = 145` |
| 7 | `145` | No | `1 + 16 + 25 = 42` |
| 8 | `42` | No | `16 + 4 = 20` |
| 9 | `20` | No | `4 + 0 = 4` |
| 10 | **`4`** | **YES! (`4` was added at Step 2)** | Stop -> return **`false`**! |

*(Fun math fact: EVERY unhappy number eventually falls into that exact 8-number cycle: `4 -> 16 -> 37 -> 58 -> 89 -> 145 -> 42 -> 20 -> 4`!)*

---

## Edge Cases & Common Pitfalls

1. **Checking `n == 1` AFTER inserting or missing `n = 1` upfront:**
   - Using `while (n != 1)` handles `n = 1` immediately in 0 iterations and returns `true`.
2. **Assuming the cycle must loop back to the *starting* number `n`:**
   - *Trap:* Checking `if (curr == originalN) return false;` will **infinite-loop** on `n = 2`! Because `2` leads to `4 -> ... -> 20 -> 4`, it NEVER returns to `2`! That's why you must store **every** visited number in a HashSet.
3. **Mutating `n` inside `sumOfSquares` without saving the result:**
   - Keep `sumOfSquares(int n)` pass-by-value so the outer variable cleanly updates via `n = sumOfSquares(n)`.
4. **Large starting `n` (e.g., `n = 2147483647`):**
   - After just 1 step, `sumOfSquares(2147483647) = 260`, so `seen` stays tiny (well under 25 elements for any 32-bit integer!).

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`07-happy-number.cpp`) | Pure Raw-Array C++ (`07-happy-number-array.cpp`) |
| :--- | :--- | :--- |
| **Visited Set** | `SeenSet` via Separate Chaining (`cap = 257`) | `SeenSet` via Linear Probing (`keys[257]`, `state[257]`) |
| **Insert & Check** | Combined `bool insert(int key)` returns `false` on cycle | Same — single probe checks & inserts |
| **Deletions Needed?** | No (states are only added) | No (`EMPTY` and `OCCUPIED` suffice) |

---

## Time & Space Complexity

- **Time Complexity:** $O(\log n)$ — computing the first `sumOfSquares(n)` takes $O(\log_{10} n)$ digit extractions, dropping `n` below `810`, after which at most a constant number of steps occur before hitting `1` or repeating in the 8-cycle.
- **Space Complexity:** $O(\log n)$ (effectively $O(1)$ for 32-bit integers since at most ~20 distinct intermediate values are ever visited before terminating).

---

## Implementations

- **Standard C++:** [07-happy-number.cpp](07-happy-number.cpp)
- **Pure Raw-Array C++:** [07-happy-number-array.cpp](07-happy-number-array.cpp)
