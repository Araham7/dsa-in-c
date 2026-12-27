# Phase 9 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. Coding-এর আগে ছোট input-এর **tree আঁকো**। বেশিরভাগ tree bug 5-node ছবিতে দেখা যায়।
2. Recursive সমাধানে তিনটি জিনিস লেখো: **ফাঁকা-tree উত্তর**, parent-কে কী **ফেরত** দাও, আর globally কী **record** করো।
3. **Edge আকার** পরীক্ষা করো: ফাঁকা tree, একটি node, left chain, right chain আর perfect tree।
4. প্রতিটি সমাধান random tree-তে brute force-এর সাথে নিজেকে যাচাই করে। ভাগ করা helper আছে
   `tree_util.h` (tree), `heap.h` (min-heap) আর `rnd.h` (random সংখ্যা)-এ। Test tree বানাও অ্যারে যেমন
   `{3, 9, 20, NIL, NIL, 15, 7}` থেকে `tree_from_level` দিয়ে।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. Binary tree-এর ভিত্তি | 1 – 8 |
| B. Path আর construction | 9 – 14 |
| C. Binary search trees | 15 – 21 |
| D. Heaps | 22 – 27 |
| E. Tries | 28 – 31 |
| F. Range-query trees | 32 – 38 |

```mermaid
flowchart TD
    A["tree সমস্যা"] --> B{"উত্তর দুটি subtree-র<br/>ওপর নির্ভর?"}
    B -- হ্যাঁ --> B1["post-order recursion<br/>(একটি ফেরত, অন্যটি record)"]
    A --> C{"level / depth /<br/>'view' প্রশ্ন?"}
    C -- হ্যাঁ --> C1["level size-সহ BFS"]
    A --> D{"sorted ক্রম গুরুত্বপূর্ণ?<br/>(BST)"}
    D -- হ্যাঁ --> D1["in-order, বা<br/>bound-সহ walk"]
    A --> E{"বারবার<br/>min / max দরকার?"}
    E -- হ্যাঁ --> E1["heap"]
    A --> F{"স্ট্রিং বা bit-এর<br/>prefix?"}
    F -- হ্যাঁ --> F1["trie / binary trie"]
    A --> G{"update-সহ<br/>range query?"}
    G -- হ্যাঁ --> G1["Fenwick বা segment tree"]
```

---

<a id="a-binary-tree-basics"></a>
## A. Binary tree-এর ভিত্তি

<a id="p01--maximum-depth-and-minimum-depth-the-minimum-must-end-at-a-leaf"></a>
### P01 🟢 Maximum depth আর minimum depth (minimum একটি leaf-এ শেষ হতে হবে)
<details><summary>ইঙ্গিত</summary>Minimum-এর জন্য: একটি child NULL হলে অন্যটিতে নিচে যেতে <b>হবেই</b>। BFS প্রথম পাওয়া leaf-এ থামতে পারে।</details>

📄 `solutions/p01_depths.c`

<a id="p02--symmetric-tree-recursive-and-iterative"></a>
### P02 🟢 Symmetric tree (recursive আর iterative)
<details><summary>ইঙ্গিত</summary><code>mirror(a, b)</code> লেখো আর a->left-কে b->right-এর সাথে, a->right-কে b->left-এর সাথে তুলনা করো।</details>

📄 `solutions/p02_symmetric_tree.c`

<a id="p03--same-tree-and-subtree-of-another-tree-also-via-serialisation"></a>
### P03 🟡 Same tree, আর অন্য tree-এর subtree (serialisation দিয়েও)
<details><summary>ইঙ্গিত</summary>Serialise করার সময় প্রতিটি token delimiter দিয়ে শুরু করো। নইলে subtree "2", "12"-এর ভেতরে মিলে যাবে।</details>

📄 `solutions/p03_same_and_subtree.c`

<a id="p04--invert-a-binary-tree-recursive-and-with-a-queue"></a>
### P04 🟢 Binary tree invert করো (recursive আর queue দিয়ে)
📄 `solutions/p04_invert_tree.c`

### P05 🟡 Zigzag level-order traversal
<details><summary>ইঙ্গিত</summary>BFS ব্যবহার করো, একবারে একটি level। বিজোড় level-এ প্রতিটি মান level-এর index <code>w − 1 − i</code>-এ লেখো।</details>

📄 `solutions/p05_zigzag_level_order.c`

