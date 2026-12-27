# Phase 12 — Practice Problems (38)

**How to practise this phase:**
1. Write the **brute-force recursion first**. It tells you exactly what the subproblems are.
2. Then write the **5 steps** on paper: state, transition, base, order, answer (README §2).
3. Memoise the recursion, test it against the brute force, and only then convert it to a table or cut the memory.
4. If you need the actual solution (items, path, string), plan the **reconstruction** before you throw away rows.
5. Every solution here checks the DP against an exhaustive search on small random inputs, using `rnd.h`.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. 1-D DP | 1 – 8 |
| B. Knapsack family | 9 – 15 |
| C. Sequences and strings | 16 – 22 |
| D. Grids, intervals and games | 23 – 29 |
| E. Bitmask, digit, tree and more | 30 – 38 |

```mermaid
flowchart TD
    A["DP problem"] --> B{"one sequence,<br/>left to right?"}
    B -- Yes --> B1["dp[i] (+ small extra state)"]
    A --> C{"pick items under<br/>a capacity / target?"}
    C -- Yes --> C1["knapsack: dp[c]<br/>0/1 down, unbounded up"]
    A --> D{"two strings?"}
    D -- Yes --> D1["dp[i][j] on prefixes"]
    A --> E{"best way to handle<br/>a range [i, j]?"}
    E -- Yes --> E1["interval DP, by length"]
    A --> F{"small n, which items used?"}
    F -- Yes --> F1["bitmask dp[mask]"]
    A --> G{"count numbers up to N?"}
    G -- Yes --> G1["digit DP (pos, tight)"]
    A --> H{"tree?"}
    H -- Yes --> H1["post-order, a few states per node<br/>(rerooting for all roots)"]
```

---

## A. 1-D DP

### P01 🟢 House robber, in a line and in a circle
<details><summary>Hint</summary>For the circle: solve the line twice, once without the first house and once without the last.</details>

📄 `solutions/p01_house_robber.c`

### P02 🟡 Decode ways
<details><summary>Hint</summary>Add dp[i−1] if the last digit is valid on its own, and dp[i−2] if the last two digits form 10–26. A '0' can't stand alone.</details>

📄 `solutions/p02_decode_ways.c`

### P03 🟡 Word break: count the splittings and rebuild one
📄 `solutions/p03_word_break.c`

### P04 🟢 Frog jump with up to k steps (min cost)
📄 `solutions/p04_frog_jump_k.c`

### P05 🟡 Maximum product subarray
<details><summary>Hint</summary>Track both the max and the min product ending here. Multiplying by a negative swaps them.</details>

📄 `solutions/p05_max_product_subarray.c`

### P06 🟡 Perfect squares (fewest squares summing to n)
📄 `solutions/p06_perfect_squares.c`

### P07 🟡 Integer break
📄 `solutions/p07_integer_break.c`

### P08 🟡 Delete and earn
<details><summary>Hint</summary>Add up value × count for each value, then solve house robber on the line of values.</details>

📄 `solutions/p08_delete_and_earn.c`

---

## B. Knapsack family

### P09 🟡 Target sum (+/− signs)
<details><summary>Hint</summary>The "+" numbers must sum to (S + target) / 2. Count the subsets with that sum.</details>

📄 `solutions/p09_target_sum.c`

### P10 🟡 Partition into two equal-sum subsets, and rebuild one half
📄 `solutions/p10_partition_equal_subset.c`

### P11 🔴 Last stone weight II
<details><summary>Hint</summary>Any smashing order ends with |sum(A) − sum(B)| for some split of the stones, so find the closest partition.</details>

📄 `solutions/p11_last_stone_weight.c`

### P12 🟡 Ones and zeroes (knapsack with two capacities)
📄 `solutions/p12_ones_and_zeroes.c`

### P13 🟡 Coin change II (combinations) vs combination sum IV (sequences)
<details><summary>Hint</summary>It's the same line of code. Only the order of the two loops changes.</details>

📄 `solutions/p13_combination_sums.c`

### P14 🔴 Bounded knapsack with binary splitting
📄 `solutions/p14_bounded_knapsack.c`

### P15 🟡 Minimum cost for train tickets (1/7/30-day passes)
📄 `solutions/p15_min_cost_tickets.c`

