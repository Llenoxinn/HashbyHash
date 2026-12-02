# 10. Majority Element (LeetCode #169)

- **Difficulty:** Easy *(Solved on LeetCode: `Acetylsphae`)*
- **Pattern:** Frequency HashMap vs. Boyer-Moore Majority Voting ($O(1)$ space)
- **Reference:** [LeetCode 169 — Majority Element](https://leetcode.com/problems/majority-element/)

---

## Problem Statement

Given an integer array `nums` of size `n`, return the **majority element** — the element that appears strictly more than $\lfloor n / 2 \rfloor$ times. You may assume that a majority element always exists in the array.

### Examples
```text
Input:  nums = [3, 2, 3]
Output: 3

Input:  nums = [2, 2, 1, 1, 1, 2, 2]
Output: 2
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt asks for an element appearing **more than half** ($> n/2$) of the time:
- **Hash Table trigger:** "Count occurrences and return the winner as soon as `count > n / 2`."
- **Optimal follow-up trigger:** *"Can you solve the problem in linear time and in $O(1)$ space?"* -> **Boyer-Moore Majority Voting**!

### Step 2: Hash Table vs. Fastest Optimal Solution
| Approach | Idea | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Sorting** | Sort array; `nums[n / 2]` must be the majority | $O(n \log n)$ | $O(1)$/$O(n)$ | Unnecessary sorting work |
| **HashMap (`majorityElementHash`)** | Store `val -> count`; return immediately once `count > n / 2` | $O(n)$ | $O(n)$ | Works for ANY threshold (e.g. $> n/3$, top-k) |
| **Fastest (`majorityElementFastest`)** | **Boyer-Moore Voting**: cancel distinct elements pairwise; the $> n/2$ element survives! | **$O(n)$** | **$O(1)$** | Zero extra memory, single pass, fastest in practice |

### Step 3: Why Boyer-Moore Works (Cancellation Intuition)
Think of a battle where every occurrence of the majority element cancels out one occurrence of any non-majority element:
- Since the majority element appears **more than all other elements combined**, even if every single non-majority element pairs up against a majority element, at least one majority element remains standing!
- Algorithm:
  1. Maintain `candidate = 0`, `votes = 0`.
  2. For each `x` in `nums`:
     - If `votes == 0`, set `candidate = x`.
     - `votes += (x == candidate) ? 1 : -1`.
  3. Return `candidate`.

---

## Step-by-Step Dry-Run Trace (`nums = [2, 2, 1, 1, 1, 2, 2]`)

### Boyer-Moore Voting Trace (`n = 7`)
| Step (`i`) | `nums[i]` | `votes == 0`? | `candidate` After | `votes` After | Explanation |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 0 | `2` | Yes | `2` | `1` | Pick `2` as candidate |
| 1 | `2` | No | `2` | `2` | Same as candidate (`+1`) |
| 2 | `1` | No | `2` | `1` | Cancels one `2` (`-1`) |
| 3 | `1` | No | `2` | `0` | Cancels last `2` (`-1`) |
| 4 | `1` | Yes | `1` | `1` | Tie at `0` -> switch to `1` |
| 5 | `2` | No | `1` | `0` | `2` cancels `1` (`-1`) |
| 6 | `2` | Yes | **`2`** | `1` | Tie at `0` -> pick **`2`** -> Answer **`2`**! |

---

## Edge Cases & Common Pitfalls

1. **Negative numbers or large values in HashMap:**
   - Use `((key % cap) + cap) % cap` so negative values like `-1000000000` don't produce negative bucket indices.
2. **No guaranteed majority (variant problem):**
   - If the problem didn't guarantee a majority exists, Boyer-Moore needs a second pass to verify `count(candidate) > n / 2`. Here it is guaranteed.
3. **Single element array (`[7]`):**
   - HashMap sees `count(7) = 1 > 0` (`n/2 = 0`); Boyer-Moore sets `candidate = 7, votes = 1` -> returns `7`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`10-majority-element.cpp`) | Pure Raw-Array C++ (`10-majority-element-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Separate-chaining `FreqMap` (`cap = 1009`) | Linear-probing `FreqMap` (`MAX = 1009`) |
| **Fastest Solution** | Boyer-Moore Majority Voting ($O(n)$ time, $O(1)$ space) | Boyer-Moore Majority Voting on raw `int nums[]` |

---

## Time & Space Complexity

- **HashMap Approach:** $O(n)$ average time, $O(n)$ space.
- **Fastest (Boyer-Moore) Approach:** $O(n)$ time, $O(1)$ space.

---

## Implementations

- **Standard C++:** [10-majority-element.cpp](10-majority-element.cpp)
- **Pure Raw-Array C++:** [10-majority-element-array.cpp](10-majority-element-array.cpp)
