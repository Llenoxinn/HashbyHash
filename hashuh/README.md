# Hashuh — DSA & LeetCode Hashing Study Playbook

A C++ study collection of **22 classic Hashing & Hash Table problems** (8 Easy, 8 Medium, and 6 Hard), modeled after [`heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) to build **LeetCode pattern recognition**, collision-resolution intuition (**Open Hashing / Separate Chaining** vs. **Closed Hashing / Linear Probing**), and clean from-scratch C++ implementations.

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

## Easy Problems (8)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Design HashSet (LC #705) | [Guide](easy/01-design-hashset.md) | [Code](easy/01-design-hashset.cpp) | [Raw Array](easy/01-design-hashset-array.cpp) | Chaining vs. Linear Probing |
| 02 | Design HashMap (LC #706) | [Guide](easy/02-design-hashmap.md) | [Code](easy/02-design-hashmap.cpp) | [Raw Array](easy/02-design-hashmap-array.cpp) | Key-value collision resolution |
| 03 | Two Sum (LC #1) | [Guide](easy/03-two-sum.md) | [Code](easy/03-two-sum.cpp) | [Raw Array](easy/03-two-sum-array.cpp) | Complement lookup in $O(n)$ |
| 04 | Contains Duplicate (LC #217) | [Guide](easy/04-contains-duplicate.md) | [Code](easy/04-contains-duplicate.cpp) | [Raw Array](easy/04-contains-duplicate-array.cpp) | HashSet membership check |
| 05 | Valid Anagram (LC #242) | [Guide](easy/05-valid-anagram.md) | [Code](easy/05-valid-anagram.cpp) | [Raw Array](easy/05-valid-anagram-array.cpp) | Direct-address frequency table |
| 06 | Isomorphic Strings (LC #205) | [Guide](easy/06-isomorphic-strings.md) | [Code](easy/06-isomorphic-strings.cpp) | [Raw Array](easy/06-isomorphic-strings-array.cpp) | Bijective two-way mapping |
| 07 | Happy Number (LC #202) | [Guide](easy/07-happy-number.md) | [Code](easy/07-happy-number.cpp) | [Raw Array](easy/07-happy-number-array.cpp) | HashSet state cycle detection |
| 08 | Intersection of Two Arrays (LC #349) | [Guide](easy/08-intersection-of-two-arrays.md) | [Code](easy/08-intersection-of-two-arrays.cpp) | [Raw Array](easy/08-intersection-of-two-arrays-array.cpp) | Set membership + consume-on-match |

---

## Medium Problems (8)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Group Anagrams (LC #49) | [Guide](medium/01-group-anagrams.md) | [Code](medium/01-group-anagrams.cpp) | [Raw Array](medium/01-group-anagrams-array.cpp) | Canonical 26-count key hashing |
| 02 | Subarray Sum Equals K (LC #560) | [Guide](medium/02-subarray-sum-equals-k.md) | [Code](medium/02-subarray-sum-equals-k.cpp) | [Raw Array](medium/02-subarray-sum-equals-k-array.cpp) | Prefix sum + frequency HashMap |
| 03 | Longest Consecutive Sequence (LC #128) | [Guide](medium/03-longest-consecutive-sequence.md) | [Code](medium/03-longest-consecutive-sequence.cpp) | [Raw Array](medium/03-longest-consecutive-sequence-array.cpp) | HashSet sequence-start check |
| 04 | Insert Delete GetRandom O(1) (LC #380) | [Guide](medium/04-insert-delete-getrandom-o1.md) | [Code](medium/04-insert-delete-getrandom-o1.cpp) | [Raw Array](medium/04-insert-delete-getrandom-o1-array.cpp) | HashMap + array swap-with-last |
| 05 | Longest Substring Without Repeating Characters (LC #3) | [Guide](medium/05-longest-substring-without-repeating-characters.md) | [Code](medium/05-longest-substring-without-repeating-characters.cpp) | [Raw Array](medium/05-longest-substring-without-repeating-characters-array.cpp) | Sliding window + last-seen jump |
| 06 | Top K Frequent Elements (LC #347) | [Guide](medium/06-top-k-frequent-elements.md) | [Code](medium/06-top-k-frequent-elements.cpp) | [Raw Array](medium/06-top-k-frequent-elements-array.cpp) | Frequency HashMap + bucket sort |
| 07 | Contiguous Array (LC #525) | [Guide](medium/07-contiguous-array.md) | [Code](medium/07-contiguous-array.cpp) | [Raw Array](medium/07-contiguous-array-array.cpp) | Prefix balance + earliest-index map |
| 08 | Valid Sudoku (LC #36) | [Guide](medium/08-valid-sudoku.md) | [Code](medium/08-valid-sudoku.cpp) | [Raw Array](medium/08-valid-sudoku-array.cpp) | Multi-constraint composite hashing |

---

## Hard Problems (6)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | LRU Cache (LC #146) | [Guide](hard/01-lru-cache.md) | [Code](hard/01-lru-cache.cpp) | [Raw Array](hard/01-lru-cache-array.cpp) | HashMap + Doubly Linked List |
| 02 | First Missing Positive (LC #41) | [Guide](hard/02-first-missing-positive.md) | [Code](hard/02-first-missing-positive.cpp) | [Raw Array](hard/02-first-missing-positive-array.cpp) | In-place index-as-hash swap |
| 03 | Longest Duplicate Substring (LC #1044) | [Guide](hard/03-longest-duplicate-substring.md) | [Code](hard/03-longest-duplicate-substring.cpp) | [Raw Array](hard/03-longest-duplicate-substring-array.cpp) | Binary search + Rolling Hash |
| 04 | Minimum Window Substring (LC #76) | [Guide](hard/04-minimum-window-substring.md) | [Code](hard/04-minimum-window-substring.cpp) | [Raw Array](hard/04-minimum-window-substring-array.cpp) | Two-map sliding window (`formed == req`) |
| 05 | LFU Cache (LC #460) | [Guide](hard/05-lfu-cache.md) | [Code](hard/05-lfu-cache.cpp) | [Raw Array](hard/05-lfu-cache-array.cpp) | HashMap + per-frequency DLLs |
| 06 | Substring with Concatenation of All Words (LC #30) | [Guide](hard/06-substring-with-concatenation-of-all-words.md) | [Code](hard/06-substring-with-concatenation-of-all-words.cpp) | [Raw Array](hard/06-substring-with-concatenation-of-all-words-array.cpp) | Offset sliding window + word freq map |

---

## Compiling & Running Any Problem

```powershell
# Standard C++ (custom HashTable with std::vector / std::string)
g++ -std=c++17 -Wall -Wextra hashuh/easy/01-design-hashset.cpp -o hashset.exe
.\hashset.exe

# Pure Raw-Array C++ (zero STL containers)
g++ -std=c++17 -Wall -Wextra hashuh/easy/01-design-hashset-array.cpp -o hashset_raw.exe
.\hashset_raw.exe
```

---

## Companion Resources

- **Repository Root:** [`HashbyHash`](../README.md) · [`hashnotes.md`](../hashnotes.md) · [`hash.cpp`](../hash.cpp)
- **Coursework Hub:** [`Data-Structures-Machine-Problems`](https://github.com/Llenoxinn/Data-Structures-Machine-Problems) (BST chaining in `hash.cpp` builds on [`MP 11`](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2011))
- **Sibling Playbook:** [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) — Heap & Priority Queue DSA/LeetCode Playbook
