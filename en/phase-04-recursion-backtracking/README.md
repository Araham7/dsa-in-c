# Phase 4 — Recursion & Backtracking

> **Goal of this phase:** think recursively with confidence, and use **backtracking** to search through
> all possibilities (subsets, permutations, combinations, puzzles) while pruning dead ends early.
> Recursion is the foundation for trees (Phase 9), graphs/DFS (Phase 10), divide and conquer
> (Phases 5 and 11) and dynamic programming (Phase 12).
>
> **Estimated time:** 1.5–2 weeks
>
> **Prerequisites:** Phase 0 (stack frames, pointers), Phase 1 (recurrences, recursion trees), Phase 2 (bitmasks).

---

## How to use this folder

```
phase-04-recursion-backtracking/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 example programs (each self-checks with assert)
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions, verified against brute force or known counts
└── Makefile             <- make / make test / make clean
```

---

## Table of Contents

**Part A — Recursion**
1. [What is recursion?](#1-what-is-recursion)
2. [The call stack: what really happens](#2-the-call-stack)
3. [How to think recursively (the leap of faith)](#3-how-to-think-recursively)
4. [Work before vs after the call](#4-work-before-vs-after-the-call)
5. [Recursion on arrays and strings](#5-recursion-on-arrays-and-strings)
6. [Mathematical recursion](#6-mathematical-recursion)
7. [Types of recursion](#7-types-of-recursion)
8. [Tree recursion and memoization](#8-tree-recursion-and-memoization)
9. [Tower of Hanoi](#9-tower-of-hanoi)
10. [Recursion vs iteration](#10-recursion-vs-iteration)

**Part B — Backtracking**

11. [The pick / not-pick pattern: subsets](#11-pick--not-pick-subsets)
12. [What is backtracking?](#12-what-is-backtracking)
13. [The backtracking template](#13-the-backtracking-template)
14. [Permutations](#14-permutations)
15. [Combinations and combination sum](#15-combinations)
16. [Handling duplicates](#16-handling-duplicates)
17. [Constraint problems: N-Queens and Sudoku](#17-n-queens-and-sudoku)
18. [Grid backtracking: mazes and word search](#18-grid-backtracking)
19. [String backtracking: parentheses, partitions](#19-string-backtracking)
20. [Pruning: making backtracking fast](#20-pruning)
21. [Complexity of recursive algorithms](#21-complexity)
22. [Common mistakes](#22-common-mistakes)
23. [Phase 4 checklist](#23-phase-4-checklist)

---

# Part A — Recursion

## 1. What is recursion?

📄 Example: `examples/01_factorial_trace.c`

> **Recursion** = a function that solves a problem by calling **itself** on a **smaller** version of the same problem.

> 🏠 **Real-life example:** you're standing in a long queue at a railway ticket counter and want to know your
> position. You can't see the front. So you ask the person ahead: "what's your position?" They don't know either,
> so they ask the person ahead of them, and so on. The person at the very front says "1" (the **base case**).
> Each person then adds 1 to the answer they received and passes it back. You finally learn your position.
> Nobody needed to see the whole queue. Each person solved a slightly smaller problem.

Every recursive function has two parts:

| Part | Meaning | Factorial |
|------|---------|-----------|
| **Base case** | the smallest input, answered directly, with no further calls | `fact(1) = 1` |
| **Recursive case** | reduce to a smaller input and use its answer | `fact(n) = n × fact(n−1)` |

```mermaid
flowchart TD
    A["f(input)"] --> B{"is the input small enough<br/>to answer directly?"}
    B -- "Yes (base case)" --> C["return the answer"]
    B -- "No" --> D["make the input SMALLER"]
    D --> E["call f(smaller input)<br/>trust it to return the right answer"]
    E --> F["combine that answer<br/>with your own piece"]
    F --> G["return the result"]
```

**Without a base case** (or with an input that never shrinks), the function calls itself forever until the
stack runs out: a **stack overflow** (segmentation fault).

---

## 2. The call stack

📄 Example: `examples/01_factorial_trace.c` (prints the calls with indentation)

Each call gets its own **stack frame** holding its own copy of the parameters and local variables (Phase 0, section 2).
Calls go **down** until the base case, and then the answers come back **up**:

```mermaid
sequenceDiagram
    participant M as main
    participant F4 as fact(4)
    participant F3 as fact(3)
    participant F2 as fact(2)
    participant F1 as fact(1)
    M->>F4: call
    F4->>F3: needs fact(3)
    F3->>F2: needs fact(2)
    F2->>F1: needs fact(1)
    F1-->>F2: base case: 1
    F2-->>F3: 2 × 1 = 2
    F3-->>F4: 3 × 2 = 6
    F4-->>M: 4 × 6 = 24
```

Output of the example:

```
call fact(4)
    call fact(3)
        call fact(2)
            call fact(1)
            base case -> return 1
        return 2 * 1 = 2
    return 3 * 2 = 6
return 4 * 6 = 24
```

While `fact(1)` runs, **four frames** are on the stack. The maximum depth is the **space complexity** of the
recursion: O(n) here.

---

## 3. How to think recursively

The most common beginner mistake is trying to trace every call in your head. Don't. Use the
**leap of faith**:

> **Assume the function already works correctly for smaller inputs.** Only ask: "If someone hands me the
> answer for the smaller problem, how do I build the answer for mine?"

> 🏠 **Real-life example:** a manager asked for the total sales of 100 shops doesn't visit all 100. She
> counts shop 1 herself and asks an assistant for "the total of the other 99". She trusts the assistant
> (who does the same thing with their own assistant). She only has to add two numbers.

**The 3-question recipe:**

```mermaid
flowchart TD
    Q1["1. What is the SMALLEST input<br/>I can answer directly?"] --> Q2["2. How do I make the input SMALLER?<br/>(n−1, n/2, array+1, lo+1..hi−1)"]
    Q2 --> Q3["3. How do I COMBINE the smaller answer<br/>with the current element?"]
    Q3 --> W["write: if base return answer<br/>else return combine(piece, f(smaller))"]
```

**Example: sum of an array**
1. Smallest: an empty array has sum 0.
2. Smaller: the array without its first element, `a + 1` with `n − 1` elements.
3. Combine: `a[0] + sum(rest)`.

```c
long long sum(const int *a, int n) {
    if (n == 0) return 0;
    return a[0] + sum(a + 1, n - 1);
}
```

---

## 4. Work before vs after the call

📄 Example: `examples/02_head_vs_tail.c`

Where you put the work relative to the recursive call changes the **order** of the output:

```c
void print_down(int n) { if (n == 0) return; printf("%d ", n); print_down(n - 1); }  // 5 4 3 2 1
void print_up(int n)   { if (n == 0) return; print_up(n - 1); printf("%d ", n); }    // 1 2 3 4 5
```

```mermaid
flowchart LR
    subgraph BEFORE["work BEFORE the call"]
        direction TB
        a1["print 3"] --> a2["call(2)"] --> a3["print 2"] --> a4["call(1)"] --> a5["print 1"]
    end
    subgraph AFTER["work AFTER the call"]
        direction TB
        b1["call(2)"] --> b2["call(1)"] --> b3["print 1<br/>(returning)"] --> b4["print 2"] --> b5["print 3"]
    end
```

> 🏠 **Real-life example:** walking down a staircase and saying each step number on the way down gives
> "5, 4, 3, 2, 1". If you stay silent on the way down and say each number on the way **back up**, you get
> "1, 2, 3, 4, 5". Work done "on the way back" is how recursion **reverses** things: printing a string
> backwards, or a linked list from the end (Phase 6).

---

## 5. Recursion on arrays and strings

📄 Example: `examples/03_arrays_strings_recursive.c`

Two ways to shrink an array:

| View | Shrink by | Examples |
|------|-----------|----------|
| **first + rest** | `a + 1, n − 1` | sum, max, count, is_sorted, linear search |
| **range lo..hi** | `lo + 1, hi − 1` or halving | reverse, palindrome, binary search |

```c
int is_palindrome(const char *s, int lo, int hi) {
    if (lo >= hi) return 1;                   // 0 or 1 characters
    if (s[lo] != s[hi]) return 0;             // mismatch: stop early
    return is_palindrome(s, lo + 1, hi - 1);  // check the inside
}
```

---

## 6. Mathematical recursion

📄 Examples: `examples/04_math_recursive.c`, `examples/05_binary_search_recursive.c`

| Function | Recurrence | Time |
|----------|------------|------|
| factorial | n · f(n−1) | O(n) |
| power (fast) | half = p(x, n/2); half² (· x if n is odd) | O(log n) |
| gcd | gcd(b, a mod b) | O(log n) |
| sum of digits | n % 10 + f(n / 10) | O(digits) |
| binary representation | f(n / 2), then print n % 2 | O(log n) |
| binary search | search one half | O(log n) |

> ⚠️ In fast power, compute `power(x, n/2)` **once** and store it. Calling it twice gives
> T(n) = 2T(n/2) + 1 = O(n) (Phase 1, problem 36).

---

## 7. Types of recursion

📄 Example: `examples/08_mutual_recursion.c`

| Type | Shape | Example |
|------|-------|---------|
| **Linear** | one recursive call | factorial, sum |
| **Tail** | the recursive call is the **last** thing done | gcd, print_down |
| **Head** | the recursive call comes first, work after | print_up |
| **Tree / multiple** | two or more calls | Fibonacci, Hanoi, subsets |
| **Indirect / mutual** | A calls B, B calls A | is_even/is_odd, expression parser |
| **Nested** | the argument is itself a recursive call | Ackermann: A(m−1, A(m, n−1)) |

**Mutual recursion** shows up naturally in parsing. In the example's calculator, `expr` calls `term`,
`term` calls `factor`, and `factor` calls `expr` again for a bracketed sub-expression:

```mermaid
flowchart LR
    E["expr<br/>handles + and −"] --> T["term<br/>handles * and /"]
    T --> F["factor<br/>a number or ( expr )"]
    F -- "sees '('" --> E
```

In C, declare a prototype (`int is_odd(int n);`) before the first function, so the compiler knows the other one exists.

---

## 8. Tree recursion and memoization

📄 Example: `examples/06_climbing_stairs_memo.c`

**Climbing stairs:** you can take 1 or 2 steps at a time. How many ways are there to climb n stairs?
The last step was either 1 or 2, so ways(n) = ways(n−1) + ways(n−2).

```mermaid
flowchart TD
    A["ways(5)"] --> B["ways(4)"]
    A --> C["ways(3)"]
    B --> D["ways(3)"]
    B --> E["ways(2)"]
    C --> F["ways(2)"]
    C --> G["ways(1)"]
    D --> H["ways(2)"]
    D --> I["ways(1)"]
    style C fill:#ffd6d6
    style D fill:#ffd6d6
    style E fill:#fff3c4
    style F fill:#fff3c4
    style H fill:#fff3c4
```

The same subproblems (highlighted) are solved again and again, so the number of calls grows exponentially (≈ 1.618ⁿ).

**Memoization:** store each answer the first time you compute it, and return the stored answer afterwards.

```c
long long memo[100];               // filled with -1 at the start
long long ways(int n) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];            // already solved
    return memo[n] = ways(n - 1) + ways(n - 2);   // solve once, store
}
```

> 🏠 **Real-life example:** a student solving maths homework writes each answer in a notebook. When a later
> question needs an earlier result, they look it up instead of solving it again. That notebook is the memo table.

Measured by the example: for n = 35, plain recursion makes **29,860,703** calls and the memoized version makes **69**.
This idea grows into **Dynamic Programming** in Phase 12.

---

## 9. Tower of Hanoi

📄 Example: `examples/07_tower_of_hanoi.c`

Move n disks from rod A to rod C. You may move only one disk at a time, and never place a bigger disk on a smaller one.

```mermaid
flowchart TD
    S["hanoi(n, A to C, using B)"] --> B{"n == 0 ?"}
    B -- Yes --> R["nothing to do"]
    B -- No --> S1["1. hanoi(n−1, A to B, using C)<br/>move the small tower out of the way"]
    S1 --> S2["2. move disk n from A to C<br/>the biggest disk reaches its final place"]
    S2 --> S3["3. hanoi(n−1, B to C, using A)<br/>put the small tower on top of it"]
```

You never need to plan individual moves. Trust that `hanoi(n−1, …)` can move a smaller tower, and the
whole solution follows. Moves: T(n) = 2T(n−1) + 1 = **2ⁿ − 1**.

The example simulates the rods as arrays and **asserts after every move** that no rule is broken, for every n from 1 to 16.

---

## 10. Recursion vs iteration

📄 Example: `examples/09_recursion_to_iteration.c`

| | Recursion | Iteration |
|---|---|---|
| Code clarity for trees, graphs, backtracking | ✅ natural | ❌ needs an explicit stack |
| Extra memory | O(depth) stack | usually O(1) |
| Risk | stack overflow if depth ≈ 10⁵ or more | none |
| Speed | small function-call overhead | slightly faster |

- **Tail recursion** converts directly to a loop (gcd → `while (b) {...}`). Compilers often do this automatically at `-O2`.
- **Any** recursion can be converted by pushing "the work still to do" onto your **own stack** (an array).
  The example does this for a divide-and-conquer sum. Phase 10 does it for DFS.

**Rule of thumb:** use recursion when the problem is naturally recursive (trees, backtracking, divide and conquer)
and the depth is modest (up to a few thousand). Use loops for simple linear processes over large n.

---

# Part B — Backtracking

## 11. Pick / not-pick (subsets)

📄 Example: `examples/10_subsets_pick_not_pick.c`

To generate **all subsets** of n items, make one yes/no decision per item:

```mermaid
flowchart TD
    R["start: {}<br/>decide item 1"] -- pick 1 --> A["{1}<br/>decide item 2"]
    R -- skip 1 --> B["{}<br/>decide item 2"]
    A -- pick 2 --> C["{1,2}"]
    A -- skip 2 --> D["{1}"]
    B -- pick 2 --> E["{2}"]
    B -- skip 2 --> F["{}"]
    C -- pick 3 --> G["{1,2,3}"]
    C -- skip 3 --> H["{1,2}"]
    D -- pick 3 --> I["{1,3}"]
    D -- skip 3 --> J["{1}"]
    E -- pick 3 --> K["{2,3}"]
    E -- skip 3 --> L["{2}"]
    F -- pick 3 --> M["{3}"]
    F -- skip 3 --> N["{}"]
```

```c
void subsets(int i) {
    if (i == n) { print(chosen); return; }   // all n decisions made
    chosen[k++] = a[i];  subsets(i + 1);     // PICK a[i]
    k--;                 subsets(i + 1);     // NOT PICK (undo the pick first)
}
```

**2ⁿ leaves**, so the time is O(2ⁿ · n). This is the recursive version of the bitmask loop in Phase 2.
The same tree answers "how many subsets sum to k?", "does any subset sum to k?", and many more questions.

---

## 12. What is backtracking?

> **Backtracking** = build a solution **step by step**. When a partial solution can no longer lead to a
> valid answer, **undo the last step** and try the next option.

> 🏠 **Real-life example:** exploring a maze. At every junction you pick a path. If you hit a dead end, you
> walk **back** to the last junction and try a different path there. You never explore a path that is already
> blocked. That's backtracking, and leaving chalk marks on visited corridors is the `visited` array.

The set of all partial solutions forms a **state-space tree**. Backtracking is a depth-first walk of this tree
that **cuts off (prunes)** branches that can't succeed:

```mermaid
flowchart TD
    R["empty solution"] --> A["choice 1"]
    R --> B["choice 2"]
    R --> C["choice 3"]
    A --> A1["valid so far"]
    A --> A2["breaks a rule<br/>PRUNED"]
    A1 --> S1["complete solution ✔"]
    B --> B1["breaks a rule<br/>PRUNED"]
    C --> C1["valid so far"]
    C1 --> C2["dead end<br/>back up"]
    style A2 fill:#ffd6d6
    style B1 fill:#ffd6d6
    style C2 fill:#ffd6d6
    style S1 fill:#d6f5d6
```

---

## 13. The backtracking template

Almost every backtracking solution has this shape:

```c
void backtrack(state) {
    if (state is a complete solution) {
        record it;
        return;
    }
    for (each choice available in this state) {
        if (choice breaks a rule) continue;   // PRUNE
        make the choice;                      // CHOOSE
        backtrack(new state);                 // EXPLORE
        undo the choice;                      // UN-CHOOSE (backtrack)
    }
}
```

```mermaid
flowchart TD
    A["backtrack(state)"] --> B{"complete solution?"}
    B -- Yes --> C["record it, return"]
    B -- No --> D["for each possible choice"]
    D --> E{"does it break a rule?"}
    E -- Yes --> D
    E -- No --> F["CHOOSE: apply it to the state"]
    F --> G["EXPLORE: backtrack(new state)"]
    G --> H["UN-CHOOSE: restore the state exactly"]
    H --> D
    D -- "no choices left" --> I["return to the caller"]
```

**Three questions to design any backtracking solution:**
1. What is a **choice** at each step? (which item, which column, which digit, which direction)
2. What makes a choice **invalid**? (that's your pruning)
3. When is the solution **complete**?

---

## 14. Permutations

📄 Example: `examples/11_permutations.c`

All n! orderings. There are two standard methods:

| Method | Idea | Undo step |
|--------|------|-----------|
| `used[]` array | fill position `pos` with any item not used yet | `used[i] = 0` |
| swapping | swap `a[pos]` with each `a[i]` (i ≥ pos), then recurse on `pos + 1` | swap back |

```mermaid
flowchart TD
    R["_ _ _"] --> A["1 _ _"]
    R --> B["2 _ _"]
    R --> C["3 _ _"]
    A --> A1["1 2 _"] --> A11["1 2 3"]
    A --> A2["1 3 _"] --> A21["1 3 2"]
    B --> B1["2 1 _"] --> B11["2 1 3"]
    B --> B2["2 3 _"] --> B21["2 3 1"]
    C --> C1["3 1 _"] --> C11["3 1 2"]
    C --> C2["3 2 _"] --> C21["3 2 1"]
```

> 🏠 **Real-life example:** seating 3 guests in 3 chairs. Chair 1 has 3 choices, then chair 2 has 2 of the
> remaining guests, and chair 3 gets whoever is left: 3 × 2 × 1 = 6 arrangements.

Time: O(n · n!). Use this only for n ≤ about 10.

---

## 15. Combinations

📄 Examples: `examples/12_combinations.c`, `examples/13_combination_sum.c`

To choose k of n where **order doesn't matter**, avoid generating both {1,2} and {2,1} by
**always picking in increasing order**: after picking x, the next pick starts from x + 1.

| Problem | Next start index | Why |
|---------|------------------|-----|
| combinations (each item once) | `i + 1` | items can't repeat |
| combination sum (unlimited reuse) | `i` | the same item may be chosen again |
| subsets with duplicates / comb. sum II | `i + 1`, and skip equal neighbours | see section 16 |

**Pruning in combination sum:** sort the candidates first. When `c[i] > remaining`, every later
candidate is also too big, so `break` instead of `continue`.

---

## 16. Handling duplicates

If the input has duplicates (e.g. `[1, 2, 2]`), the plain algorithms produce repeated answers ({1,2} twice).
The fix:

1. **Sort** the input so equal values are adjacent.
2. In the loop of choices at one level, **skip a value equal to the previous one at the same level**:

```c
for (int i = start; i < n; i++) {
    if (i > start && a[i] == a[i - 1]) continue;   // same value already tried at this level
    ...
}
```

```mermaid
flowchart TD
    R["level: choose the next element<br/>from 1, 2, 2'"] --> A["1"]
    R --> B["2"]
    R --> C["2' (same value as 2 at the same level)<br/>SKIPPED"]
    B --> B1["2, 2'<br/>(allowed: deeper level)"]
    style C fill:#ffd6d6
```

The rule skips duplicates **across siblings** (the same level), not along a path. So [2, 2] is still generated once.
For permutations with duplicates: skip `a[i]` if it equals `a[i−1]` and `a[i−1]` is **not** currently used.

---

## 17. N-Queens and Sudoku

📄 Examples: `examples/14_n_queens.c`, `examples/15_sudoku_solver.c`

### N-Queens

Place N queens on an N × N board so that no two attack each other.
Place **one queen per row**, trying each column. A position is safe if its column and both diagonals are free:

| Line | Constant along it | Array |
|------|------------------|-------|
| column | c | `col[c]` |
| "/" diagonal | r + c | `diag1[r + c]` |
| "\\" diagonal | r − c (shift by N−1 so it's ≥ 0) | `diag2[r − c + N − 1]` |

These three arrays make each safety check **O(1)**. Number of solutions: N=4 → 2, N=8 → 92, N=10 → 724 (verified by the example).

```
 . Q . .        4-Queens, one of the 2 solutions
 . . . Q
 Q . . .
 . . Q .
```

### Sudoku

Find an empty cell, try every digit allowed by its row, column and box, recurse, and erase on failure.

```mermaid
flowchart TD
    A["solve()"] --> B{"any empty cell?"}
    B -- No --> C["solved: return true"]
    B -- Yes --> D["pick the empty cell with<br/>the FEWEST allowed digits"]
    D --> E["for each allowed digit d"]
    E --> F["place d"]
    F --> G{"solve() succeeds?"}
    G -- Yes --> C
    G -- No --> H["erase d"] --> E
    E -- "no digits left" --> I["return false<br/>(the caller tries its next digit)"]
```

Two speed-ups used in the example:
- **bitmasks** `row_used[r]`, `col_used[c]`, `box_used[b]` make "is d allowed?" one bit test (Phase 2).
- **most-constrained cell first** (the MRV heuristic): a cell with only 1 option is forced. Filling the forced cells first
  shrinks the tree from millions of nodes to a few hundred.

---

## 18. Grid backtracking

📄 Examples: `examples/16_rat_in_maze.c`, `examples/18_flood_fill.c`

On a grid, the choices are the **4 directions**. Use direction arrays (Phase 3) and a `visited` array:

```c
visited[r][c] = 1;                          // choose
for (d = 0; d < 4; d++) { ... explore(nr, nc); }
visited[r][c] = 0;                          // un-choose: other paths may use this cell
```

| Task | Unmark after exploring? |
|------|-------------------------|
| list **all paths** (rat in a maze, word search) | **Yes**, because a cell can be part of a different path |
| **flood fill** / count islands / reachability | **No**, because each cell needs to be visited only once overall |

The second kind is plain DFS (Phase 10), and it runs in O(R·C). The first kind can be exponential.

> 🏠 **Real-life example for flood fill:** the paint-bucket tool in MS Paint. Clicking a region recolours
> every connected pixel of the same colour. Each pixel recolours its neighbours, which recolour theirs, until
> a border stops the spread.

---

## 19. String backtracking

📄 Example: `examples/17_generate_parentheses.c`

| Problem | Choice at each step | Validity check |
|---------|--------------------|----------------|
| generate parentheses | add `(` or `)` | open < n; close < open |
| phone letter combinations | one letter for the current digit | none |
| palindrome partitioning | where the next piece ends | the piece must be a palindrome |
| restore IP addresses | 1, 2 or 3 digits for the next part | value ≤ 255, no leading zero |
| word break (all sentences) | which dictionary word comes next | the word must match here |

**Generate parentheses (n = 2):**

```mermaid
flowchart TD
    R["(empty)<br/>open=0 close=0"] --> A["(<br/>1,0"]
    A --> B["((<br/>2,0"]
    A --> C["()<br/>1,1"]
    B --> D["(()<br/>2,1"] --> E["(())  ✔"]
    C --> F["()(<br/>2,1"] --> G["()()  ✔"]
```

Branches like `)` at the start are never created, because the constraints prune them before they exist.
The number of results is the **Catalan number**: 1, 1, 2, 5, 14, 42, 132, …

---

## 20. Pruning

Backtracking can be exponential, and **pruning** is what makes it practical. Ways to prune:

| Technique | Example |
|-----------|---------|
| Check constraints **before** recursing, not at the leaf | N-Queens: test the column/diagonals before placing |
| **Sort** and `break` when a choice exceeds the limit | combination sum |
| Count what's left: stop if the remaining items can't fill the remaining slots | combinations: `x ≤ n − (k − size) + 1` |
| Bounds: stop if even the best case can't beat the current best | partition into equal subsets: stop when a bucket overflows |
| Most-constrained choice first | Sudoku MRV, graph colouring |
| Symmetry | N-Queens: solve the first row's left half only, then double the count |

> 🏠 **Real-life example:** looking for a 4-digit lock code where you know the digits add up to 10. As soon as
> the first two digits add to 12, there's no point trying the last two. You've pruned 100 combinations in one step.

---

## 21. Complexity

| Algorithm | Time | Extra space (stack) |
|-----------|------|---------------------|
| linear recursion (factorial, sum) | O(n) | O(n) |
| halving recursion (binary search, power) | O(log n) | O(log n) |
| Tower of Hanoi | O(2ⁿ) | O(n) |
| naive Fibonacci / stairs | O(φⁿ) ≈ O(1.618ⁿ) | O(n) |
| memoized Fibonacci / stairs | O(n) | O(n) |
| all subsets | O(2ⁿ · n) | O(n) |
| all permutations | O(n! · n) | O(n) |
| combinations C(n, k) | O(C(n,k) · k) | O(k) |
| N-Queens | ≤ O(n!) (much less with pruning) | O(n) |
| Sudoku | exponential worst case, tiny in practice with pruning | O(81) |
| flood fill | O(R · C) | O(R · C) worst case depth |

**How to estimate a backtracking algorithm:** (number of leaves or solutions) × (work per leaf), where the number of
leaves is roughly (choices per step)^(depth).

---

## 22. Common mistakes

| Mistake | Symptom | Fix |
|---------|---------|-----|
| missing or wrong base case | stack overflow / segfault | handle the smallest input first |
| input doesn't shrink | infinite recursion | every call must move toward the base case |
| forgetting to **undo** a choice | wrong or missing answers | every "choose" has a matching "un-choose" |
| undoing in the wrong order | corrupted state | undo exactly the reverse of what you did |
| saving a **pointer** to the shared buffer as an answer | all saved answers look identical | **copy** the current solution when you record it |
| recursing twice on the same subproblem | exponential time | memoize, or compute once and store |
| deep recursion on big inputs (n = 10⁶) | crash | use an iterative version or an explicit stack |
| global counters not reset between tests | wrong totals | reset state before each call |
| duplicates in the output | repeated answers | sort + skip equal siblings (section 16) |

**Debugging tip:** add a `depth` parameter and print `"%*s"` indentation (as in example 01) to see the tree of calls.

---

## 23. Phase 4 checklist

- [ ] Identify the base case and recursive case of any recursive function
- [ ] Draw the call stack for `fact(4)` and say what each frame holds
- [ ] Use the leap of faith: write sum/max/reverse/palindrome recursively without tracing
- [ ] Predict the output order when the work comes before vs after the call
- [ ] Write fast power, gcd and binary search recursively
- [ ] Explain mutual recursion and write the expression evaluator
- [ ] Draw the recursion tree for fib(5) and add memoization
- [ ] Solve Tower of Hanoi and prove 2ⁿ − 1 moves
- [ ] Convert a recursion into a loop with an explicit stack
- [ ] Generate subsets (pick/not-pick), permutations (two ways) and combinations
- [ ] Write the backtracking template from memory: choose → explore → un-choose
- [ ] Remove duplicate answers with sort + skip-equal-siblings
- [ ] Solve N-Queens with O(1) safety checks, and Sudoku with bitmasks
- [ ] Do grid backtracking and know when to unmark visited cells
- [ ] Apply at least three pruning techniques
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 5 — Searching & Sorting.
