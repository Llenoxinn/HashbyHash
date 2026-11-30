# Part 2 — 04. First Non-Repeating Character in a Stream (`Queue` + `HashMap` ADTs)

- **Exam Style:** Part 2 — Application (Classic Multi-ADT Combo: `Queue` + `HashMap`!)
- **Allowed ADT Operations:**
  - `HashMap`: `put(key, val)`, `get(key)`, `containsKey(key)`, `getSize()`, `isEmpty()`
  - `Queue`: `enqueue(ch)`, `dequeue()`, `front()`, `getSize()`, `isEmpty()`
- **Prompt:**
  > Given a string `stream` representing characters arriving one by one, produce an output string of the same length where position `i` contains the **first non-repeating character** among `stream[0 .. i]`, or `'#'` if every character seen so far has repeated.
  > Solve this in **$O(n)$ average time** using **ONLY `Queue` and `HashMap` public ADT operations**.

### Examples
```text
Input:  "aabcbd"
Output: "a#bbcc"

Input:  "aabbcc"
Output: "a#b#c#"

Input:  "abac"
Output: "aabb"
```

---

## How to Approach This on an Exam

### Step 1: Split the Problem Between Two ADTs
Why can't a `HashMap` alone solve this in $O(1)$ per character?
- A `HashMap` tells you `freq[ch]` in $O(1)$, **but it does NOT remember which character arrived earliest!**
- A `Queue` remembers exact **arrival order (FIFO)**, **but it cannot tell you whether a character repeated later!**

Pair them together:
1. **`HashMap freq`**: tracks `char -> count` seen so far.
2. **`Queue candidates`**: holds characters that were *first seen* in exact arrival order.

### Step 2: The Lazy-Dequeue Trick (Why the `while` Loop Is Still $O(n)$ Total!)
When a character `ch` repeats, it might be buried in the *middle* of `candidates` — and a `Queue` does NOT allow deleting from the middle!
- **Insight:** You don't need to delete it from the middle! Leave it there until it reaches `candidates.front()`!
- At each arriving character `ch`:
  1. Increment `freq` for `ch`: `int newCount = (freq.containsKey(ch) ? freq.get(ch) : 0) + 1; freq.put(ch, newCount);`
  2. Only enqueue `ch` if `newCount == 1` (first appearance — optional optimization that keeps `candidates` tiny!).
  3. **Pop stale fronts:** `while (!candidates.isEmpty() && freq.get(candidates.front()) > 1) candidates.dequeue();`
  4. Now the front of `candidates` (if non-empty) is **guaranteed** to be the earliest character with frequency `1`! Emit `candidates.isEmpty() ? '#' : candidates.front()`.

**Why is the inner `while` loop strictly $O(n)$ overall?**
Every character in `stream` is enqueued **at most ONCE** and dequeued **at most ONCE** across the entire algorithm! So total `dequeue()` calls across all $n$ iterations $\le n$ (in fact $\le$ distinct characters $\Sigma$)!

---

## Step-by-Step Dry-Run Trace (`stream = "aabcbd"`)

| `i` | Arriving `ch` | `freq` After Update | Action on `candidates` Queue | `candidates` After (`front -> rear`) | Output Char |
| :-: | :-: | :--- | :--- | :--- | :-: |
| 0 | `'a'` | `{a:1}` | `newCount==1` -> enqueue `'a'`; front `'a'` has count 1 | `['a']` | **`'a'`** |
| 1 | `'a'` | `{a:2}` | Pop front `'a'` (`freq['a'] == 2 > 1`) -> empty! | `[]` | **`'#'`** |
| 2 | `'b'` | `{a:2, b:1}` | Enqueue `'b'`; front `'b'` has count 1 | `['b']` | **`'b'`** |
| 3 | `'c'` | `{a:2, b:1, c:1}` | Enqueue `'c'`; front `'b'` STILL has count 1 | `['b', 'c']` | **`'b'`** |
| 4 | `'b'` | `{a:2, b:2, c:1}` | Pop front `'b'` (`freq['b'] == 2 > 1`); stop at `'c'` (count 1) | `['c']` | **`'c'`** |
| 5 | `'d'` | `{a:2, b:2, c:1, d:1}` | Enqueue `'d'`; front `'c'` STILL has count 1 | `['c', 'd']` | **`'c'`** |

Final Output: **`"a#bbcc"`**!

---

## Common Exam Traps That Lose Points

1. **Using `if` instead of `while` when popping stale fronts:**
   - Suppose `candidates = ['a', 'b', 'c']` where `'b'` already repeated earlier (so `freq['b'] = 2`), and now `'a'` repeats (`freq['a'] = 2`).
   - An `if` would pop `'a'` and wrongly emit `'b'` (which has count 2)! The **`while`** loop pops BOTH `'a'` and `'b'` and lands cleanly on `'c'`!
2. **Calling `candidates.front()` BEFORE checking `!candidates.isEmpty()`:**
   - Crashes when all characters so far have repeated (`"aa"`). Always guard `!candidates.isEmpty()` first.
3. **Rescanning `stream[0 .. i]` on every step:**
   - That's $O(n^2)$ and fails the linear-time exam requirement!

---

## Complexity Analysis

- **Time Complexity:**
  - **Average Case:** $O(n)$ — each character triggers at most 1 `enqueue`, 1 `dequeue`, and $O(1)$ `HashMap` lookups/updates.
  - **Worst Case:** $O(n \cdot \Sigma)$ if all $\Sigma$ distinct characters collide in the `HashMap` (since at most $\Sigma \le 256$ unique ASCII keys ever enter `freq`, even worst-case collisions are bounded by $O(256 \cdot n) = O(n)$ for fixed ASCII!).
- **Space Complexity:** $O(\Sigma)$ (at most one queue entry and one `HashMap` entry per distinct character).

---

## Implementation

- **C++ Solution (ADT-Only):** [04-first-non-repeating-stream.cpp](04-first-non-repeating-stream.cpp)
