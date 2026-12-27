# Phase 6 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Code likhne se pehle list ko dibbon aur teeron ki tarah **banao**, aur har pointer badlaav ke baad dobara banao.
2. Har baar teen edge-case sawaal poochho: *khaali list? ek node? kya head badalta hai?*
3. Usi operation ke array version se test karo (har solution ye karta hai, `list_util.h` use karke).
4. **valgrind** ke neeche chalao. Leak ya invalid read wala linked-list solution poora nahi hai.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Basics | 1 – 8 |
| B. Reversal | 9 – 13 |
| C. Fast aur slow pointers, cycles | 14 – 19 |
| D. Merging aur sorting | 20 – 24 |
| E. Classic combinations | 25 – 34 |
| F. Variants aur upyog | 35 – 38 |

```mermaid
flowchart TD
    A["linked list problem"] --> B{"kya head badal sakta hai?"}
    B -- Haan --> C["dummy node use karo<br/>ya Node ** (pointer to pointer)"]
    B -- Nahi --> D["saadhaaran traversal"]
    A --> E{"beech, aakhir se n-th,<br/>ya cycle info chahiye?"}
    E -- Haan --> F["fast aur slow pointers"]
    A --> G{"kram palatna hai?"}
    G -- Haan --> H["3-pointer reversal<br/>(shayad aadhi list ka)"]
    A --> I{"do sorted lists / sorting?"}
    I -- Haan --> J["dummy + tail se merge<br/>merge sort"]
```

---

## A. Basics

<a id="p01--length-iterative-and-recursive-and-evenodd-length-without-counting"></a>
### P01 🟢 Length, iterative aur recursive, aur bina gine even/odd length
<details><summary>Hint</summary>Ek baar mein do nodes koodo. Agar theek NULL par utro, to length even hai.</details>

📄 `solutions/p01_length.c`

### P02 🟢 Search, k-th node, recursive contains
📄 `solutions/p02_search_nth.c`

<a id="p03--insert-at-a-1-based-position"></a>
### P03 🟡 1-based position par insert
Position 1 naye node ko head banata hai, aur position len+1 tail. Galat positions reject karo.

<details><summary>Hint</summary>Ek <code>Node **link</code> ko pos−1 baar aage chalao, phir <code>*link</code> par insert karo.</details>

📄 `solutions/p03_insert_position.c`

<a id="p04--delete-at-a-1-based-position-and-return-the-value"></a>
### P04 🟡 1-based position par delete aur value return
📄 `solutions/p04_delete_position.c`

<a id="p05--remove-every-node-with-value-v"></a>
### P05 🟢 Value v wala har node hatao
<details><summary>Hint</summary>Dummy node use karo taaki head hatane ke liye special code na chahiye.</details>

📄 `solutions/p05_remove_all_value.c`

<a id="p06--sorted-list-a-keep-one-copy-of-each-value-b-remove-every-value-that-is-duplicated"></a>
### P06 🟡 Sorted list: (a) har value ki ek copy rakho, (b) dohraayi gayi har value hatao
`[1,2,3,3,4,4,5] → (b) [1,2,5]`

📄 `solutions/p06_dedup_sorted.c`

<a id="p07--remove-duplicates-from-an-unsorted-list-keeping-the-first-occurrences"></a>
### P07 🟡 Unsorted list se duplicates hatao, pehli ghatnaayein rakhte hue
<details><summary>Hint</summary>Bina extra memory ke ye O(n²) hai: har node ke liye, baad ki copies delete karo. <code>seen[]</code> array ke saath O(n).</details>

📄 `solutions/p07_dedup_unsorted.c`

<a id="p08--count-a-value-list--new-array-array--reversed-list-deep-copy"></a>
### P08 🟢 Value gino, list → naya array, array → ulti list, deep copy
📄 `solutions/p08_list_array_roundtrip.c`

---

## B. Reversal

<a id="p09--reverse-iteratively"></a>
### P09 🟢 Iteratively ulto
Verify karo ki wahi nodes dobara use hote hain.

