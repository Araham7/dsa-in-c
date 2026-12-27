# Phase 9 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. Coding से पहले छोटे input के लिए **tree बनाएँ**। ज़्यादातर tree bugs 5-node drawing पर दिख जाते हैं।
2. Recursive समाधानों के लिए तीन चीज़ें लिखें: **ख़ाली-tree उत्तर**, parent को क्या **लौटाते** हैं, और globally क्या **record** करते हैं।
3. **Edge आकार** जाँचें: ख़ाली tree, एक node, left chain, right chain, और perfect tree।
4. हर समाधान random trees पर brute force के विरुद्ध ख़ुद को जाँचता है। साझा helpers
   `tree_util.h` (trees), `heap.h` (min-heap) और `rnd.h` (random संख्याएँ) में हैं। Test trees ऐरे जैसे
   `{3, 9, 20, NIL, NIL, 15, 7}` से `tree_from_level` द्वारा बनाएँ।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. Binary tree की बुनियाद | 1 – 8 |
| B. Paths और construction | 9 – 14 |
| C. Binary search trees | 15 – 21 |
| D. Heaps | 22 – 27 |
| E. Tries | 28 – 31 |
| F. Range-query trees | 32 – 38 |

```mermaid
flowchart TD
    A["tree प्रश्न"] --> B{"उत्तर दोनों subtrees<br/>पर निर्भर?"}
    B -- हाँ --> B1["post-order recursion<br/>(एक लौटाएँ, दूसरा record)"]
    A --> C{"level / depth /<br/>'view' प्रश्न?"}
    C -- हाँ --> C1["level size के साथ BFS"]
    A --> D{"sorted क्रम मायने रखता है?<br/>(BST)"}
    D -- हाँ --> D1["in-order, या<br/>bounds के साथ walk"]
    A --> E{"बार-बार<br/>min / max चाहिए?"}
    E -- हाँ --> E1["heap"]
    A --> F{"स्ट्रिंग या bits के<br/>prefixes?"}
    F -- हाँ --> F1["trie / binary trie"]
    A --> G{"updates के साथ<br/>range queries?"}
    G -- हाँ --> G1["Fenwick या segment tree"]
```

---

<a id="a-binary-tree-basics"></a>
## A. Binary tree की बुनियाद

<a id="p01--maximum-depth-and-minimum-depth-the-minimum-must-end-at-a-leaf"></a>
### P01 🟢 Maximum depth और minimum depth (minimum एक leaf पर ख़त्म होना चाहिए)
<details><summary>संकेत</summary>Minimum के लिए: अगर एक child NULL है, आपको दूसरे में नीचे जाना <b>ही पड़ेगा</b>। BFS पहले मिले leaf पर रुक सकता है।</details>

📄 `solutions/p01_depths.c`

<a id="p02--symmetric-tree-recursive-and-iterative"></a>
### P02 🟢 Symmetric tree (recursive और iterative)
<details><summary>संकेत</summary><code>mirror(a, b)</code> लिखें और a->left को b->right से, और a->right को b->left से compare करें।</details>

📄 `solutions/p02_symmetric_tree.c`

<a id="p03--same-tree-and-subtree-of-another-tree-also-via-serialisation"></a>
### P03 🟡 Same tree, और दूसरे tree का subtree (serialisation से भी)
<details><summary>संकेत</summary>Serialise करते समय, हर token को delimiter से शुरू करें। वरना subtree "2", "12" के अंदर मेल खा जाएगा।</details>

📄 `solutions/p03_same_and_subtree.c`

<a id="p04--invert-a-binary-tree-recursive-and-with-a-queue"></a>
### P04 🟢 Binary tree को invert करें (recursive और queue से)
📄 `solutions/p04_invert_tree.c`

### P05 🟡 Zigzag level-order traversal
<details><summary>संकेत</summary>BFS इस्तेमाल करें, एक बार में एक level। Odd levels पर, हर मान को level के index <code>w − 1 − i</code> पर लिखें।</details>

📄 `solutions/p05_zigzag_level_order.c`

