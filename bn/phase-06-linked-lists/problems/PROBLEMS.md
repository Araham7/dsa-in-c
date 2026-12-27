# Phase 6 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. কোড লেখার আগে list বাক্স আর তীর দিয়ে **আঁকো**, আর প্রতিটি পয়েন্টার বদলের পর আবার আঁকো।
2. প্রতিবার তিনটি edge-case প্রশ্ন করো: *ফাঁকা list? একটি node? head কি বদলায়?*
3. একই অপারেশনের অ্যারে সংস্করণের সাথে পরীক্ষা করো (প্রতিটি সমাধান এটা করে, `list_util.h` দিয়ে)।
4. **valgrind**-এর অধীনে চালাও। leak বা invalid read-ওয়ালা linked-list সমাধান সম্পূর্ণ নয়।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. মৌলিক বিষয় | 1 – 8 |
| B. Reversal | 9 – 13 |
| C. Fast আর slow pointers, cycle | 14 – 19 |
| D. Merging আর sorting | 20 – 24 |
| E. চিরাচরিত সমাবেশ | 25 – 34 |
| F. রূপভেদ আর প্রয়োগ | 35 – 38 |

```mermaid
flowchart TD
    A["linked list সমস্যা"] --> B{"head কি বদলাতে পারে?"}
    B -- হ্যাঁ --> C["dummy node ব্যবহার করো<br/>বা Node ** (pointer to pointer)"]
    B -- না --> D["সাধারণ traversal"]
    A --> E{"মধ্য, শেষ থেকে n-তম,<br/>বা cycle তথ্য লাগবে?"}
    E -- হ্যাঁ --> F["fast আর slow pointers"]
    A --> G{"ক্রম উল্টাতে হবে?"}
    G -- হ্যাঁ --> H["3-pointer reversal<br/>(হয়তো অর্ধেক list-এর)"]
    A --> I{"দুটি sorted list / sorting?"}
    I -- হ্যাঁ --> J["dummy + tail দিয়ে merge<br/>merge sort"]
```

---

<a id="a-basics"></a>
## A. মৌলিক বিষয়

<a id="p01--length-iterative-and-recursive-and-evenodd-length-without-counting"></a>
### P01 🟢 দৈর্ঘ্য, iterative আর recursive, আর না গুনে জোড়/বিজোড় দৈর্ঘ্য
<details><summary>ইঙ্গিত</summary>একবারে দুটি node লাফাও। ঠিক NULL-এ নামলে দৈর্ঘ্য জোড়।</details>

📄 `solutions/p01_length.c`

<a id="p02--search-k-th-node-recursive-contains"></a>
### P02 🟢 খোঁজ, k-তম node, recursive contains
📄 `solutions/p02_search_nth.c`

<a id="p03--insert-at-a-1-based-position"></a>
### P03 🟡 1-based অবস্থানে insert
অবস্থান 1 নতুন node-কে head করে, আর len+1 tail। অবৈধ অবস্থান বাতিল করো।

<details><summary>ইঙ্গিত</summary>একটি <code>Node **link</code> pos−1 বার এগোও, তারপর <code>*link</code>-এ insert করো।</details>

📄 `solutions/p03_insert_position.c`

<a id="p04--delete-at-a-1-based-position-and-return-the-value"></a>
### P04 🟡 1-based অবস্থানে delete আর মান ফেরত
📄 `solutions/p04_delete_position.c`

<a id="p05--remove-every-node-with-value-v"></a>
### P05 🟢 মান v-এর প্রতিটি node সরাও
<details><summary>ইঙ্গিত</summary>Dummy node ব্যবহার করো যাতে head সরাতে বিশেষ কোড না লাগে।</details>

📄 `solutions/p05_remove_all_value.c`

<a id="p06--sorted-list-a-keep-one-copy-of-each-value-b-remove-every-value-that-is-duplicated"></a>
### P06 🟡 Sorted list: (a) প্রতিটি মানের একটি কপি রাখো, (b) পুনরাবৃত্ত প্রতিটি মান সরাও
`[1,2,3,3,4,4,5] → (b) [1,2,5]`

📄 `solutions/p06_dedup_sorted.c`

<a id="p07--remove-duplicates-from-an-unsorted-list-keeping-the-first-occurrences"></a>
### P07 🟡 Unsorted list থেকে ডুপ্লিকেট সরাও, প্রথম উপস্থিতি রেখে
<details><summary>ইঙ্গিত</summary>বাড়তি মেমরি ছাড়া O(n²): প্রতিটি node-এর পরের কপি delete করো। <code>seen[]</code> অ্যারেতে O(n)।</details>

📄 `solutions/p07_dedup_unsorted.c`