---

## C. Sequences and strings

### P16 🔴 Number of longest increasing subsequences
<details><summary>Hint</summary>Keep len[i] and cnt[i]. A strictly better length resets the count; an equal length adds to it.</details>

📄 `solutions/p16_number_of_lis.c`

### P17 🔴 Russian doll envelopes
<details><summary>Hint</summary>Sort by width ascending and height <b>descending</b> on ties, then take the LIS of the heights.</details>

📄 `solutions/p17_russian_doll.c`

### P18 🔴 Shortest common supersequence (build it)
📄 `solutions/p18_shortest_common_supersequence.c`

### P19 🔴 Distinct subsequences (count)
📄 `solutions/p19_distinct_subsequences.c`

### P20 🟡 Interleaving string
📄 `solutions/p20_interleaving_string.c`

### P21 🔴 Wildcard matching (`?`, `*`)
📄 `solutions/p21_wildcard_matching.c`

### P22 🔴 Regular-expression matching (`.`, `x*`)
<details><summary>Hint</summary>A <code>*</code> belongs to the character before it. Either skip "x*" entirely (dp[i][j−2]) or use it once more (dp[i−1][j]) if x matches.</details>

📄 `solutions/p22_regex_matching.c`

---

## D. Grids, intervals and games

### P23 🟡 Maximal square, and count all square submatrices
📄 `solutions/p23_maximal_square.c`

### P24 🔴 Dungeon game
<details><summary>Hint</summary>Fill the table <b>backwards</b> from the princess: need = max(1, min(next) − cell).</details>

📄 `solutions/p24_dungeon_game.c`

### P25 🔴 Cherry pickup
<details><summary>Hint</summary>Send two walkers out at the same time. The state is (step, r1, r2), and don't count a cell twice when they share it.</details>

📄 `solutions/p25_cherry_pickup.c`

### P26 🔴 Burst balloons
<details><summary>Hint</summary>Choose the balloon that is burst <b>last</b> in the open interval (i, j).</details>

📄 `solutions/p26_burst_balloons.c`

### P27 🔴 Minimum cost to cut a stick
📄 `solutions/p27_cut_stick.c`

### P28 🔴 Palindrome partitioning II in O(n) extra memory
📄 `solutions/p28_palindrome_partition.c`

### P29 🟡 Stone game: the score difference under optimal play
<details><summary>Hint</summary>dp = my total − your total, so dp[i][j] = max(a[i] − dp[i+1][j], a[j] − dp[i][j−1]).</details>

📄 `solutions/p29_stone_game.c`

---

## E. Bitmask, digit, tree and more

### P30 🟡 Assignment problem (bitmask over the jobs taken)
📄 `solutions/p30_assignment_bitmask.c`

### P31 🔴 Partition into k equal-sum subsets
📄 `solutions/p31_k_equal_subsets.c`

### P32 🔴 Count numbers in [L, R] with digit sum divisible by K
📄 `solutions/p32_digit_sum_divisible.c`

### P33 🔴 Binary tree cameras (3 states per node)
📄 `solutions/p33_tree_cameras.c`

### P34 🔴 Sum of distances from every node (rerooting)
<details><summary>Hint</summary>Moving the root from p to child c brings size[c] nodes 1 closer and moves n − size[c] nodes 1 farther.</details>

📄 `solutions/p34_sum_of_distances_rerooting.c`

### P35 🟡 Longest arithmetic subsequence
📄 `solutions/p35_longest_arith_subseq.c`

### P36 🔴 Optimal binary search tree
📄 `solutions/p36_optimal_bst.c`

### P37 🔴 Domino and tromino tiling of a 2 × n board
📄 `solutions/p37_domino_tromino_tiling.c`

### P38 🔴 Weighted interval scheduling (where Phase 11's greedy fails)
<details><summary>Hint</summary>Sort by end. Either skip job i, or take it and jump (by binary search) to the last job that ends before it starts.</details>

📄 `solutions/p38_weighted_interval_scheduling.c`

---

### ✅ Done?
Solve 30 or more of these, including P16, P22, P24, P26, P34 and P38, then move on to **Phase 13 — Advanced topics**.