<a id="p06--right-side-view-and-left-side-view"></a>
### P06 🟡 Right side view और left side view
<details><summary>संकेत</summary>ऐसा DFS करें जो पहले right child पर जाए। हर नई depth पर पहुँचा पहला node वह है जो आप देखते हैं।</details>

📄 `solutions/p06_right_side_view.c`

<a id="p07--is-the-tree-height-balanced-in-on"></a>
### P07 🟢 क्या tree height-balanced है, O(n) में?
<details><summary>संकेत</summary>Height लौटाएँ, या "unbalanced" के लिए −1, और −1 को सीधे ऊपर भेजें।</details>

📄 `solutions/p07_balanced_check.c`

<a id="p08--count-the-nodes-of-a-complete-tree-in-olog²-n"></a>
### P08 🔴 Complete tree के nodes O(log² n) में गिनें
<details><summary>संकेत</summary>अगर सबसे बाईं depth सबसे दाईं depth के बराबर है, तो subtree perfect है और उसमें 2^h − 1 nodes हैं।</details>

📄 `solutions/p08_count_complete_nodes.c`

---

<a id="b-paths-and-construction"></a>
## B. Paths और construction

<a id="p09--all-root-to-leaf-paths-with-a-given-sum"></a>
### P09 🟡 दिए गए योग वाले सभी root-to-leaf paths
<details><summary>संकेत</summary>Backtrack: नीचे जाते समय मान push करें और वापस आते समय pop करें। सिर्फ़ <b>leaves</b> पर record करें।</details>

📄 `solutions/p09_root_to_leaf_paths.c`

<a id="p10--count-downward-paths-starting-anywhere-with-sum-k"></a>
### P10 🔴 योग k वाले नीचे जाते paths गिनें (कहीं से भी शुरू)
<details><summary>संकेत</summary>Root-to-node path पर count map के साथ prefix sums इस्तेमाल करें (Phase 8)। वापस आते समय current prefix को map से हटाएँ।</details>

📄 `solutions/p10_path_sum_any_downward.c`

<a id="p11--build-a-tree-from-in-order--post-order"></a>
### P11 🟡 In-order + post-order से tree बनाएँ
<details><summary>संकेत</summary>आख़िरी post-order मान root है। Post-order को उल्टा चलने से left से पहले right subtree मिलता है, इसलिए पहले right child बनाएँ।</details>

📄 `solutions/p11_build_in_post.c`

### P12 🟡 Level-order codec: `"[1,2,3,null,null,4,5]"`
📄 `solutions/p12_level_order_codec.c`

<a id="p13--flatten-a-tree-to-a-pre-order-linked-list-in-place-with-o1-memory"></a>
### P13 🟡 Tree को in place, O(1) मेमोरी के साथ, pre-order "linked list" में flatten करें
<details><summary>संकेत</summary>Right subtree को left subtree के सबसे दाएँ node पर लटकाएँ, फिर left subtree को right पर ले जाएँ।</details>

📄 `solutions/p13_flatten_to_list.c`

### P14 🔴 Vertical order traversal
<details><summary>संकेत</summary>हर node के लिए (column, row, value) इकट्ठा करें, sort करें, और column से group करें।</details>

📄 `solutions/p14_vertical_order.c`

---

## C. Binary search trees

<a id="p15--validate-a-bst-three-ways-bounds-in-order-iterative"></a>
### P15 🟢 BST को तीन तरीकों से validate करें (bounds, in-order, iterative)
<details><summary>संकेत</summary><code>long long</code> bounds इस्तेमाल करें ताकि INT_MIN और INT_MAX keys चलें।</details>

📄 `solutions/p15_validate_bst.c`

<a id="p16--order-statistic-bst-k-th-smallest-and-rank-in-oheight"></a>
### P16 🔴 Order-statistic BST: O(height) में k-वाँ सबसे छोटा और rank
<details><summary>संकेत</summary>हर node में subtree size रखें। कहाँ जाना है तय करने के लिए k को size(left) + 1 से compare करें।</details>

