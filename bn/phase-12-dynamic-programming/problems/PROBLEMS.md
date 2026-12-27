# Phase 12 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. **আগে brute-force recursion** লেখো। এটি ঠিক বলে দেয় subproblem কী।
2. তারপর কাগজে **5টি ধাপ** লেখো: state, transition, base, order, answer (README §2)।
3. Recursion memoise করো, brute force দিয়ে test করো, তবেই table-এ বদলাও বা মেমরি কমাও।
4. আসল solution (item, path, string) লাগলে row ফেলে দেওয়ার আগে **পুনর্গঠন** পরিকল্পনা করো।
5. এখানে প্রতিটি solution `rnd.h` ব্যবহার করে ছোট random input-এ DP-কে exhaustive search দিয়ে যাচাই করে।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. 1-D DP | 1 – 8 |
| B. Knapsack family | 9 – 15 |
| C. Sequence আর string | 16 – 22 |
| D. Grid, interval আর game | 23 – 29 |
| E. Bitmask, digit, tree আর আরও | 30 – 38 |

```mermaid
flowchart TD
    A["DP সমস্যা"] --> B{"একটি sequence,<br/>বাঁ থেকে ডানে?"}
    B -- হ্যাঁ --> B1["dp[i] (+ ছোট বাড়তি state)"]
    A --> C{"capacity / target-এর মধ্যে<br/>item বাছা?"}
    C -- হ্যাঁ --> C1["knapsack: dp[c]<br/>0/1 নিচে, unbounded ওপরে"]
    A --> D{"দুটি স্ট্রিং?"}
    D -- হ্যাঁ --> D1["prefix-এ dp[i][j]"]
    A --> E{"পরিসর [i, j] সামলানোর<br/>সেরা উপায়?"}
    E -- হ্যাঁ --> E1["interval DP, দৈর্ঘ্য অনুযায়ী"]
    A --> F{"ছোট n, কোন item ব্যবহৃত?"}
    F -- হ্যাঁ --> F1["bitmask dp[mask]"]
    A --> G{"N পর্যন্ত সংখ্যা গোনা?"}
    G -- হ্যাঁ --> G1["digit DP (pos, tight)"]
    A --> H{"tree?"}
    H -- হ্যাঁ --> H1["post-order, প্রতি node-এ কয়েকটি state<br/>(সব root-এর জন্য rerooting)"]
```

---

## A. 1-D DP

<a id="p01--house-robber-in-a-line-and-in-a-circle"></a>
### P01 🟢 House robber, সারিতে আর বৃত্তে
<details><summary>ইঙ্গিত</summary>বৃত্তের জন্য: সারিটি দুবার সমাধান করো, একবার প্রথম বাড়ি ছাড়া আর একবার শেষটি ছাড়া।</details>

📄 `solutions/p01_house_robber.c`

### P02 🟡 Decode ways
<details><summary>ইঙ্গিত</summary>শেষ অঙ্ক একা বৈধ হলে dp[i−1] যোগ করো, আর শেষ দুই অঙ্ক 10–26 হলে dp[i−2]। '0' একা থাকতে পারে না।</details>

📄 `solutions/p02_decode_ways.c`

<a id="p03--word-break-count-the-splittings-and-rebuild-one"></a>
### P03 🟡 Word break: splitting গোনো আর একটি পুনর্গঠন করো
📄 `solutions/p03_word_break.c`

<a id="p04--frog-jump-with-up-to-k-steps-min-cost"></a>
### P04 🟢 k ধাপ পর্যন্ত frog jump (min cost)
📄 `solutions/p04_frog_jump_k.c`

### P05 🟡 Maximum product subarray
<details><summary>ইঙ্গিত</summary>এখানে শেষ হওয়া max আর min দুটো product track করো। ঋণাত্মক দিয়ে গুণ তাদের অদলবদল করে।</details>

📄 `solutions/p05_max_product_subarray.c`

<a id="p06--perfect-squares-fewest-squares-summing-to-n"></a>
### P06 🟡 Perfect squares (n যোগফল বানানো সবচেয়ে কম বর্গ)
📄 `solutions/p06_perfect_squares.c`

### P07 🟡 Integer break
📄 `solutions/p07_integer_break.c`

