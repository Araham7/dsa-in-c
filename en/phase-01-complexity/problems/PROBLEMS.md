# Phase 1 — Practice Problems (37)

**How to practise this phase:**
1. Solve each problem **on paper** first: write the count, the sum or the recurrence, then simplify.
2. Use the hint if you're stuck for 15+ minutes.
3. Check your answer in `../solutions/SOLUTIONS.md` (full working for every problem).
4. Most problems also have a C program in `../solutions/` that **counts** the iterations and
   asserts the formula. Run it, and try changing n to see the growth yourself.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Definitions & proofs (O, Ω, Θ) | 1 – 6 |
| B. Loop analysis | 7 – 18 |
| C. Recurrences & Master Theorem | 19 – 28 |
| D. Cases, amortised analysis | 29 – 31 |
| E. Improve the complexity (coding) | 32 – 37 |

---

## A. Definitions & proofs

### P01 🟢 Find the constants
Prove that f(n) = 3n² + 5n + 2 is O(n²) by giving explicit c and n₀. Then find a valid pair with c = 4, and show that c = 3 can never work.

<details><summary>Hint</summary>

For n ≥ 1, every lower-order term is at most the same coefficient times n². For c = 4, solve n² − 5n − 2 ≥ 0.
</details>

📄 `solutions/p01_bigO_constants.c` · answer in SOLUTIONS.md

---

### P02 🟢 Prove a negative
Prove that n³ is **not** O(n²).

<details><summary>Hint</summary>

Assume constants c and n₀ exist, then find an n ≥ n₀ that breaks the inequality.
</details>

---

### P03 🟡 Exponentials
Is 2ⁿ⁺¹ = O(2ⁿ)? Is 2²ⁿ = O(2ⁿ)? Prove both answers.

<details><summary>Hint</summary>

Rewrite: 2ⁿ⁺¹ = 2 · 2ⁿ, and 2²ⁿ = (2ⁿ)² = 4ⁿ. Look at the ratio to 2ⁿ.
</details>

---

### P04 🟡 Order by growth
Sort from slowest to fastest growing:
`n log n, n^1.5, 2ⁿ, log² n, √n, n!, n, log n, n², 1, nⁿ, 3ⁿ, log log n`

<details><summary>Hint</summary>

Group them: constants, then logs, then polynomials (compare exponents), then exponentials (compare bases), then n! and nⁿ. Within the logs, compare powers of log. Any power of log n is smaller than any positive power of n.
</details>

📄 `solutions/p04_order_functions.c`

---

### P05 🟢 Log bases
Prove that log₂ n = Θ(log₁₀ n). Why do we write O(log n) without a base, but never "O(2ⁿ) or O(3ⁿ), whichever"?

<details><summary>Hint</summary>

Change of base: logₐ n = log_b n / log_b a.
</details>

---

### P06 🟡 True or false?
(a) n² = O(n³) (b) n² = Ω(n³) (c) 2n + 5 = Θ(n) (d) n log n = O(n²)
(e) log(n!) = Θ(n log n) (f) 2ⁿ = O(n¹⁰⁰) (g) f + g = Θ(max(f, g)) for f, g ≥ 0
(h) n^0.001 = Ω(log¹⁰⁰ n) (i) (n+1)! = O(n!) (j) log(n²) = Θ(log n)

<details><summary>Hint</summary>

For (e): n! ≤ nⁿ, and n! ≥ (n/2)^(n/2). For (i): (n+1)! = (n+1) · n!.
</details>

---

## B. Loop analysis

For each one, give the **exact count** (or a tight bound) of `work()` executions, then the Big-O.

### P07 🟢
```c
for (i = 0; i < n; i++) work();
for (j = 0; j < m; j++) work();
```
📄 `solutions/p07_sequential_loops.c`

### P08 🟢
```c
for (i = 0; i < n; i++)
    for (j = 0; j < n; j++) work();
```
📄 `solutions/p08_nested_square.c`

### P09 🟢
```c
for (i = 0; i < n; i++)
    for (j = 0; j < i; j++) work();
```
<details><summary>Hint</summary>0 + 1 + 2 + … + (n−1)</details>

📄 `solutions/p09_triangular.c`

### P10 🟢
```c
for (i = 1; i < n; i *= 2) work();
// and what if i *= 3 ?
```
📄 `solutions/p10_doubling_loop.c`

### P11 🔴 (classic trap)
```c
for (i = n; i > 0; i /= 2)
    for (j = 0; j < i; j++) work();
```
<details><summary>Hint</summary>