📄 `solutions/p16_order_statistics_bst.c`

<a id="p17--lca-in-a-bst-without-recursion"></a>
### P17 🟢 बिना recursion के BST में LCA
📄 `solutions/p17_lca_bst.c`

<a id="p18--sorted-array--balanced-bst-and-sorted-linked-list--balanced-bst-in-on"></a>
### P18 🟡 Sorted ऐरे → balanced BST, और sorted linked list → O(n) में balanced BST
<details><summary>संकेत</summary>List के लिए, in-order में बनाएँ: पहले left half (यह list nodes ख़र्च करता है), फिर current list node, फिर right half।</details>

📄 `solutions/p18_sorted_to_balanced_bst.c`

<a id="p19--bst-iterator-plus-two-sum-in-a-bst-with-two-iterators"></a>
### P19 🟡 BST iterator, साथ में दो iterators के साथ BST में two-sum
<details><summary>संकेत</summary>Left spine का stack रखें। next() में, एक node pop करें और उसके right child की left spine push करें।</details>

📄 `solutions/p19_bst_iterator.c`

<a id="p20--trim-a-bst-to-the-range-lo-hi-freeing-the-removed-nodes"></a>
### P20 🟡 BST को range [lo, hi] तक trim करें, हटाए nodes free करते हुए
📄 `solutions/p20_trim_bst.c`

<a id="p21--recover-a-bst-where-two-values-were-swapped-with-o1-memory"></a>
### P21 🔴 ऐसा BST recover करें जहाँ दो मान swap हो गए थे, O(1) मेमोरी के साथ
<details><summary>संकेत</summary>In-order traversal करें और "गिरावट" खोजें। पहली गिरावट का बड़ा मान और आख़िरी गिरावट का छोटा मान लें। O(1) मेमोरी के लिए Morris traversal इस्तेमाल करें।</details>

📄 `solutions/p21_recover_bst.c`

---

## D. Heaps

<a id="p22--k-th-largest-element-in-a-stream"></a>
### P22 🟢 Stream में k-वाँ सबसे बड़ा तत्व
<details><summary>संकेत</summary>आकार k का <b>min</b>-heap रखें; उसका root उत्तर है।</details>

📄 `solutions/p22_kth_largest_stream.c`

<a id="p23--merge-k-sorted-linked-lists-heap-and-divide-and-conquer"></a>
### P23 🟡 k sorted linked lists merge करें (heap, और divide and conquer)
📄 `solutions/p23_merge_k_sorted_lists.c`

<a id="p24--median-of-a-data-stream"></a>
### P24 🔴 Data stream का median
<details><summary>संकेत</summary>नीचे के आधे के लिए max-heap और ऊपर के आधे के लिए min-heap इस्तेमाल करें। Lower में push करें, lower का max ऊपर ले जाएँ, और अगर upper बहुत बड़ा हो जाए तो एक वापस नीचे ले जाएँ।</details>

📄 `solutions/p24_median_finder.c`

<a id="p25--k-closest-points-to-the-origin-heap-and-quickselect"></a>
### P25 🟡 Origin के सबसे पास k बिंदु (heap, और quickselect)
<details><summary>संकेत</summary>x² + y² compare करें। आपको कभी वर्गमूल की ज़रूरत नहीं।</details>

📄 `solutions/p25_k_closest_points.c`

<a id="p26--minimum-cost-to-connect-ropes"></a>
### P26 🟡 Ropes जोड़ने की न्यूनतम लागत
<details><summary>संकेत</summary>Greedy बनें: हमेशा दो सबसे छोटी ropes जोड़ें। यह वही merge step है जो Huffman coding इस्तेमाल करती है।</details>

📄 `solutions/p26_connect_ropes.c`

<a id="p27--is-a-pointer-based-tree-a-valid-max-heap-is-an-array-a-max-heap"></a>
### P27 🟡 क्या pointer-based tree valid max-heap है? क्या ऐरे max-heap है?
<details><summary>संकेत</summary>Nodes को ऐरे heap की तरह number करें। Tree ठीक तब complete है जब हर index n से छोटा हो।</details>

