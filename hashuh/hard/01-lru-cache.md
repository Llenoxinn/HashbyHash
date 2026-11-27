# 01. LRU Cache (LeetCode #146)

- **Difficulty:** Hard (Design Abstraction)
- **Reference:** [LeetCode 146 — LRU Cache](https://leetcode.com/problems/lru-cache/)

---

## Problem Statement

Design a Least Recently Used (LRU) cache supporting `get(key)` and `put(key, value)` in $O(1)$ average time, evicting the least recently used key when capacity is exceeded.

---

## Pattern Recognition & Intuition

- **HashMap alone** gives $O(1)$ lookup, but doesn't track recency order.
- **Doubly Linked List alone** tracks recency order ($O(1)$ move-to-front and tail eviction), but lookup takes $O(n)$.
- **Combined Abstraction:** Map `key -> list node index`. On `get` or `put` hit, unlink the node and move it right after `head`. On capacity overflow, evict `tail->prev` in $O(1)$.

---

## Time & Space Complexity

- **Time Complexity:** $O(1)$ average for both `get` and `put`.
- **Space Complexity:** $O(\text{capacity})$.

---

## Implementations

- **Standard C++:** [01-lru-cache.cpp](01-lru-cache.cpp)
- **Pure Raw-Array C++:** [01-lru-cache-array.cpp](01-lru-cache-array.cpp)