<a id="p06--right-side-view-and-left-side-view"></a>
### P06 🟡 Right side view আর left side view
<details><summary>ইঙ্গিত</summary>এমন DFS করো যা আগে right child-এ যায়। প্রতিটি নতুন depth-এ পৌঁছানো প্রথম node-ই যা তুমি দেখো।</details>

📄 `solutions/p06_right_side_view.c`

<a id="p07--is-the-tree-height-balanced-in-on"></a>
### P07 🟢 Tree কি height-balanced, O(n)-এ?
<details><summary>ইঙ্গিত</summary>Height ফেরত দাও, বা "unbalanced"-এর জন্য −1, আর −1 সরাসরি ওপরে পাঠাও।</details>

📄 `solutions/p07_balanced_check.c`

<a id="p08--count-the-nodes-of-a-complete-tree-in-olog²-n"></a>
### P08 🔴 Complete tree-এর node O(log² n)-এ গোনো
<details><summary>ইঙ্গিত</summary>সবচেয়ে বাঁয়ের depth সবচেয়ে ডানের depth-এর সমান হলে subtree perfect আর তাতে 2^h − 1টি node।</details>

📄 `solutions/p08_count_complete_nodes.c`

---

<a id="b-paths-and-construction"></a>
## B. Path আর construction

<a id="p09--all-root-to-leaf-paths-with-a-given-sum"></a>
### P09 🟡 প্রদত্ত যোগফলের সব root-to-leaf path
<details><summary>ইঙ্গিত</summary>Backtrack: নিচে যাওয়ার সময় মান push করো আর ফেরার সময় pop করো। শুধু <b>leaf</b>-এ record করো।</details>

📄 `solutions/p09_root_to_leaf_paths.c`

<a id="p10--count-downward-paths-starting-anywhere-with-sum-k"></a>
### P10 🔴 যোগফল k-এর নিম্নমুখী path গোনো (যেকোনো জায়গা থেকে শুরু)
<details><summary>ইঙ্গিত</summary>Root-to-node path-এ count map-সহ prefix sum ব্যবহার করো (Phase 8)। ফেরার সময় বর্তমান prefix map থেকে সরাও।</details>

📄 `solutions/p10_path_sum_any_downward.c`

<a id="p11--build-a-tree-from-in-order--post-order"></a>
### P11 🟡 In-order + post-order থেকে tree বানাও
<details><summary>ইঙ্গিত</summary>শেষ post-order মান হলো root। Post-order উল্টো চললে left-এর আগে right subtree পাওয়া যায়, তাই আগে right child বানাও।</details>

📄 `solutions/p11_build_in_post.c`

### P12 🟡 Level-order codec: `"[1,2,3,null,null,4,5]"`
📄 `solutions/p12_level_order_codec.c`

<a id="p13--flatten-a-tree-to-a-pre-order-linked-list-in-place-with-o1-memory"></a>
### P13 🟡 Tree-কে in place, O(1) মেমরিতে, pre-order "linked list"-এ flatten করো
<details><summary>ইঙ্গিত</summary>Right subtree-কে left subtree-র সবচেয়ে ডানের node-এ ঝোলাও, তারপর left subtree-কে right-এ সরাও।</details>

📄 `solutions/p13_flatten_to_list.c`

### P14 🔴 Vertical order traversal
<details><summary>ইঙ্গিত</summary>প্রতিটি node-এর (column, row, value) জড়ো করো, sort করো, আর column অনুযায়ী group করো।</details>

📄 `solutions/p14_vertical_order.c`

---

<a id="c-binary-search-trees"></a>
## C. Binary search tree

<a id="p15--validate-a-bst-three-ways-bounds-in-order-iterative"></a>
### P15 🟢 BST তিনভাবে validate করো (bounds, in-order, iterative)
<details><summary>ইঙ্গিত</summary><code>long long</code> bound ব্যবহার করো যাতে INT_MIN আর INT_MAX key চলে।</details>

📄 `solutions/p15_validate_bst.c`

<a id="p16--order-statistic-bst-k-th-smallest-and-rank-in-oheight"></a>
### P16 🔴 Order-statistic BST: O(height)-এ k-তম ক্ষুদ্রতম আর rank
<details><summary>ইঙ্গিত</summary>প্রতিটি node-এ subtree size রাখো। কোথায় যাবে ঠিক করতে k-কে size(left) + 1-এর সাথে তুলনা করো।</details>

