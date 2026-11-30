# 06. Isomorphic Strings (LeetCode #205)

- **Difficulty:** Easy
- **Pattern:** Bijective (Two-Way) HashMap Mapping (`s -> t` AND `t -> s`)
- **Reference:** [LeetCode 205 — Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/)

---

## Problem Statement

Given two strings `s` and `t` of equal length, determine if they are **isomorphic**.
Two strings are isomorphic if every occurrence of each character in `s` can be replaced to form `t` while preserving character order, with two strict rules:
1. Every occurrence of character `c1` in `s` must map to the **same** character `c2` in `t`.
2. **No two different characters** in `s` may map to the **same** character in `t` (a character *may* map to itself).

### Examples
```text
Input:  s = "egg", t = "add"
Output: true    ('e' <-> 'a', 'g' <-> 'd')

Input:  s = "foo", t = "bar"
Output: false   ('o' tries to map to both 'a' and 'r')

Input:  s = "badc", t = "baba"
Output: false   ('b' -> 'b' AND 'd' -> 'b' — violates one-to-one rule!)

Input:  s = "paper", t = "title"
Output: true    ('p'<->'t', 'a'<->'i', 'e'<->'l', 'r'<->'e')
```

---

## How to Approach This Problem (Thinking Process)

### Step 1: Spot the Trigger
Whenever a prompt describes a **one-to-one substitution cipher** or says *"no two distinct X may map to the same Y"* (like *Isomorphic Strings* or *Word Pattern* LC #290), you need a **Bijection** — a **TWO-WAY** mapping!

### Step 2: Why a Single HashMap FAILS (The #1 Interview Trap!)
Suppose you only maintain `mapST[s[i]] = t[i]` and test `s = "badc"`, `t = "baba"`:
- `i = 0`: `'b' -> 'b'` (OK)
- `i = 1`: `'a' -> 'a'` (OK)
- `i = 2`: `'d' -> 'b'` (Never seen `'d'` in `mapST` -> **WRONG! Accepts it!**)
- `i = 3`: `'c' -> 'a'` (Never seen `'c'` in `mapST` -> **WRONG! Returns `true`!**)

Even though `'b'` and `'d'` both mapped to `'b'`, a one-way map never noticed!

### Step 3: Fix It With Two Maps (Or Last-Seen Position Alignment)
At each position `i`, check **BOTH directions** simultaneously:
1. **`sToT[s[i]]`**: If `s[i]` was mapped before, it MUST equal `t[i]`.
2. **`tToS[t[i]]`**: If `t[i]` was already claimed by some character in `s`, it MUST equal `s[i]`.

If either direction conflicts -> immediately return `false`!
Otherwise record BOTH `sToT[s[i]] = t[i]` and `tToS[t[i]] = s[i]`.

*(Alternative mental model: `s` and `t` are isomorphic iff for every `i`, `s[i]` and `t[i]` last appeared at the exact same index — because every character's pattern of occurrence positions must match!)*

### Step 4: Algorithm Blueprint
1. If `len(s) != len(t)`, return `false`.
2. Initialize two maps: `sToT` and `tToS` (sentinel `-1` for unmapped).
3. For `i = 0` to `n - 1`:
   - `a = (unsigned char)s[i]`, `b = (unsigned char)t[i]`.
   - `mappedB = sToT.get(a)`, `mappedA = tToS.get(b)`.
   - If `(mappedB != -1 && mappedB != b) || (mappedA != -1 && mappedA != a)` -> return `false`.
   - Store `sToT.put(a, b)` and `tToS.put(b, a)`.
4. Return `true`.

---

## Step-by-Step Dry-Run Trace

### Trace 1: `s = "paper"`, `t = "title"`
| `i` | `s[i]` | `t[i]` | `sToT[s[i]]` | `tToS[t[i]]` | Conflict? | Maps After Step |
| :-: | :-: | :-: | :-: | :-: | :-: | :--- |
| 0 | `'p'` | `'t'` | `-1` | `-1` | No | `sToT:{p->t}`, `tToS:{t->p}` |
| 1 | `'a'` | `'i'` | `-1` | `-1` | No | `sToT:{p->t, a->i}`, `tToS:{t->p, i->a}` |
| 2 | `'p'` | `'t'` | `'t'` (matches!) | `'p'` (matches!) | No | unchanged |
| 3 | `'e'` | `'l'` | `-1` | `-1` | No | `sToT:{..., e->l}`, `tToS:{..., l->e}` |
| 4 | `'r'` | `'e'` | `-1` | `-1` | No | `sToT:{..., r->e}`, `tToS:{..., e->r}` |

Loop finishes -> return **`true`**! *(Notice `'e'` in `s` maps to `'l'`, while `'r'` in `s` maps to `'e'` — totally valid because `s` and `t` have separate namespaces!)*

### Trace 2: `s = "badc"`, `t = "baba"` (Why Two Maps Catch the Trap!)
| `i` | `s[i]` | `t[i]` | `sToT[s[i]]` | `tToS[t[i]]` | Conflict? | Result |
| :-: | :-: | :-: | :-: | :-: | :-: | :--- |
| 0 | `'b'` | `'b'` | `-1` | `-1` | No | `sToT:{b->b}`, `tToS:{b->b}` |
| 1 | `'a'` | `'a'` | `-1` | `-1` | No | `sToT:{b->b, a->a}`, `tToS:{b->b, a->a}` |
| 2 | `'d'` | `'b'` | `-1` | **`'b' != 'd'`** | **YES!** | Caught by `tToS` -> return **`false`**! |

---

## Edge Cases & Common Pitfalls

1. **Forgetting the reverse map (`tToS`):**
   - Fails immediately on `"badc"` vs `"baba"` or `"ab"` vs `"aa"`.
2. **Using `0` instead of `-1` as the "unmapped" sentinel:**
   - ASCII contains `'\0'` (0) or could collide if indexing raw bytes; `-1` is unambiguously "unmapped".
3. **Confusing `s`'s characters with `t`'s characters in a single shared map:**
   - In `"paper"` vs `"title"`, `'e'` appears as a key in `s` (`e -> l`) AND as a value in `t` (`r -> e`). Putting both directions in one map corrupts the mapping! Always use **two separate maps**.
4. **Non-lowercase ASCII characters (digits, spaces, punctuation):**
   - LeetCode #205 allows **any valid ASCII character** (`0..127` / `0..255`), NOT just `'a'..'z'`! Using `(unsigned char)s[i]` with size `256` (or a general HashMap) handles all ASCII safely without out-of-bounds array indexing.

---

## Comparing the Two Implementations

| Aspect | Standard C++ (`06-isomorphic-strings.cpp`) | Pure Raw-Array C++ (`06-isomorphic-strings-array.cpp`) |
| :--- | :--- | :--- |
| **Mapping Structure** | Two custom Separate-Chaining `CharMap` objects (`sToT`, `tToS`) | Two direct-address raw arrays `int sToT[256]`, `int tToS[256]` initialized to `-1` |
| **Charset Support** | Full byte / ASCII range | Full ASCII / extended byte range (`0..255`) |
| **Collision Overhead** | Modulo hashing with chaining (`cap = 67`) | Zero collisions (direct address by `(unsigned char)`) |

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — single pass over both strings with $O(1)$ map checks per character.
- **Space Complexity:** $O(1)$ — bounded by the fixed ASCII alphabet size (`<= 256` entries in each map).

---

## Implementations

- **Standard C++:** [06-isomorphic-strings.cpp](06-isomorphic-strings.cpp)
- **Pure Raw-Array C++:** [06-isomorphic-strings-array.cpp](06-isomorphic-strings-array.cpp)