Don't multiply. Add up the inner counts: n + n/2 + n/4 + …
</details>

📄 `solutions/p11_geometric_inner.c`

### P12 🟡
```c
for (i = 0; i < n; i++)
    for (j = 1; j < n; j *= 2) work();
```
📄 `solutions/p12_n_log_n.c`

### P13 🟡
```c
for (i = 1; i * i <= n; i++) work();

// and:
i = 0; s = 0;
while (s <= n) { i++; s += i; work(); }
```
<details><summary>Hint</summary>

In the second loop, after i steps s = i(i+1)/2. When does that pass n?
</details>

📄 `solutions/p13_sqrt_loop.c`

### P14 🔴
```c
for (i = 1; i <= n; i++)
    for (j = i; j <= n; j += i) work();
```
<details><summary>Hint</summary>

For a fixed i, the inner loop runs n/i times. The total involves the harmonic series.
</details>

📄 `solutions/p14_harmonic.c`

### P15 🟡
```c
for (i = 0; i < n; i++)
  for (j = i + 1; j < n; j++)
    for (k = j + 1; k < n; k++) work();
```
<details><summary>Hint</summary>Each iteration is one way to choose 3 items out of n.</details>

📄 `solutions/p15_triple_increasing.c`

### P16 🟡
```c
int l = 0, r = n - 1;
while (l < r) {
    if (a[l] + a[r] < target) l++;
    else r--;
}
```
<details><summary>Hint</summary>Track the gap r − l.</details>

📄 `solutions/p16_two_pointer_while.c`

### P17 🟢
```c
// grid has n rows and m columns
for (i = 0; i < n; i++)
    for (j = 0; j < m; j++) total += grid[i][j];
```
📄 `solutions/p17_two_variables.c`

### P18 🔴
```c
for (i = 2; i < n; i = i * i) work();
```
<details><summary>Hint</summary>

Write out the values of i: 2, 4, 16, 256 … What is i after k steps?
</details>

📄 `solutions/p18_log_log.c`

---

## C. Recurrences & Master Theorem

### P19–P23 🟢🟡 Solve exactly (by iteration)
- **P19** T(n) = T(n−1) + 1, T(0) = 0
- **P20** T(n) = T(n−1) + n, T(0) = 0
- **P21** T(n) = 2T(n−1) + 1, T(0) = 0
- **P22** T(n) = T(n/2) + 1, T(1) = 1
- **P23** T(n) = 2T(n/2) + n, T(1) = 1

For each one, also name an algorithm with that recurrence.

<details><summary>Hint</summary>

Unroll 3–4 steps, write the general k-th step, then pick k so that you reach the base case.
</details>

📄 `solutions/p19_to_p23_recurrences.c`

---

### P24 🟡 Master Theorem drill
Solve each one, and say which case applies:
1. T(n) = 2T(n/2) + n  2. T(n) = T(n/2) + 1  3. T(n) = 4T(n/2) + n
4. T(n) = 4T(n/2) + n²  5. T(n) = 4T(n/2) + n³  6. T(n) = 8T(n/2) + n²
7. T(n) = 7T(n/2) + n²  8. T(n) = 3T(n/2) + n  9. T(n) = 2T(n/2) + n log n
10. T(n) = 3T(n/4) + n log n  11. T(n) = 2T(n/4) + √n  12. T(n) = 9T(n/3) + n
13. T(n) = T(2n/3) + 1

<details><summary>Hint</summary>

Compute log_b a first, then compare it with the exponent of n in f(n).
</details>

📄 `solutions/p24_master_theorem.c` (a small Master-Theorem calculator)

---

### P25 🔴 Unequal split
T(n) = T(n/3) + T(2n/3) + n. Why doesn't the Master Theorem apply? Solve it with a recursion tree.

<details><summary>Hint</summary>

Sum each level of the tree. How deep is the deepest leaf?
</details>

📄 `solutions/p25_unequal_split.c`

---

### P26 🔴 Change of variable
T(n) = 2T(√n) + log n.

<details><summary>Hint</summary>

Let m = log₂ n and S(m) = T(2ᵐ).
</details>

📄 `solutions/p26_change_of_variable.c`

---

### P27 🟡 How many calls does naive Fibonacci make?
Find an exact formula for the number of calls C(n) made by `fib(n)`, which calls `fib(n-1) + fib(n-2)`. Give a simple upper bound and the tight growth rate.

<details><summary>Hint</summary>

