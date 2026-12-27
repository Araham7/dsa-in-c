# Phase 4 — Practice Problems (38)

**How to practise this phase:**
1. Before coding, answer the 3 recursion questions: *smallest input? how to shrink? how to combine?*
2. For backtracking, answer: *what is a choice? what makes it invalid? when is the solution complete?*
3. Draw the first two levels of the recursion tree on paper.
4. Check your answer against the counts or brute force used in `../solutions/`.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Basic recursion | 1 – 8 |
| B. Tree recursion & memoization | 9 – 14 |
| C. Subsets & subsequences | 15 – 20 |
| D. Permutations & combinations | 21 – 27 |
| E. Classic backtracking | 28 – 38 |

```mermaid
flowchart TD
    A["new problem"] --> B{"do I need ALL solutions,<br/>or to search for one?"}
    B -- "no: compute ONE value<br/>from smaller values" --> C["plain recursion<br/>(+ memo if subproblems repeat)"]
    B -- "yes" --> D{"what kind of choice?"}
    D -- "take / skip each item" --> E["subsets: pick / not-pick"]
    D -- "which item goes next,<br/>order matters" --> F["permutations: used[] or swap"]
    D -- "which item next,<br/>order doesn't matter" --> G["combinations: start index"]
    D -- "place something under rules" --> H["constraint backtracking<br/>(N-Queens, Sudoku, colouring)"]
    D -- "move on a grid" --> I["grid DFS with visited[]"]
```

---

## A. Basic recursion

### P01 🟢 Sequences without loops
Produce `1..n`, `n..1`, and the "mountain" `1 2 … n … 2 1` using recursion only.

<details><summary>Hint</summary>The mountain needs work both <b>before</b> and <b>after</b> the recursive call.</details>

📄 `solutions/p01_print_sequences.c`

### P02 🟢 Digits, recursively
Count the digits, sum them, reverse the number, and check that the digits are non-decreasing.

<details><summary>Hint</summary>

To reverse, carry an accumulator: `rev(n, acc) = rev(n/10, acc*10 + n%10)`.
</details>

📄 `solutions/p02_digits_recursive.c`

### P03 🟡 power(x, n) for any integer n
Handle negative n, including `LLONG_MIN`, using O(log |n|) calls.

<details><summary>Hint</summary>

Recurse on `n / 2`, which keeps the sign. For odd n, multiply by x (n > 0) or divide by x (n < 0). Never compute `-n`.
</details>

📄 `solutions/p03_power_recursive.c`

### P04 🟢 Reverse a string / check a palindrome, recursively
Ignore non-letters and case in the palindrome check.

📄 `solutions/p04_reverse_string_recursive.c`

### P05 🟡 Sorted check, first and last occurrence, all occurrences
<details><summary>Hint</summary>

For the **last** occurrence, search the rest of the array first. Only if nothing is found there, check the current element.
</details>

📄 `solutions/p05_first_last_sorted.c`

### P06 🟢 Number to any base (2–16), recursively
<details><summary>Hint</summary>Recurse on <code>n / b</code> first, then write the digit for <code>n % b</code>.</details>

📄 `solutions/p06_to_base_recursive.c`

### P07 🟡 Josephus problem
n people stand in a circle, and every k-th person is removed. Who survives?

<details><summary>Hint</summary>

J(1) = 0, and J(n) = (J(n−1) + k) mod n. After the first removal, the circle "restarts" k positions later.
</details>

📄 `solutions/p07_josephus.c`

### P08 🟡 Ackermann function (nested recursion)
Verify A(1,n) = n+2, A(2,n) = 2n+3 and A(3,n) = 2ⁿ⁺³ − 3.

📄 `solutions/p08_ackermann_nested.c`

---

## B. Tree recursion & memoization

### P09 🟢 Stairs with 1, 2 or 3 steps
<details><summary>Hint</summary>ways(n) = ways(n−1) + ways(n−2) + ways(n−3). Memoize it.</details>

📄 `solutions/p09_stairs_123.c`

### P10 🟡 Tiling a 2 × n board with dominoes
<details><summary>Hint</summary>

The leftmost column is covered either by one vertical domino or by two horizontal ones: T(n) = T(n−1) + T(n−2).
</details>

📄 `solutions/p10_domino_tiling.c`

### P11 🟡 Friends pairing
Each of n friends stays single or pairs with exactly one other friend. How many arrangements are there?

<details><summary>Hint</summary>f(n) = f(n−1) + (n−1)·f(n−2)</details>

📄 `solutions/p11_friends_pairing.c`

### P12 🟡 Grid paths with obstacles (right/down moves only)
<details><summary>Hint</summary>paths(r, c) = paths(r+1, c) + paths(r, c+1). Return 0 for blocked or outside cells, and memoize on (r, c).</details>

📄 `solutions/p12_grid_paths_obstacles.c`

### P13 🟢 Binary strings without two consecutive 1s
<details><summary>Hint</summary><code>'0'</code> is always allowed. <code>'1'</code> is allowed only if the previous character isn't <code>'1'</code>. The count is a Fibonacci number.</details>

📄 `solutions/p13_binary_no_consecutive_ones.c`

### P14 🔴 Integer partitions
Count the ways to write n as a sum of positive integers, ignoring order. p(100) = 190,569,292.

<details><summary>Hint</summary>

P(n, m) counts partitions using parts ≤ m, and P(n, m) = P(n−m, m) + P(n, m−1). Memoize it.
</details>

