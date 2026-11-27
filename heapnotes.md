# Hashing & Hash Table Class Notes

## Motivation
If we can associate an index in an array directly to each element, operations like **search** can run in **constant time** $O(1)$.

Example array and indices:
```text
Values:  39  14  54  31  30  44   6  20  112  87  62  518  77
Index:    0   1   2   3   4   5   6   7    8   9  10   11  12
```

---

## Hash Table Basics
- **Storage:** An array is used for storage.
- **Core Operations:**
  - `insert`
  - `search`
  - `delete`
- **Basic Hash Function:**
  $$\text{index} = \text{item} \bmod 13$$
  For example: `39 % 13 = 0`

---

## Collisions & The Birthday Paradox
What happens if other items also have the same remainder (divisibility)?

- **Birthday Paradox:** If you meet a stranger, what is the probability you share the same birthday?
- **Birthday Paradox in Hashing:** If a hash function uniformly outputs a value between `1` and `365` for any input, the probability that two hashes collide in a set of just **23 values** is **50%**.

---

## Collision (Conflict) Resolution

### 1. Linear Probing (Closed Hashing)
- Move along the array looking for an available space — probe the next available position until an open slot is found.
- **Wrap around** to the beginning of the array even when passing the last index (e.g. index `12` wraps back to `0`).
- Sentinel value idea: `double inf = std::numeric_limits<double>::infinity();`
- **When to stop searching:** Keep probing until reaching the first empty (`inf`) slot after the elements.

### 2. Chaining (Open Hashing)
- Store a collection (e.g., a linked list, or a BST as in `hash.cpp`) of elements at each index.
- Conceptually: **an array of linked lists**.
- **Search:** Compute the hash function to find the bucket index, then traverse the linked list (or tree) at that bucket.
