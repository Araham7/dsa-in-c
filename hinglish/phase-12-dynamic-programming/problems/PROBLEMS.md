# Phase 12 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. **Pehle brute-force recursion** likho. Yeh tumhe bilkul batata hai ki subproblems kya hain.
2. Phir kaagaz par **5 steps** likho: state, transition, base, order, answer (README §2).
3. Recursion ko memoise karo, brute force se test karo, aur tabhi use table mein badlo ya memory kam karo.
4. Agar asli solution (items, path, string) chahiye, rows phenkne se pehle **reconstruction** plan karo.
5. Yahan har solution `rnd.h` use karke chhote random inputs par DP ko exhaustive search se check karta hai.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. 1-D DP | 1 – 8 |
| B. Knapsack family | 9 – 15 |
| C. Sequences aur strings | 16 – 22 |
| D. Grids, intervals aur games | 23 – 29 |
| E. Bitmask, digit, tree aur aur bhi | 30 – 38 |

```mermaid
flowchart TD
    A["DP problem"] --> B{"ek sequence,<br/>left se right?"}
    B -- Haan --> B1["dp[i] (+ chhota extra state)"]
    A --> C{"capacity / target ke andar<br/>items chunna?"}
    C -- Haan --> C1["knapsack: dp[c]<br/>0/1 neeche, unbounded upar"]
    A --> D{"do strings?"}
    D -- Haan --> D1["prefixes par dp[i][j]"]
    A --> E{"range [i, j] sambhaalne ka<br/>best tareeka?"}
    E -- Haan --> E1["interval DP, lambai se"]
    A --> F{"chhota n, kaun se items use hue?"}
    F -- Haan --> F1["bitmask dp[mask]"]
    A --> G{"N tak numbers ginna?"}
    G -- Haan --> G1["digit DP (pos, tight)"]
    A --> H{"tree?"}
    H -- Haan --> H1["post-order, har node par kuch states<br/>(saare roots ke liye rerooting)"]
```

---

## A. 1-D DP

<a id="p01--house-robber-in-a-line-and-in-a-circle"></a>
### P01 🟢 House robber, line mein aur circle mein
<details><summary>Hint</summary>Circle ke liye: line ko do baar hal karo, ek baar pehle ghar ke bina aur ek baar aakhri ke bina.</details>

📄 `solutions/p01_house_robber.c`

### P02 🟡 Decode ways
<details><summary>Hint</summary>dp[i−1] jodo agar aakhri digit akela valid hai, aur dp[i−2] agar aakhri do digits 10–26 banate hain. '0' akela nahi reh sakta.</details>

📄 `solutions/p02_decode_ways.c`

<a id="p03--word-break-count-the-splittings-and-rebuild-one"></a>
### P03 🟡 Word break: splittings gino aur ek dobara banao
📄 `solutions/p03_word_break.c`

<a id="p04--frog-jump-with-up-to-k-steps-min-cost"></a>
### P04 🟢 k steps tak ka frog jump (min cost)
📄 `solutions/p04_frog_jump_k.c`

### P05 🟡 Maximum product subarray
<details><summary>Hint</summary>Yahan khatam hone wale max aur min dono product track karo. Negative se guna unhe adal-badal deta hai.</details>

📄 `solutions/p05_max_product_subarray.c`

<a id="p06--perfect-squares-fewest-squares-summing-to-n"></a>
### P06 🟡 Perfect squares (n ka sum banane wale sabse kam squares)
📄 `solutions/p06_perfect_squares.c`

### P07 🟡 Integer break
📄 `solutions/p07_integer_break.c`

### P08 🟡 Delete and earn
<details><summary>Hint</summary>Har value ke liye value × count jodo, phir values ki line par house robber hal karo.</details>

📄 `solutions/p08_delete_and_earn.c`

---

## B. Knapsack family

### P09 🟡 Target sum (+/− signs)
<details><summary>Hint</summary>"+" numbers ka sum (S + target) / 2 hona chahiye. Us sum wale subsets gino.</details>

📄 `solutions/p09_target_sum.c`

<a id="p10--partition-into-two-equal-sum-subsets-and-rebuild-one-half"></a>
### P10 🟡 Do barabar-sum subsets mein partition, aur ek aadha dobara banao
📄 `solutions/p10_partition_equal_subset.c`

### P11 🔴 Last stone weight II
<details><summary>Hint</summary>Koi bhi smashing kram patthron ke kisi split ke liye |sum(A) − sum(B)| par khatam hota hai, isliye sabse kareebi partition dhoondho.</details>

📄 `solutions/p11_last_stone_weight.c`

<a id="p12--ones-and-zeroes-knapsack-with-two-capacities"></a>
### P12 🟡 Ones and zeroes (do capacities wala knapsack)
📄 `solutions/p12_ones_and_zeroes.c`

### P13 🟡 Coin change II (combinations) vs combination sum IV (sequences)
<details><summary>Hint</summary>Code ki line wahi hai. Sirf do loops ka kram badalta hai.</details>

📄 `solutions/p13_combination_sums.c`

<a id="p14--bounded-knapsack-with-binary-splitting"></a>
### P14 🔴 Binary splitting ke saath bounded knapsack
📄 `solutions/p14_bounded_knapsack.c`

<a id="p15--minimum-cost-for-train-tickets-1730-day-passes"></a>
### P15 🟡 Train tickets ki minimum cost (1/7/30-din passes)
📄 `solutions/p15_min_cost_tickets.c`

---

<a id="c-sequences-and-strings"></a>
## C. Sequences aur strings