📄 `solutions/p14_integer_partitions.c`

---

## C. Subsets & subsequences

### P15 🟡 Power set stored in memory
Return all 2ⁿ subsets as heap arrays, and verify that they are all distinct.

<details><summary>Hint</summary>Copy the current buffer when you record it. Storing the pointer itself makes every saved subset identical.</details>

📄 `solutions/p15_power_set.c`

### P16 🟡 Subsets with duplicates
`[1,2,2] → [] [1] [1,2] [1,2,2] [2] [2,2]`

<details><summary>Hint</summary>Sort, then skip <code>a[i] == a[i-1]</code> when <code>i &gt; start</code>.</details>

📄 `solutions/p16_subsets_with_duplicates.c`

### P17 🟢 Count the subsequences with sum k
The elements may be negative.

📄 `solutions/p17_count_subsequences_sum_k.c`

### P18 🟢 All subsequences of a string (distinct ones when letters repeat)
📄 `solutions/p18_string_subsequences.c`

### P19 🟡 Subset sum with pruning
Positive numbers only. Stop at the first subset found.

<details><summary>Hint</summary>Sort in descending order, and prune when the remaining target is bigger than the sum of all the numbers still available.</details>

📄 `solutions/p19_subset_sum_pruned.c`

### P20 🔴 Partition into k subsets with equal sums
`[4,3,2,3,5,2,1], k=4 → yes`

<details><summary>Hint</summary>

Put each number into one of k buckets, largest numbers first. If placing a number into an *empty* bucket failed, trying another empty bucket is pointless, so `break`.
</details>

📄 `solutions/p20_partition_k_equal.c`

---

## D. Permutations & combinations

### P21 🟢 Permutations of a string in lexicographic order
📄 `solutions/p21_permutations_string.c`

### P22 🟡 Unique permutations when there are duplicates
<details><summary>Hint</summary>Sort, then skip <code>a[i]</code> if <code>a[i] == a[i-1]</code> and <code>a[i-1]</code> is not currently used.</details>

📄 `solutions/p22_permutations_duplicates.c`

### P23 🔴 The k-th permutation without generating the others
`n=4, k=9 → 2314`

<details><summary>Hint</summary>

Each first digit leads a block of (n−1)! permutations, so the first digit is digit number (k−1)/(n−1)! among those still unused. Recurse on the rest.
</details>

📄 `solutions/p23_kth_permutation.c`

### P24 🟢 Combinations C(n, k), with pruning
Measure how many nodes the pruning saves.

📄 `solutions/p24_combinations_nk.c`

### P25 🟡 Combination sum (reuse allowed)
📄 `solutions/p25_combination_sum.c`

### P26 🟡 Combination sum II (each element once, duplicates in the input)
📄 `solutions/p26_combination_sum2.c`

### P27 🟢 Combination sum III (k distinct digits from 1–9 summing to n)
📄 `solutions/p27_combination_sum3.c`

---

## E. Classic backtracking

### P28 🔴 N-Queens: all boards, and counts up to N = 12 using bitmasks
<details><summary>Hint</summary>

Keep three bitmasks for the attacked columns and diagonals. The free squares are `~(cols|d1|d2) & full`. Take the lowest one with `x & -x`, and shift the diagonal masks by 1 when moving to the next row.
</details>

📄 `solutions/p28_n_queens_boards.c`

### P29 🔴 Sudoku solver (including a "hardest" puzzle)
📄 `solutions/p29_sudoku_puzzles.c`

### P30 🟡 Rat in a maze: all paths, in sorted order
<details><summary>Hint</summary>Try the directions in alphabetical order (D, L, R, U), and unmark each cell after exploring it.</details>

📄 `solutions/p30_rat_maze_paths.c`

### P31 🟡 Word search in a grid
<details><summary>Hint</summary>Temporarily overwrite the current cell with <code>'#'</code> so it can't be reused, and restore it afterwards.</details>

📄 `solutions/p31_word_search.c`

### P32 🟢 Generate parentheses
📄 `solutions/p32_generate_parentheses.c`

### P33 🟢 Phone number letter combinations
📄 `solutions/p33_phone_letters.c`

### P34 🟡 Palindrome partitioning
`"aab" → [a,a,b] [aa,b]`

<details><summary>Hint</summary>The choice is where the next piece ends. Precompute <code>pal[i][j]</code> so each check is O(1).</details>

📄 `solutions/p34_palindrome_partitioning.c`

### P35 🔴 m-colouring of a graph
<details><summary>Hint</summary>Colour vertex by vertex, using only colours that no coloured neighbour has. Start with the highest-degree vertices.</details>

📄 `solutions/p35_graph_coloring.c`

### P36 🔴 Word break II (all sentences)
<details><summary>Hint</summary>Memoize "can the suffix from position i be broken at all?", so you never explore hopeless positions.</details>

📄 `solutions/p36_word_break_all.c`

### P37 🟡 Restore IP addresses
<details><summary>Hint</summary>

Each part takes 1–3 digits, has a value ≤ 255, and has no leading zero. Prune when the remaining length doesn't fit the remaining parts.
</details>

📄 `solutions/p37_restore_ip.c`

### P38 🟡 Number of islands and the largest island area
<details><summary>Hint</summary>Use flood fill that "sinks" each visited cell. No unmarking is needed.</details>

📄 `solutions/p38_number_of_islands.c`

---

### ✅ Done?
Solve 30+ of these, then move on to **Phase 5 — Searching & Sorting**.
