# Phase 4 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. কোড করার আগে 3টি recursion প্রশ্নের উত্তর দাও: *ক্ষুদ্রতম ইনপুট? কীভাবে ছোট করবে? কীভাবে মেলাবে?*
2. Backtracking-এর জন্য উত্তর দাও: *বিকল্প কী? কী একে অবৈধ করে? সমাধান কখন পূর্ণ?*
3. Recursion tree-এর প্রথম দুই স্তর কাগজে আঁকো।
4. তোমার উত্তর `../solutions/`-এ ব্যবহৃত গণনা বা brute force দিয়ে যাচাই করো।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. মৌলিক recursion | 1 – 8 |
| B. Tree recursion আর memoization | 9 – 14 |
| C. উপসেট আর subsequence | 15 – 20 |
| D. বিন্যাস আর সমাবেশ | 21 – 27 |
| E. চিরাচরিত backtracking | 28 – 38 |

```mermaid
flowchart TD
    A["নতুন সমস্যা"] --> B{"সব সমাধান চাই,<br/>নাকি একটি খুঁজতে হবে?"}
    B -- "না: ছোট মান থেকে একটি<br/>মান বের করতে হবে" --> C["সাধারণ recursion<br/>(+ memo যদি subproblem পুনরাবৃত্ত হয়)"]
    B -- "হ্যাঁ" --> D{"কী ধরনের বিকল্প?"}
    D -- "প্রতিটি বস্তু নাও / বাদ দাও" --> E["উপসেট: pick / not-pick"]
    D -- "পরে কোন বস্তু আসবে,<br/>ক্রম গুরুত্বপূর্ণ" --> F["বিন্যাস: used[] বা swap"]
    D -- "পরে কোন বস্তু,<br/>ক্রম গুরুত্বহীন" --> G["সমাবেশ: start index"]
    D -- "নিয়মের অধীনে কিছু বসানো" --> H["constraint backtracking<br/>(N-Queens, Sudoku, colouring)"]
    D -- "গ্রিডে চলা" --> I["visited[] সহ grid DFS"]
```

---

<a id="a-basic-recursion"></a>
## A. মৌলিক recursion

<a id="p01--sequences-without-loops"></a>
### P01 🟢 লুপ ছাড়া অনুক্রম
শুধু recursion দিয়ে `1..n`, `n..1`, আর "পাহাড়" `1 2 … n … 2 1` বানাও।

<details><summary>ইঙ্গিত</summary>পাহাড়ে recursive call-এর <b>আগে</b> আর <b>পরে</b> দুই জায়গাতেই কাজ লাগে।</details>

📄 `solutions/p01_print_sequences.c`

<a id="p02--digits-recursively"></a>
### P02 🟢 অঙ্ক, recursively
অঙ্ক গোনো, যোগ করো, সংখ্যা উল্টাও, আর যাচাই করো অঙ্কগুলো non-decreasing কিনা।

<details><summary>ইঙ্গিত</summary>

উল্টাতে একটি accumulator সাথে নাও: `rev(n, acc) = rev(n/10, acc*10 + n%10)`।
</details>

📄 `solutions/p02_digits_recursive.c`

<a id="p03--powerx-n-for-any-integer-n"></a>
### P03 🟡 যেকোনো পূর্ণসংখ্যা n-এর জন্য power(x, n)
ঋণাত্মক n, `LLONG_MIN` সহ, O(log |n|) call-এ সামলাও।

<details><summary>ইঙ্গিত</summary>

`n / 2`-এ recurse করো, যা চিহ্ন রাখে। বিজোড় n-এ x দিয়ে গুণ (n > 0) বা x দিয়ে ভাগ (n < 0)। কখনো `-n` বের কোরো না।
</details>

📄 `solutions/p03_power_recursive.c`

<a id="p04--reverse-a-string--check-a-palindrome-recursively"></a>
### P04 🟢 স্ট্রিং উল্টাও / প্যালিনড্রোম যাচাই, recursively
প্যালিনড্রোম যাচাইয়ে অক্ষর-নয় এমন চিহ্ন আর case উপেক্ষা করো।

📄 `solutions/p04_reverse_string_recursive.c`

<a id="p05--sorted-check-first-and-last-occurrence-all-occurrences"></a>
### P05 🟡 Sorted যাচাই, প্রথম আর শেষ উপস্থিতি, সব উপস্থিতি
<details><summary>ইঙ্গিত</summary>

**শেষ** উপস্থিতির জন্য আগে বাকি অ্যারেতে খোঁজো। সেখানে কিছু না পেলে তবেই বর্তমান উপাদান দেখো।
</details>

📄 `solutions/p05_first_last_sorted.c`