### P08 🟡 Delete and earn
<details><summary>ইঙ্গিত</summary>প্রতিটি মানের জন্য value × count যোগ করো, তারপর মানের সারিতে house robber সমাধান করো।</details>

📄 `solutions/p08_delete_and_earn.c`

---

## B. Knapsack family

<a id="p09--target-sum--signs"></a>
### P09 🟡 Target sum (+/− চিহ্ন)
<details><summary>ইঙ্গিত</summary>"+" সংখ্যাগুলোর যোগফল (S + target) / 2 হতে হবে। সেই যোগফলের subset গোনো।</details>

📄 `solutions/p09_target_sum.c`

<a id="p10--partition-into-two-equal-sum-subsets-and-rebuild-one-half"></a>
### P10 🟡 দুটি সমান-যোগফল subset-এ partition, আর একটি অর্ধেক পুনর্গঠন
📄 `solutions/p10_partition_equal_subset.c`

### P11 🔴 Last stone weight II
<details><summary>ইঙ্গিত</summary>যেকোনো smashing ক্রম পাথরের কোনো ভাগের জন্য |sum(A) − sum(B)|-এ শেষ হয়, তাই সবচেয়ে কাছের partition খোঁজো।</details>

📄 `solutions/p11_last_stone_weight.c`

<a id="p12--ones-and-zeroes-knapsack-with-two-capacities"></a>
### P12 🟡 Ones and zeroes (দুটি capacity-র knapsack)
📄 `solutions/p12_ones_and_zeroes.c`

<a id="p13--coin-change-ii-combinations-vs-combination-sum-iv-sequences"></a>
### P13 🟡 Coin change II (combination) বনাম combination sum IV (sequence)
<details><summary>ইঙ্গিত</summary>Code-এর লাইন একই। শুধু দুটি loop-এর ক্রম বদলায়।</details>

📄 `solutions/p13_combination_sums.c`

<a id="p14--bounded-knapsack-with-binary-splitting"></a>
### P14 🔴 Binary splitting-সহ bounded knapsack
📄 `solutions/p14_bounded_knapsack.c`

<a id="p15--minimum-cost-for-train-tickets-1730-day-passes"></a>
### P15 🟡 Train ticket-এর ন্যূনতম খরচ (1/7/30-দিনের pass)
📄 `solutions/p15_min_cost_tickets.c`

---

<a id="c-sequences-and-strings"></a>
## C. Sequence আর string

<a id="p16--number-of-longest-increasing-subsequences"></a>
### P16 🔴 Longest increasing subsequence-এর সংখ্যা
<details><summary>ইঙ্গিত</summary>len[i] আর cnt[i] রাখো। কঠোরভাবে ভালো দৈর্ঘ্য count reset করে; সমান দৈর্ঘ্য তাতে যোগ করে।</details>

📄 `solutions/p16_number_of_lis.c`

### P17 🔴 Russian doll envelopes
<details><summary>ইঙ্গিত</summary>Width ascending অনুযায়ী sort করো আর সমতায় height <b>descending</b>, তারপর height-এর LIS নাও।</details>

📄 `solutions/p17_russian_doll.c`

<a id="p18--shortest-common-supersequence-build-it"></a>
### P18 🔴 Shortest common supersequence (তৈরি করো)
📄 `solutions/p18_shortest_common_supersequence.c`

<a id="p19--distinct-subsequences-count"></a>
### P19 🔴 Distinct subsequence (গণনা)
📄 `solutions/p19_distinct_subsequences.c`

### P20 🟡 Interleaving string
📄 `solutions/p20_interleaving_string.c`

### P21 🔴 Wildcard matching (`?`, `*`)
📄 `solutions/p21_wildcard_matching.c`

### P22 🔴 Regular-expression matching (`.`, `x*`)
<details><summary>ইঙ্গিত</summary><code>*</code> তার আগের অক্ষরের। হয় "x*" পুরো বাদ দাও (dp[i][j−2]) নয়তো x মিললে আরও একবার ব্যবহার করো (dp[i−1][j])।</details>

📄 `solutions/p22_regex_matching.c`

---

<a id="d-grids-intervals-and-games"></a>
## D. Grid, interval আর game

<a id="p23--maximal-square-and-count-all-square-submatrices"></a>
### P23 🟡 Maximal square, আর সব square submatrix গোনো
📄 `solutions/p23_maximal_square.c`

