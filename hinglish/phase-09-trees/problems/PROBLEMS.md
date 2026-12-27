# Phase 9 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Coding se pehle chhote input ke liye **tree draw karo**. Zyadatar tree bugs 5-node drawing par dikh jaate hain.
2. Recursive solutions ke liye teen cheezein likho: **khaali-tree jawab**, parent ko kya **return** karte ho, aur globally kya **record** karte ho.
3. **Edge shapes** test karo: khaali tree, ek node, left chain, right chain, aur perfect tree.
4. Har solution random trees par brute force ke khilaaf khud ko jaanchta hai. Shared helpers
   `tree_util.h` (trees), `heap.h` (min-heap) aur `rnd.h` (random numbers) mein hain. Test trees arrays jaise
   `{3, 9, 20, NIL, NIL, 15, 7}` se `tree_from_level` dwara banao.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Binary tree ki buniyaad | 1 – 8 |
| B. Paths aur construction | 9 – 14 |
| C. Binary search trees | 15 – 21 |
| D. Heaps | 22 – 27 |
| E. Tries | 28 – 31 |
| F. Range-query trees | 32 – 38 |

```mermaid
flowchart TD
    A["tree problem"] --> B{"jawab dono subtrees<br/>par nirbhar?"}
    B -- Haan --> B1["post-order recursion<br/>(ek return, doosra record)"]
    A --> C{"level / depth /<br/>'view' sawaal?"}
    C -- Haan --> C1["level size ke saath BFS"]
    A --> D{"sorted kram maayne rakhta hai?<br/>(BST)"}
    D -- Haan --> D1["in-order, ya<br/>bounds ke saath walk"]
    A --> E{"baar-baar<br/>min / max chahiye?"}
    E -- Haan --> E1["heap"]
    A --> F{"strings ya bits ke<br/>prefixes?"}
    F -- Haan --> F1["trie / binary trie"]
    A --> G{"updates ke saath<br/>range queries?"}
    G -- Haan --> G1["Fenwick ya segment tree"]
```

---

<a id="a-binary-tree-basics"></a>
## A. Binary tree ki buniyaad

<a id="p01--maximum-depth-and-minimum-depth-the-minimum-must-end-at-a-leaf"></a>
### P01 🟢 Maximum depth aur minimum depth (minimum ek leaf par khatam hona chahiye)
<details><summary>Hint</summary>Minimum ke liye: agar ek child NULL hai, tumhe doosre mein neeche jaana <b>hi padega</b>. BFS pehle mile leaf par ruk sakta hai.</details>

📄 `solutions/p01_depths.c`

<a id="p02--symmetric-tree-recursive-and-iterative"></a>
### P02 🟢 Symmetric tree (recursive aur iterative)
<details><summary>Hint</summary><code>mirror(a, b)</code> likho aur a->left ko b->right se, aur a->right ko b->left se compare karo.</details>

📄 `solutions/p02_symmetric_tree.c`

<a id="p03--same-tree-and-subtree-of-another-tree-also-via-serialisation"></a>
### P03 🟡 Same tree, aur doosre tree ka subtree (serialisation se bhi)
<details><summary>Hint</summary>Serialise karte waqt, har token ko delimiter se shuru karo. Warna subtree "2", "12" ke andar match ho jaayega.</details>

📄 `solutions/p03_same_and_subtree.c`

<a id="p04--invert-a-binary-tree-recursive-and-with-a-queue"></a>
### P04 🟢 Binary tree ko invert karo (recursive aur queue se)
📄 `solutions/p04_invert_tree.c`

### P05 🟡 Zigzag level-order traversal
<details><summary>Hint</summary>BFS use karo, ek baar mein ek level. Odd levels par, har value ko level ke index <code>w − 1 − i</code> par likho.</details>

📄 `solutions/p05_zigzag_level_order.c`

<a id="p06--right-side-view-and-left-side-view"></a>
### P06 🟡 Right side view aur left side view
<details><summary>Hint</summary>Aisa DFS karo jo pehle right child par jaaye. Har nayi depth par pahuncha pehla node woh hai jo tum dekhte ho.</details>

📄 `solutions/p06_right_side_view.c`

<a id="p07--is-the-tree-height-balanced-in-on"></a>
### P07 🟢 Kya tree height-balanced hai, O(n) mein?
<details><summary>Hint</summary>Height return karo, ya "unbalanced" ke liye −1, aur −1 ko seedha upar bhejo.</details>

📄 `solutions/p07_balanced_check.c`

<a id="p08--count-the-nodes-of-a-complete-tree-in-olog²-n"></a>
### P08 🔴 Complete tree ke nodes O(log² n) mein gino
<details><summary>Hint</summary>Agar sabse left depth sabse right depth ke barabar hai, to subtree perfect hai aur usmein 2^h − 1 nodes hain.</details>

📄 `solutions/p08_count_complete_nodes.c`

---

<a id="b-paths-and-construction"></a>
## B. Paths aur construction

