# Phase 1 — Worked Solutions

Each answer shows the full reasoning. Where a `.c` file is listed, it **checks the answer by
counting** and asserts the formula. Run it with `make test` in the phase folder.

---

## A. Definitions & proofs

### P01 — constants for 3n² + 5n + 2 = O(n²)
**Loose pair:** for n ≥ 1 we have n ≤ n² and 1 ≤ n², so
3n² + 5n + 2 ≤ 3n² + 5n² + 2n² = 10n². Take **c = 10, n₀ = 1**.

**Tight pair (c = 4):** 3n² + 5n + 2 ≤ 4n² ⇔ n² − 5n − 2 ≥ 0. The positive root is
(5 + √33)/2 ≈ 5.37, so the inequality holds for every integer n ≥ 6. Take **c = 4, n₀ = 6**.
(n = 5 fails: 102 > 100.)

**c = 3 never works:** 3n² + 5n + 2 ≤ 3n² would need 5n + 2 ≤ 0, which is false for all n ≥ 1.
Any c > 3 works (with a large enough n₀), because the leading coefficient is 3. 📄 `p01_bigO_constants.c`

### P02 — n³ ≠ O(n²)
Suppose c, n₀ exist with n³ ≤ c·n² for all n ≥ n₀. Dividing by n² gives n ≤ c for all n ≥ n₀.
Take n = max(n₀, ⌈c⌉ + 1): then n > c, which is a contradiction. ∎

### P03 — exponentials
- 2ⁿ⁺¹ = 2·2ⁿ ≤ 2·2ⁿ, so with **c = 2** it is O(2ⁿ) (in fact Θ(2ⁿ)). ✅
- 2²ⁿ = 4ⁿ. If 4ⁿ ≤ c·2ⁿ, then 2ⁿ ≤ c for all large n. That's impossible, because 2ⁿ → ∞. ❌ **Not O(2ⁿ).**

Lesson: a constant **added to** the exponent is just a constant factor, but **multiplying** the exponent changes the growth class.

### P04 — order by growth
```
1 < log log n < log n < log² n < √n < n < n log n < n^1.5 < n² < 2ⁿ < 3ⁿ < n! < nⁿ
```
Reasons:
- Any power of log n is o(n^ε) for any ε > 0, so log² n < √n. (For small n, log² n can be bigger: log² n > √n until n ≈ 65,536.)
- n log n vs n^1.5: divide by n to compare log n with √n. √n wins.
- 2ⁿ < 3ⁿ because (3/2)ⁿ → ∞.
- 3ⁿ < n!: n! has n factors, and eventually almost all of them are larger than 3.
- n! < nⁿ: n! = 1·2·…·n while nⁿ = n·n·…·n, so n!/nⁿ ≤ 1/n → 0.

📄 `p04_order_functions.c` compares their logarithms at n = 10⁹.

### P05 — log bases
log₂ n = log₁₀ n / log₁₀ 2 ≈ 3.32 · log₁₀ n. The two differ by a **constant factor**, so
log₂ n = Θ(log₁₀ n), and the base can be dropped inside O().
Exponentials are different: 3ⁿ/2ⁿ = 1.5ⁿ is **not** a constant, it grows without bound.
So 2ⁿ and 3ⁿ are different classes, and the base must always be written.

### P06 — true or false
| | Answer | Why |
|---|---|---|
| (a) n² = O(n³) | **T** | n² ≤ n³ for n ≥ 1 |
| (b) n² = Ω(n³) | **F** | we'd need n² ≥ c·n³, i.e. 1/n ≥ c, false for large n |
| (c) 2n + 5 = Θ(n) | **T** | 2n ≤ 2n + 5 ≤ 7n for n ≥ 1 |
| (d) n log n = O(n²) | **T** | log n ≤ n |
| (e) log(n!) = Θ(n log n) | **T** | n! ≤ nⁿ gives ≤ n log n; n! ≥ (n/2)^(n/2) gives ≥ (n/2)log(n/2) |
| (f) 2ⁿ = O(n¹⁰⁰) | **F** | every exponential beats every polynomial eventually |
| (g) f + g = Θ(max(f, g)) | **T** | max ≤ f + g ≤ 2·max |
| (h) n^0.001 = Ω(log¹⁰⁰ n) | **T** | any positive power of n beats any power of log, asymptotically (but only for astronomically large n) |
| (i) (n+1)! = O(n!) | **F** | (n+1)!/n! = n + 1 is not bounded by a constant |
| (j) log(n²) = Θ(log n) | **T** | log(n²) = 2 log n |