### P24 🔴 Dungeon game
<details><summary>ইঙ্গিত</summary>Princess থেকে table <b>উল্টো</b> ভরো: need = max(1, min(next) − cell)।</details>

📄 `solutions/p24_dungeon_game.c`

### P25 🔴 Cherry pickup
<details><summary>ইঙ্গিত</summary>দুজন walker একসাথে পাঠাও। State (step, r1, r2), আর একই cell ভাগ করলে দুবার গুনো না।</details>

📄 `solutions/p25_cherry_pickup.c`

### P26 🔴 Burst balloons
<details><summary>ইঙ্গিত</summary>Open interval (i, j)-তে <b>শেষে</b> ফাটা বেলুন বাছো।</details>

📄 `solutions/p26_burst_balloons.c`

<a id="p27--minimum-cost-to-cut-a-stick"></a>
### P27 🔴 লাঠি কাটার ন্যূনতম খরচ
📄 `solutions/p27_cut_stick.c`

<a id="p28--palindrome-partitioning-ii-in-on-extra-memory"></a>
### P28 🔴 O(n) বাড়তি মেমরিতে palindrome partitioning II
📄 `solutions/p28_palindrome_partition.c`

<a id="p29--stone-game-the-score-difference-under-optimal-play"></a>
### P29 🟡 Stone game: optimal খেলায় স্কোরের পার্থক্য
<details><summary>ইঙ্গিত</summary>dp = আমার মোট − তোমার মোট, তাই dp[i][j] = max(a[i] − dp[i+1][j], a[j] − dp[i][j−1])।</details>

📄 `solutions/p29_stone_game.c`

---

<a id="e-bitmask-digit-tree-and-more"></a>
## E. Bitmask, digit, tree আর আরও

<a id="p30--assignment-problem-bitmask-over-the-jobs-taken"></a>
### P30 🟡 Assignment problem (নেওয়া job-এর ওপর bitmask)
📄 `solutions/p30_assignment_bitmask.c`

<a id="p31--partition-into-k-equal-sum-subsets"></a>
### P31 🔴 k-টি সমান-যোগফল subset-এ partition
📄 `solutions/p31_k_equal_subsets.c`

<a id="p32--count-numbers-in-l-r-with-digit-sum-divisible-by-k"></a>
### P32 🔴 [L, R]-এ সেই সংখ্যা গোনো যার digit sum K দিয়ে বিভাজ্য
📄 `solutions/p32_digit_sum_divisible.c`

<a id="p33--binary-tree-cameras-3-states-per-node"></a>
### P33 🔴 Binary tree cameras (প্রতি node-এ 3টি state)
📄 `solutions/p33_tree_cameras.c`

<a id="p34--sum-of-distances-from-every-node-rerooting"></a>
### P34 🔴 প্রতিটি node থেকে দূরত্বের যোগফল (rerooting)
<details><summary>ইঙ্গিত</summary>Root p থেকে child c-তে সরালে size[c]-টি node 1 কাছে আসে আর n − size[c]-টি node 1 দূরে যায়।</details>

📄 `solutions/p34_sum_of_distances_rerooting.c`

### P35 🟡 Longest arithmetic subsequence
📄 `solutions/p35_longest_arith_subseq.c`

### P36 🔴 Optimal binary search tree
📄 `solutions/p36_optimal_bst.c`

<a id="p37--domino-and-tromino-tiling-of-a-2--n-board"></a>
### P37 🔴 2 × n board-এর domino আর tromino tiling
📄 `solutions/p37_domino_tromino_tiling.c`

<a id="p38--weighted-interval-scheduling-where-phase-11s-greedy-fails"></a>
### P38 🔴 Weighted interval scheduling (যেখানে Phase 11-এর greedy fail করে)
<details><summary>ইঙ্গিত</summary>End অনুযায়ী sort করো। হয় job i বাদ দাও, নয়তো নিয়ে (binary search দিয়ে) সেই শেষ job-এ যাও যা এটি শুরুর আগে শেষ হয়।</details>

📄 `solutions/p38_weighted_interval_scheduling.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর মধ্যে 30টি বা বেশি সমাধান করো, P16, P22, P24, P26, P34 আর P38 সহ, তারপর **Phase 13 — Advanced topics**-এ এগোও।