<a id="p08--count-a-value-list--new-array-array--reversed-list-deep-copy"></a>
### P08 🟢 মান গোনো, list → নতুন অ্যারে, অ্যারে → উল্টো list, deep copy
📄 `solutions/p08_list_array_roundtrip.c`

---

## B. Reversal

<a id="p09--reverse-iteratively"></a>
### P09 🟢 Iteratively উল্টাও
যাচাই করো একই node আবার ব্যবহৃত হয়।

📄 `solutions/p09_reverse_iterative.c`

<a id="p10--reverse-recursively-two-ways"></a>
### P10 🟡 Recursively উল্টাও (দুভাবে)
📄 `solutions/p10_reverse_recursive.c`

<a id="p11--reverse-between-positions-m-and-n-in-one-pass"></a>
### P11 🟡 এক পাসে অবস্থান m আর n-এর মাঝে উল্টাও
`[1,2,3,4,5], m=2, n=4 → [1,4,3,2,5]`

<details><summary>ইঙ্গিত</summary>Node m−1-এ থামো। তারপর n−m বার segment-এর প্রথম node-এর পরেরটা নিয়ে segment-এর সামনে নিয়ে যাও।</details>

📄 `solutions/p11_reverse_between.c`

<a id="p12--reverse-in-groups-of-k-with-an-option-to-reverse-a-short-last-group-too"></a>
### P12 🔴 k-এর দলে উল্টাও (ছোট শেষ দলও উল্টানোর বিকল্পসহ)
📄 `solutions/p12_reverse_k_groups.c`

<a id="p13--swap-adjacent-nodes-in-pairs"></a>
### P13 🟡 পাশাপাশি node জোড়ায় অদলবদল করো
Node নিজেরাই অদলবদল করো, শুধু মান নয়।

📄 `solutions/p13_swap_pairs.c`

---

<a id="c-fast--slow-pointers-cycles"></a>
## C. Fast আর slow pointers, cycle

<a id="p14--find-the-middle-then-delete-it"></a>
### P14 🟢 মধ্য খোঁজো, তারপর delete করো
<details><summary>ইঙ্গিত</summary>Delete করতে মধ্যের আগের node লাগে, তাই fast পয়েন্টার দুই ধাপ এগিয়ে শুরু করো।</details>

📄 `solutions/p14_middle_node.c`

<a id="p15--remove-the-n-th-node-from-the-end-in-one-pass"></a>
### P15 🟡 এক পাসে শেষ থেকে n-তম node সরাও
📄 `solutions/p15_remove_nth_from_end.c`

<a id="p16--detect-a-cycle"></a>
### P16 🟢 Cycle শনাক্ত করো
📄 `solutions/p16_detect_cycle.c`

<a id="p17--find-the-start-of-the-cycle-and-the-length-of-the-tail-before-it"></a>
### P17 🟡 Cycle-এর শুরু আর তার আগের লেজের দৈর্ঘ্য খোঁজো
📄 `solutions/p17_cycle_start.c`

<a id="p18--find-the-duplicate-number-with-floyd"></a>
### P18 🔴 Floyd দিয়ে ডুপ্লিকেট সংখ্যা খোঁজো
অ্যারেতে 1..n-এ n+1টি মান। O(1) জায়গা ব্যবহার করো আর অ্যারে বদলিও না।

<details><summary>ইঙ্গিত</summary>

`i → a[i]`-কে index 0 থেকে শুরু হওয়া linked list ধরো। ডুপ্লিকেট মান সেখানেই যেখানে cycle শুরু।
</details>

📄 `solutions/p18_find_duplicate_floyd.c`

<a id="p19--happy-number-floyd-on-a-function-sequence"></a>
### P19 🟡 Happy number (function sequence-এ Floyd)
📄 `solutions/p19_happy_number.c`

---

<a id="d-merging--sorting"></a>
## D. Merging আর sorting

<a id="p20--merge-two-sorted-lists"></a>
### P20 🟢 দুটি sorted list merge করো
📄 `solutions/p20_merge_two_sorted.c`

<a id="p21--merge-k-sorted-lists-in-on-log-k"></a>
### P21 🟡 O(N log k)-এ k-টি sorted list merge করো
📄 `solutions/p21_merge_k_lists.c`

<a id="p22--sort-a-list-in-on-log-n-with-o1-extra-space-bottom-up-merge-sort"></a>
### P22 🔴 O(1) অতিরিক্ত জায়গায় O(n log n)-এ list sort করো (bottom-up merge sort)
<details><summary>ইঙ্গিত</summary>

আকার 1, 2, 4, …-এর run merge করো। দুটি সহায়ক লেখো: `split(h, n)` প্রথম n-টি node কেটে নেয়, আর `merge_into` দুটি run merge করে নতুন tail ফেরত দেয়।
</details>

📄 `solutions/p22_sort_list.c`