<a id="p09--all-root-to-leaf-paths-with-a-given-sum"></a>
### P09 🟡 Diye gaye sum wale saare root-to-leaf paths
<details><summary>Hint</summary>Backtrack: neeche jaate waqt value push karo aur wapas aate waqt pop karo. Sirf <b>leaves</b> par record karo.</details>

📄 `solutions/p09_root_to_leaf_paths.c`

<a id="p10--count-downward-paths-starting-anywhere-with-sum-k"></a>
### P10 🔴 Sum k wale neeche jaate paths gino (kahin se bhi shuru)
<details><summary>Hint</summary>Root-to-node path par count map ke saath prefix sums use karo (Phase 8). Wapas aate waqt current prefix ko map se hatao.</details>

📄 `solutions/p10_path_sum_any_downward.c`

<a id="p11--build-a-tree-from-in-order--post-order"></a>
### P11 🟡 In-order + post-order se tree banao
<details><summary>Hint</summary>Aakhri post-order value root hai. Post-order ko ulta chalne se left se pehle right subtree milta hai, isliye pehle right child banao.</details>

📄 `solutions/p11_build_in_post.c`

### P12 🟡 Level-order codec: `"[1,2,3,null,null,4,5]"`
📄 `solutions/p12_level_order_codec.c`

<a id="p13--flatten-a-tree-to-a-pre-order-linked-list-in-place-with-o1-memory"></a>
### P13 🟡 Tree ko in place, O(1) memory ke saath, pre-order "linked list" mein flatten karo
<details><summary>Hint</summary>Right subtree ko left subtree ke sabse right node par latkao, phir left subtree ko right par le jao.</details>

📄 `solutions/p13_flatten_to_list.c`

### P14 🔴 Vertical order traversal
<details><summary>Hint</summary>Har node ke liye (column, row, value) ikattha karo, sort karo, aur column se group karo.</details>

📄 `solutions/p14_vertical_order.c`

---

## C. Binary search trees

<a id="p15--validate-a-bst-three-ways-bounds-in-order-iterative"></a>
### P15 🟢 BST ko teen tareekon se validate karo (bounds, in-order, iterative)
<details><summary>Hint</summary><code>long long</code> bounds use karo taaki INT_MIN aur INT_MAX keys chalein.</details>

📄 `solutions/p15_validate_bst.c`

<a id="p16--order-statistic-bst-k-th-smallest-and-rank-in-oheight"></a>
### P16 🔴 Order-statistic BST: O(height) mein k-th smallest aur rank
<details><summary>Hint</summary>Har node mein subtree size rakho. Kahan jaana hai tay karne ke liye k ko size(left) + 1 se compare karo.</details>

📄 `solutions/p16_order_statistics_bst.c`

<a id="p17--lca-in-a-bst-without-recursion"></a>
### P17 🟢 Bina recursion ke BST mein LCA
📄 `solutions/p17_lca_bst.c`

<a id="p18--sorted-array--balanced-bst-and-sorted-linked-list--balanced-bst-in-on"></a>
### P18 🟡 Sorted array → balanced BST, aur sorted linked list → O(n) mein balanced BST
<details><summary>Hint</summary>List ke liye, in-order mein banao: pehle left half (yeh list nodes khatam karta hai), phir current list node, phir right half.</details>

📄 `solutions/p18_sorted_to_balanced_bst.c`

<a id="p19--bst-iterator-plus-two-sum-in-a-bst-with-two-iterators"></a>
### P19 🟡 BST iterator, plus do iterators ke saath BST mein two-sum
<details><summary>Hint</summary>Left spine ka stack rakho. next() mein, ek node pop karo aur uske right child ki left spine push karo.</details>

📄 `solutions/p19_bst_iterator.c`

<a id="p20--trim-a-bst-to-the-range-lo-hi-freeing-the-removed-nodes"></a>
### P20 🟡 BST ko range [lo, hi] tak trim karo, hataye nodes free karte hue
📄 `solutions/p20_trim_bst.c`

<a id="p21--recover-a-bst-where-two-values-were-swapped-with-o1-memory"></a>
### P21 🔴 Aisa BST recover karo jahan do values swap ho gayi thi, O(1) memory ke saath
<details><summary>Hint</summary>In-order traversal karo aur "girawat" dhoondho. Pehli girawat ki badi value aur aakhri girawat ki chhoti value lo. O(1) memory ke liye Morris traversal use karo.</details>

📄 `solutions/p21_recover_bst.c`

---

## D. Heaps

<a id="p22--k-th-largest-element-in-a-stream"></a>
### P22 🟢 Stream mein k-th largest element
<details><summary>Hint</summary>Size k ka <b>min</b>-heap rakho; uska root jawab hai.</details>

📄 `solutions/p22_kth_largest_stream.c`

<a id="p23--merge-k-sorted-linked-lists-heap-and-divide-and-conquer"></a>
### P23 🟡 k sorted linked lists merge karo (heap, aur divide and conquer)
📄 `solutions/p23_merge_k_sorted_lists.c`

