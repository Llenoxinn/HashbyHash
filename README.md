# HashbyHash

A study repository for learning and practicing **Hashing** and **Hash Table** data structures and algorithms in **C++**.

## Overview

This repository covers hashing fundamentals, collision-resolution strategies (**Open Hashing / Separate Chaining** and **Closed Hashing / Linear Probing**), a from-scratch BST-chained hash table, and LeetCode-style pattern practice for Data Structures & Algorithms (DSA) study.

### Current Contents

- [`hashnotes.md`](hashnotes.md) — Class notes covering direct-index $O(1)$ motivation, modulo hash functions (`item % 13`), collisions and the Birthday Paradox, Linear Probing (Closed Hashing) with wrap-around and sentinel values, and Separate Chaining (Open Hashing).
- [`hash.cpp`](hash.cpp) — Array-based **Separate Chaining HashTable** (`MAX = 11`) in C++ where each bucket stores a Binary Search Tree (`BST`), with:
  - `hash(int x)` — Negative-safe modulo hash `((x % MAX) + MAX) % MAX`.
  - `insert(int x)` / `search(int x)` / `remove(int x)` — Delegates bucket operations to each slot's `BST` while tracking total `size`.
  - `getSize()` / `display()` — Reports item count and prints each bucket's inorder traversal, verified by assertion tests in `main()`.
- [`hashuh/`](hashuh/README.md) — **DSA & LeetCode Hashing Playbook**: 40 Easy, Medium, and Hard hashing problems across 9 pattern recognition triggers (organized in per-problem folders, with `-solved` markers for `Acetylsphae` solves), with comprehensive step-by-step approach guides & dry-run traces and dual from-scratch C++ implementations (standard C++ comparing **Hash Table** vs. **Fastest Optimal** solutions without `std::unordered_map`/`std::unordered_set`, plus pure raw-array C++), plus [`hashuh/adt/`](hashuh/adt/README.md) demonstrating **pure black-box ADT solutions** running identically on Chaining & Probing backends.
- [`cmsc123/`](cmsc123/README.md) — **CMSC 123 Hashing Long Exam Reviewer**: Structured around the two 50-point exam sections — **Part 1: Implementation** (6 twisted data structure drills: sorted chaining, backward-shift deletion, quadratic/double hashing, zero-alloc rehash, dual tables in 1 array, and `hash.cpp` BST-chaining extensions), **Part 2: Application** (6 strict ADT-only problems + full Linear Probing vs. LL-Chaining vs. BST-Chaining complexity analyses), plus a **100-point Mock Long Exam & Answer Key**.

## Complexity Reference (Hash Table)

| Operation | Average Case | Worst Case |
| --- | :---: | :---: |
| Search | $O(1)$ | $O(n)$ |
| Insert | $O(1)$ | $O(n)$ |
| Delete | $O(1)$ | $O(n)$ |

Space Complexity: $O(n + m)$, where $n$ is the number of stored keys and $m$ is the number of buckets. *(Worst-case time occurs when all keys collide into a single chain or probe sequence; using balanced trees per bucket bounds lookup to $O(\log n)$.)*

## Build & Run

Compile and run using `g++` (or any C++17 compiler):

```bash
g++ -std=c++17 -Wall -Wextra hash.cpp -o hash
./hash
```

On Windows (PowerShell):

```powershell
g++ -std=c++17 -Wall -Wextra hash.cpp -o hash.exe
.\hash.exe
```

## Study Topics

- [x] Direct-index motivation, modulo hashing & Birthday Paradox collisions ([`hashnotes.md`](hashnotes.md))
- [x] Separate Chaining (Open Hashing) with per-bucket BSTs ([`hash.cpp`](hash.cpp))
- [x] Linear Probing (Closed Hashing) with `EMPTY` / `OCCUPIED` / `DELETED` states ([`hashuh/`](hashuh/README.md))
- [x] 40 DSA & LeetCode Hashing Problems across 9 patterns ([`hashuh/`](hashuh/README.md))
- [x] CMSC 123 Exam Prep — Twisted Implementations, ADT-Only Applications & 100-pt Mock Exam ([`cmsc123/`](cmsc123/README.md))

## Related Repositories

Part of a connected Data Structures & Algorithms study series:

| Repository | Topic | Key Connections |
| --- | --- | --- |
| [**Data-Structures-Machine-Problems**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems) | Coursework MPs, Assignments & 2nd LE Reviewer | See [**MP 11: Binary Search Tree**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2011) (BST operations used in `hash.cpp`) and the [Topics/Hashing guide](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/Topics/Hashing) |
| [**Heap-Heap-Hooray**](https://github.com/Llenoxinn/Heap-Heap-Hooray) | Binary Heaps & Priority Queues | Companion topic notes (`heapNotes.md`), heap implementations, and the [`heaps-dont-lie/`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) playbook that `hashuh` is modeled after |