<a id="p16--number-of-longest-increasing-subsequences"></a>
### P16 🔴 Longest increasing subsequences ki sankhya
<details><summary>Hint</summary>len[i] aur cnt[i] rakho. Sakhti se behtar lambai count reset karti hai; barabar lambai usmein jodti hai.</details>

📄 `solutions/p16_number_of_lis.c`

### P17 🔴 Russian doll envelopes
<details><summary>Hint</summary>Width ascending se sort karo aur barabari par height <b>descending</b>, phir heights ka LIS lo.</details>

📄 `solutions/p17_russian_doll.c`

<a id="p18--shortest-common-supersequence-build-it"></a>
### P18 🔴 Shortest common supersequence (use banao)
📄 `solutions/p18_shortest_common_supersequence.c`

<a id="p19--distinct-subsequences-count"></a>
### P19 🔴 Distinct subsequences (ginti)
📄 `solutions/p19_distinct_subsequences.c`

### P20 🟡 Interleaving string
📄 `solutions/p20_interleaving_string.c`

### P21 🔴 Wildcard matching (`?`, `*`)
📄 `solutions/p21_wildcard_matching.c`

### P22 🔴 Regular-expression matching (`.`, `x*`)
<details><summary>Hint</summary><code>*</code> apne pehle wale character ka hai. Ya to "x*" ko poori tarah chhodo (dp[i][j−2]) ya agar x match karta hai to use ek baar aur use karo (dp[i−1][j]).</details>

📄 `solutions/p22_regex_matching.c`

---

<a id="d-grids-intervals-and-games"></a>
## D. Grids, intervals aur games

<a id="p23--maximal-square-and-count-all-square-submatrices"></a>
### P23 🟡 Maximal square, aur saare square submatrices gino
📄 `solutions/p23_maximal_square.c`

### P24 🔴 Dungeon game
<details><summary>Hint</summary>Princess se table <b>ulta</b> bharo: need = max(1, min(next) − cell).</details>

📄 `solutions/p24_dungeon_game.c`

### P25 🔴 Cherry pickup
<details><summary>Hint</summary>Do walkers ek saath bhejo. State (step, r1, r2) hai, aur jab woh ek cell share karein to use do baar mat gino.</details>

📄 `solutions/p25_cherry_pickup.c`

### P26 🔴 Burst balloons
<details><summary>Hint</summary>Open interval (i, j) mein <b>aakhir</b> mein phootne wala balloon chuno.</details>

📄 `solutions/p26_burst_balloons.c`

<a id="p27--minimum-cost-to-cut-a-stick"></a>
### P27 🔴 Stick kaatne ki minimum cost
📄 `solutions/p27_cut_stick.c`

<a id="p28--palindrome-partitioning-ii-in-on-extra-memory"></a>
### P28 🔴 O(n) extra memory mein palindrome partitioning II
📄 `solutions/p28_palindrome_partition.c`

<a id="p29--stone-game-the-score-difference-under-optimal-play"></a>
### P29 🟡 Stone game: optimal play mein score ka antar
<details><summary>Hint</summary>dp = mera total − tumhara total, isliye dp[i][j] = max(a[i] − dp[i+1][j], a[j] − dp[i][j−1]).</details>

📄 `solutions/p29_stone_game.c`

---

<a id="e-bitmask-digit-tree-and-more"></a>
## E. Bitmask, digit, tree aur aur bhi

<a id="p30--assignment-problem-bitmask-over-the-jobs-taken"></a>
### P30 🟡 Assignment problem (liye gaye jobs par bitmask)
📄 `solutions/p30_assignment_bitmask.c`

<a id="p31--partition-into-k-equal-sum-subsets"></a>
### P31 🔴 k barabar-sum subsets mein partition
📄 `solutions/p31_k_equal_subsets.c`

<a id="p32--count-numbers-in-l-r-with-digit-sum-divisible-by-k"></a>
### P32 🔴 [L, R] mein woh numbers gino jinka digit sum K se divisible ho
📄 `solutions/p32_digit_sum_divisible.c`

<a id="p33--binary-tree-cameras-3-states-per-node"></a>
### P33 🔴 Binary tree cameras (har node par 3 states)
📄 `solutions/p33_tree_cameras.c`

<a id="p34--sum-of-distances-from-every-node-rerooting"></a>
### P34 🔴 Har node se distances ka sum (rerooting)
<details><summary>Hint</summary>Root ko p se child c par le jaana size[c] nodes ko 1 paas aur n − size[c] nodes ko 1 door kar deta hai.</details>

📄 `solutions/p34_sum_of_distances_rerooting.c`

### P35 🟡 Longest arithmetic subsequence
📄 `solutions/p35_longest_arith_subseq.c`

### P36 🔴 Optimal binary search tree
📄 `solutions/p36_optimal_bst.c`

<a id="p37--domino-and-tromino-tiling-of-a-2--n-board"></a>
### P37 🔴 2 × n board ki domino aur tromino tiling
📄 `solutions/p37_domino_tromino_tiling.c`

<a id="p38--weighted-interval-scheduling-where-phase-11s-greedy-fails"></a>
### P38 🔴 Weighted interval scheduling (jahan Phase 11 ka greedy fail hota hai)
<details><summary>Hint</summary>End se sort karo. Ya to job i chhodo, ya use lo aur (binary search se) us aakhri job par jao jo iske shuru hone se pehle khatam hoti hai.</details>

📄 `solutions/p38_weighted_interval_scheduling.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30 ya zyada hal karo, P16, P22, P24, P26, P34 aur P38 samet, phir **Phase 13 — Advanced topics** par aage badho.
