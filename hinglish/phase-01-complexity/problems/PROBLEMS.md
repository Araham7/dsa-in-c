# Phase 1 — Practice Problems (37)

**Is phase ki practice kaise karein:**
1. Har problem pehle **kaagaz par** hal karo: ginti, jod ya recurrence likho, phir saral karo.
2. 15+ minute atke ho to hint use karo.
3. Apna jawab `../solutions/SOLUTIONS.md` mein check karo (har problem ka poora hal).
4. Zyadatar problems ka `../solutions/` mein ek C program bhi hai jo iterations **ginta** hai aur
   formula ko assert karta hai. Ise chalao, aur n badalkar khud growth dekho.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Definitions & proofs (O, Ω, Θ) | 1 – 6 |
| B. Loop analysis | 7 – 18 |
| C. Recurrences & Master Theorem | 19 – 28 |
| D. Cases, amortised analysis | 29 – 31 |
| E. Complexity behtar karo (coding) | 32 – 37 |

---

## A. Definitions & proofs

<a id="p01--find-the-constants"></a>
### P01 🟢 Constants dhoondho
Spasht c aur n₀ dekar saabit karo ki f(n) = 3n² + 5n + 2 O(n²) hai. Phir c = 4 ke saath ek valid jodi dhoondho, aur dikhao ki c = 3 kabhi kaam nahi karega.

<details><summary>Hint</summary>

n ≥ 1 ke liye, har chhota term zyada se zyada usi coefficient × n² hai. c = 4 ke liye n² − 5n − 2 ≥ 0 hal karo.
</details>

📄 `solutions/p01_bigO_constants.c` · jawab SOLUTIONS.md mein

---

<a id="p02--prove-a-negative"></a>
### P02 🟢 Nakaratmak saabit karo
Saabit karo ki n³ O(n²) **nahi** hai.

<details><summary>Hint</summary>

Maano constants c aur n₀ hain, phir aisa n ≥ n₀ dhoondho jo inequality tod de.
</details>

---

### P03 🟡 Exponentials
Kya 2ⁿ⁺¹ = O(2ⁿ)? Kya 2²ⁿ = O(2ⁿ)? Dono jawab saabit karo.

<details><summary>Hint</summary>

Dobara likho: 2ⁿ⁺¹ = 2 · 2ⁿ, aur 2²ⁿ = (2ⁿ)² = 4ⁿ. 2ⁿ se ratio dekho.
</details>

---

<a id="p04--order-by-growth"></a>
### P04 🟡 Growth ke kram mein lagao
Sabse dheeme se sabse tez badhne wale tak sort karo:
`n log n, n^1.5, 2ⁿ, log² n, √n, n!, n, log n, n², 1, nⁿ, 3ⁿ, log log n`

<details><summary>Hint</summary>

Group banao: constants, phir logs, phir polynomials (exponents compare karo), phir exponentials (base compare karo), phir n! aur nⁿ. Logs ke andar log ki powers compare karo. log n ki koi bhi power n ki kisi bhi positive power se chhoti hai.
</details>

📄 `solutions/p04_order_functions.c`

---

<a id="p05--log-bases"></a>
### P05 🟢 Log ke base
Saabit karo ki log₂ n = Θ(log₁₀ n). Hum O(log n) bina base ke kyun likhte hain, par kabhi "O(2ⁿ) ya O(3ⁿ), jo bhi" nahi likhte?

<details><summary>Hint</summary>

Base badalna: logₐ n = log_b n / log_b a.
</details>

---

<a id="p06--true-or-false"></a>
### P06 🟡 Sahi ya galat?
(a) n² = O(n³) (b) n² = Ω(n³) (c) 2n + 5 = Θ(n) (d) n log n = O(n²)
(e) log(n!) = Θ(n log n) (f) 2ⁿ = O(n¹⁰⁰) (g) f, g ≥ 0 ke liye f + g = Θ(max(f, g))
(h) n^0.001 = Ω(log¹⁰⁰ n) (i) (n+1)! = O(n!) (j) log(n²) = Θ(log n)

<details><summary>Hint</summary>

(e) ke liye: n! ≤ nⁿ, aur n! ≥ (n/2)^(n/2). (i) ke liye: (n+1)! = (n+1) · n!.
</details>

---

## B. Loop analysis

Har ek ke liye `work()` ke chalne ki **theek ginti** (ya kasa bound) do, phir Big-O.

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
// aur agar i *= 3 ho to?
```
📄 `solutions/p10_doubling_loop.c`

<a id="p11--classic-trap"></a>
### P11 🔴 (classic jaal)
```c
for (i = n; i > 0; i /= 2)
    for (j = 0; j < i; j++) work();
```
<details><summary>Hint</summary>

Guna mat karo. Andar ki gintiyan jodo: n + n/2 + n/4 + …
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

// aur:
i = 0; s = 0;
while (s <= n) { i++; s += i; work(); }
```
<details><summary>Hint</summary>

