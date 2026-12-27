# Phase 11 — Greedy & Divide and Conquer

> **Goal of this phase:** master two of the big **algorithm design paradigms**.
> **Greedy:** make the locally best choice at each step and never look back. That's simple and fast, but it is right
> **only** when you can prove it. **Divide and conquer:** split the problem, solve the parts recursively, combine the
> results. You'll learn to *prove* greedy choices (the exchange argument), to see when greedy fails, and to analyse
> recursive algorithms with the **master theorem**. Along the way: Huffman coding, interval scheduling, closest pair,
> Karatsuba, Strassen, median of medians and fast exponentiation.
>
> **Estimated time:** 1.5–2 weeks
>
> **Prerequisites:** Phase 4 (recursion), Phase 5 (sorting, binary search, merge sort), Phase 9 (heaps), Phase 10 (DSU, MST).

---

## How to use this folder

```
phase-11-greedy-divide-conquer/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 17 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions + heap.h, dsu.h, rnd.h, all verified against brute force
└── Makefile             <- make / make test / make clean
```

Every greedy solution in this phase is checked against an **exhaustive search** on small random inputs.
That's the most important habit in this phase: **a greedy idea is guilty until proven innocent.**

---

## Table of Contents

**Part A — Greedy**
1. [What is a greedy algorithm?](#1-what-is-greedy)
2. [When does greedy work?](#2-when-does-greedy-work)
3. [Proving a greedy choice](#3-proving-greedy)
4. [Coin change: greedy can fail](#4-coin-change)
5. [Activity selection](#5-activity-selection)
6. [Interval patterns](#6-interval-patterns)
7. [Fractional vs 0/1 knapsack](#7-knapsack)
8. [Scheduling](#8-scheduling)
9. [Huffman coding](#9-huffman-coding)
10. ["Farthest reach" greedy](#10-farthest-reach)
11. [Greedy with sorting, heaps and two pointers](#11-greedy-toolbox)
12. [Greedy or DP?](#12-greedy-or-dp)

**Part B — Divide and conquer**

13. [The three steps](#13-three-steps)
14. [Recurrences and the master theorem](#14-master-theorem)
15. [Fast exponentiation](#15-fast-exponentiation)
16. [Closest pair of points](#16-closest-pair)
17. [Karatsuba and Strassen](#17-karatsuba-and-strassen)
18. [Median of medians](#18-median-of-medians)
19. [Skyline and majority](#19-skyline-and-majority)
20. [D&C you already know](#20-dc-you-already-know)
21. [Summary and common bugs](#21-summary-and-common-bugs)
22. [Phase 11 checklist](#22-phase-11-checklist)

---

# Part A — Greedy

## 1. What is greedy?

> A **greedy algorithm** builds a solution step by step. At each step it takes the choice that looks **best right now**
> and **never changes its mind**.

> 🏠 **Real-life example:** a shopkeeper giving change. For ₹2888 he hands over 2000, 500, 200, 100, 50, 20, 10, 5, 2, 1:
> always the biggest note that still fits. No planning ahead, and no taking notes back.

```mermaid
flowchart TD
    S["start with an empty solution"] --> C{"choices left?"}
    C -- No --> D["done"]
    C -- Yes --> B["pick the choice that looks best NOW<br/>(by some rule: smallest, earliest, cheapest...)"]
    B --> F{"still feasible?"}
    F -- Yes --> A["add it - permanently"]
    F -- No --> X["skip it - permanently"]
    A --> C
    X --> C
```

A greedy algorithm is usually **sort + one pass** (O(n log n)) or **heap + one pass**. It's fast and short,
and it's **often wrong**.

---

## 2. When does greedy work?

Greedy is correct when the problem has both of these:

| Property | Meaning |
|----------|---------|
| **Greedy-choice property** | some optimal solution **starts with** the greedy choice |
| **Optimal substructure** | after making that choice, what remains is a smaller copy of the same problem, and solving it optimally finishes the job |

If only optimal substructure holds, you usually need **dynamic programming** (Phase 12). DP tries all choices;
greedy commits to one.

---

## 3. Proving greedy

### The exchange argument (the most used proof)

```mermaid
flowchart LR
    O["take ANY optimal solution OPT"] --> D{"does OPT agree with<br/>greedy's first choice?"}
    D -- Yes --> R["recurse on the rest"]
    D -- No --> S["SWAP OPT's choice for greedy's choice"]
    S --> N["show the result is still valid<br/>and no worse"]
    N --> R
```

For example, in activity selection, swap OPT's first activity for the one that **ends earliest**. It ends no later,
so it can't clash with anything OPT kept. The count stays the same.

### "Greedy stays ahead"

Show by induction that after every step, greedy's partial solution is at least as good as any other algorithm's
after the same number of steps. Example: after k picks, greedy's k-th activity ends no later than OPT's k-th.

### The practical check

Write a **brute force** (try all subsets or all orders) and compare on thousands of small random inputs.
Every solution here does that. Example 02 shows that "earliest start" and "shortest first" look reasonable but
fail in hundreds of random cases.

---

## 4. Coin change

📄 Example: `examples/01_coin_change_greedy.c`

| Coins | Amount | Greedy | Best |
|-------|--------|--------|------|
| Indian ₹ {1,2,5,10,20,50,100,200,500,2000} | any | optimal (checked 0..3000) | same |
| {1, 3, 4} | 6 | 4+1+1 = **3 coins** | 3+3 = **2 coins** |

Coin systems where greedy is always optimal are called **canonical**. Real currencies are designed to be canonical.
For an arbitrary coin set you need DP (Phase 12).

> ⚠️ **Lesson:** the same algorithm can be right for one input family and wrong for another.
> Never trust a greedy idea because it worked on the example in the question.

---

## 5. Activity selection

📄 Example: `examples/02_activity_selection.c`

Problem: activities `[start, end)`. Choose the **maximum number** that don't overlap.

**Greedy: sort by END time, and take every activity that starts after the last one taken ends.**

```
time   0    2    4    6    8    10   12   14
A      [=======)                               ends 4  ✓ take
B           [====)                             ends 5  ✗ overlaps A
C         [===========)                        ends 6  ✗
D                  [===)                       ends 7  ✓ take (starts 5 ≥ 4)
E                          [=======)           ends 11 ✓ take
```

| Rule | Optimal? | Counter-example idea |
|------|----------|----------------------|
| earliest **end** | ✅ | (none, it's proved) |
| earliest start | ❌ | one long activity that starts first blocks many short ones |
| shortest first | ❌ | a short activity overlapping two compatible long ones |
| fewest conflicts | ❌ | tricky constructions exist |

> 🏠 **Real-life example:** fitting the maximum number of talks into one seminar hall.

---

## 6. Interval patterns

📄 Example: `examples/04_interval_patterns.c`

| Question | Sort by | Sweep |
|----------|---------|-------|
| **merge** overlapping intervals | start | extend the last merged interval or start a new one |
| fewest **removals** so none overlap | end | n − (activity selection) |
| fewest **points** that stab every interval | end | put a point at the end of each interval that isn't stabbed yet |
| fewest **rooms** for all meetings | starts and ends separately | +1 at a start, −1 at an end; the answer is the maximum count |
| **insert** a new interval | (already sorted) | copy the ones before, merge the overlaps, copy the ones after |

```mermaid
flowchart TD
    Q{"interval question"} -- "combine overlapping" --> M["sort by START, merge"]
    Q -- "keep / stab / remove" --> E["sort by END, greedy"]
    Q -- "how many at the same time" --> W["events: +1 start, -1 end<br/>sort, running max"]
```

> ⚠️ Decide whether `[1, 3]` and `[3, 5]` overlap. For closed intervals they share the point 3. For meetings
> `[s, e)`, one ending at 10:00 frees the room for one starting at 10:00. Most interval bugs are `<` vs `<=`.

> 🏠 **Real-life example:** how many lecture halls a college needs (rooms); merging a doctor's booked slots (merge);
> placing the fewest security guards so every shift has one (stabbing points).

---

## 7. Knapsack

📄 Example: `examples/03_fractional_knapsack.c`

A bag of capacity W and items with (weight, value):

| Variant | Can you take part of an item? | Algorithm |
|---------|------------------------|-----------|
| **fractional** (rice, sugar, gold dust) | yes | **greedy** by value/weight, the last item fractionally |
| **0/1** (laptop, camera) | no | **DP** (Phase 12). Greedy fails: W=50, items (10,60), (20,100), (30,120) → greedy 160, best 220 |

> 💡 Compare ratios `v1/w1` and `v2/w2` with integers: `v1 * w2` vs `v2 * w1`. No floating-point rounding.

---

## 8. Scheduling

📄 Examples: `examples/07_scheduling_exchange.c`, `examples/05_job_sequencing.c`

| Goal (one machine) | Greedy rule | Why (exchange argument) |
|--------------------|-------------|-------------------------|
| minimise **total / average completion time** | **shortest job first** | swapping a long job ahead of a short one makes the short one wait |
| minimise **maximum lateness** | **earliest deadline first** (ignore lengths!) | swapping an out-of-order pair never increases the worst lateness |
| maximise **profit**, unit jobs with deadlines | highest profit first, in the **latest free slot** ≤ its deadline | keep early slots for jobs with tight deadlines |
| maximise the number of jobs done before their deadlines (lengths vary) | by deadline, with a **max-heap**; drop the longest when late | problem 14 |

> 🏠 **Real-life example:** a photocopy shop. Doing the 300-page thesis first makes every customer wait 1217 minutes in total;
> doing the short jobs first makes it 320 (example 07).

**Job sequencing with union-find:** to find "the latest free slot ≤ d", let `parent[t]` point to the latest free slot ≤ t.
Using slot t links it to t−1. That's almost O(1) per job instead of scanning backwards (example 05).

---

## 9. Huffman coding

📄 Example: `examples/06_huffman_coding.c`

**Goal:** a binary code for each symbol, with frequent symbols getting **short** codes, where **no code is a prefix of
another**. Then the bit stream can be decoded without separators.

**Greedy:** repeatedly merge the **two least frequent** nodes (using a min-heap).

```mermaid
flowchart TD
    R["35"] -->|0| X["15"]
    R -->|1| A["a: 20"]
    X -->|0| Y["7"]
    X -->|1| B["b: 8"]
    Y -->|0| C["c: 3"]
    Y -->|1| D["d: 4"]
```

The codes read off the edges: a = `1`, b = `01`, d = `001`, c = `000`.

- Total encoded bits = the sum of the weights of all **internal** nodes (the merge costs). Example 06 asserts this.
- Example 06 encodes a 35-character message in **113 bits**, compared with 280 bits for a fixed 8-bit code.
- The same "merge the two smallest" greedy solves **"connect ropes at minimum cost"** and **optimal merge of sorted files**.

> 🏠 **Real-life example:** ZIP/gzip, PNG, JPEG and MP3 all use Huffman coding as one stage. Morse code follows the same idea:
> E (the most common letter) is a single dot.

---

## 10. Farthest reach

📄 Example: `examples/08_jump_game_reach.c`

Some greedy algorithms just track **how far you can get**:

| Problem | Greedy state |
|---------|--------------|
| jump game: can you reach the end? | `reach = max(reach, i + a[i])` for every i ≤ reach |
| fewest jumps | BFS by levels without a queue: the window [l, r] of indices reachable with k jumps |
| gas station circuit | if the tank goes negative at i, no start before i works, so start from i+1 |
| fewest taps / video clips to cover [0, T] | sort by start, extend to the farthest end each time |
| refuelling stops (problem 22) | pass the stations, remember them in a max-heap, and refuel from the **biggest** only when you must |

> 🏠 **Real-life example:** a truck driver deciding at which petrol pumps to stop. Drive as far as possible,
> and when you must stop, wish you had filled up at the biggest pump you passed.

---

## 11. Greedy toolbox

| Tool | Typical greedy |
|------|----------------|
| **sort** by a key | intervals, scheduling, assign cookies, boats |
| custom **comparator** | "largest number from digits": order a, b by comparing the concatenations `ab` and `ba` |
| **heap** | always process the most urgent / cheapest / most frequent next (Huffman, task scheduler, IPO) |
| **two pointers** after sorting | pair the heaviest with the lightest (boats), match the smallest to the smallest (cookies) |
| **monotonic stack** | the lexicographically smallest result after deletions (remove k digits, remove duplicate letters) |
| **counting** | reorganise a string so no two neighbours match: place the most frequent letter first |

---

## 12. Greedy or DP?

```mermaid
flowchart TD
    P["optimisation problem"] --> Q{"is there a natural 'best first' rule?"}
    Q -- No --> DP["try DP (Phase 12)"]
    Q -- Yes --> E{"can you prove it?<br/>(exchange argument)"}
    E -- Yes --> G["GREEDY: sort/heap + one pass"]
    E -- "not sure" --> B["write brute force,<br/>compare on random inputs"]
    B -- "always matches" --> G
    B -- "counter-example found" --> DP
```

| Problem | Greedy? |
|---------|---------|
| fractional knapsack / 0-1 knapsack | ✅ / ❌ (DP) |
| activity selection / weighted activity selection (each has a value) | ✅ / ❌ (DP) |
| coin change, canonical / arbitrary coins | ✅ / ❌ (DP) |
| MST (Kruskal, Prim), Dijkstra | ✅ (both are greedy!) |
| shortest path with negative edges | ❌ (Bellman-Ford is DP-like) |
| longest increasing subsequence | ❌ (DP, or patience sorting) |

---

# Part B — Divide and conquer

## 13. Three steps

📄 Example: `examples/09_dc_max_subarray.c`

```mermaid
flowchart TD
    P["problem of size n"] --> D["DIVIDE<br/>into a subproblems of size n/b"]
    D --> C1["CONQUER<br/>solve each recursively"]
    D --> C2["..."]
    C1 --> M["COMBINE<br/>the sub-answers in f(n) time"]
    C2 --> M
    M --> A["answer"]
```

| Algorithm | Divide | Combine |
|-----------|--------|---------|
| merge sort | split in the middle | **merge**: O(n) |
| quick sort | **partition**: O(n) | nothing |
| binary search | look at the middle, keep one half | nothing |
| max subarray | split in the middle | best answer **crossing** the middle |
| closest pair | split by x | check the **strip** near the line |
| Karatsuba | split the digits | 3 products plus additions |

> 🏠 **Real-life example:** counting a stadium crowd. Give each of 4 supervisors a quarter of the stands; each splits theirs
> between section leaders, and so on; then the counts are added on the way back up.

**Trick: return extra information.** If each half returns (sum, best prefix, best suffix, best), the max-subarray combine
becomes O(1) and the whole algorithm O(n). That's exactly what segment-tree nodes store (Phase 9, problem 36).

---

## 14. Master theorem

📄 Example: `examples/15_master_theorem.c`

For **T(n) = a·T(n/b) + O(n^d)**:

```mermaid
flowchart TD
    T["T(n) = a T(n/b) + n^d"] --> C{"compare a with b^d"}
    C -- "a < b^d" --> R1["Theta(n^d)<br/>top level dominates"]
    C -- "a = b^d" --> R2["Theta(n^d log n)<br/>every level equal"]
    C -- "a > b^d" --> R3["Theta(n^(log_b a))<br/>leaves dominate"]
```

| Algorithm | a, b, d | Result |
|-----------|---------|--------|
| binary search | 1, 2, 0 | Θ(log n) |
| merge sort | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (simple combine) | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (4-value combine) | 2, 2, 0 | Θ(n) |
| Karatsuba | 3, 2, 1 | Θ(n^1.585) |
| Strassen | 7, 2, 2 | Θ(n^2.807) |
| naive block matrix multiply | 8, 2, 2 | Θ(n³) |

**Recursion-tree intuition:** level k has aᵏ subproblems, each of size n/bᵏ, doing (n/bᵏ)^d work. So the work per level
grows, stays flat, or shrinks geometrically, which gives the three cases.

**Not covered** by the simple form: unequal splits like median of medians, T(n) = T(n/5) + T(7n/10) + n. Use a recursion
tree there: the fractions add up to 9/10 < 1, so each level shrinks and the total is O(n).

---

## 15. Fast exponentiation

📄 Example: `examples/10_fast_power.c`

```c
u64 power(u64 x, u64 n, u64 m) {        // O(log n)
    u64 r = 1 % m; x %= m;
    while (n) { if (n & 1) r = r * x % m; x = x * x % m; n >>= 1; }
    return r;
}
```

- Recursive form: `xⁿ = (x^(n/2))²` (times x if n is odd). Make **one** recursive call and reuse it.
  Two calls would bring back O(n).
- **Matrix exponentiation:** any linear recurrence (Fibonacci, tribonacci, counting paths of length k) becomes a matrix power.
  Example 10 computes F(10¹⁸) mod 10⁹+7 with about 60 matrix multiplications.
- Keep both factors below 2³² before multiplying in `uint64_t`, or the product overflows.

> 🏠 **Real-life example:** RSA encryption computes huge powers mod n every time you open an `https://` page.

---

## 16. Closest pair

📄 Example: `examples/11_closest_pair.c`

1. Sort by x and split at the median x.
2. d = the smaller of the closest distances on the left and on the right.
3. Only points within d of the dividing line (the **strip**) can do better. Sorted by y, each strip point needs to be
   compared only with neighbours whose y is within d (at most about 7 of them, a packing argument).

Merging by y during the recursion (as merge sort does) keeps it at **O(n log n)**. Compare squared distances in
`long long`, so you need no `sqrt` and no floating point.

> 🏠 **Real-life example:** air-traffic control warning when two planes are too close; collision checks in games.

---

## 17. Karatsuba and Strassen

📄 Examples: `examples/12_karatsuba.c`, `examples/13_strassen.c`

The theme: **fewer recursive calls beats a cheaper combine.**

**Karatsuba** (big-number multiplication). With x = a·B + b and y = c·B + d:

```
ac,   bd,   (a+b)(c+d) − ac − bd = ad + bc      ← 3 multiplications instead of 4
T(n) = 3T(n/2) + O(n) = O(n^1.585)
```

**Strassen** (matrices): 7 block products instead of 8, giving O(n^2.807).

Both switch to the simple method below a cutoff (32 here), because recursion overhead dominates for small inputs.

> 🏠 **Real-life example:** big-integer libraries (Python's `int`, GMP) use Karatsuba for numbers of a few hundred digits,
> and even faster FFT-based methods above that.

---

## 18. Median of medians

📄 Example: `examples/14_median_of_medians.c`

Quickselect is O(n) on **average**. To **guarantee** O(n), pick a pivot that is provably near the middle:

1. Split into groups of 5 and take each group's median.
2. **Recursively** take the median of those medians as the pivot.
3. Do a three-way partition and recurse into **one** side.

The pivot has at least ~3n/10 elements on each side, so T(n) ≤ T(n/5) + T(7n/10) + O(n) = **O(n)**.

---

## 19. Skyline and majority

📄 Examples: `examples/16_skyline.c`, `examples/17_majority_vote.c`

- **Skyline:** compute the outline of each half, then **merge** the two outlines like two sorted lists, keeping
  max(h₁, h₂). O(n log n).
- **Majority element** (more than n/2 occurrences):
  - D&C: the majority of the whole must be the majority of at least one half.
  - **Boyer-Moore voting**: pairs of different elements cancel out; O(n) time, O(1) memory.
    Always **verify** with a second pass, because there may be no majority at all.

> 🏠 **Real-life example:** triple-redundant sensors in aircraft and spacecraft take the value that at least 2 of 3 agree on.
> That's majority voting.

---

## 20. D&C you already know

| Phase | Algorithm | Divide and conquer? |
|-------|-----------|---------------------|
| 5 | binary search, merge sort, quick sort, quickselect | yes |
| 5 | counting inversions (inside merge sort) | yes |
| 9 | segment tree build/query | yes, on index ranges |
| 9 | tree recursion (height, diameter) | yes, left and right subtrees |
| 11 | everything in Part B | yes |
| 12 | dynamic programming | D&C **plus memory**, for when subproblems overlap |

> 💡 **D&C vs DP:** if the subproblems are **independent** (the two halves of an array), use D&C. If the same subproblem
> appears again and again (fib(n−1) and fib(n−2) both need fib(n−3)), plain D&C is exponential. Store the answers.
> That is DP.

---

## 21. Summary and common bugs

| Technique | Typical cost | Key idea |
|-----------|-------------|----------|
| greedy (sort + pass) | O(n log n) | a proved "best first" rule |
| greedy (heap) | O(n log n) | always process the best current option |
| interval sweep | O(n log n) | sort by start (merge) or end (select) |
| Huffman | O(n log n) | merge the two smallest |
| D&C with an O(n) combine | O(n log n) | merge sort pattern |
| fast power | O(log n) | square and multiply |
| Karatsuba / Strassen | n^1.585 / n^2.807 | fewer subproblems |
| median of medians | O(n) worst case | guaranteed good pivot |

| Bug | Fix |
|-----|-----|
| "it worked on the example" greedy | compare against brute force on random small inputs |
| sorting intervals by the wrong key | merge: start; select/stab/remove: end |
| `<` vs `<=` for touching intervals | decide closed vs half-open first |
| comparing ratios with floats | cross-multiply in `long long` |
| comparator `return a - b` overflow | `(a > b) - (a < b)` |
| fast power calling itself twice | compute half once, then square it |
| overflow in `x * x % m` | keep x < 2³², or use `__int128` |
| D&C base case missing or wrong (n = 1 vs n = 2) | test sizes 0, 1, 2, 3 explicitly |
| recursing on overlapping subproblems without memory | that's DP (Phase 12) |
| Boyer-Moore result not verified | always do the second counting pass |

---

## 22. Phase 11 checklist

- [ ] Explain the greedy-choice property and optimal substructure
- [ ] Prove a greedy choice with an exchange argument, and test one against brute force
- [ ] Show a coin system where greedy change fails
- [ ] Activity selection, and the 4 interval patterns (merge, remove, stab, rooms)
- [ ] Fractional knapsack, and explain why 0/1 needs DP
- [ ] Scheduling: SPT, EDF, job sequencing with DSU
- [ ] Build Huffman codes; encode and decode
- [ ] Farthest-reach greedy (jump game, gas station, refuelling)
- [ ] D&C: the three steps; the D&C max subarray, and how a 4-value combine makes it O(n)
- [ ] Solve recurrences with the master theorem (all three cases)
- [ ] Fast exponentiation and matrix exponentiation
- [ ] Closest pair, Karatsuba, Strassen, median of medians, skyline, majority vote
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 12 — Dynamic programming.