<a id="p23--insertion-sort-on-a-list"></a>
### P23 🟡 List-এ insertion sort
📄 `solutions/p23_insertion_sort_list.c`

<a id="p24--partition-around-x-keeping-the-order-in-both-parts"></a>
### P24 🟡 x-এর চারপাশে partition, দুই অংশেই ক্রম রেখে
<details><summary>ইঙ্গিত</summary>দুটি dummy দিয়ে দুটি list বানিয়ে জোড়ো। শেষ node-এর <code>next</code> NULL করতে মনে রাখো।</details>

📄 `solutions/p24_partition_list.c`

---

<a id="e-classic-combinations"></a>
## E. চিরাচরিত সমাবেশ

<a id="p25--palindrome-check-in-o1-space-restoring-the-list"></a>
### P25 🟡 O(1) জায়গায় প্যালিনড্রোম যাচাই, list ফিরিয়ে দিয়ে
📄 `solutions/p25_palindrome_o1.c`

<a id="p26--intersection-of-two-lists-y-shape"></a>
### P26 🟡 দুটি list-এর intersection (Y আকার)
<details><summary>ইঙ্গিত</summary>A তারপর B-তে হাঁটো, আর B তারপর A-তে। দুটি পয়েন্টার সমান মোট দূরত্ব পার হয়, তাই junction-এ মেলে।</details>

📄 `solutions/p26_intersection.c`

<a id="p27--add-two-numbers-stored-in-reverse-digit-order"></a>
### P27 🟢 উল্টো অঙ্ক-ক্রমে রাখা দুটি সংখ্যা যোগ করো
📄 `solutions/p27_add_numbers_reverse.c`

<a id="p28--add-two-numbers-stored-in-forward-digit-order"></a>
### P28 🟡 সোজা অঙ্ক-ক্রমে রাখা দুটি সংখ্যা যোগ করো
📄 `solutions/p28_add_numbers_forward.c`

<a id="p29--rotate-right-by-k"></a>
### P29 🟡 k দিয়ে ডানে rotate
📄 `solutions/p29_rotate_list.c`

<a id="p30--odd-positions-first-then-even-positions"></a>
### P30 🟡 আগে বিজোড় অবস্থান, তারপর জোড় অবস্থান
📄 `solutions/p30_odd_even_list.c`

### P31 🔴 Reorder L0 Ln L1 Ln−1 …
<details><summary>ইঙ্গিত</summary>মধ্য খোঁজো, দ্বিতীয় অর্ধেক উল্টাও, তারপর দুই অর্ধেক পালা করে জোড়ো।</details>

📄 `solutions/p31_reorder_list.c`

<a id="p32--copy-a-list-with-random-pointers-in-o1-extra-space"></a>
### P32 🔴 O(1) অতিরিক্ত জায়গায় random pointer-ওয়ালা list কপি করো
<details><summary>ইঙ্গিত</summary>কপি মাঝে মাঝে বসাও (A A' B B' …), <code>copy-&gt;random = orig-&gt;random-&gt;next</code> সেট করো, তারপর list আলাদা করো।</details>

📄 `solutions/p32_copy_random_list.c`

<a id="p33--flatten-a-multilevel-doubly-linked-list"></a>
### P33 🔴 Multilevel doubly linked list flat করো
📄 `solutions/p33_flatten_multilevel.c`

<a id="p34--delete-a-node-given-only-a-pointer-to-it"></a>
### P34 🟢 শুধু পয়েন্টার দেওয়া node delete করো
📄 `solutions/p34_delete_given_node.c`

---

<a id="f-variants--applications"></a>
## F. রূপভেদ আর প্রয়োগ

<a id="p35--a-deque-on-a-doubly-linked-list-plus-in-place-reversal"></a>
### P35 🟡 Doubly linked list-এ deque, আর in-place reversal
📄 `solutions/p35_deque_doubly.c`

<a id="p36--split-a-circular-list-into-two-circular-halves"></a>
### P36 🟡 Circular list দুই circular অর্ধেকে ভাঙো
📄 `solutions/p36_split_circular.c`

<a id="p37--lru-cache-with-o1-get-and-put"></a>
### P37 🔴 O(1) get আর put-সহ LRU cache
<details><summary>ইঙ্গিত</summary>Sentinel-সহ doubly linked list (সাম্প্রতিকটা সামনে) আর key → node টেবিল ব্যবহার করো।</details>

📄 `solutions/p37_lru_cache.c`

<a id="p38--polynomial-multiplication-with-linked-lists"></a>
### P38 🟡 Linked list দিয়ে polynomial গুণ
📄 `solutions/p38_polynomial_multiply.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30+ পরিষ্কার valgrind রানসহ সমাধান করো, তারপর **Phase 7 — Stacks আর Queues**-এ যাও।