---

## B. Loop analysis

| P | Count of `work()` | Big-O | Key idea |
|---|-------------------|-------|----------|
| 07 | n + m | **O(n + m)** | sequential loops add |
| 08 | n² | **O(n²)** | independent nested loops multiply |
| 09 | 0 + 1 + … + (n−1) = n(n−1)/2 | **O(n²)** | triangular sum |
| 10 | ⌈log₂ n⌉ (×3: ⌈log₃ n⌉) | **O(log n)** | multiply by a constant |
| 11 | n + n/2 + n/4 + … < 2n | **O(n)** | shrinking geometric series |
| 12 | n · ⌈log₂ n⌉ | **O(n log n)** | log loop inside a linear loop |
| 13 | ⌊√n⌋ ; second loop ≈ √(2n) | **O(√n)** | i² ≤ n ; i(i+1)/2 > n |
| 14 | Σ ⌊n/i⌋ ≈ n ln n | **O(n log n)** | harmonic series |
| 15 | C(n,3) = n(n−1)(n−2)/6 | **O(n³)** | choosing 3 of n |
| 16 | exactly n − 1 | **O(n)** | gap r − l shrinks by 1 each step |
| 17 | n · m | **O(n·m)** | two independent sizes |
| 18 | ⌈log₂ log₂ n⌉ (approximately) | **O(log log n)** | i = 2^(2ᵏ) |

**P11 in detail:** the outer loop takes i = n, n/2, n/4, …, 1. The inner loop runs i times, so
total = n(1 + 1/2 + 1/4 + …) < 2n. The answer O(n log n) is wrong because the inner loop does **not** always run n times.

**P13 second loop:** after i iterations s = 1 + 2 + … + i = i(i+1)/2. It exceeds n when i² ≈ 2n, i.e. i ≈ √(2n). So O(√n).

**P14 in detail:** Σ (i = 1..n) n/i = n·(1 + 1/2 + … + 1/n) = n·Hₙ, with Hₙ ≈ ln n + 0.577. Total Θ(n log n).

**P18 in detail:** after k steps i = 2^(2ᵏ). Stop when 2^(2ᵏ) ≥ n ⇔ 2ᵏ ≥ log₂ n ⇔ k ≥ log₂ log₂ n.

📄 Each has its own file, `p07_…c` through `p18_…c`.

---

## C. Recurrences

### P19 — T(n) = T(n−1) + 1
T(n) = T(n−2) + 2 = … = T(0) + n = **n → Θ(n)**. Example: recursive factorial, recursive linear search.

### P20 — T(n) = T(n−1) + n
T(n) = T(n−2) + (n−1) + n = … = 1 + 2 + … + n = **n(n+1)/2 → Θ(n²)**. Example: recursive selection sort (find the max in O(n), then recurse on n−1).

### P21 — T(n) = 2T(n−1) + 1
T(n) = 2ᵏT(n−k) + (2ᵏ⁻¹ + … + 2 + 1). Put k = n: **T(n) = 2ⁿ − 1 → Θ(2ⁿ)**. Example: Tower of Hanoi.

### P22 — T(n) = T(n/2) + 1
T(n) = T(n/2ᵏ) + k. With n/2ᵏ = 1, k = log₂ n: **T(n) = log₂ n + 1 → Θ(log n)**. Example: binary search.

### P23 — T(n) = 2T(n/2) + n
T(n) = 2ᵏT(n/2ᵏ) + k·n. With k = log₂ n: T(n) = n·T(1) + n log₂ n = **n log₂ n + n → Θ(n log n)**. Example: merge sort.

📄 `p19_to_p23_recurrences.c` verifies all five exact formulas.

