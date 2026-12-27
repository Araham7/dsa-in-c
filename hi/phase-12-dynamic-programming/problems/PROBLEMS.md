# Phase 12 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. **पहले brute-force recursion** लिखें। यह आपको ठीक-ठीक बताता है कि subproblems क्या हैं।
2. फिर काग़ज़ पर **5 steps** लिखें: state, transition, base, order, answer (README §2)।
3. Recursion को memoise करें, brute force से test करें, और तभी उसे table में बदलें या मेमोरी कम करें।
4. अगर असली solution (items, path, string) चाहिए, rows फेंकने से पहले **reconstruction** plan करें।
5. यहाँ हर solution `rnd.h` इस्तेमाल करके छोटे random inputs पर DP को exhaustive search से जाँचता है।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. 1-D DP | 1 – 8 |
| B. Knapsack family | 9 – 15 |
| C. Sequences और strings | 16 – 22 |
| D. Grids, intervals और games | 23 – 29 |
| E. Bitmask, digit, tree और भी | 30 – 38 |

```mermaid
flowchart TD
    A["DP प्रश्न"] --> B{"एक sequence,<br/>बाएँ से दाएँ?"}
    B -- हाँ --> B1["dp[i] (+ छोटा extra state)"]
    A --> C{"capacity / target के अंदर<br/>items चुनना?"}
    C -- हाँ --> C1["knapsack: dp[c]<br/>0/1 नीचे, unbounded ऊपर"]
    A --> D{"दो strings?"}
    D -- हाँ --> D1["prefixes पर dp[i][j]"]
    A --> E{"range [i, j] संभालने का<br/>best तरीका?"}
    E -- हाँ --> E1["interval DP, लंबाई से"]
    A --> F{"छोटा n, कौन से items इस्तेमाल हुए?"}
    F -- हाँ --> F1["bitmask dp[mask]"]
    A --> G{"N तक संख्याएँ गिनना?"}
    G -- हाँ --> G1["digit DP (pos, tight)"]
    A --> H{"tree?"}
    H -- हाँ --> H1["post-order, हर node पर कुछ states<br/>(सभी roots के लिए rerooting)"]
```

---

## A. 1-D DP

<a id="p01--house-robber-in-a-line-and-in-a-circle"></a>
### P01 🟢 House robber, line में और circle में
<details><summary>संकेत</summary>Circle के लिए: line को दो बार हल करें, एक बार पहले घर के बिना और एक बार आख़िरी के बिना।</details>

📄 `solutions/p01_house_robber.c`

### P02 🟡 Decode ways
<details><summary>संकेत</summary>dp[i−1] जोड़ें अगर आख़िरी अंक अकेला valid है, और dp[i−2] अगर आख़िरी दो अंक 10–26 बनाते हैं। '0' अकेला नहीं रह सकता।</details>

📄 `solutions/p02_decode_ways.c`

<a id="p03--word-break-count-the-splittings-and-rebuild-one"></a>
### P03 🟡 Word break: splittings गिनें और एक दोबारा बनाएँ
📄 `solutions/p03_word_break.c`

<a id="p04--frog-jump-with-up-to-k-steps-min-cost"></a>
### P04 🟢 k steps तक का frog jump (min cost)
📄 `solutions/p04_frog_jump_k.c`

### P05 🟡 Maximum product subarray
<details><summary>संकेत</summary>यहाँ ख़त्म होने वाले max और min दोनों product track करें। ऋणात्मक से गुणा उन्हें अदल-बदल देता है।</details>

📄 `solutions/p05_max_product_subarray.c`

<a id="p06--perfect-squares-fewest-squares-summing-to-n"></a>
### P06 🟡 Perfect squares (n का sum बनाने वाले सबसे कम squares)
📄 `solutions/p06_perfect_squares.c`

### P07 🟡 Integer break
📄 `solutions/p07_integer_break.c`

### P08 🟡 Delete and earn
<details><summary>संकेत</summary>हर मान के लिए value × count जोड़ें, फिर मानों की line पर house robber हल करें।</details>

