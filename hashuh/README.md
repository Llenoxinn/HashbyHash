# Hashuh — DSA & LeetCode Hashing Study Playbook

A C++ study collection of **40 classic Hashing & Hash Table problems** (15 Easy, 15 Medium, and 10 Hard), modeled after [`heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) to build **LeetCode pattern recognition**, collision-resolution intuition (**Open Hashing / Separate Chaining** vs. **Closed Hashing / Linear Probing**), and clean from-scratch C++ implementations (including both **Hash Table** solutions and **Fastest / $O(1)$-space Optimal** solutions where applicable, plus solved picks from [`Acetylsphae`](https://leetcode.com/u/Acetylsphae/)).

Every problem includes:
1. **Comprehensive Guide & Trace (`<slug>.md`)**: Problem statement + examples, step-by-step thinking blueprint (how to spot the trigger, find the brute-force bottleneck, design the key/value mapping), full dry-run state tables, edge cases & common pitfalls, and complexity reasoning.
2. **Standard C++ (`<slug>.cpp`)**: Implements its own custom `HashSet`, `HashMap`, or hashing logic from scratch (no `std::unordered_map` or `std::unordered_set`) using `std::vector` / `std::string` where helpful.
3. **Pure Raw-Array C++ (`<slug>-array.cpp`)**: Zero STL containers (`vector`, `list`, `map`, `set`, `queue`, `algorithm`, `string`) — uses fixed-size raw arrays (`#define MAX ...`, `int keys[MAX]`, `int state[MAX]`, `int arr[], int n`) directly matching [`hash.cpp`](../hash.cpp).

All `.cpp` solutions:
- Use **no global variables**, **no `const`**, **no `static`**, and **no `Node*` parameters** in helper methods.
- Compile cleanly with `g++ -std=c++17 -Wall -Wextra` and include runnable `main()` test cases.

---

## LeetCode Pattern Recognition Cheat Sheet

When reading a problem prompt, look for these triggers:

| Pattern | Prompt Triggers | Hashing Strategy |
| :--- | :--- | :--- |
| **1. Direct Hash Table Design** | *"Design HashSet"*, *"Design HashMap"*, *"Handle collisions"* | **Open Hashing (Chaining)** with bucket lists/BSTs, or **Closed Hashing (Linear Probing)** with `EMPTY` / `DELETED` tombstones. |
| **2. Complement, Membership & Cycle Detection** | *"Two sum"*, *"Contains duplicate"*, *"Intersection"*, *"Loops endlessly"* | **HashMap** (`val -> index`) or **HashSet** (`seen` states / consume-on-match removal) for $O(1)$ lookup in a single pass. |
| **3. Frequency Counting & Bijection** | *"Valid anagram"*, *"Isomorphic strings"*, *"One-to-one mapping"* | Direct-address frequency array (`freq[26]` / `freq[256]`) or **two-way HashMaps** (`sToT` and `tToS`). |
| **4. Canonical Signature & Multi-Constraint Keys** | *"Group anagrams"*, *"Valid Sudoku"*, *"No duplicate per row/col/box"* | Convert each item into a **canonical fingerprint** (26-letter signature) or pack composite constraint keys `(tag, group, digit)`. |
| **5. Prefix Sum / Balance + HashMap** | *"Subarray sum equals K"*, *"Equal 0s and 1s"*, *"Negatives allowed"* | Store `prefixSum -> count` (for counting, seeded `{0: 1}`) or `balance -> earliestIndex` (for longest, seeded `{0: -1}`). |
| **6. Sliding Window + HashMap** | *"Longest unique substring"*, *"Minimum window"*, *"Word concatenation"* | Pair `[left .. right]` with `char -> lastSeenIndex` (instant jump) or `need`/`window` frequency maps (`formed == required`). |
| **7. Frequency Map + Bucket Sort / Sequence Start** | *"Top K frequent in O(n)"*, *"Longest consecutive sequence in O(n)"* | Invert `val -> freq` into `freqBuckets[1..n]`, or expand forward from a **HashSet** only when `x - 1` is absent. |
| **8. HashMap + Structure Abstraction** | *"LRU Cache"*, *"LFU Cache"*, *"Insert Delete GetRandom O(1)"* | Pair a **HashMap** ($O(1)$ key lookup) with **Doubly Linked Lists** (recency/frequency buckets) or a **Dense Array** (swap-with-last removal). |
| **9. In-Place & Rolling Hash** | *"First missing positive in O(1) space"*, *"Duplicate substring"* | **Cyclic index placement** (`nums[i]` at `nums[i] - 1`) or **Polynomial Rolling Hash** (Rabin-Karp) + character verification. |

---

## Easy Problems (15)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Design HashSet (LC #705) *(Acetylsphae)* | [Guide](easy/01-design-hashset-solved/01-design-hashset.md) | [Code](easy/01-design-hashset-solved/01-design-hashset.cpp) | [Raw Array](easy/01-design-hashset-solved/01-design-hashset-array.cpp) | Chaining vs. Linear Probing |
| 02 | Design HashMap (LC #706) | [Guide](easy/02-design-hashmap/02-design-hashmap.md) | [Code](easy/02-design-hashmap/02-design-hashmap.cpp) | [Raw Array](easy/02-design-hashmap/02-design-hashmap-array.cpp) | Key-value collision resolution |
| 03 | Two Sum (LC #1) | [Guide](easy/03-two-sum/03-two-sum.md) | [Code](easy/03-two-sum/03-two-sum.cpp) | [Raw Array](easy/03-two-sum/03-two-sum-array.cpp) | Complement lookup in $O(n)$ |
| 04 | Contains Duplicate (LC #217) | [Guide](easy/04-contains-duplicate/04-contains-duplicate.md) | [Code](easy/04-contains-duplicate/04-contains-duplicate.cpp) | [Raw Array](easy/04-contains-duplicate/04-contains-duplicate-array.cpp) | HashSet membership check |
| 05 | Valid Anagram (LC #242) | [Guide](easy/05-valid-anagram/05-valid-anagram.md) | [Code](easy/05-valid-anagram/05-valid-anagram.cpp) | [Raw Array](easy/05-valid-anagram/05-valid-anagram-array.cpp) | Direct-address frequency table |
| 06 | Isomorphic Strings (LC #205) | [Guide](easy/06-isomorphic-strings/06-isomorphic-strings.md) | [Code](easy/06-isomorphic-strings/06-isomorphic-strings.cpp) | [Raw Array](easy/06-isomorphic-strings/06-isomorphic-strings-array.cpp) | Bijective two-way mapping |
| 07 | Happy Number (LC #202) | [Guide](easy/07-happy-number/07-happy-number.md) | [Code](easy/07-happy-number/07-happy-number.cpp) | [Raw Array](easy/07-happy-number/07-happy-number-array.cpp) | HashSet state cycle detection |
| 08 | Intersection of Two Arrays (LC #349) | [Guide](easy/08-intersection-of-two-arrays/08-intersection-of-two-arrays.md) | [Code](easy/08-intersection-of-two-arrays/08-intersection-of-two-arrays.cpp) | [Raw Array](easy/08-intersection-of-two-arrays/08-intersection-of-two-arrays-array.cpp) | Set membership + consume-on-match |
| 09 | Ransom Note (LC #383) *(Acetylsphae)* | [Guide](easy/09-ransom-note-solved/09-ransom-note.md) | [Code](easy/09-ransom-note-solved/09-ransom-note.cpp) | [Raw Array](easy/09-ransom-note-solved/09-ransom-note-array.cpp) | `CharFreqMap` vs. direct `freq[26]` |
| 10 | Majority Element (LC #169) *(Acetylsphae)* | [Guide](easy/10-majority-element-solved/10-majority-element.md) | [Code](easy/10-majority-element-solved/10-majority-element.cpp) | [Raw Array](easy/10-majority-element-solved/10-majority-element-array.cpp) | Frequency HashMap vs. Boyer-Moore $O(1)$ |
| 11 | Missing Number (LC #268) *(Acetylsphae)* | [Guide](easy/11-missing-number-solved/11-missing-number.md) | [Code](easy/11-missing-number-solved/11-missing-number.cpp) | [Raw Array](easy/11-missing-number-solved/11-missing-number-array.cpp) | HashSet membership vs. XOR $O(1)$ |
| 12 | Find the Difference (LC #389) *(Acetylsphae)* | [Guide](easy/12-find-the-difference-solved/12-find-the-difference.md) | [Code](easy/12-find-the-difference-solved/12-find-the-difference.cpp) | [Raw Array](easy/12-find-the-difference-solved/12-find-the-difference-array.cpp) | Frequency HashMap vs. XOR $O(1)$ |
| 13 | Contains Duplicate II (LC #219) | [Guide](easy/13-contains-duplicate-ii/13-contains-duplicate-ii.md) | [Code](easy/13-contains-duplicate-ii/13-contains-duplicate-ii.cpp) | [Raw Array](easy/13-contains-duplicate-ii/13-contains-duplicate-ii-array.cpp) | Last-index map vs. size-$k$ window set |
| 14 | Word Pattern (LC #290) | [Guide](easy/14-word-pattern/14-word-pattern.md) | [Code](easy/14-word-pattern/14-word-pattern.cpp) | [Raw Array](easy/14-word-pattern/14-word-pattern-array.cpp) | Two-way bijection vs. last-pos index |
| 15 | Roman to Integer (LC #13) | [Guide](easy/15-roman-to-integer/15-roman-to-integer.md) | [Code](easy/15-roman-to-integer/15-roman-to-integer.cpp) | [Raw Array](easy/15-roman-to-integer/15-roman-to-integer-array.cpp) | Symbol HashMap vs. direct right-to-left |

---

## Medium Problems (15)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Group Anagrams (LC #49) | [Guide](medium/01-group-anagrams/01-group-anagrams.md) | [Code](medium/01-group-anagrams/01-group-anagrams.cpp) | [Raw Array](medium/01-group-anagrams/01-group-anagrams-array.cpp) | Canonical 26-count key hashing |
| 02 | Subarray Sum Equals K (LC #560) *(Acetylsphae)* | [Guide](medium/02-subarray-sum-equals-k-solved/02-subarray-sum-equals-k.md) | [Code](medium/02-subarray-sum-equals-k-solved/02-subarray-sum-equals-k.cpp) | [Raw Array](medium/02-subarray-sum-equals-k-solved/02-subarray-sum-equals-k-array.cpp) | Prefix sum + frequency HashMap |
| 03 | Longest Consecutive Sequence (LC #128) | [Guide](medium/03-longest-consecutive-sequence/03-longest-consecutive-sequence.md) | [Code](medium/03-longest-consecutive-sequence/03-longest-consecutive-sequence.cpp) | [Raw Array](medium/03-longest-consecutive-sequence/03-longest-consecutive-sequence-array.cpp) | HashSet sequence-start check |
| 04 | Insert Delete GetRandom O(1) (LC #380) | [Guide](medium/04-insert-delete-getrandom-o1/04-insert-delete-getrandom-o1.md) | [Code](medium/04-insert-delete-getrandom-o1/04-insert-delete-getrandom-o1.cpp) | [Raw Array](medium/04-insert-delete-getrandom-o1/04-insert-delete-getrandom-o1-array.cpp) | HashMap + array swap-with-last |
| 05 | Longest Substring Without Repeating Characters (LC #3) *(Acetylsphae)* | [Guide](medium/05-longest-substring-without-repeating-characters-solved/05-longest-substring-without-repeating-characters.md) | [Code](medium/05-longest-substring-without-repeating-characters-solved/05-longest-substring-without-repeating-characters.cpp) | [Raw Array](medium/05-longest-substring-without-repeating-characters-solved/05-longest-substring-without-repeating-characters-array.cpp) | Sliding window + last-seen jump |
| 06 | Top K Frequent Elements (LC #347) | [Guide](medium/06-top-k-frequent-elements/06-top-k-frequent-elements.md) | [Code](medium/06-top-k-frequent-elements/06-top-k-frequent-elements.cpp) | [Raw Array](medium/06-top-k-frequent-elements/06-top-k-frequent-elements-array.cpp) | Frequency HashMap + bucket sort |
| 07 | Contiguous Array (LC #525) | [Guide](medium/07-contiguous-array/07-contiguous-array.md) | [Code](medium/07-contiguous-array/07-contiguous-array.cpp) | [Raw Array](medium/07-contiguous-array/07-contiguous-array-array.cpp) | Prefix balance + earliest-index map |
| 08 | Valid Sudoku (LC #36) | [Guide](medium/08-valid-sudoku/08-valid-sudoku.md) | [Code](medium/08-valid-sudoku/08-valid-sudoku.cpp) | [Raw Array](medium/08-valid-sudoku/08-valid-sudoku-array.cpp) | Multi-constraint composite hashing |
| 09 | 4Sum II (LC #454) | [Guide](medium/09-4sum-ii/09-4sum-ii.md) | [Code](medium/09-4sum-ii/09-4sum-ii.cpp) | [Raw Array](medium/09-4sum-ii/09-4sum-ii-array.cpp) | Meet-in-the-middle `a+b` vs `-(c+d)` |
| 10 | Find All Anagrams in a String (LC #438) | [Guide](medium/10-find-all-anagrams-in-a-string/10-find-all-anagrams-in-a-string.md) | [Code](medium/10-find-all-anagrams-in-a-string/10-find-all-anagrams-in-a-string.cpp) | [Raw Array](medium/10-find-all-anagrams-in-a-string/10-find-all-anagrams-in-a-string-array.cpp) | Fixed window + `matches == 26` counter |
| 11 | Permutation in String (LC #567) | [Guide](medium/11-permutation-in-string/11-permutation-in-string.md) | [Code](medium/11-permutation-in-string/11-permutation-in-string.cpp) | [Raw Array](medium/11-permutation-in-string/11-permutation-in-string-array.cpp) | Fixed window + `matches == 26` early exit |
| 12 | Subarray Sums Divisible by K (LC #974) | [Guide](medium/12-subarray-sums-divisible-by-k/12-subarray-sums-divisible-by-k.md) | [Code](medium/12-subarray-sums-divisible-by-k/12-subarray-sums-divisible-by-k.cpp) | [Raw Array](medium/12-subarray-sums-divisible-by-k/12-subarray-sums-divisible-by-k-array.cpp) | Negative-safe prefix remainder count |
| 13 | Continuous Subarray Sum (LC #523) | [Guide](medium/13-continuous-subarray-sum/13-continuous-subarray-sum.md) | [Code](medium/13-continuous-subarray-sum/13-continuous-subarray-sum.cpp) | [Raw Array](medium/13-continuous-subarray-sum/13-continuous-subarray-sum-array.cpp) | Prefix remainder -> earliest index (`>= 2`) |
| 14 | Copy List with Random Pointer (LC #138) | [Guide](medium/14-copy-list-with-random-pointer/14-copy-list-with-random-pointer.md) | [Code](medium/14-copy-list-with-random-pointer/14-copy-list-with-random-pointer.cpp) | [Raw Array](medium/14-copy-list-with-random-pointer/14-copy-list-with-random-pointer-array.cpp) | Clone HashMap vs. $O(1)$ interweaving |
| 15 | Time Based Key-Value Store (LC #981) | [Guide](medium/15-time-based-key-value-store/15-time-based-key-value-store.md) | [Code](medium/15-time-based-key-value-store/15-time-based-key-value-store.cpp) | [Raw Array](medium/15-time-based-key-value-store/15-time-based-key-value-store-array.cpp) | HashMap + timestamp binary search |

---

## Hard Problems (10)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | LRU Cache (LC #146) | [Guide](hard/01-lru-cache/01-lru-cache.md) | [Code](hard/01-lru-cache/01-lru-cache.cpp) | [Raw Array](hard/01-lru-cache/01-lru-cache-array.cpp) | HashMap + Doubly Linked List |
| 02 | First Missing Positive (LC #41) *(Acetylsphae)* | [Guide](hard/02-first-missing-positive-solved/02-first-missing-positive.md) | [Code](hard/02-first-missing-positive-solved/02-first-missing-positive.cpp) | [Raw Array](hard/02-first-missing-positive-solved/02-first-missing-positive-array.cpp) | In-place index-as-hash swap |
| 03 | Longest Duplicate Substring (LC #1044) | [Guide](hard/03-longest-duplicate-substring/03-longest-duplicate-substring.md) | [Code](hard/03-longest-duplicate-substring/03-longest-duplicate-substring.cpp) | [Raw Array](hard/03-longest-duplicate-substring/03-longest-duplicate-substring-array.cpp) | Binary search + Rolling Hash |
| 04 | Minimum Window Substring (LC #76) | [Guide](hard/04-minimum-window-substring/04-minimum-window-substring.md) | [Code](hard/04-minimum-window-substring/04-minimum-window-substring.cpp) | [Raw Array](hard/04-minimum-window-substring/04-minimum-window-substring-array.cpp) | Two-map sliding window (`formed == req`) |
| 05 | LFU Cache (LC #460) | [Guide](hard/05-lfu-cache/05-lfu-cache.md) | [Code](hard/05-lfu-cache/05-lfu-cache.cpp) | [Raw Array](hard/05-lfu-cache/05-lfu-cache-array.cpp) | HashMap + per-frequency DLLs |
| 06 | Substring with Concatenation of All Words (LC #30) | [Guide](hard/06-substring-with-concatenation-of-all-words/06-substring-with-concatenation-of-all-words.md) | [Code](hard/06-substring-with-concatenation-of-all-words/06-substring-with-concatenation-of-all-words.cpp) | [Raw Array](hard/06-substring-with-concatenation-of-all-words/06-substring-with-concatenation-of-all-words-array.cpp) | Offset sliding window + word freq map |
| 07 | All O`one Data Structure (LC #432) | [Guide](hard/07-all-oone-data-structure/07-all-oone-data-structure.md) | [Code](hard/07-all-oone-data-structure/07-all-oone-data-structure.cpp) | [Raw Array](hard/07-all-oone-data-structure/07-all-oone-data-structure-array.cpp) | HashMap + $O(1)$ count-bucket DLL |
| 08 | Max Points on a Line (LC #149) | [Guide](hard/08-max-points-on-a-line/08-max-points-on-a-line.md) | [Code](hard/08-max-points-on-a-line/08-max-points-on-a-line.cpp) | [Raw Array](hard/08-max-points-on-a-line/08-max-points-on-a-line-array.cpp) | Anchor + normalized GCD slope map |
| 09 | Subarrays with K Different Integers (LC #992) | [Guide](hard/09-subarrays-with-k-different-integers/09-subarrays-with-k-different-integers.md) | [Code](hard/09-subarrays-with-k-different-integers/09-subarrays-with-k-different-integers.cpp) | [Raw Array](hard/09-subarrays-with-k-different-integers/09-subarrays-with-k-different-integers-array.cpp) | `atMost` vs. 1-pass 3-pointer window |
| 10 | Number of Submatrices That Sum to Target (LC #1074) | [Guide](hard/10-number-of-submatrices-that-sum-to-target/10-number-of-submatrices-that-sum-to-target.md) | [Code](hard/10-number-of-submatrices-that-sum-to-target/10-number-of-submatrices-that-sum-to-target.cpp) | [Raw Array](hard/10-number-of-submatrices-that-sum-to-target/10-number-of-submatrices-that-sum-to-target-array.cpp) | 2D->1D compression + prefix sum map |

---

## Compiling & Running Any Problem

```powershell
# Standard C++ (custom HashTable with std::vector / std::string)
g++ -std=c++17 -Wall -Wextra hashuh/easy/01-design-hashset-solved/01-design-hashset.cpp -o hashset.exe
.\hashset.exe

# Pure Raw-Array C++ (zero STL containers)
g++ -std=c++17 -Wall -Wextra hashuh/easy/01-design-hashset-solved/01-design-hashset-array.cpp -o hashset_raw.exe
.\hashset_raw.exe
```

---

## Companion Resources

- **Black-Box ADT Showcase:** [`hashuh/adt/`](adt/README.md) — Shared `HashTable` & `HashMap<K, V>` ADT header ([`hash_adt.hpp`](adt/hash_adt.hpp)) running identical LeetCode solutions on both Chaining and Probing backends
- **Repository Root:** [`HashbyHash`](../README.md) · [`hashnotes.md`](../hashnotes.md) · [`hash.cpp`](../hash.cpp)
- **Coursework Hub:** [`Data-Structures-Machine-Problems`](https://github.com/Llenoxinn/Data-Structures-Machine-Problems) (BST chaining in `hash.cpp` builds on [`MP 11`](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2011))
- **Sibling Playbook:** [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) — Heap & Priority Queue DSA/LeetCode Playbook