### P24 — Master Theorem drill
| # | a, b, f(n) | log_b a | Case | Answer |
|---|-----------|---------|------|--------|
| 1 | 2, 2, n | 1 | 2 | Θ(n log n) |
| 2 | 1, 2, 1 | 0 | 2 | Θ(log n) |
| 3 | 4, 2, n | 2 | 1 | Θ(n²) |
| 4 | 4, 2, n² | 2 | 2 | Θ(n² log n) |
| 5 | 4, 2, n³ | 2 | 3 | Θ(n³) |
| 6 | 8, 2, n² | 3 | 1 | Θ(n³) |
| 7 | 7, 2, n² | 2.807 | 1 | Θ(n^2.807) |
| 8 | 3, 2, n | 1.585 | 1 | Θ(n^1.585) |
| 9 | 2, 2, n log n | 1 | 2 (k=1) | Θ(n log² n) |
| 10 | 3, 4, n log n | 0.792 | 3 | Θ(n log n) |
| 11 | 2, 4, √n | 0.5 | 2 | Θ(√n log n) |
| 12 | 9, 3, n | 2 | 1 | Θ(n²) |
| 13 | 1, 3/2, 1 | 0 | 2 | Θ(log n) |

Case 3 also needs the **regularity condition** a·f(n/b) ≤ k·f(n) with k < 1. For #5:
4·(n/2)³ = n³/2 ≤ ½·n³ ✓. For #10: 3·(n/4)log(n/4) ≤ (3/4)·n log n ✓.

📄 `p24_master_theorem.c` implements the theorem and checks 4T(n/2) + n numerically.

### P25 — T(n) = T(n/3) + T(2n/3) + n
The Master Theorem needs a·T(n/b), i.e. **equal-size** subproblems, and here they differ.
Recursion tree: level 0 costs n. Level 1 costs n/3 + 2n/3 = n. Every complete level costs n.
The shortest path (always n/3) has log₃ n levels, and the longest (always 2n/3) has log₃/₂ n levels.
So n·log₃ n ≤ T(n) ≤ n·log₃/₂ n, which gives **Θ(n log n)**. 📄 `p25_unequal_split.c`

### P26 — T(n) = 2T(√n) + log n
Let m = log₂ n, so √n = 2^(m/2). Define S(m) = T(2ᵐ):
S(m) = 2S(m/2) + m → (Master case 2) S(m) = Θ(m log m).
Substitute back: **T(n) = Θ(log n · log log n)**. 📄 `p26_change_of_variable.c`

### P27 — calls of naive Fibonacci
C(0) = C(1) = 1 and C(n) = 1 + C(n−1) + C(n−2).
Let D(n) = C(n) + 1. Then D(n) = D(n−1) + D(n−2), with D(0) = D(1) = 2 = 2F₁ = 2F₂. So D(n) = 2F(n+1), and
**C(n) = 2F(n+1) − 1**.
- Easy upper bound: each call makes at most 2 calls and the depth is ≤ n, so C(n) ≤ 2ⁿ⁺¹. That gives **O(2ⁿ)**.
- Tight bound: F(n) ≈ φⁿ/√5 with φ = (1+√5)/2 ≈ 1.618, so **Θ(φⁿ) ≈ Θ(1.618ⁿ)**.

📄 `p27_fib_calls.c`

### P28 — time vs space of recursion
| Function | Time | Space (max depth) |
|----------|------|-------------------|
| (a) down(n) | Θ(n) | Θ(n) |
| (b) halve(n) | Θ(log n) | Θ(log n) |
| (c) fib(n) | Θ(φⁿ) | **Θ(n)** |

For fib: the program follows one root-to-leaf path at a time, which is a depth-first walk of the call tree.
When a call returns, its frame is freed before the sibling call starts. So the stack never holds
more than n frames, even though the total number of calls is exponential. 📄 `p28_space_depth.c`

---

## D. Cases & amortised analysis

### P29 — insertion sort
- **Best (sorted):** each new key is compared once and stops at once, giving **n − 1** comparisons → Θ(n).
- **Worst (reversed):** key i passes all i earlier elements, giving 1 + 2 + … + (n−1) = **n(n−1)/2** → Θ(n²).
- **Average (random):** key i passes about half of the earlier elements, giving Σ i/2 ≈ **n²/4** → Θ(n²).

📄 `p29_insertion_sort_cases.c` counts all three cases (random comes out within 10% of n²/4).