📄 `solutions/p16_order_statistics_bst.c`

<a id="p17--lca-in-a-bst-without-recursion"></a>
### P17 🟢 Recursion ছাড়া BST-তে LCA
📄 `solutions/p17_lca_bst.c`

<a id="p18--sorted-array--balanced-bst-and-sorted-linked-list--balanced-bst-in-on"></a>
### P18 🟡 Sorted অ্যারে → balanced BST, আর sorted linked list → O(n)-এ balanced BST
<details><summary>ইঙ্গিত</summary>List-এর জন্য in-order-এ বানাও: আগে left half (এটি list node খরচ করে), তারপর বর্তমান list node, তারপর right half।</details>

📄 `solutions/p18_sorted_to_balanced_bst.c`

<a id="p19--bst-iterator-plus-two-sum-in-a-bst-with-two-iterators"></a>
### P19 🟡 BST iterator, সাথে দুটি iterator দিয়ে BST-তে two-sum
<details><summary>ইঙ্গিত</summary>Left spine-এর stack রাখো। next()-এ একটি node pop করো আর তার right child-এর left spine push করো।</details>

📄 `solutions/p19_bst_iterator.c`

<a id="p20--trim-a-bst-to-the-range-lo-hi-freeing-the-removed-nodes"></a>
### P20 🟡 BST-কে পরিসর [lo, hi]-এ trim করো, সরানো node free করে
📄 `solutions/p20_trim_bst.c`

<a id="p21--recover-a-bst-where-two-values-were-swapped-with-o1-memory"></a>
### P21 🔴 এমন BST recover করো যেখানে দুটি মান swap হয়েছিল, O(1) মেমরিতে
<details><summary>ইঙ্গিত</summary>In-order traversal করে "পতন" খোঁজো। প্রথম পতনের বড় মান আর শেষ পতনের ছোট মান নাও। O(1) মেমরির জন্য Morris traversal ব্যবহার করো।</details>

📄 `solutions/p21_recover_bst.c`

---

<a id="d-heaps"></a>
## D. Heap

<a id="p22--k-th-largest-element-in-a-stream"></a>
### P22 🟢 Stream-এ k-তম বৃহত্তম উপাদান
<details><summary>ইঙ্গিত</summary>আকার k-এর <b>min</b>-heap রাখো; তার root-ই উত্তর।</details>

📄 `solutions/p22_kth_largest_stream.c`

<a id="p23--merge-k-sorted-linked-lists-heap-and-divide-and-conquer"></a>
### P23 🟡 k-টি sorted linked list merge করো (heap, আর divide and conquer)
📄 `solutions/p23_merge_k_sorted_lists.c`

<a id="p24--median-of-a-data-stream"></a>
### P24 🔴 Data stream-এর median
<details><summary>ইঙ্গিত</summary>নিচের অর্ধেকের জন্য max-heap আর ওপরের অর্ধেকের জন্য min-heap ব্যবহার করো। Lower-এ push করো, lower-এর max ওপরে নাও, আর upper খুব বড় হলে একটি আবার নিচে নামাও।</details>

📄 `solutions/p24_median_finder.c`

<a id="p25--k-closest-points-to-the-origin-heap-and-quickselect"></a>
### P25 🟡 Origin-এর নিকটতম k-টি বিন্দু (heap, আর quickselect)
<details><summary>ইঙ্গিত</summary>x² + y² তুলনা করো। কখনো বর্গমূল লাগে না।</details>

📄 `solutions/p25_k_closest_points.c`

<a id="p26--minimum-cost-to-connect-ropes"></a>
### P26 🟡 দড়ি জোড়ার ন্যূনতম খরচ
<details><summary>ইঙ্গিত</summary>Greedy হও: সবসময় দুটি সবচেয়ে ছোট দড়ি জোড়ো। এটি সেই merge ধাপ যা Huffman coding ব্যবহার করে।</details>

📄 `solutions/p26_connect_ropes.c`

<a id="p27--is-a-pointer-based-tree-a-valid-max-heap-is-an-array-a-max-heap"></a>
### P27 🟡 Pointer-based tree কি valid max-heap? অ্যারে কি max-heap?
<details><summary>ইঙ্গিত</summary>Node-গুলো অ্যারে heap-এর মতো নম্বর দাও। প্রতিটি index n-এর ছোট হলেই tree complete।</details>