<a id="p06--number-to-any-base-216-recursively"></a>
### P06 🟢 সংখ্যা যেকোনো ভিত্তিতে (2–16), recursively
<details><summary>ইঙ্গিত</summary>আগে <code>n / b</code>-এ recurse করো, তারপর <code>n % b</code>-এর অঙ্ক লেখো।</details>

📄 `solutions/p06_to_base_recursive.c`

<a id="p07--josephus-problem"></a>
### P07 🟡 Josephus সমস্যা
n জন বৃত্তে দাঁড়িয়ে, প্রতি k-তম জনকে সরানো হয়। কে বাঁচে?

<details><summary>ইঙ্গিত</summary>

J(1) = 0, আর J(n) = (J(n−1) + k) mod n। প্রথম সরানোর পর বৃত্ত k ঘর পরে "আবার শুরু" হয়।
</details>

📄 `solutions/p07_josephus.c`

<a id="p08--ackermann-function-nested-recursion"></a>
### P08 🟡 Ackermann ফাংশন (nested recursion)
A(1,n) = n+2, A(2,n) = 2n+3 আর A(3,n) = 2ⁿ⁺³ − 3 যাচাই করো।

📄 `solutions/p08_ackermann_nested.c`

---

<a id="b-tree-recursion--memoization"></a>
## B. Tree recursion আর memoization

<a id="p09--stairs-with-1-2-or-3-steps"></a>
### P09 🟢 1, 2 বা 3 ধাপের সিঁড়ি
<details><summary>ইঙ্গিত</summary>ways(n) = ways(n−1) + ways(n−2) + ways(n−3)। এটা memoize করো।</details>

📄 `solutions/p09_stairs_123.c`

<a id="p10--tiling-a-2--n-board-with-dominoes"></a>
### P10 🟡 2 × n বোর্ড ডমিনো দিয়ে ঢাকা
<details><summary>ইঙ্গিত</summary>

সবচেয়ে বাঁয়ের কলাম হয় একটি খাড়া ডমিনো নয়তো দুটি শোয়ানো দিয়ে ঢাকে: T(n) = T(n−1) + T(n−2)।
</details>

📄 `solutions/p10_domino_tiling.c`

<a id="p11--friends-pairing"></a>
### P11 🟡 বন্ধু জোড়া
n বন্ধুর প্রত্যেকে একা থাকে বা ঠিক আরেকজনের সাথে জোড়া বাঁধে। কতগুলো বিন্যাস?

<details><summary>ইঙ্গিত</summary>f(n) = f(n−1) + (n−1)·f(n−2)</details>

📄 `solutions/p11_friends_pairing.c`

<a id="p12--grid-paths-with-obstacles-rightdown-moves-only"></a>
### P12 🟡 বাধাসহ grid path (শুধু ডান/নিচে চাল)
<details><summary>ইঙ্গিত</summary>paths(r, c) = paths(r+1, c) + paths(r, c+1)। আটকানো বা বাইরের ঘরে 0 ফেরত দাও, আর (r, c)-এ memoize করো।</details>

📄 `solutions/p12_grid_paths_obstacles.c`

<a id="p13--binary-strings-without-two-consecutive-1s"></a>
### P13 🟢 পরপর দুটি 1 ছাড়া বাইনারি স্ট্রিং
<details><summary>ইঙ্গিত</summary><code>'0'</code> সবসময় চলে। <code>'1'</code> চলে শুধু আগের অক্ষর <code>'1'</code> না হলে। গণনাটি একটি Fibonacci সংখ্যা।</details>

📄 `solutions/p13_binary_no_consecutive_ones.c`

<a id="p14--integer-partitions"></a>
### P14 🔴 পূর্ণসংখ্যা বিভাজন
n-কে ধনাত্মক পূর্ণসংখ্যার যোগফল হিসেবে লেখার উপায় গোনো, ক্রম উপেক্ষা করে। p(100) = 190,569,292।

<details><summary>ইঙ্গিত</summary>

P(n, m) ≤ m অংশ দিয়ে বিভাজন গোনে, আর P(n, m) = P(n−m, m) + P(n, m−1)। এটা memoize করো।
</details>

📄 `solutions/p14_integer_partitions.c`

---

<a id="c-subsets--subsequences"></a>
## C. উপসেট আর subsequence

<a id="p15--power-set-stored-in-memory"></a>
### P15 🟡 মেমরিতে রাখা power set
সব 2ⁿ উপসেট heap অ্যারে হিসেবে ফেরত দাও, আর যাচাই করো সব আলাদা।

