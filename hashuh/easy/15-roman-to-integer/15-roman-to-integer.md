# 15. Roman to Integer (LeetCode #13)

- **Difficulty:** Easy
- **Pattern:** Symbol-Value HashMap vs. Direct-Indexed Right-to-Left Scan
- **Reference:** [LeetCode 13 — Roman to Integer](https://leetcode.com/problems/roman-to-integer/)

---

## Problem Statement

Given a Roman numeral string `s`, convert it to an integer. Roman numerals use seven symbols:

| Symbol | `I` | `V` | `X` | `L` | `C` | `D` | `M` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Value** | `1` | `5` | `10` | `50` | `100` | `500` | `1000` |

When a smaller symbol appears **before** a larger symbol (`IV`, `IX`, `XL`, `XC`, `CD`, `CM`), its value is **subtracted** instead of added.

### Examples
```text
Input:  s = "III"
Output: 3

Input:  s = "LVIII"
Output: 58   (50 + 5 + 3)

Input:  s = "MCMXCIV"
Output: 1994 (1000 + (1000 - 100) + (100 - 10) + (5 - 1))
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
- Mapping fixed symbols (`'I'..'M'`) to integer values is a classic **HashMap (`char -> int`)** or **Direct-Address Lookup Table** problem!
- The single twist is the **subtractive pair rule**: if `val(s[i]) < val(s[i + 1])`, subtract `val(s[i])`; otherwise add `val(s[i])`.

### Step 2: HashMap vs. Fastest Optimal Solution
| Approach | Lookup Mechanism | Time | Space | Notes |
| :--- | :--- | :---: | :---: | :--- |
| **Custom HashMap (`romanToIntHash`)** | Separate-chaining / probing `RomanMap` (`char -> int`) | $O(n)$ | $O(1)$ | Extensible to arbitrary symbol-value tables |
| **Fastest (`romanToIntFastest`)** | Direct 26-letter / ASCII lookup `val[ch - 'A']` + **Right-to-Left scan** tracking `prevVal` | **$O(n)$** | **$O(1)$** | Zero hashing overhead, zero lookahead bounds checks! |

### Step 3: Why Right-to-Left Scan Is Cleanest
Scanning from `i = n - 1` down to `0` while maintaining `prev = 0`:
- Look up `cur = val(s[i])`.
- If `cur < prev`: `total -= cur`.
- Else: `total += cur`.
- Update `prev = cur`.
Notice: you never touch `s[i + 1]`, so there are no out-of-bounds checks at `i == n - 1`!

---

## Step-by-Step Dry-Run Trace (`s = "MCMXCIV"`)

Scan **Right-to-Left**:

| Step (`i`) | `s[i]` | `cur` | `prev` | `cur < prev`? | Action | `total` After |
| :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| `6` | `'V'` | `5` | `0` | No | `+5` | `5` |
| `5` | `'I'` | `1` | `5` | **Yes** | `-1` | `4` |
| `4` | `'C'` | `100` | `1` | No | `+100` | `104` |
| `3` | `'X'` | `10` | `100` | **Yes** | `-10` | `94` |
| `2` | `'M'` | `1000` | `10` | No | `+1000` | `1094` |
| `1` | `'C'` | `100` | `1000` | **Yes** | `-100` | `994` |
| `0` | `'M'` | `1000` | `100` | No | `+1000` | **`1994`** |

---

## Edge Cases & Common Pitfalls

1. **Equal adjacent numerals (`"III"`, `"XX"`, `"CC"`):**
   - Condition MUST be strictly `cur < prev` (NOT `<=`), because `I` followed by `I` adds `+1`, it does not subtract!
2. **Single character (`"M"` or `"I"`):**
   - `prev = 0`, `cur >= 1`, so `cur < prev` is false -> adds `cur`.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`15-roman-to-integer.cpp`) | Pure Raw-Array C++ (`15-roman-to-integer-array.cpp`) |
| :--- | :--- | :--- |
| **Hash Solution** | Separate-chaining `RomanMap` (`cap = 17`) | Linear-probing `RomanMap` (`MAX = 17`) |
| **Fastest Solution** | Direct-address `int table[26]` + Right-to-Left scan | Direct-address `int table[26]` + Right-to-Left scan on `char[]` |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ where $n$ is the length of `s`.
- **Space Complexity:** $O(1)$ — fixed 7-symbol mapping.

---

## Implementations

- **Standard C++:** [15-roman-to-integer.cpp](15-roman-to-integer.cpp)
- **Pure Raw-Array C++:** [15-roman-to-integer-array.cpp](15-roman-to-integer-array.cpp)