📄 `solutions/p27_tree_is_heap.c`

---

<a id="e-tries"></a>
## E. Trie

<a id="p28--word-dictionary-with--wildcard-search"></a>
### P28 🟡 `.` wildcard search-সহ word dictionary
<details><summary>ইঙ্গিত</summary>অক্ষর একটি child অনুসরণ করে; <code>.</code> DFS দিয়ে সব 26টি child চেষ্টা করে।</details>

📄 `solutions/p28_wildcard_trie.c`

### P29 🟢 Longest common prefix (vertical scan, trie, sorting)
📄 `solutions/p29_longest_common_prefix.c`

<a id="p30--maximum-xor-of-two-numbers"></a>
### P30 🔴 দুটি সংখ্যার সর্বোচ্চ XOR
<details><summary>ইঙ্গিত</summary>Bit-এর ওপর high থেকে low binary trie বানাও। প্রতিটি level-এ <b>বিপরীত</b> bit থাকলে সেখানে যাও।</details>

📄 `solutions/p30_max_xor_pair.c`

<a id="p31--replace-each-word-with-its-shortest-dictionary-root"></a>
### P31 🟡 প্রতিটি শব্দকে তার ক্ষুদ্রতম dictionary root দিয়ে বদলাও
📄 `solutions/p31_replace_words.c`

---

<a id="f-range-query-trees"></a>
## F. Range-query tree

<a id="p32--range-sum-with-point-updates-fenwick-tree-and-iterative-segment-tree"></a>
### P32 🟡 Point update-সহ range sum: Fenwick tree আর iterative segment tree
📄 `solutions/p32_range_sum_mutable.c`

<a id="p33--count-smaller-elements-to-the-right"></a>
### P33 🔴 ডানে ছোট উপাদান গোনো
<details><summary>ইঙ্গিত</summary>গণনার Fenwick tree নিয়ে ডান থেকে scan করো। আগে মানগুলো rank-এ compress করো।</details>

📄 `solutions/p33_count_smaller_after_self.c`

<a id="p34--range-add--range-sum-with-two-fenwick-trees"></a>
### P34 🔴 দুটি Fenwick tree দিয়ে range add + range sum
<details><summary>ইঙ্গিত</summary>Prefix sum P(i) = B1(i)·i − B2(i)। বের করো [l, r]-এ add B1 আর B2-তে কী করে।</details>

📄 `solutions/p34_range_add_range_sum_bit.c`

<a id="p35--dynamic-k-th-smallest-with-a-fenwick-tree-binary-lifting"></a>
### P35 🔴 Fenwick tree দিয়ে dynamic k-তম ক্ষুদ্রতম (binary lifting)
📄 `solutions/p35_dynamic_kth_fenwick.c`

<a id="p36--maximum-subarray-sum-in-a-range-with-point-updates"></a>
### P36 🔴 Range-এ maximum subarray sum, point update-সহ
<details><summary>ইঙ্গিত</summary>প্রতিটি node চারটি সংখ্যা রাখে: sum, best prefix, best suffix আর best। Best উত্তর মাঝখান পেরোতে পারে: L.suf + R.pre।</details>

📄 `solutions/p36_segment_max_subarray.c`

<a id="p37--static-range-minimum-in-o1-sparse-table"></a>
### P37 🟡 O(1)-এ static range minimum: sparse table
<details><summary>ইঙ্গিত</summary>দৈর্ঘ্য 2^k-এর দুটি overlap করা block [l, r] ঢাকে। Min-এ overlap ঠিক, কিন্তু sum-এ ভুল হবে।</details>

📄 `solutions/p37_sparse_table_rmq.c`

<a id="p38--lazy-segment-tree-with-range-assign-and-range-min"></a>
### P38 🔴 Range **assign** আর range min-সহ lazy segment tree
<details><summary>ইঙ্গিত</summary>নতুন assignment pending-টিকে <b>প্রতিস্থাপন</b> করে। আলাদা "has pending" flag রাখো, কারণ যেকোনো মান (0-ও) assign হতে পারে।</details>

📄 `solutions/p38_lazy_assign_min.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30 বা বেশি সমাধান করো, P10, P16, P24 আর P36 সহ, তারপর **Phase 10 — Graphs**-এ যাও।