📄 `solutions/p27_tree_is_heap.c`

---

## E. Tries

<a id="p28--word-dictionary-with--wildcard-search"></a>
### P28 🟡 `.` wildcard search वाला word dictionary
<details><summary>संकेत</summary>अक्षर एक child का पालन करता है; <code>.</code> DFS से सभी 26 children आज़माता है।</details>

📄 `solutions/p28_wildcard_trie.c`

### P29 🟢 Longest common prefix (vertical scan, trie, sorting)
📄 `solutions/p29_longest_common_prefix.c`

<a id="p30--maximum-xor-of-two-numbers"></a>
### P30 🔴 दो संख्याओं का अधिकतम XOR
<details><summary>संकेत</summary>Bits पर high से low binary trie बनाएँ। हर level पर, अगर <b>उल्टा</b> bit मौजूद हो तो वहाँ जाएँ।</details>

📄 `solutions/p30_max_xor_pair.c`

<a id="p31--replace-each-word-with-its-shortest-dictionary-root"></a>
### P31 🟡 हर शब्द को उसके सबसे छोटे dictionary root से बदलें
📄 `solutions/p31_replace_words.c`

---

## F. Range-query trees

<a id="p32--range-sum-with-point-updates-fenwick-tree-and-iterative-segment-tree"></a>
### P32 🟡 Point updates के साथ range sum: Fenwick tree और iterative segment tree
📄 `solutions/p32_range_sum_mutable.c`

<a id="p33--count-smaller-elements-to-the-right"></a>
### P33 🔴 दाईं ओर छोटे तत्व गिनें
<details><summary>संकेत</summary>गिनतियों के Fenwick tree के साथ दाएँ से scan करें। पहले मानों को ranks में compress करें।</details>

📄 `solutions/p33_count_smaller_after_self.c`

<a id="p34--range-add--range-sum-with-two-fenwick-trees"></a>
### P34 🔴 दो Fenwick trees के साथ range add + range sum
<details><summary>संकेत</summary>Prefix sum P(i) = B1(i)·i − B2(i) है। निकालें कि [l, r] पर add B1 और B2 के साथ क्या करता है।</details>

📄 `solutions/p34_range_add_range_sum_bit.c`

<a id="p35--dynamic-k-th-smallest-with-a-fenwick-tree-binary-lifting"></a>
### P35 🔴 Fenwick tree के साथ dynamic k-वाँ सबसे छोटा (binary lifting)
📄 `solutions/p35_dynamic_kth_fenwick.c`

<a id="p36--maximum-subarray-sum-in-a-range-with-point-updates"></a>
### P36 🔴 Range में maximum subarray sum, point updates के साथ
<details><summary>संकेत</summary>हर node चार संख्याएँ रखता है: sum, best prefix, best suffix और best। Best उत्तर बीच को पार कर सकता है: L.suf + R.pre।</details>

📄 `solutions/p36_segment_max_subarray.c`

<a id="p37--static-range-minimum-in-o1-sparse-table"></a>
### P37 🟡 O(1) में static range minimum: sparse table
<details><summary>संकेत</summary>लंबाई 2^k के दो overlap करते blocks [l, r] को cover करते हैं। Min के लिए overlap ठीक है, पर sum के लिए ग़लत होगा।</details>

📄 `solutions/p37_sparse_table_rmq.c`

<a id="p38--lazy-segment-tree-with-range-assign-and-range-min"></a>
### P38 🔴 Range **assign** और range min वाला lazy segment tree
<details><summary>संकेत</summary>नया assignment pending वाले को <b>बदल देता</b> है। अलग "has pending" flag रखें, क्योंकि कोई भी मान (0 भी) assign हो सकता है।</details>

📄 `solutions/p38_lazy_assign_min.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30 या ज़्यादा हल करें, P10, P16, P24 और P36 समेत, फिर **Phase 10 — Graphs** पर जाएँ।