📄 `solutions/p08_delete_and_earn.c`

---

## B. Knapsack family

<a id="p09--target-sum--signs"></a>
### P09 🟡 Target sum (+/− चिह्न)
<details><summary>संकेत</summary>"+" संख्याओं का sum (S + target) / 2 होना चाहिए। उस sum वाले subsets गिनें।</details>

📄 `solutions/p09_target_sum.c`

<a id="p10--partition-into-two-equal-sum-subsets-and-rebuild-one-half"></a>
### P10 🟡 दो बराबर-sum subsets में partition, और एक आधा दोबारा बनाएँ
📄 `solutions/p10_partition_equal_subset.c`

### P11 🔴 Last stone weight II
<details><summary>संकेत</summary>कोई भी smashing क्रम पत्थरों के किसी split के लिए |sum(A) − sum(B)| पर ख़त्म होता है, इसलिए सबसे क़रीबी partition खोजें।</details>

📄 `solutions/p11_last_stone_weight.c`

<a id="p12--ones-and-zeroes-knapsack-with-two-capacities"></a>
### P12 🟡 Ones and zeroes (दो capacities वाला knapsack)
📄 `solutions/p12_ones_and_zeroes.c`

<a id="p13--coin-change-ii-combinations-vs-combination-sum-iv-sequences"></a>
### P13 🟡 Coin change II (combinations) बनाम combination sum IV (sequences)
<details><summary>संकेत</summary>Code की line वही है। सिर्फ़ दो loops का क्रम बदलता है।</details>

📄 `solutions/p13_combination_sums.c`

<a id="p14--bounded-knapsack-with-binary-splitting"></a>
### P14 🔴 Binary splitting के साथ bounded knapsack
📄 `solutions/p14_bounded_knapsack.c`

<a id="p15--minimum-cost-for-train-tickets-1730-day-passes"></a>
### P15 🟡 Train tickets की न्यूनतम cost (1/7/30-दिन passes)
📄 `solutions/p15_min_cost_tickets.c`

---

<a id="c-sequences-and-strings"></a>
## C. Sequences और strings

<a id="p16--number-of-longest-increasing-subsequences"></a>
### P16 🔴 Longest increasing subsequences की संख्या
<details><summary>संकेत</summary>len[i] और cnt[i] रखें। सख़्ती से बेहतर लंबाई count reset करती है; बराबर लंबाई उसमें जोड़ती है।</details>

📄 `solutions/p16_number_of_lis.c`

### P17 🔴 Russian doll envelopes
<details><summary>संकेत</summary>Width ascending से sort करें और बराबरी पर height <b>descending</b>, फिर heights का LIS लें।</details>

📄 `solutions/p17_russian_doll.c`

<a id="p18--shortest-common-supersequence-build-it"></a>
### P18 🔴 Shortest common supersequence (उसे बनाएँ)
📄 `solutions/p18_shortest_common_supersequence.c`

<a id="p19--distinct-subsequences-count"></a>
### P19 🔴 Distinct subsequences (गिनती)
📄 `solutions/p19_distinct_subsequences.c`

### P20 🟡 Interleaving string
📄 `solutions/p20_interleaving_string.c`

### P21 🔴 Wildcard matching (`?`, `*`)
📄 `solutions/p21_wildcard_matching.c`

### P22 🔴 Regular-expression matching (`.`, `x*`)
<details><summary>संकेत</summary><code>*</code> अपने पहले वाले अक्षर का है। या तो "x*" को पूरी तरह छोड़ें (dp[i][j−2]) या अगर x मेल खाता है तो उसे एक बार और इस्तेमाल करें (dp[i−1][j])।</details>

📄 `solutions/p22_regex_matching.c`

---

<a id="d-grids-intervals-and-games"></a>
## D. Grids, intervals और games

<a id="p23--maximal-square-and-count-all-square-submatrices"></a>
### P23 🟡 Maximal square, और सभी square submatrices गिनें
📄 `solutions/p23_maximal_square.c`

