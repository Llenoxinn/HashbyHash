# Hashuh — DSA & LeetCode Hashing Study Playbook

A C++ study collection of **11 classic Hashing & Hash Table problems** (Easy, Medium, and Hard), modeled after [`heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) to build **LeetCode pattern recognition**, collision-resolution intuition (**Open Hashing / Separate Chaining** vs. **Closed Hashing / Linear Probing**), and clean from-scratch C++ implementations.

Every problem provides **two standalone C++ solutions**:
1. **Standard C++ (`<slug>.cpp`)**: Implements its own custom `HashSet`, `HashMap`, or hashing logic from scratch (no `std::unordered_map` or `std::unordered_set`) using `std::vector` / `std::string` where helpful.
2. **Pure Raw-Array C++ (`<slug>-array.cpp`)**: Zero STL containers (`vector`, `list`, `map`, `set`, `queue`, `algorithm`, `string`) — uses fixed-size raw arrays (`#define MAX ...`, `int keys[MAX]`, `int state[MAX]`, `int arr[], int n`) directly matching [`hash.cpp`](../hash.cpp).

All `.cpp` solutions:
- Use **no global variables**, **no `const`**, **no `static`**, and **no `Node*` parameters** in helper methods.
- Compile cleanly with `g++ -std=c++17 -Wall -Wextra` and include runnable `main()` test cases.

---

## LeetCode Pattern Recognition Cheat Sheet

When reading a problem prompt, look for these triggers:

| Pattern | Prompt Triggers | Hashing Strategy |
| :--- | :--- | :--- |
| **1. Direct Hash Table Design** | *"Design HashSet"*, *"Design HashMap"*, *"Handle collisions"* | **Open Hashing (Chaining)** with bucket lists/BSTs, or **Closed Hashing (Linear Probing)** with `EMPTY` / `DELETED` tombstones. |
| **2. Complement & Membership** | *"Two numbers sum to target"*, *"Contains duplicate"*, *"Seen before"* | **HashMap** (`val -> index`) or **HashSet** for $O(1)$ lookup while scanning once. |
| **3. Canonical Signature Grouping** | *"Group anagrams"*, *"Group shifted strings"*, *"Isomorphic"* | Convert each item into a **canonical key** (e.g., 26-letter frequency signature) and bucket matching items. |
| **4. Prefix Sum + Frequency Map** | *"Subarray sum equals K"*, *"Count subarrays with target"* | Store seen `prefixSum -> count`; at each step check `currSum - K`. |
| **5. Boundary / Sequence Start** | *"Longest consecutive sequence"*, *"O(n) unsorted range"* | Put all elements in a **HashSet**; only expand forward when `x - 1` is absent. |
| **6. HashMap + Structure Abstraction** | *"LRU Cache"*, *"Insert Delete GetRandom O(1)"* | Pair a **HashMap** ($O(1)$ key lookup) with a **Doubly Linked List** (eviction order) or **Dynamic Array** (swap-with-last removal). |
| **7. In-Place & Rolling Hash** | *"First missing positive in O(1) space"*, *"Duplicate substring"* | **Cyclic index placement** (`nums[i]` at `nums[i] - 1`) or **Polynomial Rolling Hash** (Rabin-Karp) + collision check. |

---

## Easy Problems (4)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Design HashSet (LC #705) | [Guide](easy/01-design-hashset.md) | [Code](easy/01-design-hashset.cpp) | [Raw Array](easy/01-design-hashset-array.cpp) | Chaining vs. Linear Probing |
| 02 | Design HashMap (LC #706) | [Guide](easy/02-design-hashmap.md) | [Code](easy/02-design-hashmap.cpp) | [Raw Array](easy/02-design-hashmap-array.cpp) | Key-value collision resolution |
| 03 | Two Sum (LC #1) | [Guide](easy/03-two-sum.md) | [Code](easy/03-two-sum.cpp) | [Raw Array](easy/03-two-sum-array.cpp) | Complement lookup in $O(n)$ |
| 04 | Contains Duplicate (LC #217) | [Guide](easy/04-contains-duplicate.md) | [Code](easy/04-contains-duplicate.cpp) | [Raw Array](easy/04-contains-duplicate-array.cpp) | HashSet membership check |

---

## Medium Problems (4)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Group Anagrams (LC #49) | [Guide](medium/01-group-anagrams.md) | [Code](medium/01-group-anagrams.cpp) | [Raw Array](medium/01-group-anagrams-array.cpp) | Canonical 26-count key hashing |
| 02 | Subarray Sum Equals K (LC #560) | [Guide](medium/02-subarray-sum-equals-k.md) | [Code](medium/02-subarray-sum-equals-k.cpp) | [Raw Array](medium/02-subarray-sum-equals-k-array.cpp) | Prefix sum + frequency HashMap |
| 03 | Longest Consecutive Sequence (LC #128) | [Guide](medium/03-longest-consecutive-sequence.md) | [Code](medium/03-longest-consecutive-sequence.cpp) | [Raw Array](medium/03-longest-consecutive-sequence-array.cpp) | HashSet sequence-start check |
| 04 | Insert Delete GetRandom O(1) (LC #380) | [Guide](medium/04-insert-delete-getrandom-o1.md) | [Code](medium/04-insert-delete-getrandom-o1.cpp) | [Raw Array](medium/04-insert-delete-getrandom-o1-array.cpp) | HashMap + array swap-with-last |

---

## Hard Problems (3)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | LRU Cache (LC #146) | [Guide](hard/01-lru-cache.md) | [Code](hard/01-lru-cache.cpp) | [Raw Array](hard/01-lru-cache-array.cpp) | HashMap + Doubly Linked List |
| 02 | First Missing Positive (LC #41) | [Guide](hard/02-first-missing-positive.md) | [Code](hard/02-first-missing-positive.cpp) | [Raw Array](hard/02-first-missing-positive-array.cpp) | In-place index-as-hash swap |
| 03 | Longest Duplicate Substring (LC #1044) | [Guide](hard/03-longest-duplicate-substring.md) | [Code](hard/03-longest-duplicate-substring.cpp) | [Raw Array](hard/03-longest-duplicate-substring-array.cpp) | Binary search + Rolling Hash |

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