<a id="p24--median-of-a-data-stream"></a>
### P24 🔴 Data stream ka median
<details><summary>Hint</summary>Neeche ke aadhe ke liye max-heap aur upar ke aadhe ke liye min-heap use karo. Lower mein push karo, lower ka max upar le jao, aur agar upper bahut bada ho jaaye to ek wapas neeche le jao.</details>

📄 `solutions/p24_median_finder.c`

<a id="p25--k-closest-points-to-the-origin-heap-and-quickselect"></a>
### P25 🟡 Origin ke sabse paas k points (heap, aur quickselect)
<details><summary>Hint</summary>x² + y² compare karo. Tumhe kabhi square root ki zaroorat nahi.</details>

📄 `solutions/p25_k_closest_points.c`

<a id="p26--minimum-cost-to-connect-ropes"></a>
### P26 🟡 Ropes jodne ki minimum keemat
<details><summary>Hint</summary>Greedy bano: hamesha do sabse chhoti ropes jodo. Yeh wahi merge step hai jo Huffman coding use karti hai.</details>

📄 `solutions/p26_connect_ropes.c`

<a id="p27--is-a-pointer-based-tree-a-valid-max-heap-is-an-array-a-max-heap"></a>
### P27 🟡 Kya pointer-based tree valid max-heap hai? Kya array max-heap hai?
<details><summary>Hint</summary>Nodes ko array heap ki tarah number karo. Tree theek tab complete hai jab har index n se chhota ho.</details>

📄 `solutions/p27_tree_is_heap.c`

---

## E. Tries

<a id="p28--word-dictionary-with--wildcard-search"></a>
### P28 🟡 `.` wildcard search wala word dictionary
<details><summary>Hint</summary>Letter ek child follow karta hai; <code>.</code> DFS se saare 26 children try karta hai.</details>

📄 `solutions/p28_wildcard_trie.c`

### P29 🟢 Longest common prefix (vertical scan, trie, sorting)
📄 `solutions/p29_longest_common_prefix.c`

<a id="p30--maximum-xor-of-two-numbers"></a>
### P30 🔴 Do numbers ka maximum XOR
<details><summary>Hint</summary>Bits par high se low binary trie banao. Har level par, agar <b>ulta</b> bit maujood ho to wahan jao.</details>

📄 `solutions/p30_max_xor_pair.c`

<a id="p31--replace-each-word-with-its-shortest-dictionary-root"></a>
### P31 🟡 Har word ko uske sabse chhote dictionary root se badlo
📄 `solutions/p31_replace_words.c`

---

## F. Range-query trees

<a id="p32--range-sum-with-point-updates-fenwick-tree-and-iterative-segment-tree"></a>
### P32 🟡 Point updates ke saath range sum: Fenwick tree aur iterative segment tree
📄 `solutions/p32_range_sum_mutable.c`

<a id="p33--count-smaller-elements-to-the-right"></a>
### P33 🔴 Right mein chhote elements gino
<details><summary>Hint</summary>Counts ke Fenwick tree ke saath right se scan karo. Pehle values ko ranks mein compress karo.</details>

📄 `solutions/p33_count_smaller_after_self.c`

<a id="p34--range-add--range-sum-with-two-fenwick-trees"></a>
### P34 🔴 Do Fenwick trees ke saath range add + range sum
<details><summary>Hint</summary>Prefix sum P(i) = B1(i)·i − B2(i) hai. Nikaalo ki [l, r] par add B1 aur B2 ke saath kya karta hai.</details>

📄 `solutions/p34_range_add_range_sum_bit.c`

<a id="p35--dynamic-k-th-smallest-with-a-fenwick-tree-binary-lifting"></a>
### P35 🔴 Fenwick tree ke saath dynamic k-th smallest (binary lifting)
📄 `solutions/p35_dynamic_kth_fenwick.c`

<a id="p36--maximum-subarray-sum-in-a-range-with-point-updates"></a>
### P36 🔴 Range mein maximum subarray sum, point updates ke saath
<details><summary>Hint</summary>Har node chaar numbers rakhta hai: sum, best prefix, best suffix aur best. Best jawab beech ko paar kar sakta hai: L.suf + R.pre.</details>

📄 `solutions/p36_segment_max_subarray.c`

<a id="p37--static-range-minimum-in-o1-sparse-table"></a>
### P37 🟡 O(1) mein static range minimum: sparse table
<details><summary>Hint</summary>Lambai 2^k ke do overlap karte blocks [l, r] ko cover karte hain. Min ke liye overlap theek hai, par sum ke liye galat hoga.</details>

📄 `solutions/p37_sparse_table_rmq.c`

<a id="p38--lazy-segment-tree-with-range-assign-and-range-min"></a>
### P38 🔴 Range **assign** aur range min wala lazy segment tree
<details><summary>Hint</summary>Naya assignment pending wale ko <b>badal deta</b> hai. Alag "has pending" flag rakho, kyunki koi bhi value (0 bhi) assign ho sakti hai.</details>

📄 `solutions/p38_lazy_assign_min.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30 ya zyada hal karo, P10, P16, P24 aur P36 samet, phir **Phase 10 — Graphs** par jao.