📄 `solutions/p09_reverse_iterative.c`

<a id="p10--reverse-recursively-two-ways"></a>
### P10 🟡 Recursively ulto (do tareeke)
📄 `solutions/p10_reverse_recursive.c`

<a id="p11--reverse-between-positions-m-and-n-in-one-pass"></a>
### P11 🟡 Ek pass mein positions m aur n ke beech ulto
`[1,2,3,4,5], m=2, n=4 → [1,4,3,2,5]`

<details><summary>Hint</summary>Node m−1 par ruko. Phir n−m baar, segment ke pehle node ke baad wala node lo aur use segment ke aage le jao.</details>

📄 `solutions/p11_reverse_between.c`

<a id="p12--reverse-in-groups-of-k-with-an-option-to-reverse-a-short-last-group-too"></a>
### P12 🔴 k ke groups mein ulto (chhote aakhri group ko bhi ulatne ke vikalp ke saath)
📄 `solutions/p12_reverse_k_groups.c`

<a id="p13--swap-adjacent-nodes-in-pairs"></a>
### P13 🟡 Paas-paas ke nodes ko jodiyon mein swap karo
Nodes khud swap karo, sirf unki values nahi.

📄 `solutions/p13_swap_pairs.c`

---

<a id="c-fast--slow-pointers-cycles"></a>
## C. Fast aur slow pointers, cycles

<a id="p14--find-the-middle-then-delete-it"></a>
### P14 🟢 Beech dhoondho, phir use delete karo
<details><summary>Hint</summary>Delete karne ke liye beech se pehle wala node chahiye, isliye fast pointer ko do steps aage se shuru karo.</details>

📄 `solutions/p14_middle_node.c`

<a id="p15--remove-the-n-th-node-from-the-end-in-one-pass"></a>
### P15 🟡 Ek pass mein aakhir se n-th node hatao
📄 `solutions/p15_remove_nth_from_end.c`

<a id="p16--detect-a-cycle"></a>
### P16 🟢 Cycle detect karo
📄 `solutions/p16_detect_cycle.c`

<a id="p17--find-the-start-of-the-cycle-and-the-length-of-the-tail-before-it"></a>
### P17 🟡 Cycle ki shuruaat aur usse pehle ki poonchh ki length dhoondho
📄 `solutions/p17_cycle_start.c`

<a id="p18--find-the-duplicate-number-with-floyd"></a>
### P18 🔴 Floyd se duplicate number dhoondho
Array mein 1..n mein n+1 values hain. O(1) space use karo aur array mat badlo.

<details><summary>Hint</summary>

`i → a[i]` ko index 0 se shuru hone wali linked list maano. Duplicate value wahi hai jahan cycle shuru hoti hai.
</details>

📄 `solutions/p18_find_duplicate_floyd.c`

<a id="p19--happy-number-floyd-on-a-function-sequence"></a>
### P19 🟡 Happy number (function sequence par Floyd)
📄 `solutions/p19_happy_number.c`

---

<a id="d-merging--sorting"></a>
## D. Merging aur sorting

<a id="p20--merge-two-sorted-lists"></a>
### P20 🟢 Do sorted lists merge karo
📄 `solutions/p20_merge_two_sorted.c`

<a id="p21--merge-k-sorted-lists-in-on-log-k"></a>
### P21 🟡 O(N log k) mein k sorted lists merge karo
📄 `solutions/p21_merge_k_lists.c`

<a id="p22--sort-a-list-in-on-log-n-with-o1-extra-space-bottom-up-merge-sort"></a>
### P22 🔴 O(1) extra space ke saath O(n log n) mein list sort karo (bottom-up merge sort)
<details><summary>Hint</summary>

Size 1, 2, 4, … ke runs merge karo. Do helpers likho: `split(h, n)` pehle n nodes kaatta hai, aur `merge_into` do runs merge karke naya tail return karta hai.
</details>

📄 `solutions/p22_sort_list.c`