C(n) = 1 + C(n−1) + C(n−2). Compare it with the Fibonacci numbers themselves.
</details>

📄 `solutions/p27_fib_calls.c`

---

### P28 🟡 Time vs space of recursion
Give the time **and** space complexity:
(a) `down(n) { if (n > 0) down(n - 1); }`
(b) `halve(n) { if (n > 1) halve(n / 2); }`
(c) naive `fib(n)`

<details><summary>Hint</summary>

Space = maximum number of frames on the stack **at the same time**. For fib, think about how many calls are active at once.
</details>

📄 `solutions/p28_space_depth.c`

---

## D. Cases & amortised analysis

### P29 🟡 Insertion sort: best, worst, average
Count the comparisons insertion sort makes on (a) a sorted array, (b) a reverse-sorted array, (c) a random array.

```c
for (i = 1; i < n; i++) {
    key = a[i]; j = i - 1;
    while (j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
    a[j+1] = key;
}
```
<details><summary>Hint</summary>

On average, the key moves past half of the elements before it.
</details>

📄 `solutions/p29_insertion_sort_cases.c`

---

### P30 🟡 Growth policy of a dynamic array
A dynamic array grows its capacity by a constant **+k** when full. Show that n pushes cost Θ(n²/k) copies. Compare with ×2 growth.

<details><summary>Hint</summary>

The copies happen at sizes k, 2k, 3k, … Sum them.
</details>

📄 `solutions/p30_growth_policies.c`

---

### P31 🔴 Binary counter
Incrementing a binary counter flips all the trailing 1s to 0 and then one 0 to 1. A single increment can flip about log n bits. Prove that n increments flip fewer than 2n bits in total (so each increment is O(1) amortised).

<details><summary>Hint</summary>

How often does bit 0 flip? Bit 1? Bit k?
</details>

📄 `solutions/p31_binary_counter.c`

---

## E. Improve the complexity (coding)

### P32 🟡 Pair with a given sum (sorted array)
Decide whether two elements sum to `target`. First write the O(n²) version, then an O(n) version. Count the steps of both.

<details><summary>Hint</summary>

Use two pointers. If the sum is too small, move the left pointer right.
</details>

📄 `solutions/p32_pair_sum.c`

---

### P33 🟡 Find a duplicate
An array of n+1 integers, each in 1..n, has at least one duplicate. Give an O(n²) solution with O(1) space, an O(n log n) one, and an O(n) one with O(n) space.

<details><summary>Hint</summary>

Brute force; sorting brings equal values together; a `seen[]` array.
</details>

📄 `solutions/p33_find_duplicate.c`

---

### P34 🟡 Count primes up to N
Count the primes ≤ N three ways: trial division up to k−1, trial division up to √k, and the Sieve of Eratosthenes. Compare the step counts for N = 20,000.

<details><summary>Hint</summary>

In the sieve, for each prime p cross out p², p² + p, p² + 2p, …
</details>

📄 `solutions/p34_count_primes.c`

---

### P35 🟡 Range sum queries
Given n numbers and q queries "sum of a[l..r]", give an O(n·q) solution and an O(n + q) solution.

<details><summary>Hint</summary>

Precompute P[i] = a[0] + … + a[i−1]. Then sum(l..r) = P[r+1] − P[l].
</details>

📄 `solutions/p35_range_sums.c`

---

### P36 🔴 The "fast" power that isn't
```c
long long power(long long x, int n) {
    if (n == 0) return 1;
    if (n % 2 == 0) return power(x, n/2) * power(x, n/2);
    return x * power(x, n/2) * power(x, n/2);
}
```
Write its recurrence and complexity. Fix it so it's Θ(log n).

<details><summary>Hint</summary>

How many recursive calls does each call make?
</details>

📄 `solutions/p36_fast_power_bug.c`

---

### P37 🟢 Constraints → complexity
Assume about 10⁸ simple operations per second and a 1-second limit. What is the most expensive complexity you can afford for n = 10, 20, 80, 400, 5000, 10⁶, 10⁸, 10¹⁵, 10¹⁸?

<details><summary>Hint</summary>

Plug n into each candidate (n!, n·2ⁿ, n⁴, n³, n², n log n, n, √n, log n) and keep the most expensive one that stays ≤ 10⁸.
</details>

📄 `solutions/p37_constraints.c`

---

### ✅ Done?
If you can do 30+ of these without the hints, you're ready for **Phase 2 — Math & Bit Manipulation**.