<details><summary>ইঙ্গিত</summary>লেখার সময় বর্তমান buffer কপি করো। পয়েন্টার নিজে রাখলে প্রতিটি রাখা উপসেট একই হয়ে যায়।</details>

📄 `solutions/p15_power_set.c`

<a id="p16--subsets-with-duplicates"></a>
### P16 🟡 ডুপ্লিকেটসহ উপসেট
`[1,2,2] → [] [1] [1,2] [1,2,2] [2] [2,2]`

<details><summary>ইঙ্গিত</summary>Sort করো, তারপর <code>i &gt; start</code> হলে <code>a[i] == a[i-1]</code> বাদ দাও।</details>

📄 `solutions/p16_subsets_with_duplicates.c`

<a id="p17--count-the-subsequences-with-sum-k"></a>
### P17 🟢 যোগফল k-এর subsequence গোনো
উপাদান ঋণাত্মক হতে পারে।

📄 `solutions/p17_count_subsequences_sum_k.c`

<a id="p18--all-subsequences-of-a-string-distinct-ones-when-letters-repeat"></a>
### P18 🟢 স্ট্রিংয়ের সব subsequence (অক্ষর পুনরাবৃত্ত হলে ভিন্নগুলো)
📄 `solutions/p18_string_subsequences.c`

<a id="p19--subset-sum-with-pruning"></a>
### P19 🟡 Pruning-সহ subset sum
শুধু ধনাত্মক সংখ্যা। প্রথম পাওয়া উপসেটে থামো।

<details><summary>ইঙ্গিত</summary>অবরোহী ক্রমে sort করো, আর prune করো যখন বাকি target এখনো-পাওয়া সব সংখ্যার যোগফলের চেয়ে বড়।</details>

📄 `solutions/p19_subset_sum_pruned.c`

<a id="p20--partition-into-k-subsets-with-equal-sums"></a>
### P20 🔴 সমান যোগফলের k উপসেটে partition
`[4,3,2,3,5,2,1], k=4 → হ্যাঁ`

<details><summary>ইঙ্গিত</summary>

প্রতিটি সংখ্যা k-টি bucket-এর একটিতে রাখো, বড় সংখ্যা আগে। কোনো সংখ্যা *ফাঁকা* bucket-এ রাখা ব্যর্থ হলে অন্য ফাঁকা bucket চেষ্টা অর্থহীন, তাই `break`।
</details>

📄 `solutions/p20_partition_k_equal.c`

---

<a id="d-permutations--combinations"></a>
## D. বিন্যাস আর সমাবেশ

<a id="p21--permutations-of-a-string-in-lexicographic-order"></a>
### P21 🟢 Lexicographic ক্রমে স্ট্রিংয়ের বিন্যাস
📄 `solutions/p21_permutations_string.c`

<a id="p22--unique-permutations-when-there-are-duplicates"></a>
### P22 🟡 ডুপ্লিকেট থাকলে অনন্য বিন্যাস
<details><summary>ইঙ্গিত</summary>Sort করো, তারপর <code>a[i]</code> বাদ দাও যদি <code>a[i] == a[i-1]</code> আর <code>a[i-1]</code> এখন ব্যবহৃত না হয়।</details>

📄 `solutions/p22_permutations_duplicates.c`

<a id="p23--the-k-th-permutation-without-generating-the-others"></a>
### P23 🔴 বাকিগুলো না বানিয়ে k-তম বিন্যাস
`n=4, k=9 → 2314`

<details><summary>ইঙ্গিত</summary>

প্রতিটি প্রথম অঙ্ক (n−1)!-টি বিন্যাসের একটি ব্লকের নেতৃত্ব দেয়, তাই প্রথম অঙ্ক হলো বাকি অঙ্কের মধ্যে (k−1)/(n−1)! নম্বর অঙ্ক। বাকিতে recurse করো।
</details>

📄 `solutions/p23_kth_permutation.c`

<a id="p24--combinations-cn-k-with-pruning"></a>
### P24 🟢 Pruning-সহ সমাবেশ C(n, k)
মাপো pruning কতগুলো node বাঁচায়।

📄 `solutions/p24_combinations_nk.c`

<a id="p25--combination-sum-reuse-allowed"></a>
### P25 🟡 Combination sum (পুনর্ব্যবহার চলবে)
📄 `solutions/p25_combination_sum.c`

<a id="p26--combination-sum-ii-each-element-once-duplicates-in-the-input"></a>
### P26 🟡 Combination sum II (প্রতিটি উপাদান একবার, ইনপুটে ডুপ্লিকেট)
📄 `solutions/p26_combination_sum2.c`

