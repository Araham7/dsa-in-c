# Phase 1 — Complexity Analysis
<!-- visual-update-v1 -->

> **Goal of this phase:** learn to look at any piece of code and say how its running time and
> memory grow as the input grows, *before* you run it. This is the language of the rest of the
> course. Every data structure and algorithm from Phase 2 onwards is described with it
> ("insert is O(log n)", "this DP is O(n²) time, O(n) space").
>
> **Estimated time:** 1 week
>
> **Prerequisite:** Phase 0. You also need basic school algebra: powers, logarithms, and the sum
> 1 + 2 + … + n. All of it is revised below.

---

## How to use this folder

```
phase-01-complexity/
├── README.md            <- theory (this file)
├── examples/            <- 14 programs that MEASURE complexity (counting steps & timing)
├── problems/
│   └── PROBLEMS.md      <- 37 problems with hints
├── solutions/
│   ├── SOLUTIONS.md     <- full worked answers for all 37 problems
│   └── pXX_*.c          <- C programs that VERIFY the answers by counting
└── Makefile             <- make / make test / make clean
```

Most of this phase is analysis on paper. The C programs exist so you can **check your pen-and-paper
answer by experiment**: count the iterations and compare with your formula. Do that habitually.

---

## Table of Contents

1. [Why analyse algorithms?](#1-why-analyse-algorithms)
2. [Maths you need (revision)](#2-maths-you-need)
3. [Counting operations](#3-counting-operations)
4. [Order of growth](#4-order-of-growth)
5. [Asymptotic notation: O, Ω, Θ, o, ω](#5-asymptotic-notation)
6. [Simplification rules](#6-simplification-rules)
7. [Analysing loops: the 12 patterns](#7-analysing-loops)
8. [Best, average and worst case](#8-best-average-and-worst-case)
9. [Space complexity](#9-space-complexity)
10. [Analysing recursion: recurrence relations](#10-analysing-recursion)
11. [Solving recurrences: substitution, iteration, recursion tree](#11-solving-recurrences)
12. [The Master Theorem](#12-the-master-theorem)
13. [Amortised analysis](#13-amortised-analysis)
14. [Measuring real time in C](#14-measuring-real-time)
15. [From constraints to complexity](#15-from-constraints-to-complexity)
16. [Common mistakes and hidden costs](#16-common-mistakes-and-hidden-costs)
17. [Complexity cheat sheet](#17-complexity-cheat-sheet)
18. [Phase 1 checklist](#18-phase-1-checklist)

---

## 1. Why analyse algorithms?

📄 Example: `examples/07_max_subarray_three_ways.c`

> 🏠 **Real-life example:** you need to travel from Durgapur to Kolkata (about 170 km). Buying faster shoes
> (a faster computer) makes walking maybe 20% quicker. Taking the train (a better algorithm) is 20× quicker.
> Complexity analysis is about choosing between walking and the train, not about buying better shoes.

The *maximum subarray sum* problem asks for the largest sum of a contiguous part of an array.
It can be solved three ways:

| Algorithm | Complexity | Time for n = 1500 (measured) |
|-----------|------------|------------------------------|
| Try all (i, j), sum each from scratch | O(n³) | ~1.3 s |
| Try all (i, j), extend the sum | O(n²) | ~0.002 s |
| Kadane's algorithm | O(n) | ~0.000005 s |

All three give the same answer. The O(n) version is about **250,000× faster** than the O(n³) one,
and the gap keeps growing as n grows. A faster computer gives you maybe 2–10×. A better algorithm
can give you millions.

### Why not just measure seconds?

Running time depends on the CPU, the compiler, optimisation flags, other programs, and the cache.
We want a measure that depends **only on the algorithm and the input size**. So we:

1. pick an **input size n** (number of elements, number of characters, number of vertices …),
2. count the **basic operations** (comparisons, additions, assignments, array accesses) as a function of n,
3. keep only **how fast that function grows** (its *order of growth*).

### The RAM model

We assume an idealised machine where every basic operation (`+`, `-`, `*`, `/`, `%`, comparison,
assignment, array index, function call, `return`) takes **one unit of time**, and memory access is
equally fast everywhere. Real machines are not exactly like this, but the model predicts growth
very well.

---

## 2. Maths you need

> 🏠 **Real-life example for log₂ n:** a knockout tournament with 1024 teams. Each round halves the number of
> teams: 1024 → 512 → … → 1. The number of rounds is log₂ 1024 = **10**. With a million teams it's only
> about 20 rounds. Whenever something is **halved again and again**, a logarithm appears.

### Powers

| Rule | Example |
|------|---------|
| aᵐ · aⁿ = aᵐ⁺ⁿ | 2³ · 2⁴ = 2⁷ |
| (aᵐ)ⁿ = aᵐⁿ | (2³)² = 2⁶ |
| a⁰ = 1 | |

Memorise: 2¹⁰ = 1024 ≈ 10³, so 2²⁰ ≈ 10⁶ and 2³⁰ ≈ 10⁹.

### Logarithms

**log₂ n = "how many times can I halve n until I reach 1?"** (equivalently, how many times I must double 1 to reach n).

| n | 2 | 8 | 1024 | 10⁶ | 10⁹ |
|---|---|---|---|---|---|
| log₂ n | 1 | 3 | 10 | ≈ 20 | ≈ 30 |

| Rule | |
|------|---|
| log(ab) = log a + log b | |
| log(a/b) = log a − log b | |
| log(aᵏ) = k · log a | so log(n²) = 2 log n |
| logₐ n = log_b n / log_b a | **change of base** |
| a^(log_a n) = n | |

**The change-of-base rule is why the base doesn't matter in Big-O**: log₂ n and log₁₀ n differ
only by the constant factor log₂ 10 ≈ 3.32. We just write O(log n).

`log² n` means (log n)². `log log n` means log(log n), which grows extremely slowly (for n = 2³² it is 5).

### Sums (series)

| Sum | Closed form | Order |
|-----|-------------|-------|
| 1 + 1 + … + 1 (n times) | n | Θ(n) |
| 1 + 2 + 3 + … + n | n(n+1)/2 | Θ(n²) |
| 1² + 2² + … + n² | n(n+1)(2n+1)/6 | Θ(n³) |
| 1 + 2 + 4 + … + 2ᵏ | 2ᵏ⁺¹ − 1 | Θ(2ᵏ) — **dominated by the last term** |
| n + n/2 + n/4 + … + 1 | < 2n | Θ(n) — **dominated by the first term** |
| 1 + 1/2 + 1/3 + … + 1/n (harmonic, Hₙ) | ≈ ln n + 0.577 | Θ(log n) |
| log 1 + log 2 + … + log n = log(n!) | ≈ n log n − n | Θ(n log n) |

**Geometric-series intuition:** when terms keep multiplying by a constant, the sum is
dominated by its biggest term. Growing (×2) → last term. Shrinking (÷2) → first term.

---

## 3. Counting operations

📄 Example: `examples/01_counting_operations.c`

> 🏠 **Real-life example:** a teacher checks n answer sheets.
> - Reading every sheet once takes n units of work → **O(n)**.
> - Comparing **every sheet with every other sheet** to catch copying takes about n²/2 comparisons → **O(n²)**.
>   With 40 students that's 780 comparisons. With 400 students it's 79,800. Ten times more students means
>   100 times more work.

Let's count exactly, once, so you see where Big-O comes from.

```c
int sum(const int *a, int n) {
    int s = 0;                    // 1
    for (int i = 0; i < n; i++)   // init 1, compare n+1, increment n
        s += a[i];                // n
    return s;                     // 1
}
```

Total = 1 + 1 + (n+1) + n + n + 1 = **3n + 4**.

For n = 1,000,000 that's 3,000,004. The `+4` is irrelevant, and the `3` depends on what we called
"one operation". What matters is that **doubling n doubles the work**. That is linear growth: **O(n)**.

```c
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (a[i] + a[j] == target) c++;
```

The inner body runs (n−1) + (n−2) + … + 1 + 0 = **n(n−1)/2 = 0.5n² − 0.5n** times.
Doubling n multiplies the work by about 4. That is quadratic growth: **O(n²)**.

> In practice we never count every operation. We find the **innermost, most-executed statement**
> and count how many times it runs. That count *is* the complexity.

---

## 4. Order of growth

📄 Example: `examples/02_growth_table.c`

> 🏠 **Real-life example:** finding a name in a printed telephone directory of 10 lakh names.
> - **O(n):** read from page 1 until you find it. That's up to 10 lakh names.
> - **O(log n):** open the middle and decide whether the name is in the left or the right half, then repeat.
>   About 20 looks.
> - **O(1):** someone already told you "page 734, line 12".

From fastest (best) to slowest (worst):

| Order | Name | Example | n = 10⁶ at 10⁹ ops/s |
|-------|------|---------|----------------------|
| O(1) | constant | array index, push on a stack | instant |
| O(log log n) | double log | interpolation search (average) | instant |
| O(log n) | logarithmic | binary search, balanced BST operations | instant |
| O(√n) | square root | primality by trial division | instant |
| O(n) | linear | linear search, one pass over an array | 1 ms |
| O(n log n) | linearithmic | merge sort, heap sort | 20 ms |
| O(n²) | quadratic | bubble sort, all pairs | ~17 minutes |
| O(n³) | cubic | naive matrix multiplication, Floyd-Warshall | ~31 years |
| O(2ⁿ) | exponential | all subsets, naive Fibonacci | impossible beyond n ≈ 40–50 |
| O(n!) | factorial | all permutations | impossible beyond n ≈ 12 |

```
How the work grows when n goes from 10 to 1000 (100x bigger input):

  O(1)        1          ->  1               (no change)
  O(log n)    3.3        ->  10              (x3)
  O(n)        10         ->  1,000           (x100)
  O(n log n)  33         ->  10,000          (x300)
  O(n²)       100        ->  1,000,000       (x10,000)
  O(2ⁿ)       1,024      ->  1e301           (impossible)
```

For small n, constants can make a "worse" algorithm faster (100n vs n² for n < 100). This is why
real libraries switch to insertion sort for tiny sub-arrays. **For large n, growth always wins.**

---

## 5. Asymptotic notation

> 🏠 **Real-life example:** your daily travel time to the office.
> - **Big-O** (upper bound): "it never takes **more than** 60 minutes". A promise about the worst.
> - **Big-Ω** (lower bound): "it never takes **less than** 20 minutes, even with empty roads".
> - **Big-Θ** (tight bound): "it always takes **about** 40 minutes, give or take a constant factor".
>
> All three describe *growth*, so constant factors (a 20% faster bus) are ignored.

```mermaid
flowchart LR
    F["your function f(n)"] --> Q{"compare with g(n)<br/>for large n"}
    Q -- "f stays BELOW c·g(n)" --> O["f = O(g)<br/>upper bound"]
    Q -- "f stays ABOVE c·g(n)" --> W["f = Ω(g)<br/>lower bound"]
    Q -- "f is BETWEEN c1·g(n) and c2·g(n)" --> T["f = Θ(g)<br/>tight bound"]
```

"Asymptotic" means "what happens as n becomes very large". We use five notations.

### Big-O: upper bound ("grows at most as fast as")

> **f(n) = O(g(n))** if there exist constants **c > 0** and **n₀ ≥ 1** such that
> **f(n) ≤ c · g(n) for all n ≥ n₀**.

In words: past some point n₀, f never exceeds a constant multiple of g.

```
      ▲             c·g(n)
      │           ／
      │         ／   f(n)
      │       ／  ___----
      │     ／__--
      │  _-／
      │-‾ ／
      │ ／
      └──┼──────────────────► n
         n₀   (after n₀, f stays below c·g)
```

**Example proof:** f(n) = 3n² + 5n + 2. Show f(n) = O(n²).
For n ≥ 1: 5n ≤ 5n² and 2 ≤ 2n². So 3n² + 5n + 2 ≤ 3n² + 5n² + 2n² = **10n²**.
Choose **c = 10, n₀ = 1**. ∎

**Disproof example:** n³ = O(n²)? We would need n³ ≤ c·n², i.e. n ≤ c for all large n.
That is false for any constant c (take n = c + 1). So **n³ ≠ O(n²)**.

Big-O is an *upper bound*, so these are all true: n = O(n), n = O(n²), n = O(2ⁿ).
By convention we always state the **tightest** bound, which is the useful one.

### Big-Ω (Omega): lower bound ("grows at least as fast as")

> **f(n) = Ω(g(n))** if there exist c > 0 and n₀ such that **f(n) ≥ c · g(n) for all n ≥ n₀**.

Example: 3n² + 5n + 2 ≥ 3n² for all n ≥ 1, so it is Ω(n²) (c = 3).

A famous fact: **any comparison-based sorting algorithm needs Ω(n log n) comparisons** in the
worst case (Phase 5 explains why).

### Big-Θ (Theta): tight bound ("grows exactly as fast as")

> **f(n) = Θ(g(n))** if f(n) = O(g(n)) **and** f(n) = Ω(g(n)).
> In other words, c₁·g(n) ≤ f(n) ≤ c₂·g(n) for n ≥ n₀.

3n² + 5n + 2 = Θ(n²), because 3n² ≤ f(n) ≤ 10n² for n ≥ 1.

> **Note:** in everyday speech (and interviews), people say "O(n²)" when they really mean Θ(n²).
> This course does the same. In exams, use the precise one.

### Little-o and little-ω: strict bounds

- **f = o(g)**: f grows **strictly slower** than g, i.e. f(n)/g(n) → 0. Example: n = o(n²), but n² ≠ o(n²).
- **f = ω(g)**: f grows **strictly faster**, i.e. f(n)/g(n) → ∞. Example: n² = ω(n).

### Limit test (quick way to compare two functions)

Compute L = lim (n→∞) f(n)/g(n):

| L | Conclusion |
|---|------------|
| 0 | f = o(g), so f = O(g) but not Θ |
| constant, 0 < L < ∞ | f = Θ(g) |
| ∞ | f = ω(g), so f = Ω(g) but not Θ |

Example: f = n log n, g = n² → (n log n)/n² = (log n)/n → 0, so n log n = o(n²).

### Analogy

| Notation | Like comparing numbers |
|----------|------------------------|
| f = O(g) | f ≤ g |
| f = Ω(g) | f ≥ g |
| f = Θ(g) | f = g |
| f = o(g) | f < g |
| f = ω(g) | f > g |

---

## 6. Simplification rules

1. **Drop constant factors:** 5n² → n², n/2 → n, 100 → 1.
2. **Keep only the dominant term:** n³ + 1000n² + n log n → n³.
3. **Sequential code adds:** O(f) then O(g) costs O(f + g) = O(max(f, g)).
   A loop of n followed by a loop of n² is O(n²).
4. **Nested code multiplies:** an O(f) loop whose body costs O(g) is O(f · g).
5. **Log bases don't matter:** O(log₂ n) = O(log₁₀ n) = O(log n).
6. **Exponential bases DO matter:** 2ⁿ = O(3ⁿ), but **3ⁿ ≠ O(2ⁿ)**, because 3ⁿ/2ⁿ = 1.5ⁿ → ∞.
   Also 2²ⁿ = 4ⁿ ≠ O(2ⁿ), while 2ⁿ⁺¹ = 2·2ⁿ = O(2ⁿ).
7. **Polynomial powers matter:** n² ≠ O(n^1.99).
8. **Several input sizes stay separate:** looping over n rows and m columns is O(n·m), not O(n²).

Hierarchy to memorise (each is o() of the next):

```
1 < log log n < log n < log² n < √n < n < n log n < n² < n³ < 2ⁿ < 3ⁿ < n! < nⁿ
```

---

## 7. Analysing loops

📄 Example: `examples/03_loop_patterns.c` (counts every pattern and prints the formula)

**A step-by-step routine for any loop:**

```mermaid
flowchart TD
    A["Find the innermost statement"] --> B{"How does the<br/>loop variable change?"}
    B -- "i++ or i += c" --> C["about n/c iterations<br/>O(n)"]
    B -- "i *= c or i /= c" --> D["about log n iterations<br/>O(log n)"]
    B -- "i*i up to n" --> E["about √n iterations<br/>O(√n)"]
    B -- "i = i*i" --> F["about log log n<br/>O(log log n)"]
    C --> G{"Is this loop inside<br/>another loop?"}
    D --> G
    E --> G
    F --> G
    G -- No --> H["Loops one after another: ADD them,<br/>keep the biggest"]
    G -- Yes --> I{"Does the inner count<br/>depend on the outer variable?"}
    I -- No --> J["MULTIPLY the counts"]
    I -- Yes --> K["Write the SUM over the outer loop<br/>and simplify it<br/>(triangular, geometric, harmonic)"]
```

> 🏠 **Real-life example for pattern 9 (the O(n) trap):** you have n chores. On day 1 you do all n, on day 2
> half of them, on day 3 a quarter, and so on. The total is n + n/2 + n/4 + … < 2n, which is *not* n × (number of days).

The rule is: **find how many times the innermost statement runs.**

| # | Pattern | Count | Complexity |
|---|---------|-------|------------|
| 1 | `for (i=0; i<n; i++)` | n | O(n) |
| 2 | `for (i=0; i<n; i+=2)` | n/2 | O(n) |
| 3 | `for i<n` → `for j<n` | n² | O(n²) |
| 4 | `for i<n` → `for (j=i; j<n; j++)` | n(n+1)/2 | O(n²) |
| 5 | `for (i=1; i<n; i*=2)` | log₂ n | O(log n) |
| 6 | `for (i=n; i>1; i/=2)` | log₂ n | O(log n) |
| 7 | `for i<n` → `for (j=1; j<n; j*=2)` | n log n | O(n log n) |
| 8 | `for (i=1; i*i<=n; i++)` | √n | O(√n) |
| 9 | `for (i=n; i>=1; i/=2)` → `for (j=0; j<i; j++)` | n + n/2 + … < 2n | **O(n)** |
| 10 | `for (i=1; i<=n; i++)` → `for (j=0; j<n; j+=i)` | n/1 + n/2 + … + n/n | O(n log n) |
| 11 | `for i<n { }` then `for j<n { }` | 2n | O(n) |
| 12 | `for (i=2; i<n; i=i*i)` | log log n | O(log log n) |

### How to derive pattern 5 (`i *= 2`)

After k iterations, i = 2ᵏ. The loop stops when 2ᵏ ≥ n, i.e. k ≥ log₂ n. So it runs about log₂ n times.
**Any loop where the variable is multiplied or divided by a constant runs O(log n) times.**

### How to derive pattern 9 (the classic trap)

The outer loop runs log n times, so it's tempting to answer "log n × n = n log n". But the inner
loop runs *i* times, and i shrinks: n + n/2 + n/4 + … + 1 < 2n. A shrinking geometric series is
dominated by its first term, so the total is **O(n)**.

### How to derive pattern 10 (harmonic)

For each i, the inner loop runs n/i times: n(1 + 1/2 + 1/3 + … + 1/n) = n · Hₙ ≈ n ln n → **O(n log n)**.
This pattern appears in the Sieve of Eratosthenes (Phase 2), which is even better: O(n log log n).

### How to derive pattern 12 (`i = i * i`)

i takes the values 2, 2², 2⁴, 2⁸, …, 2^(2ᵏ). It stops when 2^(2ᵏ) ≥ n → 2ᵏ ≥ log n → k ≥ log log n.

### While loops

Ask: **what quantity changes each iteration, and by how much?**

```c
int l = 0, r = n - 1;
while (l < r) {
    if (cond) l++; else r--;
}
```

Each iteration shrinks the gap r − l by exactly 1, and it starts at n − 1. So there are at most n
iterations → O(n). This is the *two-pointer* technique (Phase 3).

### Dependent loops: write the sum

When the bounds depend on each other, write the count as a sum and simplify it:

```c
for (i = 0; i < n; i++)
    for (j = 0; j < i * i; j++)   // i² iterations
        work();
```

Σ i² (i from 0 to n−1) ≈ n³/3 → **O(n³)**.

### Loops with `break`

A `break` can only reduce the work, so the loop's full count is still a valid **upper bound**. For a
tight bound, analyse the worst-case input, i.e. the one where the break happens as late as possible.

---

## 8. Best, average and worst case

📄 Example: `examples/05_best_avg_worst.c`

> 🏠 **Real-life example:** looking for your keys in 10 pockets of a bag, one pocket at a time.
> - **Best case:** they're in the first pocket you check. 1 check.
> - **Worst case:** they're in the last pocket, or you left them at home. 10 checks.
> - **Average case:** if every pocket is equally likely, about 5.5 checks.
>
> When you promise someone "I'll find them within 10 checks", you're quoting the **worst case**. That's
> the number we usually report.

For the *same n*, different inputs can take different times. Linear search for `key` in n elements:

| Case | Input | Comparisons | Complexity |
|------|-------|-------------|------------|
| **Best** | key at index 0 | 1 | O(1) |
| **Worst** | key last or absent | n | O(n) |
| **Average** | key equally likely at any index | (1 + 2 + … + n)/n = (n+1)/2 | O(n) |

- **Worst case** is the one we usually report. It is a *guarantee*: it can never be slower.
- **Average case** needs an assumption about how inputs are distributed (e.g. "all orders equally likely").
- **Best case** is rarely useful by itself. Insertion sort being O(n) on already-sorted input is a famous exception.

> ⚠️ Don't confuse the two ideas. Best/worst/average describe **which input** we look at.
> O/Ω/Θ describe **what kind of bound** we give. You can state a Θ bound for the worst case
> ("worst case of linear search is Θ(n)"), or an O bound for the average case, and so on.

**Quick sort** (Phase 5) is the classic case where they differ: average O(n log n), worst O(n²).

---

## 9. Space complexity

📄 Example: `examples/09_recursion_space.c`

> 🏠 **Real-life example:** recursion is like asking a chain of people for help. You ask person A, who asks B,
> who asks C… Everyone in the chain is **waiting** (occupying a chair) until the answer comes back. With
> 10,000 people in the chain you need 10,000 chairs, even though each person does very little. Those chairs
> are the **stack frames**, and running out of chairs is a **stack overflow**.

Space complexity = how much **extra memory** the algorithm needs as a function of n.

- **Auxiliary space:** memory beyond the input itself. This is what we usually report.
- **Total space:** input + auxiliary.

| Code | Auxiliary space |
|------|-----------------|
| a few variables (`int i, sum`) | O(1) |
| `malloc(n * sizeof(int))` | O(n) |
| `malloc(n * n * sizeof(int))` | O(n²) |
| recursion of depth d, O(1) per frame | **O(d)** (call stack!) |

### Recursion uses stack space

Every pending call keeps its stack frame alive until it returns:

```c
long long sum_rec(int n) { return n == 0 ? 0 : n + sum_rec(n - 1); }
```

```
sum_rec(4) waiting
  sum_rec(3) waiting
    sum_rec(2) waiting
      sum_rec(1) waiting
        sum_rec(0) returns 0      <- max depth = n + 1 frames
```

This is **O(n) space**, even though no `malloc` appears. The iterative loop version is O(1).
On Linux the default stack is about 8 MB, so a recursion depth of a few hundred thousand frames can crash
with a **stack overflow** (segfault).

| Recursion | Depth | Space |
|-----------|-------|-------|
| linear (n → n−1) | n | O(n) |
| halving (n → n/2) | log n | O(log n) |
| naive Fibonacci (two calls) | n (only one branch is active at a time) | O(n), even though time is O(2ⁿ) |

**Time–space trade-off:** we often spend memory to save time. Memoised Fibonacci uses O(n) space to go
from O(2ⁿ) time to O(n). Hash tables use extra memory for O(1) lookups.

---

## 10. Analysing recursion

📄 Examples: `examples/08_recursion_counting.c`, `examples/14_hanoi_exponential.c`

**The recursion tree of naive `fib(4)`.** Notice the repeated work: `fib(2)` is computed twice and `fib(1)` three times.

```mermaid
flowchart TD
    A["fib(4)"] --> B["fib(3)"]
    A --> C["fib(2)"]
    B --> D["fib(2)"]
    B --> E["fib(1)"]
    D --> F["fib(1)"]
    D --> G["fib(0)"]
    C --> H["fib(1)"]
    C --> I["fib(0)"]
```

Counting the nodes of this tree gives the number of calls. A tree that keeps branching into 2 grows exponentially.

For a recursive function, we write a **recurrence relation**: an equation that expresses T(n)
in terms of T on smaller inputs.

**Recipe:**
1. T(n) = (number of recursive calls) × T(size of each call) + (work done outside the calls).
2. Add a base case: T(small) = O(1).

| Code shape | Recurrence |
|------------|------------|
| `f(n) { work O(1); f(n-1); }` | T(n) = T(n−1) + O(1) |
| `f(n) { loop O(n); f(n-1); }` | T(n) = T(n−1) + O(n) |
| `f(n) { O(1); f(n/2); }` (binary search) | T(n) = T(n/2) + O(1) |
| `f(n) { f(n/2); f(n/2); merge O(n); }` (merge sort) | T(n) = 2T(n/2) + O(n) |
| `f(n) { f(n-1); f(n-1); }` (Hanoi) | T(n) = 2T(n−1) + O(1) |
| `fib(n) = fib(n-1) + fib(n-2)` | T(n) = T(n−1) + T(n−2) + O(1) |

### Common recurrences — memorise this table

| Recurrence | Solution | Example algorithm |
|------------|----------|-------------------|
| T(n) = T(n−1) + 1 | Θ(n) | factorial, linear recursion |
| T(n) = T(n−1) + n | Θ(n²) | selection sort (recursive) |
| T(n) = T(n/2) + 1 | Θ(log n) | binary search |
| T(n) = T(n/2) + n | Θ(n) | quickselect (average) |
| T(n) = 2T(n/2) + 1 | Θ(n) | tree traversal |
| T(n) = 2T(n/2) + n | Θ(n log n) | merge sort |
| T(n) = 2T(n−1) + 1 | Θ(2ⁿ) | Tower of Hanoi |
| T(n) = T(n−1) + T(n−2) + 1 | Θ(φⁿ), φ ≈ 1.618 | naive Fibonacci |

---

## 11. Solving recurrences

### Method 1: Iteration (unrolling / back-substitution)

Keep substituting until you see the pattern, then plug in the base case.

**T(n) = T(n−1) + n, T(0) = 0:**
```
T(n) = T(n−1) + n
     = T(n−2) + (n−1) + n
     = T(n−3) + (n−2) + (n−1) + n
     = ...
     = T(0) + 1 + 2 + ... + n = n(n+1)/2  =  Θ(n²)
```

**T(n) = 2T(n−1) + 1, T(0) = 0 (Hanoi):**
```
T(n) = 2T(n−1) + 1
     = 4T(n−2) + 2 + 1
     = 8T(n−3) + 4 + 2 + 1
     = 2ᵏ T(n−k) + (2ᵏ⁻¹ + ... + 1)
k = n:  = 2ⁿ·0 + (2ⁿ − 1)  =  Θ(2ⁿ)
```

**T(n) = T(n/2) + 1, T(1) = 1:**
```
T(n) = T(n/2) + 1 = T(n/4) + 2 = ... = T(n/2ᵏ) + k
n/2ᵏ = 1  →  k = log₂ n  →  T(n) = 1 + log₂ n = Θ(log n)
```

### Method 2: Recursion tree

Draw the calls as a tree, write the work done at each node, add up each level, then add the levels.

**T(n) = 2T(n/2) + n (merge sort):**
```
level 0:                n                       → n
                      /    \
level 1:           n/2      n/2                 → n
                  /  \      /  \
level 2:       n/4  n/4  n/4  n/4               → n
                 ...
level k:   n/2ᵏ … (2ᵏ nodes)                    → n
leaves:    1 1 1 ... 1  (n leaves)              → n

levels = log₂ n + 1, each costs n  →  T(n) = Θ(n log n)
```

**T(n) = T(n/3) + T(2n/3) + n:** every full level still sums to n. The longest path
(always taking the 2n/3 branch) has log₃/₂ n levels → **Θ(n log n)**. (The Master Theorem can't
handle this one because the subproblems have different sizes.)

**What the tree tells you:**
- Level costs **equal** → total = (cost per level) × (number of levels).
- Level costs **shrink geometrically** → the root dominates.
- Level costs **grow geometrically** → the leaves dominate.

These three situations are exactly the three cases of the Master Theorem.

### Method 3: Substitution (guess and prove by induction)

Guess the form, then prove it by induction. Example: T(n) = 2T(n/2) + n. Guess T(n) ≤ c·n log₂ n.
Assume it holds for n/2:
T(n) ≤ 2·c(n/2)log₂(n/2) + n = c·n(log₂ n − 1) + n = c·n log₂ n − cn + n ≤ c·n log₂ n when c ≥ 1. ∎

### Change of variables

T(n) = 2T(√n) + log n. Let m = log₂ n, so n = 2ᵐ and √n = 2^(m/2). Define S(m) = T(2ᵐ):
S(m) = 2S(m/2) + m → S(m) = Θ(m log m) → **T(n) = Θ(log n · log log n)**.

---

## 12. The Master Theorem

> 🏠 **Real-life example:** a manager divides a project among a team. Each sub-team divides its part again, and
> so on. The total effort is either dominated by the **workers at the bottom** (case 1: there are so many of
> them), spread **evenly across every level** (case 2), or dominated by the **top manager's** own work of
> splitting and combining (case 3).

```mermaid
flowchart TD
    A["T(n) = a·T(n/b) + f(n)"] --> B{"Are the subproblems<br/>all the same size n/b,<br/>with a and b constants?"}
    B -- No --> X["Master Theorem does NOT apply<br/>use a recursion tree / iteration"]
    B -- Yes --> C["compute c* = log_b(a)<br/>compare f(n) with n^c*"]
    C --> D{"f(n) vs n^c*"}
    D -- "f is polynomially SMALLER" --> E["Case 1<br/>T(n) = Θ(n^c*)"]
    D -- "f equals n^c* · log^k n" --> F["Case 2<br/>T(n) = Θ(n^c* · log^(k+1) n)"]
    D -- "f is polynomially BIGGER<br/>(and regularity holds)" --> G["Case 3<br/>T(n) = Θ(f(n))"]
```

For divide-and-conquer recurrences of the form

> **T(n) = a · T(n/b) + f(n)**, with a ≥ 1 and b > 1

- **a** = number of subproblems
- **n/b** = size of each subproblem
- **f(n)** = work outside the recursive calls (splitting + combining)

Compute the **critical exponent** **c\* = log_b a**, and compare f(n) with **n^(c\*)** (which is the number of leaves of the recursion tree):

| Case | Condition | Result | Meaning |
|------|-----------|--------|---------|
| 1 | f(n) = O(n^(c\* − ε)) for some ε > 0 (f is polynomially smaller) | **T(n) = Θ(n^(c\*))** | leaves dominate |
| 2 | f(n) = Θ(n^(c\*) · logᵏ n), k ≥ 0 | **T(n) = Θ(n^(c\*) · logᵏ⁺¹ n)** | every level equal |
| 3 | f(n) = Ω(n^(c\* + ε)) **and** a·f(n/b) ≤ k·f(n) for some k < 1 (regularity) | **T(n) = Θ(f(n))** | root dominates |

### Simplified version (when f(n) = Θ(nᵈ))

Compare d with log_b a:

| | Result |
|---|---|
| d < log_b a | Θ(n^(log_b a)) |
| d = log_b a | Θ(nᵈ log n) |
| d > log_b a | Θ(nᵈ) |

### Worked examples

| Recurrence | a, b, f | log_b a | Case | Answer |
|------------|---------|---------|------|--------|
| T(n) = 2T(n/2) + n | 2, 2, n | 1 | 2 (d = 1) | Θ(n log n) |
| T(n) = T(n/2) + 1 | 1, 2, 1 | 0 | 2 (d = 0) | Θ(log n) |
| T(n) = 4T(n/2) + n | 4, 2, n | 2 | 1 (1 < 2) | Θ(n²) |
| T(n) = 4T(n/2) + n² | 4, 2, n² | 2 | 2 | Θ(n² log n) |
| T(n) = 4T(n/2) + n³ | 4, 2, n³ | 2 | 3 (3 > 2) | Θ(n³) |
| T(n) = 8T(n/2) + n² | 8, 2, n² | 3 | 1 | Θ(n³) (naive matrix multiplication) |
| T(n) = 7T(n/2) + n² | 7, 2, n² | ≈ 2.81 | 1 | Θ(n^2.81) (Strassen) |
| T(n) = 3T(n/2) + n | 3, 2, n | ≈ 1.585 | 1 | Θ(n^1.585) (Karatsuba) |
| T(n) = 2T(n/2) + n log n | 2, 2, n log n | 1 | 2 with k = 1 | Θ(n log² n) |
| T(n) = 3T(n/4) + n log n | 3, 4, n log n | ≈ 0.79 | 3 | Θ(n log n) |
| T(n) = 2T(n/4) + √n | 2, 4, √n | 0.5 | 2 | Θ(√n log n) |

### When the Master Theorem does NOT apply

- **Subtract-style recurrences:** T(n) = T(n−1) + n. The subproblem is not n/b. Use iteration instead.
- **Unequal splits:** T(n) = T(n/3) + T(2n/3) + n. Use a recursion tree.
- **a < 1**, or a that isn't a constant (e.g. T(n) = n·T(n/2)).
- **f(n) falls in a gap between cases:** e.g. T(n) = 2T(n/2) + n/log n. It is not polynomially smaller than n and doesn't fit case 2 with k ≥ 0. (Answer: Θ(n log log n), found with a recursion tree.)

### Master theorem for decreasing functions (bonus)

T(n) = a·T(n − b) + f(n), with f(n) = O(nᵏ):

| a | Result |
|---|--------|
| a < 1 | O(nᵏ) |
| a = 1 | O(nᵏ⁺¹) |
| a > 1 | O(nᵏ · a^(n/b)) |

Checks: T(n) = T(n−1) + n → a = 1, k = 1 → O(n²) ✓. T(n) = 2T(n−1) + 1 → a = 2, k = 0 → O(2ⁿ) ✓.

---

## 13. Amortised analysis

📄 Example: `examples/10_amortized_vector.c`

> 🏠 **Real-life example:** a household pays ₹500 a month for electricity, but once a year it also pays a big
> ₹6,000 maintenance bill. Looking only at that one month, the cost seems huge. Spread over the year, it adds
> only ₹500 per month: the **amortised** cost. A dynamic array's occasional expensive resize is that yearly bill.

```mermaid
flowchart LR
    P1["push: cost 1"] --> P2["push: cost 1"] --> P3["push: FULL<br/>copy n elements<br/>(expensive, but rare)"] --> P4["push: cost 1"] --> P5["push: cost 1"] --> P6["... next resize only<br/>after n more pushes"]
```

Some operations are usually cheap but **occasionally expensive**. Amortised analysis gives the
**average cost per operation over a whole sequence of operations, in the worst case**. No
probability is involved: it is a guarantee for every sequence.

### The dynamic array (from Phase 0)

When the array is full, `push` allocates double the space and copies everything. That single push
costs O(n). But how often does that happen?

Starting from capacity 1, the copies happen at sizes 1, 2, 4, 8, …, up to n:
```
total copies = 1 + 2 + 4 + ... + n/2 + n  <  2n
total work for n pushes  <  n (writes) + 2n (copies) = 3n
amortised cost per push  <  3  =  O(1)
```

Measured in the example (n = 100,000):

| Growth policy | Copies per push | Amortised cost |
|---------------|-----------------|----------------|
| +1 each time | ~50,000 | O(n) ❌ |
| +100 each time | ~500 | O(n) ❌ (only 100× better) |
| ×2 | ~1.3 | **O(1)** ✅ |
| ×1.5 | ~2.8 | **O(1)** ✅ |

**Key lesson:** adding a constant to the capacity is O(n) per push. **Multiplying** it by a constant
is O(1) amortised.

### Three formal methods (overview)

1. **Aggregate method:** compute the total cost T(n) of n operations and divide by n. (What we did above.)
2. **Accounting (banker's) method:** charge each cheap operation a little extra (e.g. 3 coins for a push:
   1 pays for the write, and 2 are saved). The saved coins pay for the expensive copies later.
   As long as the bank balance never goes negative, the charge is a valid amortised cost.
3. **Potential method:** define a "potential energy" Φ of the data structure (e.g. Φ = 2·size − capacity).
   Amortised cost = actual cost + ΔΦ. Expensive operations release potential, and cheap ones build it up.

**Another classic, the binary counter:** incrementing a binary counter flips some trailing 1s to 0
and one 0 to 1. A single increment can flip log n bits, but over n increments bit 0 flips n times,
bit 1 flips n/2 times, bit 2 flips n/4 times, and so on, for a total under 2n. So it is O(1) amortised.
(See Problem 31.)

Later uses: stack with multi-pop, Union-Find with path compression (Phase 10), splay trees (Phase 13).

---

## 14. Measuring real time

📄 Examples: `examples/06_timing_clock.c`, `examples/04_linear_vs_binary_search.c`

**The doubling experiment as a procedure:**

```mermaid
flowchart TD
    A["Pick n large enough that<br/>the run takes at least 0.1 s"] --> B["Measure time(n)"]
    B --> C["Measure time(2n)"]
    C --> D["ratio = time(2n) / time(n)"]
    D --> E{"ratio is about?"}
    E -- "1" --> F["O(1) or O(log n)"]
    E -- "2" --> G["O(n)<br/>(a bit more than 2: O(n log n))"]
    E -- "4" --> H["O(n²)"]
    E -- "8" --> I["O(n³)"]
```

```c
#include <time.h>
clock_t start = clock();
algorithm(n);
double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;
```

### The doubling experiment

Run the code for n, 2n, 4n, 8n and look at the **ratio** time(2n)/time(n):

| Ratio | Complexity is probably |
|-------|------------------------|
| ≈ 1 | O(1) or O(log n) |
| ≈ 2 | O(n) |
| slightly above 2 (≈ 2.1–2.2) | O(n log n) |
| ≈ 4 | O(n²) |
| ≈ 8 | O(n³) |
| grows when n increases by +1 | exponential |

(In general, a ratio of 2ᵏ means O(nᵏ).) Measured output from the example:

```
O(n) loop:     ratios 1.69  2.00  1.99  1.93
O(n^2) loop:   ratios 3.74  3.79  3.78  4.15
```

### Tips for reliable timing

- Use input sizes large enough that runs take at least 0.1 s. Tiny timings are mostly noise.
- Compile with `-O2` when timing, but make sure the compiler doesn't delete unused work (store results in a `volatile` variable).
- Repeat the measurement and take the minimum or the median.
- Use a fixed random seed (`srand(42)`) so every run uses the same data.

---

## 15. From constraints to complexity

```mermaid
flowchart TD
    A["Read the largest n<br/>in the constraints"] --> B{"n up to?"}
    B -- "about 10" --> C["O(n!)<br/>try all orders"]
    B -- "about 20" --> D["O(2^n)<br/>try all subsets"]
    B -- "about 500" --> E["O(n³)"]
    B -- "about 5,000" --> F["O(n²)"]
    B -- "about 10^6" --> G["O(n log n)<br/>sort, heap, binary search"]
    B -- "about 10^8" --> H["O(n)<br/>one pass"]
    B -- "10^12 or more" --> I["O(√n), O(log n), O(1)<br/>maths, binary search"]
```

Programming problems give limits on n. A typical computer does about **10⁸ simple operations per
second**, and a typical time limit is 1–2 seconds. So the constraint tells you which complexity you
need **before you design anything**:

| Max n | Acceptable complexity | Typical techniques |
|-------|----------------------|--------------------|
| n ≤ 10–12 | O(n!), O(n · n!) | all permutations, backtracking |
| n ≤ 20–25 | O(2ⁿ), O(n · 2ⁿ) | all subsets, bitmask DP |
| n ≤ 100 | O(n⁴) | |
| n ≤ 500 | O(n³) | Floyd-Warshall, interval DP |
| n ≤ 5,000 | O(n²) | 2D DP, all pairs |
| n ≤ 10⁶ | O(n log n) | sorting, heaps, binary search, segment trees |
| n ≤ 10⁸ | O(n) | single pass, two pointers, prefix sums |
| n ≤ 10¹⁸ | O(log n), O(√n), O(1) | binary search on the answer, fast power, maths |

**Example:** "n ≤ 2 × 10⁵". O(n²) = 4 × 10¹⁰ operations, which is far too slow. You need O(n log n)
or better, so think about sorting, binary search, a heap or hashing.

---

## 16. Common mistakes and hidden costs

📄 Examples: `examples/12_hidden_costs.c`, `examples/13_prime_check_sqrt.c`

1. **Library calls inside loops.** `for (i = 0; i < strlen(s); i++)` calls the O(n) `strlen` on every
   iteration, so the loop is O(n²). Other traps: `strcat` in a loop, inserting at the front of an array,
   passing large structs by value inside loops.
2. **"Two loops means O(n²)".** Only *nested* loops multiply. Sequential loops add.
3. **"A loop inside a loop means O(n²)".** Not when the inner loop is log n (pattern 7), or when the
   total inner work is bounded (pattern 9, two pointers).
4. **The counting variable is not n.** In `for (i = 1; i < n; i *= 2)` the loop runs log n times, not n.
5. **Forgetting the recursion stack** when stating space complexity.
6. **Calling a recursive function twice with the same argument.** `power(x, n/2) * power(x, n/2)` gives
   T(n) = 2T(n/2) + 1 = O(n) instead of O(log n). Store the result in a variable (example 11).
7. **Value vs size of the input.** Trial division `is_prime(n)` is O(√n) in the *value* n. But the input
   size is the number of digits, about log n, so the algorithm is exponential in the input size.
   Such algorithms are called **pseudo-polynomial**. You will meet this again with the knapsack DP (O(n·W)).
8. **Ignoring the cost of arithmetic on huge numbers.** In C, `int` and `long long` operations are O(1).
   Big-number arithmetic (more digits than fit in 64 bits) is not.
9. **Mixing up input size names.** With a graph of V vertices and E edges, write O(V + E), not O(n).

---

## 17. Complexity cheat sheet

| Operation / Algorithm | Time | Space |
|-----------------------|------|-------|
| Array access by index | O(1) | — |
| Linear search | O(n) | O(1) |
| Binary search (sorted) | O(log n) | O(1) iterative |
| Dynamic array push (amortised) | O(1) | — |
| Insert/delete at the front of an array | O(n) | — |
| Linked list insert at head | O(1) | — |
| Linked list search | O(n) | — |
| Stack/queue push & pop | O(1) | — |
| Hash table insert/search (average) | O(1) | O(n) |
| Balanced BST insert/search/delete | O(log n) | O(n) |
| Heap insert / extract-min | O(log n) | O(n) |
| Bubble / insertion / selection sort | O(n²) | O(1) |
| Merge sort | O(n log n) | O(n) |
| Quick sort | O(n log n) average, O(n²) worst | O(log n) |
| Heap sort | O(n log n) | O(1) |
| Counting sort | O(n + k) | O(k) |
| BFS / DFS on a graph | O(V + E) | O(V) |
| Dijkstra with a binary heap | O((V + E) log V) | O(V) |
| Floyd-Warshall | O(V³) | O(V²) |
| All subsets of n items | O(2ⁿ) | |
| All permutations of n items | O(n!) | |

You'll understand every row by the end of the course. Come back to this table often.

---

## 18. Phase 1 checklist

- [ ] Explain why we count operations instead of measuring seconds
- [ ] Recite the growth hierarchy from 1 to nⁿ
- [ ] Give the formal definitions of O, Ω and Θ, and prove 3n² + 5n + 2 = Θ(n²) with explicit c and n₀
- [ ] Prove that n³ ≠ O(n²) and 3ⁿ ≠ O(2ⁿ)
- [ ] Explain why log bases don't matter but exponential bases do
- [ ] Recognise all 12 loop patterns at a glance, including the geometric (O(n)) and harmonic (O(n log n)) traps
- [ ] Give the best, average and worst case of linear search
- [ ] Find the space complexity of a recursive function from its maximum depth
- [ ] Write the recurrence for any recursive function
- [ ] Solve recurrences by iteration and by recursion tree
- [ ] Apply all three cases of the Master Theorem, and know when it doesn't apply
- [ ] Explain why ×2 growth is O(1) amortised but +k growth isn't
- [ ] Use the doubling experiment to guess a complexity from timings
- [ ] Turn a constraint like n ≤ 10⁵ into a target complexity
- [ ] Spot hidden O(n) calls inside loops
- [ ] Solve at least 30 of the 37 problems in `problems/PROBLEMS.md`

**Next:** Phase 2 — Math & Bit Manipulation.
