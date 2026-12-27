# Phase 9 — Practice Problems (38)

**How to practise this phase:**
1. **Draw the tree** for a small input before coding. Most tree bugs are visible on a 5-node drawing.
2. For recursive solutions, write down three things: the **empty-tree answer**, what you **return** to the parent, and anything you **record** globally.
3. Test the **edge shapes**: an empty tree, a single node, a left chain, a right chain, and a perfect tree.
4. Every solution checks itself against a brute force on random trees. The shared helpers are in
   `tree_util.h` (trees), `heap.h` (min-heap) and `rnd.h` (random numbers). Build test trees from arrays like
   `{3, 9, 20, NIL, NIL, 15, 7}` with `tree_from_level`.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Binary tree basics | 1 – 8 |
| B. Paths and construction | 9 – 14 |
| C. Binary search trees | 15 – 21 |
| D. Heaps | 22 – 27 |
| E. Tries | 28 – 31 |
| F. Range-query trees | 32 – 38 |

```mermaid
flowchart TD
    A["tree problem"] --> B{"answer depends on<br/>both subtrees?"}
    B -- Yes --> B1["post-order recursion<br/>(return one, record another)"]
    A --> C{"level / depth /<br/>'view' questions?"}
    C -- Yes --> C1["BFS with level size"]
    A --> D{"sorted order matters?<br/>(BST)"}
    D -- Yes --> D1["in-order, or<br/>walk with bounds"]
    A --> E{"repeatedly need<br/>the min / max?"}
    E -- Yes --> E1["heap"]
    A --> F{"prefixes of strings<br/>or bits?"}
    F -- Yes --> F1["trie / binary trie"]
    A --> G{"range queries<br/>with updates?"}
    G -- Yes --> G1["Fenwick or segment tree"]
```

---

## A. Binary tree basics

### P01 🟢 Maximum depth and minimum depth (the minimum must end at a leaf)
<details><summary>Hint</summary>For the minimum: if one child is NULL, you <b>must</b> go down the other one. BFS can stop at the first leaf it meets.</details>

📄 `solutions/p01_depths.c`

### P02 🟢 Symmetric tree (recursive and iterative)
<details><summary>Hint</summary>Write <code>mirror(a, b)</code> and compare a->left with b->right, and a->right with b->left.</details>

📄 `solutions/p02_symmetric_tree.c`

### P03 🟡 Same tree, and subtree of another tree (also via serialisation)
<details><summary>Hint</summary>When serialising, start every token with a delimiter. Otherwise the subtree "2" would match inside "12".</details>

📄 `solutions/p03_same_and_subtree.c`

### P04 🟢 Invert a binary tree (recursive and with a queue)
📄 `solutions/p04_invert_tree.c`

### P05 🟡 Zigzag level-order traversal
<details><summary>Hint</summary>Use BFS, one level at a time. On odd levels, write each value at index <code>w − 1 − i</code> of the level.</details>

📄 `solutions/p05_zigzag_level_order.c`

### P06 🟡 Right side view and left side view
<details><summary>Hint</summary>Do a DFS that visits the right child first. The first node you reach at each new depth is the one you see.</details>

📄 `solutions/p06_right_side_view.c`

### P07 🟢 Is the tree height-balanced, in O(n)?
<details><summary>Hint</summary>Return the height, or −1 for "unbalanced", and pass the −1 straight up.</details>

📄 `solutions/p07_balanced_check.c`

### P08 🔴 Count the nodes of a complete tree in O(log² n)
<details><summary>Hint</summary>If the leftmost depth equals the rightmost depth, the subtree is perfect and has 2^h − 1 nodes.</details>

📄 `solutions/p08_count_complete_nodes.c`

---

## B. Paths and construction

### P09 🟡 All root-to-leaf paths with a given sum
<details><summary>Hint</summary>Backtrack: push the value on the way down and pop it on the way back. Record only at <b>leaves</b>.</details>

📄 `solutions/p09_root_to_leaf_paths.c`

### P10 🔴 Count downward paths (starting anywhere) with sum k
<details><summary>Hint</summary>Use prefix sums with a count map along the root-to-node path (Phase 8). Remove the current prefix from the map when you return.</details>

📄 `solutions/p10_path_sum_any_downward.c`

### P11 🟡 Build a tree from in-order + post-order
<details><summary>Hint</summary>The last post-order value is the root. Walking post-order backwards gives the right subtree before the left, so build the right child first.</details>

📄 `solutions/p11_build_in_post.c`

### P12 🟡 Level-order codec: `"[1,2,3,null,null,4,5]"`
📄 `solutions/p12_level_order_codec.c`

### P13 🟡 Flatten a tree to a pre-order "linked list" in place, with O(1) memory
<details><summary>Hint</summary>Hang the right subtree on the rightmost node of the left subtree, then move the left subtree over to the right.</details>

📄 `solutions/p13_flatten_to_list.c`

### P14 🔴 Vertical order traversal
<details><summary>Hint</summary>Collect (column, row, value) for every node, sort, and group by column.</details>

📄 `solutions/p14_vertical_order.c`

---

## C. Binary search trees

### P15 🟢 Validate a BST three ways (bounds, in-order, iterative)
<details><summary>Hint</summary>Use <code>long long</code> bounds so that INT_MIN and INT_MAX keys work.</details>