### P24 🔴 Dungeon game
<details><summary>संकेत</summary>Princess से table <b>उल्टा</b> भरें: need = max(1, min(next) − cell)।</details>

📄 `solutions/p24_dungeon_game.c`

### P25 🔴 Cherry pickup
<details><summary>संकेत</summary>दो walkers एक साथ भेजें। State (step, r1, r2) है, और जब वे एक cell share करें तो उसे दो बार न गिनें।</details>

📄 `solutions/p25_cherry_pickup.c`

### P26 🔴 Burst balloons
<details><summary>संकेत</summary>Open interval (i, j) में <b>आख़िर</b> में फूटने वाला balloon चुनें।</details>

📄 `solutions/p26_burst_balloons.c`

<a id="p27--minimum-cost-to-cut-a-stick"></a>
### P27 🔴 Stick काटने की न्यूनतम cost
📄 `solutions/p27_cut_stick.c`

<a id="p28--palindrome-partitioning-ii-in-on-extra-memory"></a>
### P28 🔴 O(n) अतिरिक्त मेमोरी में palindrome partitioning II
📄 `solutions/p28_palindrome_partition.c`

<a id="p29--stone-game-the-score-difference-under-optimal-play"></a>
### P29 🟡 Stone game: optimal play में score का अंतर
<details><summary>संकेत</summary>dp = मेरा total − आपका total, इसलिए dp[i][j] = max(a[i] − dp[i+1][j], a[j] − dp[i][j−1])।</details>

📄 `solutions/p29_stone_game.c`

---

<a id="e-bitmask-digit-tree-and-more"></a>
## E. Bitmask, digit, tree और भी

<a id="p30--assignment-problem-bitmask-over-the-jobs-taken"></a>
### P30 🟡 Assignment problem (लिए गए jobs पर bitmask)
📄 `solutions/p30_assignment_bitmask.c`

<a id="p31--partition-into-k-equal-sum-subsets"></a>
### P31 🔴 k बराबर-sum subsets में partition
📄 `solutions/p31_k_equal_subsets.c`

<a id="p32--count-numbers-in-l-r-with-digit-sum-divisible-by-k"></a>
### P32 🔴 [L, R] में वे संख्याएँ गिनें जिनका digit sum K से divisible हो
📄 `solutions/p32_digit_sum_divisible.c`

<a id="p33--binary-tree-cameras-3-states-per-node"></a>
### P33 🔴 Binary tree cameras (हर node पर 3 states)
📄 `solutions/p33_tree_cameras.c`

<a id="p34--sum-of-distances-from-every-node-rerooting"></a>
### P34 🔴 हर node से distances का sum (rerooting)
<details><summary>संकेत</summary>Root को p से child c पर ले जाना size[c] nodes को 1 पास और n − size[c] nodes को 1 दूर कर देता है।</details>

📄 `solutions/p34_sum_of_distances_rerooting.c`

### P35 🟡 Longest arithmetic subsequence
📄 `solutions/p35_longest_arith_subseq.c`

### P36 🔴 Optimal binary search tree
📄 `solutions/p36_optimal_bst.c`

<a id="p37--domino-and-tromino-tiling-of-a-2--n-board"></a>
### P37 🔴 2 × n board की domino और tromino tiling
📄 `solutions/p37_domino_tromino_tiling.c`

<a id="p38--weighted-interval-scheduling-where-phase-11s-greedy-fails"></a>
### P38 🔴 Weighted interval scheduling (जहाँ Phase 11 का greedy fail होता है)
<details><summary>संकेत</summary>End से sort करें। या तो job i छोड़ें, या उसे लें और (binary search से) उस आख़िरी job पर जाएँ जो इसके शुरू होने से पहले ख़त्म होती है।</details>

📄 `solutions/p38_weighted_interval_scheduling.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30 या ज़्यादा हल करें, P16, P22, P24, P26, P34 और P38 समेत, फिर **Phase 13 — Advanced topics** पर आगे बढ़ें।
