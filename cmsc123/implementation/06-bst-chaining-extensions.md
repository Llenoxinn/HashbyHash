# Part 1 — 06. BST-Chained HashTable Extensions (`hash.cpp` Style)

- **Exam Style:** Part 1 — Implementation (directly extending your class's [`hash.cpp`](../../hash.cpp) `BST *table[MAX]`!)
- **Twists & Constraints:**
  Look closely at [`hash.cpp`](../../hash.cpp): each bucket `table[i]` holds a `BST*`, and `BST::~BST()` originally ran `while (root != nullptr) remove(root->data);`.
  Suppose on the exam, your professor adds these twists:
  1. **`BST::~BST()` (Direct Destructor — NO calling `remove()`!):** Free every node in $O(k)$ time (not $O(k \log k)$ or $O(k^2)$!) directly without calling `remove()` or any helper method.
  2. **`int HashTable::findMin()`:** Return the smallest key stored anywhere in the `HashTable` in **$O(\text{MAX} + \text{sum of left-spine heights})$** — do **NOT** do a full inorder traversal of every bucket!
  3. **`int HashTable::countInRange(int lo, int hi)`:** Count all keys $x$ with $\text{lo} \le x \le \text{hi}$ using **BST pruning** inside each bucket (skip left subtrees when `curr->data <= lo` and skip right subtrees when `curr->data >= hi`).
  4. **`int HashTable::maxBucketSize()`:** Return the maximum number of elements in any single bucket (useful for measuring worst-case bucket imbalance / collision load).

---

## How to Approach This on an Exam

### Twist 1: Why `while (root != nullptr) remove(root->data);` Is Slow — And How to Free a BST Directly in $O(k)$
In `hash.cpp`, calling `remove(root->data)` repeatedly deletes the root by hunting for its inorder successor over and over — taking $O(k \log k)$ average and **$O(k^2)$ worst case** on a skewed BST!
- **Direct Iterative Destructor (Using a `stack<Node*>` — zero recursion, zero calls to `remove()`):**
  1. If `root == nullptr`, return.
  2. Push `root` onto `stack<Node*> s`.
  3. While `!s.empty()`:
     - Pop `curr`.
     - If `curr->left != nullptr`, push `curr->left`.
     - If `curr->right != nullptr`, push `curr->right`.
     - `delete curr;`!
  4. Set `root = nullptr;`.
- **Alternative $O(1)$-Space Trick (Right-Rotation Spine Flattening — zero stack AND zero recursion!):**
  While `root != nullptr`: if `root->left != nullptr`, rotate `left` right (`Node *L = root->left; root->left = L->right; L->right = root; root = L;`); else delete `root` and advance `root = root->right;`! Every node is rotated at most once and deleted once -> **$O(k)$ time AND $O(1)$ space!** (This is also shown in `BST::destroyConstantSpace()` in the `.cpp` file in case the professor demands $O(1)$ space!)

### Twist 2: `HashTable::findMin()` — Why Hash Tables Aren't Globally Ordered
A classic trap: students try `return table[0]->findMin();`, forgetting that `hash(x) = x % MAX` scatters small numbers into **any** bucket (e.g., `-8` hashes to bucket `3`, `1` hashes to bucket `1`, `11` hashes to bucket `0`)!
- You **MUST** check all `MAX` buckets!
- **HOWEVER**, inside each individual non-empty `BST`, the minimum is strictly at the **leftmost node** (`while (curr->left != nullptr) curr = curr->left;`) — so you never visit right subtrees!

### Twist 3: `BST::countInRange(int lo, int hi)` With Pruning
When walking a BST iteratively with a `stack<Node*>`:
- If `curr->data >= lo && curr->data <= hi`, increment `count++`.
- **Only push `curr->left` if `curr->data > lo`** (if `curr->data <= lo`, every node in `curr->left` is strictly `< lo` -> prune the entire left subtree!).
- **Only push `curr->right` if `curr->data < hi`** (if `curr->data >= hi`, every node in `curr->right` is strictly `> hi` -> prune the entire right subtree!).

---

## Step-by-Step Trace: $O(1)$-Space BST Destructor (Right-Rotation Spine)

Suppose a bucket holds BST:
```text
      25
     /  \
   14    36
  /
 3
```
| Step | Action | Remaining Tree Structure |
| :-: | :--- | :--- |
| 1 | `root=25` has `left=14` -> rotate `14` up (`25->left = 14->right (null)`, `14->right = 25`, `root = 14`) | `3 <- 14 -> 25 -> 36` |
| 2 | `root=14` has `left=3` -> rotate `3` up (`14->left = null`, `3->right = 14`, `root = 3`) | `3 -> 14 -> 25 -> 36` (pure right spine!) |
| 3 | `root=3` has `left == null` -> delete `3`, advance `root = 14` | `14 -> 25 -> 36` |
| 4 | `root=14` has `left == null` -> delete `14`, advance `root = 25` | `25 -> 36` |
| 5 | `root=25` has `left == null` -> delete `25`, advance `root = 36` | `36` |
| 6 | `root=36` has `left == null` -> delete `36`, advance `root = null` | `nullptr` (ALL FREED in $O(k)$ time, $O(1)$ space!) |

---

## Common Exam Traps That Lose Points

1. **Assuming `findMin()` lives in `table[0]`:**
   - Modulo hashing destroys global order — you must take the minimum across all `MAX` buckets (skipping empty buckets!).
2. **Returning `0` or `INT_MAX` without checking empty buckets:**
   - Track `bool foundAny = false;` and initialize `bestMin` from the **first non-empty bucket** so negative keys or large keys never collide with a fake sentinel!
3. **Pruning with `>=` instead of `>` in `countInRange`:**
   - Since duplicates aren't stored in our BST, `curr->data > lo` safely prunes `left` when `curr->data == lo`. (If a variant *allowed* duplicates on the left, you would need `curr->data >= lo`!)

---

## Complexity Analysis

Let $n$ = total keys across all buckets, $m = \text{MAX}$, $h_i$ = height of bucket $i$'s BST:
- **`~BST()` (Right-Rotation Spine):** $O(k)$ time and **$O(1)$ extra space** -> `~HashTable()` is $O(n + m)$ time, $O(1)$ space!
- **`findMin()`:** $O(m + \sum h_i)$ — $O(m)$ average when $\alpha = O(1)$, $O(n + m)$ worst case (skewed bucket).
- **`countInRange(lo, hi)`:** $O(m + \sum (\text{visited nodes}))$ — prunes subtrees outside `[lo, hi]`.
- **`maxBucketSize()`:** $O(m)$ if each `BST` tracks `int count`, or $O(n + m)$ if traversing buckets.

---

## Implementation

- **C++ Solution:** [06-bst-chaining-extensions.cpp](06-bst-chaining-extensions.cpp)