📄 `solutions/p15_validate_bst.c`

### P16 🔴 Order-statistic BST: k-th smallest and rank in O(height)
<details><summary>Hint</summary>Store the subtree size in every node. Compare k with size(left) + 1 to decide where to go.</details>

📄 `solutions/p16_order_statistics_bst.c`

### P17 🟢 LCA in a BST without recursion
📄 `solutions/p17_lca_bst.c`

### P18 🟡 Sorted array → balanced BST, and sorted linked list → balanced BST in O(n)
<details><summary>Hint</summary>For the list, build in in-order: left half first (this uses up list nodes), then the current list node, then the right half.</details>

📄 `solutions/p18_sorted_to_balanced_bst.c`

### P19 🟡 BST iterator, plus two-sum in a BST with two iterators
<details><summary>Hint</summary>Keep a stack of the left spine. In next(), pop a node and push the left spine of its right child.</details>

📄 `solutions/p19_bst_iterator.c`

### P20 🟡 Trim a BST to the range [lo, hi], freeing the removed nodes
📄 `solutions/p20_trim_bst.c`

### P21 🔴 Recover a BST where two values were swapped, with O(1) memory
<details><summary>Hint</summary>Do an in-order traversal and look for "drops". Take the first drop's bigger value and the last drop's smaller value. Use Morris traversal to get O(1) memory.</details>

📄 `solutions/p21_recover_bst.c`

---

## D. Heaps

### P22 🟢 K-th largest element in a stream
<details><summary>Hint</summary>Keep a <b>min</b>-heap of size k; its root is the answer.</details>

📄 `solutions/p22_kth_largest_stream.c`

### P23 🟡 Merge k sorted linked lists (heap, and divide and conquer)
📄 `solutions/p23_merge_k_sorted_lists.c`

### P24 🔴 Median of a data stream
<details><summary>Hint</summary>Use a max-heap for the lower half and a min-heap for the upper half. Push into lower, move lower's max up, and move one back down if upper grows too big.</details>

📄 `solutions/p24_median_finder.c`

### P25 🟡 K closest points to the origin (heap, and quickselect)
<details><summary>Hint</summary>Compare x² + y². You never need a square root.</details>

📄 `solutions/p25_k_closest_points.c`

### P26 🟡 Minimum cost to connect ropes
<details><summary>Hint</summary>Be greedy: always join the two shortest ropes. This is the same merge step Huffman coding uses.</details>

📄 `solutions/p26_connect_ropes.c`

### P27 🟡 Is a pointer-based tree a valid max-heap? Is an array a max-heap?
<details><summary>Hint</summary>Number the nodes as in an array heap. The tree is complete exactly when every index is less than n.</details>

📄 `solutions/p27_tree_is_heap.c`

---

## E. Tries

### P28 🟡 Word dictionary with `.` wildcard search
<details><summary>Hint</summary>A letter follows one child; <code>.</code> tries all 26 children with DFS.</details>

📄 `solutions/p28_wildcard_trie.c`

### P29 🟢 Longest common prefix (vertical scan, trie, sorting)
📄 `solutions/p29_longest_common_prefix.c`

### P30 🔴 Maximum XOR of two numbers
<details><summary>Hint</summary>Build a binary trie over the bits from high to low. At each level, go to the <b>opposite</b> bit if it exists.</details>

📄 `solutions/p30_max_xor_pair.c`

### P31 🟡 Replace each word with its shortest dictionary root
📄 `solutions/p31_replace_words.c`

---

## F. Range-query trees

### P32 🟡 Range sum with point updates: Fenwick tree and iterative segment tree
📄 `solutions/p32_range_sum_mutable.c`

### P33 🔴 Count smaller elements to the right
<details><summary>Hint</summary>Scan from the right with a Fenwick tree of counts. Compress the values to ranks first.</details>

📄 `solutions/p33_count_smaller_after_self.c`

### P34 🔴 Range add + range sum with two Fenwick trees
<details><summary>Hint</summary>The prefix sum is P(i) = B1(i)·i − B2(i). Work out what an add on [l, r] does to B1 and B2.</details>

📄 `solutions/p34_range_add_range_sum_bit.c`

### P35 🔴 Dynamic k-th smallest with a Fenwick tree (binary lifting)
📄 `solutions/p35_dynamic_kth_fenwick.c`

### P36 🔴 Maximum subarray sum in a range, with point updates
<details><summary>Hint</summary>Each node stores four numbers: sum, best prefix, best suffix and best. The best answer can cross the middle: L.suf + R.pre.</details>

📄 `solutions/p36_segment_max_subarray.c`

### P37 🟡 Static range minimum in O(1): sparse table
<details><summary>Hint</summary>Two overlapping blocks of length 2^k cover [l, r]. Overlap is fine for min, but would be wrong for sum.</details>

📄 `solutions/p37_sparse_table_rmq.c`

### P38 🔴 Lazy segment tree with range **assign** and range min
<details><summary>Hint</summary>A new assignment <b>replaces</b> the pending one. Keep a separate "has pending" flag, because any value (even 0) can be assigned.</details>

📄 `solutions/p38_lazy_assign_min.c`

---

### ✅ Done?
Solve 30 or more of these, including P10, P16, P24 and P36, then move on to **Phase 10 — Graphs**.