### P30 — +k growth vs ×2 growth
**+k:** the array is full at sizes k, 2k, …, ⌊n/k⌋·k, and each time it copies everything:
k(1 + 2 + … + n/k) = k·(n/k)(n/k + 1)/2 ≈ **n²/(2k)** = Θ(n²). Per push that's Θ(n/k) = Θ(n).
A bigger k only shrinks the constant.

**×2:** the copies are 1 + 2 + 4 + … + 2^⌊log n⌋ < 2n, so Θ(1) per push, amortised.

📄 `p30_growth_policies.c`

### P31 — binary counter
Over n increments, bit 0 flips n times, bit 1 flips ⌊n/2⌋ times, bit k flips ⌊n/2ᵏ⌋ times.
Total < n(1 + 1/2 + 1/4 + …) = **2n**. So the amortised cost is < 2 = O(1), even though a single
increment can cost Θ(log n) (e.g. 0111…1 → 1000…0).

**Accounting view:** charge 2 coins per increment. One coin pays for setting a bit to 1, and the
other stays on that bit to pay for its future reset to 0. The bank never goes negative. 📄 `p31_binary_counter.c`

---

## E. Improve the complexity

### P32 — pair sum in a sorted array
- Brute force: all pairs, O(n²).
- Two pointers: l = 0, r = n−1. If a[l] + a[r] < target, the only way to increase the sum is l++.
  If it's > target, the only way to decrease it is r--. Each step shrinks the gap, so at most n−1 steps → **O(n)**.

📄 `p32_pair_sum.c` (when no pair exists: 4,498,500 brute-force steps vs 2,999 two-pointer steps).

### P33 — find a duplicate
| Method | Time | Extra space |
|--------|------|-------------|
| All pairs | O(n²) | O(1) |
| Sort a copy, compare neighbours | O(n log n) | O(n) for the copy (O(1) if you may sort the input) |
| `seen[1..n]` flags | **O(n)** | O(n) |

This is the classic **time–space trade-off**. (Phase 6 shows an O(n)-time, O(1)-space method:
Floyd's cycle detection.) 📄 `p33_find_duplicate.c`

### P34 — count primes ≤ N
| Method | Complexity | Steps for N = 20,000 |
|--------|------------|----------------------|
| divisors up to k−1 | O(N²/log N) roughly | 21,267,570 |
| divisors up to √k | O(N√N) | 301,276 |
| Sieve of Eratosthenes | O(N log log N) | 35,485 |

π(20000) = 2262. 📄 `p34_count_primes.c`

### P35 — range sums
- Naive: each query loops over l..r, O(n) per query, so **O(n·q)** total.
- Prefix sums: build P in O(n). Each query is P[r+1] − P[l], which is O(1). Total **O(n + q)**.

For n = q = 10⁵ that is 10¹⁰ steps vs 2·10⁵ steps. 📄 `p35_range_sums.c`

### P36 — the "fast" power that isn't
Each call makes **two** recursive calls on n/2, so T(n) = 2T(n/2) + O(1). By Master Theorem case 1
(log₂ 2 = 1 > 0), that is **Θ(n)**, no better than a plain loop.
**Fix:** compute `half = power(x, n/2)` **once** and return `half * half` (times x if n is odd).
Then T(n) = T(n/2) + O(1) = **Θ(log n)**.
📄 `p36_fast_power_bug.c` (for n = 2²⁰ the bad version makes 4,194,303 calls and the good one 22).

### P37 — constraints → complexity
| n | Best affordable | Check |
|---|-----------------|-------|
| 10 | O(n!) | 10! ≈ 3.6·10⁶ |
| 20 | O(n·2ⁿ) | 20·2²⁰ ≈ 2·10⁷ |
| 80 | O(n⁴) | 80⁴ ≈ 4·10⁷ |
| 400 | O(n³) | 6.4·10⁷ |
| 5,000 | O(n²) | 2.5·10⁷ |
| 10⁶ | O(n log n) | 2·10⁷ |
| 10⁸ | O(n) | 10⁸ |
| 10¹⁵ | O(√n) | 3·10⁷ |
| 10¹⁸ | O(log n) | 60 |

📄 `p37_constraints.c`
