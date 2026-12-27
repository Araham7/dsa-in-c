# Phase 12 — Dynamic Programming

> **Goal of this phase:** learn to solve the problems that greedy can't and brute force is too slow for.
> **Dynamic programming (DP)** = recursion + memory: break a problem into **overlapping** subproblems, solve each one
> **once**, and store the answer. You will learn a fixed **5-step recipe**, both styles (memoization and tabulation),
> how to cut memory, how to rebuild the actual solution (not just its value), and the big DP families:
> 1-D, knapsack, sequences (LIS, LCS, edit distance), grids, intervals, bitmasks, digits, trees, state machines
> and probability.
>
> **Estimated time:** 3 weeks. This is the phase that separates "knows DSA" from "can solve hard problems".
>
> **Prerequisites:** Phase 4 (recursion), Phase 11 (greedy, D&C: and why they sometimes fail).

---

## How to use this folder

```
phase-12-dynamic-programming/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions, every one checked against brute force
└── Makefile             <- make / make test / make clean
```

Every program compares its DP with an **exhaustive search** on small random inputs.
Writing that brute force first is the best way to discover the DP: the brute force **is** the recursion,
and DP is that recursion plus memory.

---

## Table of Contents

**Part A — The idea**
1. [What is dynamic programming?](#1-what-is-dp)
2. [The 5-step DP recipe](#2-the-recipe)
3. [Memoization vs tabulation](#3-memo-vs-table)
4. [Rebuilding the solution](#4-rebuilding)
5. [Saving memory](#5-saving-memory)

**Part B — The DP families**

6. [1-D DP and counting](#6-one-d-dp)
7. [Coin change: min, combinations, sequences](#7-coin-change)
8. [0/1 knapsack](#8-knapsack)
9. [Unbounded and bounded knapsack](#9-unbounded-knapsack)
10. [Longest increasing subsequence](#10-lis)
11. [LCS and edit distance](#11-lcs-and-edit-distance)
12. [Grid DP](#12-grid-dp)
13. [Interval DP](#13-interval-dp)
14. [Bitmask DP](#14-bitmask-dp)
15. [Digit DP](#15-digit-dp)
16. [Tree DP](#16-tree-dp)
17. [State-machine DP](#17-state-machine-dp)
18. [Changing the state: egg drop](#18-changing-the-state)
19. [Probability and expected value](#19-probability)

**Part C — Putting it together**

20. [How to find the state](#20-finding-the-state)
21. [DP vs greedy vs D&C vs backtracking](#21-dp-vs-others)
22. [Summary and common bugs](#22-summary-and-common-bugs)
23. [Phase 12 checklist](#23-phase-12-checklist)

---

# Part A — The idea

## 1. What is DP?

📄 Example: `examples/01_fibonacci_four_ways.c`

```c
long long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
```

`fib(32)` makes **7,049,155** calls. Why? `fib(30)` is computed inside `fib(31)` and again directly from `fib(32)`.
The same small questions get asked again and again.

```mermaid
flowchart TD
    F5["fib(5)"] --> F4["fib(4)"]
    F5 --> F3a["fib(3)"]
    F4 --> F3b["fib(3)"]
    F4 --> F2a["fib(2)"]
    F3a --> F2b["fib(2)"]
    F3a --> F1a["fib(1)"]
    F3b --> F2c["fib(2)"]
    F3b --> F1b["fib(1)"]
    style F3a fill:#ffd6d6
    style F3b fill:#ffd6d6
    style F2a fill:#fff3c4
    style F2b fill:#fff3c4
    style F2c fill:#fff3c4
```

Write each answer down the first time, and `fib(32)` takes **63** calls. That is dynamic programming.

DP works when a problem has **both** of these:

| Property | Meaning |
|----------|---------|
| **Optimal substructure** | the best answer is built from best answers to smaller subproblems |
| **Overlapping subproblems** | the same subproblems come up again and again (otherwise plain D&C is enough) |

> 🏠 **Real-life example:** a student solving a long maths paper writes the answer to each sub-question in the margin.
> When a later question needs "the value from question 3(b)", they read it instead of solving it again.

---

## 2. The recipe

📄 Example: `examples/02_climbing_stairs.c`

Use these five steps for **every** DP problem. Write them down before coding.

```mermaid
flowchart LR
    S["1. STATE<br/>what does dp[...] mean?"] --> T["2. TRANSITION<br/>dp from smaller states"]
    T --> B["3. BASE CASES<br/>the smallest states"]
    B --> O["4. ORDER<br/>compute dependencies first"]
    O --> A["5. ANSWER<br/>which state(s)?"]
```

Climbing stairs with steps of 1 or 2:

| Step | Climbing stairs |
|------|-----------------|
| state | `dp[i]` = number of ways to stand on step i |
| transition | `dp[i] = dp[i-1] + dp[i-2]` (the **last move** was a 1-step or a 2-step) |
| base | `dp[0] = 1` (one way to be at the bottom: do nothing) |
| order | i = 1, 2, …, n |
| answer | `dp[n]` |

> 💡 The transition almost always comes from asking **"what was the last decision?"** or **"what do I do with
> the first item?"**. Then cover every possible answer to that question.

---

## 3. Memo vs table

| | Memoization (top-down) | Tabulation (bottom-up) |
|--|-------------------------|------------------------|
| how | the plain recursion plus a `memo[]` check | loops that fill `dp[]` in dependency order |
| writing it | easiest: just add memory to the brute force | you must work out the fill order |
| states computed | only the ones actually needed | all of them |
| recursion depth | can overflow the stack (deep chains) | none |
| memory tricks (rolling rows) | hard | easy |
| speed | function-call overhead | usually faster, cache-friendly |

**Typical workflow:** write the brute-force recursion, add memoization, test it, then convert to a table if you
need speed or less memory. Every example here keeps a brute force for testing.

> ⚠️ Initialise memo arrays to a value that can **never** be a real answer, such as −1 (`memset(memo, -1, ...)`),
> and not to 0 if 0 is a valid answer.

---

## 4. Rebuilding

The table gives the **value**, but people usually need **the solution**: which items, which path, which edits.
There are two standard ways:
1. **Walk the table backwards:** at each state, check which transition produced its value.
   In knapsack, if `dp[i][c] != dp[i-1][c]`, item i was taken.
2. **Store the choice** (`choice[a]`, `split[i][j]`, `parent[]`) while filling, then follow it.

Examples 03 (coins used), 04 (knapsack items), 05 (rod pieces), 06 (an actual LIS), 07 (an actual LCS),
08 (the edit script), 11 (the bracketing) and 13 (the TSP tour) all rebuild their solutions.

> 💡 You can't rebuild from a space-optimised table (§5), because the old rows are gone. Keep the full table, or
> store the choices, when you need the solution itself.

---

## 5. Saving memory

If row i only uses row i−1, keep **two rows**, or even **one row**:

```mermaid
flowchart TD
    Q{"dp[i][c] uses only row i-1?"} -- Yes --> R["keep 2 rows: prev, cur"]
    R --> O{"uses dp[i-1][c] and dp[i-1][c - w] only?"}
    O -- Yes --> One["ONE row:<br/>0/1 knapsack -> loop c DOWNWARDS<br/>unbounded -> loop c UPWARDS"]
    Q -- No --> K["keep the full table"]
```

| Problem | Full table | Optimised |
|---------|-----------|-----------|
| Fibonacci | O(n) | O(1): two variables |
| knapsack | O(nW) | O(W): one row |
| LCS length | O(mn) | O(min(m, n)): two rows |
| grid paths | O(RC) | O(C): one row |

---

# Part B — The DP families

## 6. One-D DP

`dp[i]` depends on a few earlier values:

| Problem | Transition |
|---------|-----------|
| climbing stairs | `dp[i] = dp[i-1] + dp[i-2]` |
| house robber (no two adjacent houses) | `dp[i] = max(dp[i-1], dp[i-2] + money[i])` |
| decode ways ("12" → AB or L) | `dp[i] = (one digit valid ? dp[i-1]) + (two digits valid ? dp[i-2])` |
| word break | `dp[i] = OR over j < i of (dp[j] && s[j..i) in dict)` |
| max subarray (Kadane) | `best_end[i] = max(a[i], best_end[i-1] + a[i])` |
| max product subarray | track **both** max and min (a negative flips them) |

---

## 7. Coin change

📄 Example: `examples/03_coin_change_dp.c`

Phase 11 showed greedy failing for coins {1, 3, 4}. DP handles any coin set:

| Question | Transition | Loop order |
|----------|-----------|-----------|
| fewest coins | `best[a] = 1 + min(best[a - c])` | any |
| number of **combinations** (1+2 = 2+1) | `dp[a] += dp[a - c]` | **coins outside**, amounts inside |
| number of **sequences** (1+2 ≠ 2+1) | `dp[a] += dp[a - c]` | **amounts outside**, coins inside |

> ⚠️ It's the same line of code. Only the order of the two loops differs, and the answers differ: for amount 5 with {1, 2, 5}
> there are 4 combinations and 9 sequences. This is a classic interview trap.

---

## 8. Knapsack

📄 Example: `examples/04_knapsack_01.c`

**0/1 knapsack:** n items with (weight, value), capacity W, each item used at most once.

```
dp[i][c] = max( dp[i-1][c],                       // skip item i
                dp[i-1][c - w[i]] + v[i] )        // take item i (if w[i] <= c)
```

```mermaid
flowchart LR
    S["dp[i][c]"] --> K["skip item i<br/>dp[i-1][c]"]
    S --> T["take item i<br/>dp[i-1][c - w] + v"]
    K --> M["max"]
    T --> M
```

- Time O(nW). That's **pseudo-polynomial**: fine for W = 10⁵, hopeless for W = 10¹⁸.
- **One row:** loop `c` from W **down** to w[i], so `dp[c - w]` still holds the previous row's value.
- The knapsack pattern covers more than you'd expect: subset sum (value = weight, the question is yes/no),
  partition into equal halves, target sum with +/− signs, and 2-D capacities (ones-and-zeroes).

> 🏠 **Real-life example:** packing a 7 kg cabin bag with the most useful things; choosing projects within a fixed budget.

**Subset sum with bitsets** (example 10): store the reachable sums as bits and do `bits |= bits << x`.
That processes 64 sums per CPU operation, which is a big speed-up in C.

---

## 9. Unbounded knapsack

📄 Example: `examples/05_unbounded_knapsack_rod.c`

| Variant | Each item | One-row loop over c |
|---------|-----------|---------------------|
| 0/1 | at most once | **downwards** |
| unbounded | any number of times | **upwards** (dp[c − w] may already include item i) |
| bounded (k copies) | at most k[i] times | split into 1, 2, 4, … copies ("binary splitting"), then 0/1 |

**Rod cutting** is unbounded knapsack: a piece of length L sells for price[L], so
`best[n] = max over L of price[L] + best[n − L]`.

---

## 10. LIS

📄 Example: `examples/06_lis.c`

**Longest increasing subsequence.** It doesn't have to be contiguous.

| Method | Idea | Time |
|--------|------|------|
| DP | `dp[i]` = the LIS **ending at i** = 1 + max dp[j] over j < i with a[j] < a[i]; answer = **max** of all dp[i] | O(n²) |
| patience sorting | `tails[k]` = the smallest possible last value of an increasing subsequence of length k+1; binary-search each x into it | O(n log n) |

```
x:      10   9   2   5   3   7   101  18
tails:  10 → 9 → 2 → 2,5 → 2,3 → 2,3,7 → 2,3,7,101 → 2,3,7,18      length 4
```

`tails` is **not** itself an LIS. Keep parent links (indices) to rebuild a real one.
Related problems: Russian-doll envelopes (sort cleverly, then LIS), the number of LIS, the longest chain of pairs,
and non-decreasing subsequences (use `upper_bound`).

---

## 11. LCS and edit distance

📄 Examples: `examples/07_lcs.c`, `examples/08_edit_distance.c`

Two strings mean a 2-D table indexed by **prefixes**: `dp[i][j]` is about `a[0..i)` and `b[0..j)`.

```mermaid
flowchart TD
    Q{"a[i-1] == b[j-1]?"} -- Yes --> D["use dp[i-1][j-1]<br/>(LCS: +1, edit: +0)"]
    Q -- No --> C["combine the three neighbours:<br/>dp[i-1][j] (drop from a)<br/>dp[i][j-1] (drop from b)<br/>dp[i-1][j-1] (replace)"]
```

| Problem | Characters match | Characters differ | Base |
|---------|---------|---------|------|
| **LCS** | `dp[i-1][j-1] + 1` | `max(dp[i-1][j], dp[i][j-1])` | 0 |
| **edit distance** | `dp[i-1][j-1]` | `1 + min(replace, delete, insert)` | `dp[i][0] = i`, `dp[0][j] = j` |
| shortest common supersequence | from LCS: m + n − LCS | — | — |
| distinct subsequences (count) | `dp[i-1][j-1] + dp[i-1][j]` | `dp[i-1][j]` | `dp[i][0] = 1` |
| wildcard / regex matching | a boolean dp over (text prefix, pattern prefix) | — | the empty pattern matches only empty text |

> 🏠 **Real-life example:** `git diff` (LCS of the two files' lines), spell-checkers suggesting "did you mean…?"
> (edit distance), and DNA comparison.

---

## 12. Grid DP

📄 Example: `examples/09_grid_paths.c`

Moving only right or down, every cell depends on the cell above and the cell to the left:

```
ways[r][c] = ways[r-1][c] + ways[r][c-1]       (0 on an obstacle)
cost[r][c] = grid[r][c] + min(cost[r-1][c], cost[r][c-1])
```

Check: with no obstacles, ways = C(R+C−2, R−1). Other grid DPs include the largest square of 1s
(`1 + min(left, up, diagonal)`), dungeon game (fill **backwards** from the exit), and cherry pickup
(two walkers moving at the same time, so the state is (step, r1, r2)).

---

## 13. Interval DP

📄 Examples: `examples/11_matrix_chain.c`, `examples/12_palindrome_dp.c`

**State:** `dp[i][j]` = the best answer for the range i..j. **Transition:** choose the split point k, or the element
handled **last**, inside the range. **Order:** by interval **length**, shortest first.

```mermaid
flowchart TD
    A["dp[i][j]"] --> K["try every split k in i..j-1"]
    K --> L["dp[i][k]"]
    K --> R["dp[k+1][j]"]
    K --> C["+ cost of joining them"]
    L --> M["take the min / max over k"]
    R --> M
    C --> M
```

| Problem | What "k" means |
|---------|----------------|
| matrix-chain order | the last multiplication splits at k |
| burst balloons | balloon k is burst **last** in (i, j) |
| minimum cost to cut a stick | the first cut in the range |
| longest palindromic subsequence | match the two ends, or drop one |
| palindrome partitioning (min cuts) | the last palindrome piece starts at i |
| stone game (two players) | take the left or the right end |

The cost is usually O(n³). For matrix chain, the order matters a lot: ((A1 A2) A3) costs 4500, and A1(A2 A3) costs 27000.

---

## 14. Bitmask DP

📄 Example: `examples/13_bitmask_tsp.c`

When n ≤ ~20, a **set** of items fits in an integer: bit i set means item i is in the set.

**Travelling salesman (Held-Karp):** `dp[mask][v]` = the shortest path from city 0 that visits exactly the cities in
`mask` and ends at v.

```
dp[mask | 1<<u][u] = min(dp[mask][v] + d[v][u])     for each u not in mask
```

The cost is O(2ⁿ · n²). For 15 cities that's about 7 million steps, compared with 87 billion orders for brute force.
Other bitmask problems: the assignment problem (n workers, n jobs), "visit all nodes" (Phase 10),
and splitting into k equal-sum groups.

> 🔧 Bit tricks from Phase 2 are essential here: `mask >> i & 1`, `mask | 1 << i`, `mask & (mask − 1)`, `__builtin_popcount`.

---

## 15. Digit DP

📄 Example: `examples/14_digit_dp.c`

The question: "How many numbers in [0, N] have property P?" with N up to 10¹⁸, so you can't loop over them.
Walk N's digits **from the left** with the state **(position, information so far, tight)**:
- `tight` = all the digits so far equal N's digits, so the next digit can be at most N's digit
- once you place a smaller digit you're **free**: 0–9 from then on
- some problems also need `started`, because leading zeros are not real digits

Memoise only the non-tight states (the tight path is a single path). For a range [L, R], compute count(R) − count(L − 1).

> 🏠 **Real-life example:** counting valid registration numbers or meter readings in a range that satisfy a rule.

---

## 16. Tree DP

📄 Example: `examples/15_tree_dp.c`

Compute each node from its children (post-order), often with **two values per node**:

```
take[v] = w[v] + Σ skip[child]                 (v chosen: children can't be)
skip[v] = Σ max(take[child], skip[child])      (v not chosen: children are free)
```

> 🏠 **Real-life example:** the "company party". Invite employees to maximise total fun, but nobody comes together with
> their direct boss. That's a maximum-weight independent set in the org-chart tree.

Other tree DPs: minimum vertex cover, tree diameter (Phase 9), and **rerooting** (sum of distances from every node,
problem 34): one pass down and one pass up.

---

## 17. State-machine DP

📄 Example: `examples/16_stock_state_machine.c`

Each day you are in one of a few **states**, and the DP keeps the best value for each state:

```mermaid
flowchart LR
    F["FREE<br/>(no share)"] -- "buy: -price" --> H["HOLD"]
    H -- "sell: +price - fee" --> C["COOL<br/>(just sold)"]
    C -- "next day" --> F
    F -- "rest" --> F
    H -- "rest" --> H
```

Stock problems (unlimited trades, a fee, a cooldown, at most K trades) differ only in the **states and arrows**.

> 🔧 **Embedded view:** this is a finite state machine (like the ones you write in firmware) with a "best cost so far"
> attached to each state. It's also how the Viterbi decoder works in communication receivers.

---

## 18. Changing the state

📄 Example: `examples/17_egg_drop.c`

**Egg drop:** with k eggs and n floors, find the minimum number of worst-case drops needed to locate the highest safe floor.

| State | Transition | Cost |
|-------|-----------|------|
| `E[k][n]` = drops needed | `1 + min over x of max(E[k-1][x-1], E[k][n-x])` | O(k n²) |
| `f[m][k]` = floors you can handle with m drops | `f[m-1][k-1] + 1 + f[m-1][k]` | O(k · answer) |

The second version answers "3 eggs, 10⁹ floors" (1818 drops) instantly. **Lesson:** if a DP is too slow, try swapping
the roles: make the answer an index and something else the stored value.

---

## 19. Probability

📄 Example: `examples/18_probability_dp.c`

- **Distributions:** `ways[i][s]` = the number of ways i dice can total s. Count with integers, divide at the end.
- **Expected value:** E = Σ P(outcome) × (cost + E[next state]). If the states form a DAG, fill it in order.
  If they loop (a random walk), you get a system of equations: solve it, or iterate until it converges.
- Example 18 checks every formula with a simulation using random numbers.

---

# Part C — Putting it together

## 20. Finding the state

```mermaid
flowchart TD
    P["problem"] --> A{"input is one array/string,<br/>decisions left to right?"}
    A -- Yes --> A1["dp[i] = answer for the prefix (or suffix) i<br/>add a small extra: last choice, count used..."]
    P --> B{"two strings/arrays?"}
    B -- Yes --> B1["dp[i][j] over prefixes of both"]
    P --> C{"choose a subset under a capacity?"}
    C -- Yes --> C1["dp[i][capacity]  (knapsack)"]
    P --> D{"answer for a sub-range,<br/>by splitting it?"}
    D -- Yes --> D1["dp[i][j] over intervals"]
    P --> E{"n <= 20, 'which ones are used'?"}
    E -- Yes --> E1["dp[mask][...]"]
    P --> F{"count numbers up to N?"}
    F -- Yes --> F1["digit DP (pos, tight, ...)"]
    P --> G{"tree?"}
    G -- Yes --> G1["dp[node][a few states]"]
```

**The state must hold everything the future depends on, and nothing more.** If two different histories lead to the
same state but would need different decisions later, you're missing information. Add it to the state.
If the state space is too large, look for a smarter state (§18).

---

## 21. DP vs others

| Technique | Use when | Example |
|-----------|----------|---------|
| greedy | one locally best choice is provably safe | activity selection, Huffman |
| divide & conquer | the subproblems are **independent** | merge sort, closest pair |
| **DP** | the subproblems **overlap** and you need the best/count over all choices | knapsack, edit distance |
| backtracking | you need **all** solutions, or the constraints are complex and DP state would be too large | N-queens, sudoku |

| Phase 11 problem where greedy fails | DP solution here |
|------------------------------|------------------|
| coin change, arbitrary coins | example 03 |
| 0/1 knapsack | example 04 |
| weighted activity selection | problem 38 |

---

## 22. Summary and common bugs

| Family | State | Time |
|--------|-------|------|
| 1-D | dp[i] | O(n)–O(n²) |
| knapsack | dp[i][c] → dp[c] | O(nW) |
| LIS | dp[i], or tails[] | O(n²), O(n log n) |
| LCS / edit | dp[i][j] | O(mn) |
| grid | dp[r][c] | O(RC) |
| interval | dp[i][j] + a split | O(n³) |
| bitmask | dp[mask][v] | O(2ⁿ n²) |
| digit | (pos, info, tight) | O(digits · info · 10) |
| tree | dp[v][k] | O(n) |

| Bug | Fix |
|-----|-----|
| memo initialised to 0 when 0 is a valid answer | use −1 or a separate "computed" flag |
| wrong base case (dp[0] = 0 instead of 1 when counting) | "how many ways to do nothing?" is 1 |
| filling in the wrong order (using an unfilled cell) | check: does every dependency come earlier? |
| 0/1 knapsack loop going upwards | go downwards (upwards = unbounded) |
| combinations vs sequences mix-up | coins outside = combinations |
| answer read from dp[n−1] when it can end anywhere (LIS) | take the max over all i |
| INF + cost overflow | check INF before adding; use `long long` and INF ≈ 10¹⁸ / 4 |
| counting overflow | use `% MOD` at every addition |
| off-by-one between string index and dp index | dp[i] is about the prefix of length i, i.e. character i−1 |
| state missing information | add it (last choice, count used, tight, ...) |
| state too big | change the state (egg drop), or use bitsets / rolling rows |

---

## 23. Phase 12 checklist

- [ ] Explain overlapping subproblems and optimal substructure; turn a recursion into memoization and then a table
- [ ] Apply the 5-step recipe (state, transition, base, order, answer) to new problems
- [ ] Rebuild the solution (items, path, edit script) from the table or the stored choices
- [ ] Reduce memory with rolling rows; know when the loop direction matters
- [ ] 1-D DP: stairs, house robber, decode ways, word break, max product
- [ ] Coin change: min, combinations, sequences (and why the loop order matters)
- [ ] 0/1, unbounded and bounded knapsack; subset sum (with bitsets) and partition
- [ ] LIS in O(n²) and O(n log n), with reconstruction
- [ ] LCS, edit distance, distinct subsequences, wildcard/regex matching
- [ ] Grid DP, interval DP (matrix chain, burst balloons, palindromes)
- [ ] Bitmask DP (TSP), digit DP, tree DP (including rerooting), state-machine DP
- [ ] Improve a slow DP by changing the state (egg drop); probability and expectation DPs
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 13 — Advanced topics.