Doosre loop mein, i steps ke baad s = i(i+1)/2. Ye n ko kab paar karta hai?
</details>

📄 `solutions/p13_sqrt_loop.c`

### P14 🔴
```c
for (i = 1; i <= n; i++)
    for (j = i; j <= n; j += i) work();
```
<details><summary>Hint</summary>

Ek fixed i ke liye andar ka loop n/i baar chalta hai. Kul mein harmonic series aati hai.
</details>

📄 `solutions/p14_harmonic.c`

### P15 🟡
```c
for (i = 0; i < n; i++)
  for (j = i + 1; j < n; j++)
    for (k = j + 1; k < n; k++) work();
```
<details><summary>Hint</summary>Har iteration n mein se 3 items chunne ka ek tareeka hai.</details>

📄 `solutions/p15_triple_increasing.c`

### P16 🟡
```c
int l = 0, r = n - 1;
while (l < r) {
    if (a[l] + a[r] < target) l++;
    else r--;
}
```
<details><summary>Hint</summary>Gap r − l par nazar rakho.</details>

📄 `solutions/p16_two_pointer_while.c`

### P17 🟢
```c
// grid mein n rows aur m columns hain
for (i = 0; i < n; i++)
    for (j = 0; j < m; j++) total += grid[i][j];
```
📄 `solutions/p17_two_variables.c`

### P18 🔴
```c
for (i = 2; i < n; i = i * i) work();
```
<details><summary>Hint</summary>

i ki values likho: 2, 4, 16, 256 … k steps ke baad i kya hai?
</details>

📄 `solutions/p18_log_log.c`

---

## C. Recurrences & Master Theorem

<a id="p19p23--solve-exactly-by-iteration"></a>
### P19–P23 🟢🟡 Theek-theek hal karo (iteration se)
- **P19** T(n) = T(n−1) + 1, T(0) = 0
- **P20** T(n) = T(n−1) + n, T(0) = 0
- **P21** T(n) = 2T(n−1) + 1, T(0) = 0
- **P22** T(n) = T(n/2) + 1, T(1) = 1
- **P23** T(n) = 2T(n/2) + n, T(1) = 1

Har ek ke liye us recurrence wala ek algorithm bhi batao.

<details><summary>Hint</summary>

3–4 steps kholo, general k-th step likho, phir k aisa chuno ki base case tak pahuncho.
</details>

📄 `solutions/p19_to_p23_recurrences.c`

---

<a id="p24--master-theorem-drill"></a>
### P24 🟡 Master Theorem abhyas
Har ek hal karo, aur batao kaunsa case lagu hota hai:
1. T(n) = 2T(n/2) + n  2. T(n) = T(n/2) + 1  3. T(n) = 4T(n/2) + n
4. T(n) = 4T(n/2) + n²  5. T(n) = 4T(n/2) + n³  6. T(n) = 8T(n/2) + n²
7. T(n) = 7T(n/2) + n²  8. T(n) = 3T(n/2) + n  9. T(n) = 2T(n/2) + n log n
10. T(n) = 3T(n/4) + n log n  11. T(n) = 2T(n/4) + √n  12. T(n) = 9T(n/3) + n
13. T(n) = T(2n/3) + 1

<details><summary>Hint</summary>

Pehle log_b a nikaalo, phir use f(n) mein n ke exponent se compare karo.
</details>

📄 `solutions/p24_master_theorem.c` (ek chhota Master-Theorem calculator)

---

<a id="p25--unequal-split"></a>
### P25 🔴 Asamaan bantwara
T(n) = T(n/3) + T(2n/3) + n. Master Theorem kyun lagu nahi hota? Ise recursion tree se hal karo.

<details><summary>Hint</summary>

Tree ke har level ko jodo. Sabse gehri leaf kitni gehri hai?
</details>

📄 `solutions/p25_unequal_split.c`

---

<a id="p26--change-of-variable"></a>
### P26 🔴 Variable badalna
T(n) = 2T(√n) + log n.

<details><summary>Hint</summary>

Maano m = log₂ n aur S(m) = T(2ᵐ).
</details>

📄 `solutions/p26_change_of_variable.c`

---

<a id="p27--how-many-calls-does-naive-fibonacci-make"></a>
### P27 🟡 Naive Fibonacci kitni calls karta hai?
`fib(n)` dwara ki gayi calls C(n) ka theek formula dhoondho, jo `fib(n-1) + fib(n-2)` bulata hai. Ek saral upper bound aur kasa growth rate do.

<details><summary>Hint</summary>

C(n) = 1 + C(n−1) + C(n−2). Ise khud Fibonacci numbers se compare karo.
</details>

📄 `solutions/p27_fib_calls.c`

---

<a id="p28--time-vs-space-of-recursion"></a>
### P28 🟡 Recursion ka time vs space
Time **aur** space complexity do:
(a) `down(n) { if (n > 0) down(n - 1); }`
(b) `halve(n) { if (n > 1) halve(n / 2); }`
(c) naive `fib(n)`

