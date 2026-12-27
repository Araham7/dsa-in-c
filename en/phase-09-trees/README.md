# Phase 9 — Trees

> **Goal of this phase:** master the most important non-linear data structure, in pure C.
> You will learn binary trees and every way to traverse them, then binary search trees (BST) and how to
> keep them balanced (AVL). After that come **heaps** (priority queues), **tries** (prefix trees), and the
> two range-query workhorses: the **segment tree** and the **Fenwick tree**. Trees are where
> recursion (Phase 4) really pays off.
>
> **Estimated time:** 2.5–3 weeks (this is the biggest phase; take it in parts A → E)
>
> **Prerequisites:** Phase 4 (recursion), Phase 6 (pointers, linked lists), Phase 7 (stacks, queues, BFS).

---

## How to use this folder

```
phase-09-trees/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions + tree_util.h (shared helpers), all verified
└── Makefile             <- make / make test / make clean
```

`solutions/tree_util.h` gives you `Node`, `new_node`, `tree_free`, `tree_from_level` (build a tree from
`{3, 9, 20, NIL, NIL, 15, 7}` like LeetCode does), `tree_print`, and random tree generators for tests.
Read it first.

---

## Table of Contents

**Part A — Binary trees**
1. [What is a tree?](#1-what-is-a-tree)
2. [Binary trees in C](#2-binary-trees-in-c)
3. [The recursive pattern](#3-the-recursive-pattern)
4. [Traversals: pre, in, post, level](#4-traversals)
5. [Traversals without recursion (and Morris)](#5-iterative-traversals)
6. [Building and serialising trees](#6-building-and-serialising)
7. ["Return one thing, record another": diameter, path sum](#7-return-one-record-another)
8. [Lowest common ancestor](#8-lowest-common-ancestor)

**Part B — Binary search trees**

9. [BST: search and insert](#9-bst-search-and-insert)
10. [BST delete](#10-bst-delete)
11. [Order queries: k-th, floor, ceil, range](#11-order-queries)
12. [Why balance matters](#12-why-balance-matters)
13. [AVL trees and rotations](#13-avl-trees)

**Part C — Heaps**

14. [Binary heap in an array](#14-binary-heap)
15. [Heap applications](#15-heap-applications)

**Part D — Tries**

16. [Trie (prefix tree)](#16-trie)

**Part E — Range queries**

17. [Segment tree](#17-segment-tree)
18. [Lazy propagation](#18-lazy-propagation)
19. [Fenwick tree (BIT)](#19-fenwick-tree)
20. [Which range structure?](#20-which-range-structure)

**Part F — More shapes**

21. [N-ary trees and expression trees](#21-n-ary-and-expression-trees)
22. [Summary and common bugs](#22-summary-and-common-bugs)
23. [Phase 9 checklist](#23-phase-9-checklist)

---

# Part A — Binary trees

## 1. What is a tree?

> A **tree** is a set of **nodes** connected by **edges**, with one special node called the **root**.
> Every other node has exactly **one parent**, and there are **no cycles**.

> 🏠 **Real-life example:** a family tree, a company org chart (CEO at the root), or the folders on your
> laptop (`C:\` at the root, files at the leaves).

```mermaid
flowchart TD
    R["A (root, depth 0)"] --> B["B (depth 1)"]
    R --> C["C (depth 1)"]
    B --> D["D (leaf)"]
    B --> E["E"]
    C --> F["F (leaf)"]
    E --> G["G (leaf, depth 3)"]
```

| Term | Meaning (for the tree above) |
|------|------------------------------|
| root | the top node, with no parent (A) |
| parent / child | B is the parent of D and E |
| siblings | children of the same parent (D, E) |
| leaf | a node with no children (D, F, G) |
| internal node | has at least one child (A, B, C, E) |
| depth of a node | edges from the root (depth of G = 3) |
| height of a tree | the longest root-to-leaf path. In this course: counted in **nodes** (here 4), and empty tree = 0. Some books count edges; always check. |
| subtree | a node together with all its descendants |
| ancestor / descendant | A is an ancestor of G; G is a descendant of A |

A tree with **n nodes has n − 1 edges** (every node except the root has one edge to its parent).

---

## 2. Binary trees in C

📄 Example: `examples/01_binary_tree_basics.c`

A **binary tree** is one where every node has at most two children, **left** and **right**.

```c
typedef struct Node {
    int val;
    struct Node *left, *right;    // NULL = no child
} Node;
```

| Shape | Meaning | Height for n nodes |
|-------|---------|--------------------|
| **full** | every node has 0 or 2 children | — |
| **complete** | every level is full except possibly the last, which fills from the left | ⌊log₂ n⌋ + 1 |
| **perfect** | all leaves at the same depth (2^h − 1 nodes) | log₂(n+1) |
| **balanced** | the two subtree heights of every node differ by at most 1 | O(log n) |
| **degenerate** | every node has one child, so it's really a linked list | n |

Height decides speed: most tree operations cost **O(height)**. That is O(log n) for a balanced tree
and O(n) for a chain. Example 01 shows that inserting 10 sorted keys into a plain BST builds a chain
of height 10.

---

## 3. The recursive pattern

A tree is defined recursively: *a tree is either empty, or a node with a left tree and a right tree*.
So almost every tree function has the same three lines:

```c
int f(Node *t) {
    if (t == NULL) return BASE;                 // the answer for an empty tree
    int a = f(t->left), b = f(t->right);        // trust recursion for the subtrees
    return COMBINE(t->val, a, b);               // build this node's answer
}
```

| Function | BASE | COMBINE |
|----------|------|---------|
| size | 0 | 1 + a + b |
| height | 0 | 1 + max(a, b) |
| sum | 0 | val + a + b |
| count leaves | 0 | (no children) ? 1 : a + b |
| mirror / invert | NULL | swap the children |
| equal(s, t) | both NULL? | same val && equal(lefts) && equal(rights) |

> 🏠 **Real-life example:** "How many people work under the CEO?" Ask each direct report how many work
> under *them*, add the answers, then add 1 for each report. Nobody needs to see the whole company.

> ⚠️ **Free a tree in post-order** (children first, then the node). If you free the parent first,
> you can no longer reach its children.

---

## 4. Traversals

📄 Example: `examples/02_traversals.c`

```mermaid
flowchart TD
    F["F"] --> B["B"]
    F --> G["G"]
    B --> A["A"]
    B --> D["D"]
    G --> GX[" "]
    G --> I["I"]
    D --> C["C"]
    D --> E["E"]
    I --> H["H"]
    I --> IX[" "]
    style GX fill:none,stroke:none
    style IX fill:none,stroke:none
```

| Traversal | Order | Result | Typical use |
|-----------|-------|--------|-------------|
| **pre-order** | Node, Left, Right | F B A D C E G I H | copy or serialise a tree; print a folder listing |
| **in-order** | Left, Node, Right | A B C D E F G H I | **a BST in sorted order** |
| **post-order** | Left, Right, Node | A C E D B H I G F | free a tree; compute sizes and heights; evaluate expressions |
| **level order** | depth by depth (BFS) | F B G A D I C E H | print by levels; shortest depth; right-side view |

The three depth-first traversals differ only in **where the visit line goes**:

```c
void dfs(Node *t) {
    if (!t) return;
    /* visit here -> PRE-order  */
    dfs(t->left);
    /* visit here -> IN-order   */
    dfs(t->right);
    /* visit here -> POST-order */
}
```

**Level order** uses a **queue** (Phase 7). To handle one level at a time, read the queue size at the
start of each level. That's the trick behind zigzag order, right-side view, and level averages.

> 🏠 **Real-life example:** reading a book's table of contents is pre-order: chapter, then its sections,
> then the next chapter. Announcing exam results school-wide, then class-wide, then section-wide is level order.

---

## 5. Iterative traversals

📄 Example: `examples/03_iterative_traversals.c`

Recursion depth equals the tree height. For a degenerate tree with 1,000,000 nodes, that crashes the
call stack, and embedded systems often have only a few KB of stack. Every traversal can be done with an
**explicit stack** instead:

```mermaid
flowchart TD
    S["cur = root"] --> L{"cur != NULL?"}
    L -- Yes --> P["push cur<br/>cur = cur->left"]
    P --> L
    L -- No --> E{"stack empty?"}
    E -- Yes --> D["done"]
    E -- No --> V["cur = pop<br/>VISIT cur<br/>cur = cur->right"]
    V --> L
```

- **Pre-order**: pop, visit, push the **right** child and then the **left** (so left comes out first).
- **Post-order**: one stack plus a `last_visited` pointer. Visit a node only after its right subtree is done.
- **Morris in-order** uses **O(1) extra memory**. Before going left, it makes the in-order predecessor's
  empty `right` pointer point back to the current node (a "thread"). When it arrives back through that
  thread, it removes it. The tree is left exactly as it was.

> ⚠️ Lesson from example 03: the first version sized its stack with the **recursive** `tree_size()`,
> and that crashed on a 200,000-node chain. That was the very thing it was trying to avoid. Use a growable stack.

---

## 6. Building and serialising

📄 Examples: `examples/04_build_from_traversals.c`, `examples/15_serialize_tree.c`

**From pre-order + in-order** (distinct values):
1. The first pre-order value is the **root**.
2. Find the root in the in-order sequence. Everything to its left is the left subtree, and everything to its right is the right subtree.
3. Recurse on both sides. A value → index lookup table makes it O(n).

```
pre = 3 9 20 15 7        root = 3
in  = 9 | 3 | 15 20 7    left = {9}, right = {15, 20, 7}
```

One traversal on its own can't fix the shape, because many trees share the same pre-order. Pre-order **with
null markers** can, and that's how you **serialise** a tree to text:

```
        1
       / \        "1 2 # # 3 4 # # 5 # #"
      2   3
         / \
        4   5
```

Reading it back uses the same recursion as writing it: read a token; `#` means NULL; otherwise make a node,
read its left subtree, then its right subtree.

---

## 7. Return one, record another

📄 Example: `examples/18_diameter_path_sum.c`

Some answers are about a path that **passes through** a node and bends there. These paths can't be
returned to the parent, because a parent can only extend a path going **downward**. So each call does two jobs:

```mermaid
flowchart LR
    C["call on node t"] --> L["l = result(left)<br/>r = result(right)"]
    L --> R["RECORD in a global best:<br/>path bending at t<br/>(uses l AND r)"]
    L --> T["RETURN to parent:<br/>best path going down from t<br/>(uses max of l, r)"]
```

| Problem | Record | Return |
|---------|--------|--------|
| diameter (edges) | `l + r` | `1 + max(l, r)` (height) |
| max path sum | `val + max(0,l) + max(0,r)` | `val + max(0, max(l, r))` |
| longest same-value path | the two arms of the same value | the longer arm |
| balanced? | (fail if \|l − r\| > 1) | height, or −1 for "unbalanced" |

That's one pass and O(n). The naive way ("compute the height at every node") is O(n²).

---

## 8. Lowest common ancestor

📄 Example: `examples/14_lca.c`

The **LCA** of u and v is the deepest node that has both of them in its subtree.

> 🏠 **Real-life example:** the nearest common boss of two employees; the common parent folder of
> `/home/user/a.txt` and `/home/user/docs/b.txt`, which is `/home/user`; the merge base of two git branches.

- **One query in a binary tree:** recurse. If this node is u or v, return it. If the left and right recursive
  calls both find something, this node is the LCA. Otherwise pass up whichever side found something. O(n).
- **One query in a BST:** walk down from the root. If both keys are smaller, go left; if both are bigger,
  go right; otherwise you've found it. O(height).
- **Many queries:** use **binary lifting**. Store `up[j][x]` = the 2ʲ-th ancestor of x. Lift the deeper node to the
  same depth, then jump both nodes by decreasing powers of two while they stay different. O(log n) per query.

---

# Part B — Binary search trees

## 9. BST search and insert

📄 Example: `examples/05_bst_basics.c`

> **BST rule:** for **every** node, all keys in the left subtree are smaller than the node, and all keys in the
> right subtree are larger. An in-order traversal therefore gives the keys **sorted**.

> 🏠 **Real-life example:** the "higher or lower" number-guessing game. Each answer throws away one side,
> which is binary search (Phase 5) stored as a tree.

```mermaid
flowchart TD
    S["t = root"] --> N{"t == NULL?"}
    N -- Yes --> NF["not found<br/>(insert would go here)"]
    N -- No --> Q{"key vs t->val"}
    Q -- "equal" --> F["found"]
    Q -- "smaller" --> GL["t = t->left"]
    Q -- "bigger" --> GR["t = t->right"]
    GL --> N
    GR --> N
```

Search, insert, min (go left until you can't) and max (go right) are all **O(height)**.
Decide on a duplicates policy up front: ignore them, keep a count per node, or always send them right.

---

## 10. BST delete

```mermaid
flowchart TD
    D["delete node z"] --> C{"how many children?"}
    C -- "0 (leaf)" --> A["just remove it"]
    C -- "1" --> B["its child takes its place"]
    C -- "2" --> S["find the SUCCESSOR s<br/>(smallest key in z's right subtree)"]
    S --> S2["copy s's key into z"]
    S2 --> S3["delete s from the right subtree<br/>(s has no left child: case 0 or 1)"]
```

```
delete 50:      50                60
               /  \              /  \
             30    70    ->    30    70
                  /  \                 \
                60    80                80
```

Write delete recursively so that it **returns the new root of the subtree**: `t->left = del(t->left, key)`.
Then you never need parent pointers or special cases for the root.

---

## 11. Order queries

📄 Example: `examples/06_bst_queries.c`

These are questions a **hash table can't answer** (Phase 8), but a BST answers in O(height):

| Query | Idea |
|-------|------|
| is it a valid BST? | pass the allowed range `(lo, hi)` down; left child gets `(lo, val)`, right gets `(val, hi)` |
| k-th smallest | in-order walk, stop at the k-th visit (or store subtree sizes for O(height)) |
| floor(x): largest key ≤ x | going right remembers a candidate, going left doesn't |
| ceil(x): smallest key ≥ x | the mirror image |
| keys in [lo, hi] | skip the left subtree when val ≤ lo, and the right one when val ≥ hi |
| successor of a node | the minimum of its right subtree, else the nearest ancestor you reached by going left |

> ⚠️ **The classic validation bug:** checking only a node against its own children. In the tree
> `10 → (5, 15 → (6, 20))`, the 6 is fine as the left child of 15, but it sits in the **right** subtree of 10
> and 6 < 10. You must pass the bounds down the whole tree.

---

## 12. Why balance matters

| Insert order | Plain BST height (n = 100,000) |
|--------------|-------------------------------|
| random | about 50 (expected ≈ 2.99 log₂ n) |
| **sorted** | **100,000** (a linked list; every operation is O(n)) |
| AVL, any order | **17** (≤ 1.44 log₂ n, guaranteed) |

Real data is often nearly sorted: timestamps, IDs, sensor readings. That makes a plain BST
**dangerous**. A **self-balancing** tree fixes its shape after every change:

| Balanced tree | Idea | Used in |
|---------------|------|---------|
| **AVL** | subtree heights differ by ≤ 1; rotate to fix | lookup-heavy workloads |
| Red-black | colouring rules; height ≤ 2 log₂ n; fewer rotations | Linux kernel (`rbtree.h`), C++ `std::map`, Java `TreeMap` |
| B-tree / B+ tree | many keys per node, so the tree is very shallow | databases, file systems |
| Treap / skip list | randomness keeps them balanced on average | competitive programming, Redis |

---

## 13. AVL trees

📄 Example: `examples/07_avl_tree.c`

Each node stores its **height**. The **balance factor** is `height(left) − height(right)`, and it must stay in **{−1, 0, +1}**.
After an insert or delete, walk back up. Wherever the balance becomes ±2, fix it with a **rotation**:

```mermaid
flowchart LR
    subgraph Before["before: rotate RIGHT at y"]
        Y["y"] --> X["x"]
        Y --> C1["C"]
        X --> A1["A"]
        X --> B1["B"]
    end
    subgraph After["after"]
        X2["x"] --> A2["A"]
        X2 --> Y2["y"]
        Y2 --> B2["B"]
        Y2 --> C2["C"]
    end
    Before --> After
```

The in-order sequence `A x B y C` is unchanged, so the tree is still a valid BST, and only 3 pointers change.

| Case | Where the extra height is | Fix |
|------|---------------------------|-----|
| **LL** | left child's left subtree | rotate right at the node |
| **RR** | right child's right subtree | rotate left |
| **LR** | left child's **right** subtree | rotate left at the child, then right at the node |
| **RL** | right child's **left** subtree | rotate right at the child, then left at the node |

```c
static AVL *rebalance(AVL *t) {
    fix_height(t);
    if (balance(t) > 1)  { if (balance(t->left)  < 0) t->left  = rot_left(t->left);   return rot_right(t); }
    if (balance(t) < -1) { if (balance(t->right) > 0) t->right = rot_right(t->right); return rot_left(t);  }
    return t;
}
```

Call `rebalance` on the way back up from every recursive insert or delete. Example 07 inserts
1..100,000 in sorted order and the height is **17**. The checker verifies the BST order, the stored heights and
the balance factor of every node.

---

# Part C — Heaps

## 14. Binary heap

📄 Example: `examples/08_binary_heap.c`

A **min-heap** is a **complete** binary tree where every parent ≤ its children, so the smallest element is always at the root.
Because it's complete, it fits in a plain **array** without any pointers:

```
index:   0   1   2   3   4   5
value: [ 1 | 3 | 2 | 5 | 9 | 8 ]       parent(i) = (i−1)/2
                                        left(i)   = 2i+1
        1                               right(i)  = 2i+2
      /   \
     3     2
    / \   /
   5   9 8
```

```mermaid
flowchart TD
    P["push(x): put x at a[n], n++"] --> U{"x < parent?"}
    U -- Yes --> S["swap with parent<br/>(sift UP)"]
    S --> U
    U -- No --> D1["done: O(log n)"]
    Q["pop(): answer = a[0]<br/>a[0] = a[n-1], n--"] --> W{"bigger than<br/>the smaller child?"}
    W -- Yes --> T["swap with the smaller child<br/>(sift DOWN)"]
    T --> W
    W -- No --> D2["done: O(log n)"]
```

| Operation | Cost |
|-----------|------|
| peek min | O(1) |
| push / pop | O(log n) |
| **heapify** an array (sift down from the last parent to index 0) | **O(n)**, not O(n log n): most nodes are near the bottom and sift only a little |
| heapsort (max-heap, swap the max to the end, repeat) | O(n log n), in place, not stable |

> 🏠 **Real-life example:** a hospital emergency room. The most urgent patient is seen next, whenever they arrived.
> An operating-system scheduler picking the highest-priority task works the same way.

A heap is **not** sorted. You can only get the minimum quickly. Searching for an arbitrary value is still O(n).

---

## 15. Heap applications

📄 Example: `examples/09_heap_applications.c`

| Problem | Heap trick | Cost |
|---------|-----------|------|
| k largest of a stream | keep a **min**-heap of size k; its root is the k-th largest | O(n log k), O(k) memory |
| merge k sorted lists | heap of the k front elements | O(N log k) |
| running median | **max**-heap for the lower half + **min**-heap for the upper half, with sizes within 1 | O(log n) per add, O(1) per median |
| Dijkstra, Prim (Phase 10) | always expand the cheapest frontier node | O(E log V) |
| scheduling / event simulation | the next event by time | O(log n) per event |

> 💡 In C you have no `priority_queue`. A max-heap is just a min-heap of **negated** values,
> and extra data can be packed into the key (example 09 packs value, list id and index into one `long long`).

---

# Part D — Tries

## 16. Trie

📄 Example: `examples/10_trie.c`

A **trie** stores strings character by character. Every node has up to 26 children (for lowercase words)
and a flag that marks "a word ends here". Words that share a prefix share a path.

```mermaid
flowchart TD
    R["root"] --> C["c"]
    R --> D["d"]
    C --> CA["a"]
    CA --> CAT["t ●"]
    CA --> CAR["r ●"]
    CAR --> CARD["d ●"]
    CAR --> CARE["e ●"]
    D --> DO["o ●"]
    DO --> DOV["v"]
    DOV --> DOVE["e ●"]
```

`●` marks the end of a word. This trie holds cat, car, card, care, do and dove.

| Operation | Cost |
|-----------|------|
| insert / search / starts_with | **O(length of the word)**, however many words are stored |
| count the words with a prefix | O(prefix length), if each node keeps a `pass` count |
| autocomplete | walk to the prefix, then DFS; children in a–z order give alphabetical output |

> 🏠 **Real-life example:** your phone keyboard's word suggestions; a dictionary's thumb index; an internet router
> finding the longest matching IP prefix (a **binary trie** on address bits).

Memory is the cost: 26 pointers per node. For bigger alphabets use a hash map per node, or a
sorted child list. A **binary trie** (two children, 0 and 1, one level per bit) solves "maximum XOR of two numbers"
in O(32) per query (problem 30).

---

# Part E — Range queries

## 17. Segment tree

📄 Example: `examples/11_segment_tree.c`

The problem: an array changes often, and you often ask for the sum or minimum of `a[l..r]`.

| Approach | Update | Range query |
|----------|--------|-------------|
| plain array | O(1) | O(n) |
| prefix sums (Phase 3) | O(n) | O(1) |
| **segment tree** | **O(log n)** | **O(log n)** |

Each node stores the answer for a segment, and its two children split that segment in half:

```mermaid
flowchart TD
    A["[0..7] sum 36"] --> B["[0..3] sum 10"]
    A --> C["[4..7] sum 26"]
    B --> D["[0..1] 3"]
    B --> E["[2..3] 7"]
    C --> F["[4..5] 11"]
    C --> G["[6..7] 15"]
    D --> H["a0=1"]
    D --> I["a1=2"]
```

It's stored like a heap: node `v` has children `2v` and `2v+1`, the root is 1, and an array of size **4n** is always enough.

A query `[l, r]` has three cases at each node:
1. **no overlap** → return the identity (0 for a sum, +∞ for a min)
2. **fully inside** → return the stored value
3. **partial** → ask both children and combine

Any **associative** combine works: sum, min, max, gcd, product, XOR, or even a whole struct
(problem 38 stores four numbers per node to answer "maximum subarray sum in a range").

> 🏠 **Real-life example:** a cricket scoreboard that must answer "runs between over 12 and over 35" instantly,
> while every ball keeps changing the scores.

---

## 18. Lazy propagation

📄 Example: `examples/12_segment_tree_lazy.c`

The problem now: **add x to every element of [l, r]**. Updating the leaves one by one costs O(n log n).
Be **lazy** instead: when a node's segment lies completely inside [l, r], update that node's sum
(`sum += x × length`), write "+x pending" into `lazy[v]`, and **stop**. Later, before you go below that node,
**push** the pending value down to its two children.

```mermaid
flowchart TD
    Q["range add x on [l, r] at node v"] --> O{"overlap?"}
    O -- none --> N["return"]
    O -- "fully inside" --> L["sum[v] += x * len<br/>lazy[v] += x<br/>return (stop here!)"]
    O -- partial --> P["PUSH lazy[v] to both children"]
    P --> R["recurse left and right"]
    R --> U["sum[v] = sum[left] + sum[right]"]
```

> 🏠 **Real-life example:** a teacher giving 5 grace marks to a whole section. She writes "+5 for section B"
> on the register's cover instead of editing 60 rows, and a single row is updated only when someone looks at it.

Both range update and range query become **O(log n)**.

---

## 19. Fenwick tree

📄 Example: `examples/13_fenwick_tree.c`

A **Binary Indexed Tree** is about ten lines of code and n+1 ints of memory, and gives prefix sums with updates in O(log n).
`bit[i]` (indices start at 1) stores the sum of the block of length `lowbit(i) = i & −i` that ends at i:

```
i      binary   lowbit   bit[i] covers
1      0001     1        a[1]
2      0010     2        a[1..2]
4      0100     4        a[1..4]
6      0110     2        a[5..6]
8      1000     8        a[1..8]
12     1100     4        a[9..12]

prefix(13): 13 → 12 → 8 → 0     (i -= i & -i : drop the lowest set bit)
add(5, x):  5 → 6 → 8 → 16 ...  (i += i & -i : add the lowest set bit)
```

```c
void add(int i, long long x) { for (; i <= n; i += i & -i) bit[i] += x; }
long long prefix(int i)      { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
```

**Tricks with a Fenwick tree**
- range sum = `prefix(r) − prefix(l−1)`
- **range add, point query**: store differences. `add(l, x); add(r+1, −x)`, then the value at i is `prefix(i)`.
- **inversion count**: scan left to right; for each a[j], count earlier values > a[j] as `j − prefix(a[j])`.
  Values must be small, or **compressed** first (sort the distinct values, replace each with its rank).

---

## 20. Which range structure?

```mermaid
flowchart TD
    Q{"does the array change?"} -- No --> P["PREFIX SUMS (sum)<br/>sparse table (min/max)"]
    Q -- Yes --> O{"operation invertible?<br/>(sum, xor)"}
    O -- Yes --> F["FENWICK TREE<br/>shortest code"]
    O -- "No (min, max, gcd, custom)" --> S["SEGMENT TREE"]
    S --> R{"range UPDATES too?"}
    R -- Yes --> L["segment tree + LAZY"]
```

---

# Part F — More shapes

## 21. N-ary and expression trees

📄 Examples: `examples/17_nary_tree.c`, `examples/16_expression_tree.c`

**N-ary trees** (any number of children), such as a file system, HTML DOM, or menu system:
- an array of child pointers per node, or
- **left-child, right-sibling**: just `child` and `sibling` pointers. Any tree then becomes a binary tree
  in disguise, which is handy in C and in fixed-size embedded memory pools.

Folder size is a **post-order** sum, and printing the tree like the `tree` command is a **pre-order** walk (example 17).

**Expression trees** have operators at internal nodes and numbers at the leaves. Post-order gives postfix (Phase 7),
pre-order gives prefix, and in-order with brackets gives infix. Evaluating one is a post-order walk.
Compilers build exactly this; it's called an **abstract syntax tree**.

---

## 22. Summary and common bugs

| Structure | Search | Insert | Delete | Special power |
|-----------|--------|--------|--------|---------------|
| binary tree | O(n) | — | — | hierarchy |
| BST (random input) | O(log n) avg | O(log n) avg | O(log n) avg | sorted order, floor/ceil |
| BST (sorted input) | **O(n)** | O(n) | O(n) | — |
| AVL | O(log n) | O(log n) | O(log n) | guaranteed balance |
| binary heap | O(n) | O(log n) | pop-min O(log n) | min in O(1), heapify O(n) |
| trie | O(L) | O(L) | O(L) | prefix queries |
| segment tree | — | point update O(log n) | — | any associative range query |
| Fenwick tree | — | O(log n) | — | prefix sums in 10 lines |

| Bug | Fix |
|-----|-----|
| forgetting `if (!t) return ...` | every recursive tree function starts with the empty case |
| freeing the parent before the children | free in post-order |
| validating a BST only against the children | pass `(lo, hi)` bounds; use `long long` bounds so INT_MIN/INT_MAX keys work |
| BST insert that loses the new node | `t->left = insert(t->left, k)`, i.e. return the subtree root |
| deep recursion on a skewed tree | use an iterative version with a growable stack |
| AVL: updating heights in the wrong order after a rotation | update the node that moved **down** first |
| heap index off by one | 0-based: children 2i+1 and 2i+2; 1-based: 2i and 2i+1 (don't mix them) |
| segment tree array too small | allocate 4n |
| forgetting to **push** lazy values before recursing | push in both update and query |
| Fenwick tree with index 0 | it is 1-based; `i & −i` is 0 at index 0, so the loop never ends |
| trie node pointers not initialised | use `calloc` |

---

## 23. Phase 9 checklist

- [ ] Explain root, leaf, depth, height, and the full/complete/perfect/balanced shapes
- [ ] Write size, height, sum, leaves, mirror and equal with the 3-line recursive pattern
- [ ] Do the pre/in/post-order traversals recursively **and** with a stack; level order with a queue (one level at a time)
- [ ] Explain Morris traversal
- [ ] Rebuild a tree from pre-order + in-order; serialise/deserialise with null markers
- [ ] Use "return one, record another" for diameter and max path sum
- [ ] Find the LCA recursively, in a BST, and with binary lifting
- [ ] Implement BST search, insert, delete (3 cases), validate, k-th, floor/ceil, range
- [ ] Explain why sorted input breaks a BST; implement an AVL tree with the four rotation cases
- [ ] Implement an array heap: push, pop, O(n) heapify, heapsort; k-th largest, k-way merge, running median
- [ ] Implement a trie with prefix counts, delete and autocomplete; know the binary trie for XOR
- [ ] Implement a segment tree (sum/min), lazy propagation (range add), and a Fenwick tree (incl. inversions)
- [ ] Choose between prefix sums, Fenwick, segment tree and lazy segment tree
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 10 — Graphs.