<a id="p27--combination-sum-iii-k-distinct-digits-from-19-summing-to-n"></a>
### P27 🟢 Combination sum III (1–9 থেকে k-টি ভিন্ন অঙ্ক যার যোগফল n)
📄 `solutions/p27_combination_sum3.c`

---

<a id="e-classic-backtracking"></a>
## E. চিরাচরিত backtracking

<a id="p28--n-queens-all-boards-and-counts-up-to-n--12-using-bitmasks"></a>
### P28 🔴 N-Queens: সব বোর্ড, আর bitmask দিয়ে N = 12 পর্যন্ত গণনা
<details><summary>ইঙ্গিত</summary>

আক্রান্ত কলাম আর কর্ণের জন্য তিনটি bitmask রাখো। ফাঁকা ঘর `~(cols|d1|d2) & full`। সবচেয়ে নিচেরটা `x & -x` দিয়ে নাও, আর পরের সারিতে যাওয়ার সময় কর্ণ-mask 1 সরাও।
</details>

📄 `solutions/p28_n_queens_boards.c`

<a id="p29--sudoku-solver-including-a-hardest-puzzle"></a>
### P29 🔴 Sudoku solver ("সবচেয়ে কঠিন" ধাঁধাসহ)
📄 `solutions/p29_sudoku_puzzles.c`

<a id="p30--rat-in-a-maze-all-paths-in-sorted-order"></a>
### P30 🟡 Rat in a maze: সব পথ, sorted ক্রমে
<details><summary>ইঙ্গিত</summary>দিকগুলো বর্ণানুক্রমে চেষ্টা করো (D, L, R, U), আর প্রতিটি ঘর explore করার পর unmark করো।</details>

📄 `solutions/p30_rat_maze_paths.c`

<a id="p31--word-search-in-a-grid"></a>
### P31 🟡 গ্রিডে word search
<details><summary>ইঙ্গিত</summary>বর্তমান ঘর সাময়িকভাবে <code>'#'</code> দিয়ে overwrite করো যাতে আবার ব্যবহার না হয়, পরে ফিরিয়ে দাও।</details>

📄 `solutions/p31_word_search.c`

<a id="p32--generate-parentheses"></a>
### P32 🟢 বন্ধনী বানাও
📄 `solutions/p32_generate_parentheses.c`

<a id="p33--phone-number-letter-combinations"></a>
### P33 🟢 ফোন নম্বর অক্ষর সমাবেশ
📄 `solutions/p33_phone_letters.c`

<a id="p34--palindrome-partitioning"></a>
### P34 🟡 প্যালিনড্রোম partitioning
`"aab" → [a,a,b] [aa,b]`

<details><summary>ইঙ্গিত</summary>বিকল্প হলো পরের টুকরো কোথায় শেষ। <code>pal[i][j]</code> আগে থেকে বের করো যাতে প্রতিটি যাচাই O(1)।</details>

📄 `solutions/p34_palindrome_partitioning.c`

<a id="p35--m-colouring-of-a-graph"></a>
### P35 🔴 Graph-এর m-colouring
<details><summary>ইঙ্গিত</summary>Vertex ধরে ধরে রাঙাও, শুধু সেই রঙ দিয়ে যা কোনো রাঙানো প্রতিবেশীর নেই। সর্বোচ্চ degree-র vertex থেকে শুরু করো।</details>

📄 `solutions/p35_graph_coloring.c`

<a id="p36--word-break-ii-all-sentences"></a>
### P36 🔴 Word break II (সব বাক্য)
<details><summary>ইঙ্গিত</summary>"অবস্থান i থেকে suffix কি ভাঙা যায়?" memoize করো, যাতে হতাশাজনক অবস্থান কখনো explore না হয়।</details>

📄 `solutions/p36_word_break_all.c`

<a id="p37--restore-ip-addresses"></a>
### P37 🟡 IP address পুনর্গঠন
<details><summary>ইঙ্গিত</summary>

প্রতিটি অংশ 1–3 অঙ্ক নেয়, মান ≤ 255, আর সামনে শূন্য নয়। বাকি দৈর্ঘ্য বাকি অংশে না ধরলে prune করো।
</details>

📄 `solutions/p37_restore_ip.c`

<a id="p38--number-of-islands-and-the-largest-island-area"></a>
### P38 🟡 দ্বীপের সংখ্যা আর বৃহত্তম দ্বীপের ক্ষেত্রফল
<details><summary>ইঙ্গিত</summary>এমন flood fill ব্যবহার করো যা প্রতিটি দেখা ঘর "ডুবিয়ে" দেয়। Unmark লাগে না।</details>

📄 `solutions/p38_number_of_islands.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30+ সমাধান করো, তারপর **Phase 5 — Searching আর Sorting**-এ যাও।