<details><summary>Hint</summary>

Space = **ek saath** stack par frames ki max sankhya. fib ke liye socho ek saath kitni calls active hain.
</details>

📄 `solutions/p28_space_depth.c`

---

## D. Cases & amortised analysis

### P29 🟡 Insertion sort: best, worst, average
Insertion sort (a) sorted array, (b) ulte sorted array, (c) random array par kitne comparisons karta hai, gino.

```c
for (i = 1; i < n; i++) {
    key = a[i]; j = i - 1;
    while (j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
    a[j+1] = key;
}
```
<details><summary>Hint</summary>

Ausatan, key apne se pehle ke aadhe elements paar karti hai.
</details>

📄 `solutions/p29_insertion_sort_cases.c`

---

<a id="p30--growth-policy-of-a-dynamic-array"></a>
### P30 🟡 Dynamic array ki growth policy
Ek dynamic array bhar jaane par capacity ek constant **+k** se badhata hai. Dikhao ki n pushes Θ(n²/k) copies lete hain. ×2 growth se compare karo.

<details><summary>Hint</summary>

Copies size k, 2k, 3k, … par hoti hain. Inhe jodo.
</details>

📄 `solutions/p30_growth_policies.c`

---

### P31 🔴 Binary counter
Binary counter badhane par peeche ke saare 1 → 0 palat-te hain aur phir ek 0 → 1. Ek increment lagbhag log n bits palat sakta hai. Saabit karo ki n increments kul 2n se kam bits palat-te hain (yaani har increment O(1) amortised hai).

<details><summary>Hint</summary>

Bit 0 kitni baar palat-ta hai? Bit 1? Bit k?
</details>

📄 `solutions/p31_binary_counter.c`

---

<a id="e-improve-the-complexity-coding"></a>
## E. Complexity behtar karo (coding)

<a id="p32--pair-with-a-given-sum-sorted-array"></a>
### P32 🟡 Diye gaye sum wali jodi (sorted array)
Tay karo ki do elements ka jod `target` hai ya nahi. Pehle O(n²) version likho, phir O(n) version. Dono ke steps gino.

<details><summary>Hint</summary>

Two pointers use karo. Sum bahut chhota ho to left pointer ko right khiskao.
</details>

📄 `solutions/p32_pair_sum.c`

---

<a id="p33--find-a-duplicate"></a>
### P33 🟡 Duplicate dhoondho
n+1 integers ka array, har ek 1..n mein, mein kam se kam ek duplicate hai. O(1) space ke saath O(n²) hal, ek O(n log n) hal, aur O(n) space ke saath O(n) hal do.

<details><summary>Hint</summary>

Brute force; sorting barabar values ko paas laati hai; ek `seen[]` array.
</details>

📄 `solutions/p33_find_duplicate.c`

---

<a id="p34--count-primes-up-to-n"></a>
### P34 🟡 N tak primes gino
N tak ke primes teen tareekon se gino: k−1 tak trial division, √k tak trial division, aur Sieve of Eratosthenes. N = 20,000 ke liye step counts compare karo.

<details><summary>Hint</summary>

Sieve mein, har prime p ke liye p², p² + p, p² + 2p, … kaato
</details>

📄 `solutions/p34_count_primes.c`

---

### P35 🟡 Range sum queries
n numbers aur q queries "a[l..r] ka jod" diye hain, ek O(n·q) hal aur ek O(n + q) hal do.

<details><summary>Hint</summary>

P[i] = a[0] + … + a[i−1] pehle se nikaalo. Phir sum(l..r) = P[r+1] − P[l].
</details>

📄 `solutions/p35_range_sums.c`

---

<a id="p36--the-fast-power-that-isnt"></a>
### P36 🔴 "Tez" power jo tez nahi hai
```c
long long power(long long x, int n) {
    if (n == 0) return 1;
    if (n % 2 == 0) return power(x, n/2) * power(x, n/2);
    return x * power(x, n/2) * power(x, n/2);
}
```
Iska recurrence aur complexity likho. Ise theek karo taaki ye Θ(log n) ho.

<details><summary>Hint</summary>

Har call kitni recursive calls karta hai?
</details>

📄 `solutions/p36_fast_power_bug.c`

---

### P37 🟢 Constraints → complexity
Maano lagbhag 10⁸ simple operations per second aur 1-second limit. n = 10, 20, 80, 400, 5000, 10⁶, 10⁸, 10¹⁵, 10¹⁸ ke liye sabse mehngi kaunsi complexity chal sakti hai?

<details><summary>Hint</summary>

n ko har ummeedwaar mein daalo (n!, n·2ⁿ, n⁴, n³, n², n log n, n, √n, log n) aur sabse mehnga wo rakho jo ≤ 10⁸ rahe.
</details>

📄 `solutions/p37_constraints.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Agar inmein se 30+ bina hints ke kar sako, to aap **Phase 2 — Math & Bit Manipulation** ke liye taiyaar ho.