<a id="p23--insertion-sort-on-a-list"></a>
### P23 🟡 List par insertion sort
📄 `solutions/p23_insertion_sort_list.c`

<a id="p24--partition-around-x-keeping-the-order-in-both-parts"></a>
### P24 🟡 x ke aas-paas partition, dono hisson mein kram rakhte hue
<details><summary>Hint</summary>Do dummies se do lists banao aur jodo. Aakhri node ka <code>next</code> NULL karna yaad rakho.</details>

📄 `solutions/p24_partition_list.c`

---

## E. Classic combinations

<a id="p25--palindrome-check-in-o1-space-restoring-the-list"></a>
### P25 🟡 O(1) space mein palindrome check, list wapas theek karte hue
📄 `solutions/p25_palindrome_o1.c`

<a id="p26--intersection-of-two-lists-y-shape"></a>
### P26 🟡 Do lists ka intersection (Y aakaar)
<details><summary>Hint</summary>A phir B par chalo, aur B phir A par. Dono pointers barabar kul doori tay karte hain, isliye junction par milte hain.</details>

📄 `solutions/p26_intersection.c`

<a id="p27--add-two-numbers-stored-in-reverse-digit-order"></a>
### P27 🟢 Ulte digit kram mein store do numbers jodo
📄 `solutions/p27_add_numbers_reverse.c`

<a id="p28--add-two-numbers-stored-in-forward-digit-order"></a>
### P28 🟡 Seedhe digit kram mein store do numbers jodo
📄 `solutions/p28_add_numbers_forward.c`

<a id="p29--rotate-right-by-k"></a>
### P29 🟡 k se right rotate
📄 `solutions/p29_rotate_list.c`

<a id="p30--odd-positions-first-then-even-positions"></a>
### P30 🟡 Pehle odd positions, phir even positions
📄 `solutions/p30_odd_even_list.c`

### P31 🔴 Reorder L0 Ln L1 Ln−1 …
<details><summary>Hint</summary>Beech dhoondho, doosra aadha ulto, phir dono aadhon ko baari-baari jodo.</details>

📄 `solutions/p31_reorder_list.c`

<a id="p32--copy-a-list-with-random-pointers-in-o1-extra-space"></a>
### P32 🔴 O(1) extra space mein random pointers wali list copy karo
<details><summary>Hint</summary>Copies beech-beech mein rakho (A A' B B' …), <code>copy-&gt;random = orig-&gt;random-&gt;next</code> set karo, phir lists alag karo.</details>

📄 `solutions/p32_copy_random_list.c`

<a id="p33--flatten-a-multilevel-doubly-linked-list"></a>
### P33 🔴 Multilevel doubly linked list ko flat karo
📄 `solutions/p33_flatten_multilevel.c`

<a id="p34--delete-a-node-given-only-a-pointer-to-it"></a>
### P34 🟢 Sirf pointer diye gaye node ko delete karo
📄 `solutions/p34_delete_given_node.c`

---

<a id="f-variants--applications"></a>
## F. Variants aur upyog

<a id="p35--a-deque-on-a-doubly-linked-list-plus-in-place-reversal"></a>
### P35 🟡 Doubly linked list par deque, plus in-place reversal
📄 `solutions/p35_deque_doubly.c`

<a id="p36--split-a-circular-list-into-two-circular-halves"></a>
### P36 🟡 Circular list ko do circular aadhon mein todo
📄 `solutions/p36_split_circular.c`

<a id="p37--lru-cache-with-o1-get-and-put"></a>
### P37 🔴 O(1) get aur put ke saath LRU cache
<details><summary>Hint</summary>Sentinels wali doubly linked list (sabse haal ka aage) plus key → node table use karo.</details>

📄 `solutions/p37_lru_cache.c`

<a id="p38--polynomial-multiplication-with-linked-lists"></a>
### P38 🟡 Linked lists se polynomial guna
📄 `solutions/p38_polynomial_multiply.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30+ saaf valgrind runs ke saath hal karo, phir **Phase 7 — Stacks aur Queues** par jao.
