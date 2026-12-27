# Phase 1 — Hal kiye gaye solutions

Har jawab poora tark dikhata hai. Jahan `.c` file di gayi hai, wo **ginkar jawab check karti hai**
aur formula ko assert karti hai. Phase folder mein `make test` se chalao.

---

## A. Definitions & proofs

<a id="p01--constants-for-3n²--5n--2--on²"></a>
### P01 — 3n² + 5n + 2 = O(n²) ke constants
**Dheeli jodi:** n ≥ 1 ke liye n ≤ n² aur 1 ≤ n², isliye
3n² + 5n + 2 ≤ 3n² + 5n² + 2n² = 10n². **c = 10, n₀ = 1** lo.

**Kasi jodi (c = 4):** 3n² + 5n + 2 ≤ 4n² ⇔ n² − 5n − 2 ≥ 0. Positive root
(5 + √33)/2 ≈ 5.37 hai, isliye inequality har integer n ≥ 6 ke liye sahi hai. **c = 4, n₀ = 6** lo.
(n = 5 fail hota hai: 102 > 100.)

**c = 3 kabhi kaam nahi karta:** 3n² + 5n + 2 ≤ 3n² ke liye 5n + 2 ≤ 0 chahiye, jo saare n ≥ 1 ke liye galat hai.
Koi bhi c > 3 kaam karta hai (kaafi bade n₀ ke saath), kyunki leading coefficient 3 hai. 📄 `p01_bigO_constants.c`

### P02 — n³ ≠ O(n²)
Maano c, n₀ hain jinke saath saare n ≥ n₀ ke liye n³ ≤ c·n². n² se bhaag dene par saare n ≥ n₀ ke liye n ≤ c.
n = max(n₀, ⌈c⌉ + 1) lo: tab n > c, jo virodhabhaas hai. ∎

### P03 — exponentials
- 2ⁿ⁺¹ = 2·2ⁿ ≤ 2·2ⁿ, isliye **c = 2** ke saath ye O(2ⁿ) hai (asal mein Θ(2ⁿ)). ✅
- 2²ⁿ = 4ⁿ. Agar 4ⁿ ≤ c·2ⁿ, to saare bade n ke liye 2ⁿ ≤ c. Ye namumkin hai, kyunki 2ⁿ → ∞. ❌ **O(2ⁿ) nahi.**

Sabak: exponent mein **joda gaya** constant bas ek constant factor hai, par exponent ko **guna** karna growth class badal deta hai.

<a id="p04--order-by-growth"></a>
### P04 — growth ke kram mein
```
1 < log log n < log n < log² n < √n < n < n log n < n^1.5 < n² < 2ⁿ < 3ⁿ < n! < nⁿ
```
Kaaran:
- log n ki koi bhi power kisi bhi ε > 0 ke liye o(n^ε) hai, isliye log² n < √n. (Chhote n ke liye log² n bada ho sakta hai: n ≈ 65,536 tak log² n > √n.)
- n log n vs n^1.5: n se bhaag do taaki log n ko √n se compare kar sako. √n jeet-ta hai.
- 2ⁿ < 3ⁿ kyunki (3/2)ⁿ → ∞.
- 3ⁿ < n!: n! mein n factors hain, aur aakhir mein lagbhag sab 3 se bade hote hain.
- n! < nⁿ: n! = 1·2·…·n jabki nⁿ = n·n·…·n, isliye n!/nⁿ ≤ 1/n → 0.

📄 `p04_order_functions.c` n = 10⁹ par unke logarithms compare karta hai.

<a id="p05--log-bases"></a>
### P05 — log ke base
log₂ n = log₁₀ n / log₁₀ 2 ≈ 3.32 · log₁₀ n. Dono mein **constant factor** ka fark hai, isliye
log₂ n = Θ(log₁₀ n), aur O() ke andar base hataya ja sakta hai.
Exponentials alag hain: 3ⁿ/2ⁿ = 1.5ⁿ constant **nahi** hai, ye bina seema ke badhta hai.
Isliye 2ⁿ aur 3ⁿ alag classes hain, aur base hamesha likhna chahiye.

<a id="p06--true-or-false"></a>
### P06 — sahi ya galat
| | Jawab | Kyun |
|---|---|---|
| (a) n² = O(n³) | **T** | n ≥ 1 ke liye n² ≤ n³ |
| (b) n² = Ω(n³) | **F** | n² ≥ c·n³ chahiye, yaani 1/n ≥ c, bade n ke liye galat |
| (c) 2n + 5 = Θ(n) | **T** | n ≥ 1 ke liye 2n ≤ 2n + 5 ≤ 7n |
| (d) n log n = O(n²) | **T** | log n ≤ n |
| (e) log(n!) = Θ(n log n) | **T** | n! ≤ nⁿ se ≤ n log n; n! ≥ (n/2)^(n/2) se ≥ (n/2)log(n/2) |
| (f) 2ⁿ = O(n¹⁰⁰) | **F** | har exponential aakhir mein har polynomial ko hara deta hai |
| (g) f + g = Θ(max(f, g)) | **T** | max ≤ f + g ≤ 2·max |
| (h) n^0.001 = Ω(log¹⁰⁰ n) | **T** | n ki koi bhi positive power log ki kisi bhi power ko asymptotically harati hai (par sirf behad bade n ke liye) |
| (i) (n+1)! = O(n!) | **F** | (n+1)!/n! = n + 1 kisi constant se seemit nahi |
| (j) log(n²) = Θ(log n) | **T** | log(n²) = 2 log n |

---

## B. Loop analysis

| P | `work()` ki ginti | Big-O | Mukhya idea |
|---|-------------------|-------|----------|
| 07 | n + m | **O(n + m)** | ek ke baad ek loops jodte hain |
| 08 | n² | **O(n²)** | swatantra nested loops guna hote hain |
| 09 | 0 + 1 + … + (n−1) = n(n−1)/2 | **O(n²)** | triangular jod |
| 10 | ⌈log₂ n⌉ (×3: ⌈log₃ n⌉) | **O(log n)** | constant se guna |
| 11 | n + n/2 + n/4 + … < 2n | **O(n)** | ghatti geometric series |
| 12 | n · ⌈log₂ n⌉ | **O(n log n)** | linear loop ke andar log loop |
| 13 | ⌊√n⌋ ; second loop ≈ √(2n) | **O(√n)** | i² ≤ n ; i(i+1)/2 > n |
| 14 | Σ ⌊n/i⌋ ≈ n ln n | **O(n log n)** | harmonic series |
| 15 | C(n,3) = n(n−1)(n−2)/6 | **O(n³)** | n mein se 3 chunna |
| 16 | theek n − 1 | **O(n)** | gap r − l har step 1 ghatta hai |
| 17 | n · m | **O(n·m)** | do swatantra sizes |
| 18 | ⌈log₂ log₂ n⌉ (lagbhag) | **O(log log n)** | i = 2^(2ᵏ) |

**P11 detail mein:** bahar ka loop i = n, n/2, n/4, …, 1 leta hai. Andar ka loop i baar chalta hai, isliye
kul = n(1 + 1/2 + 1/4 + …) < 2n. Jawab O(n log n) galat hai kyunki andar ka loop hamesha n baar **nahi** chalta.

**P13 doosra loop:** i iterations ke baad s = 1 + 2 + … + i = i(i+1)/2. Ye n se tab aage jaata hai jab i² ≈ 2n, yaani i ≈ √(2n). Isliye O(√n).

**P14 detail mein:** Σ (i = 1..n) n/i = n·(1 + 1/2 + … + 1/n) = n·Hₙ, jahan Hₙ ≈ ln n + 0.577. Kul Θ(n log n).

**P18 detail mein:** k steps ke baad i = 2^(2ᵏ). Ruko jab 2^(2ᵏ) ≥ n ⇔ 2ᵏ ≥ log₂ n ⇔ k ≥ log₂ log₂ n.

📄 Har ek ki apni file hai, `p07_…c` se `p18_…c` tak.

---

## C. Recurrences

### P19 — T(n) = T(n−1) + 1
T(n) = T(n−2) + 2 = … = T(0) + n = **n → Θ(n)**. Example: recursive factorial, recursive linear search.

### P20 — T(n) = T(n−1) + n
T(n) = T(n−2) + (n−1) + n = … = 1 + 2 + … + n = **n(n+1)/2 → Θ(n²)**. Example: recursive selection sort (O(n) mein max dhoondho, phir n−1 par recurse).

### P21 — T(n) = 2T(n−1) + 1
T(n) = 2ᵏT(n−k) + (2ᵏ⁻¹ + … + 2 + 1). k = n rakho: **T(n) = 2ⁿ − 1 → Θ(2ⁿ)**. Example: Tower of Hanoi.

### P22 — T(n) = T(n/2) + 1
T(n) = T(n/2ᵏ) + k. n/2ᵏ = 1, k = log₂ n ke saath: **T(n) = log₂ n + 1 → Θ(log n)**. Example: binary search.

### P23 — T(n) = 2T(n/2) + n
T(n) = 2ᵏT(n/2ᵏ) + k·n. k = log₂ n ke saath: T(n) = n·T(1) + n log₂ n = **n log₂ n + n → Θ(n log n)**. Example: merge sort.

📄 `p19_to_p23_recurrences.c` paanchon theek formulas verify karta hai.

<a id="p24--master-theorem-drill"></a>
### P24 — Master Theorem abhyas
| # | a, b, f(n) | log_b a | Case | Jawab |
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

Case 3 ko k < 1 ke saath **regularity condition** a·f(n/b) ≤ k·f(n) bhi chahiye. #5 ke liye:
4·(n/2)³ = n³/2 ≤ ½·n³ ✓. #10 ke liye: 3·(n/4)log(n/4) ≤ (3/4)·n log n ✓.

📄 `p24_master_theorem.c` theorem ko implement karta hai aur 4T(n/2) + n ko numerically check karta hai.

### P25 — T(n) = T(n/3) + T(2n/3) + n
Master Theorem ko a·T(n/b) chahiye, yaani **barabar size** ke subproblems, aur yahan wo alag hain.
Recursion tree: level 0 ka kharcha n. Level 1 ka n/3 + 2n/3 = n. Har poore level ka kharcha n.
Sabse chhota raasta (hamesha n/3) mein log₃ n levels, aur sabse lamba (hamesha 2n/3) mein log₃/₂ n levels.
Isliye n·log₃ n ≤ T(n) ≤ n·log₃/₂ n, jo **Θ(n log n)** deta hai. 📄 `p25_unequal_split.c`

### P26 — T(n) = 2T(√n) + log n
Maano m = log₂ n, to √n = 2^(m/2). S(m) = T(2ᵐ) define karo:
S(m) = 2S(m/2) + m → (Master case 2) S(m) = Θ(m log m).
Wapas rakho: **T(n) = Θ(log n · log log n)**. 📄 `p26_change_of_variable.c`

<a id="p27--calls-of-naive-fibonacci"></a>
### P27 — naive Fibonacci ki calls
C(0) = C(1) = 1 aur C(n) = 1 + C(n−1) + C(n−2).
Maano D(n) = C(n) + 1. Tab D(n) = D(n−1) + D(n−2), jahan D(0) = D(1) = 2 = 2F₁ = 2F₂. Isliye D(n) = 2F(n+1), aur
**C(n) = 2F(n+1) − 1**.
- Aasaan upper bound: har call zyada se zyada 2 calls karta hai aur depth ≤ n hai, isliye C(n) ≤ 2ⁿ⁺¹. Ye **O(2ⁿ)** deta hai.
- Kasa bound: φ = (1+√5)/2 ≈ 1.618 ke saath F(n) ≈ φⁿ/√5, isliye **Θ(φⁿ) ≈ Θ(1.618ⁿ)**.

📄 `p27_fib_calls.c`

<a id="p28--time-vs-space-of-recursion"></a>
### P28 — recursion ka time vs space
| Function | Time | Space (max depth) |
|----------|------|-------------------|
| (a) down(n) | Θ(n) | Θ(n) |
| (b) halve(n) | Θ(log n) | Θ(log n) |
| (c) fib(n) | Θ(φⁿ) | **Θ(n)** |

fib ke liye: program ek samay par root se leaf tak ek raasta follow karta hai, jo call tree ka depth-first safar hai.
Jab ek call return hota hai, uska frame bhai wale call ke shuru hone se pehle free ho jaata hai. Isliye stack mein kabhi
n se zyada frames nahi hote, bhale hi kul calls exponential hon. 📄 `p28_space_depth.c`

---

## D. Cases & amortised analysis

### P29 — insertion sort
- **Best (sorted):** har nayi key ek baar compare hokar turant rukti hai, **n − 1** comparisons → Θ(n).
- **Worst (ulta):** key i pehle ke saare i elements paar karti hai, 1 + 2 + … + (n−1) = **n(n−1)/2** → Θ(n²).
- **Average (random):** key i pehle ke lagbhag aadhe elements paar karti hai, Σ i/2 ≈ **n²/4** → Θ(n²).

📄 `p29_insertion_sort_cases.c` teeno cases ginta hai (random n²/4 ke 10% ke andar aata hai).

### P30 — +k growth vs ×2 growth
**+k:** array size k, 2k, …, ⌊n/k⌋·k par bhar jaata hai, aur har baar sab copy karta hai:
k(1 + 2 + … + n/k) = k·(n/k)(n/k + 1)/2 ≈ **n²/(2k)** = Θ(n²). Har push par ye Θ(n/k) = Θ(n) hai.
Bada k sirf constant ghatata hai.

**×2:** copies 1 + 2 + 4 + … + 2^⌊log n⌋ < 2n hain, isliye har push Θ(1), amortised.

📄 `p30_growth_policies.c`

### P31 — binary counter
n increments mein bit 0 n baar palat-ta hai, bit 1 ⌊n/2⌋ baar, bit k ⌊n/2ᵏ⌋ baar.
Kul < n(1 + 1/2 + 1/4 + …) = **2n**. Isliye amortised kharcha < 2 = O(1), bhale hi ek
increment Θ(log n) le sakta hai (jaise 0111…1 → 1000…0).

**Accounting nazariya:** har increment par 2 sikke lo. Ek sikka ek bit ko 1 karne ka bhugtan karta hai, aur
doosra us bit par rehta hai taaki baad mein uske 0 hone ka bhugtan kare. Bank kabhi negative nahi hota. 📄 `p31_binary_counter.c`

---

<a id="e-improve-the-complexity"></a>
## E. Complexity behtar karo

<a id="p32--pair-sum-in-a-sorted-array"></a>
### P32 — sorted array mein pair sum
- Brute force: saare pairs, O(n²).
- Two pointers: l = 0, r = n−1. Agar a[l] + a[r] < target, to jod badhane ka ikloota tareeka l++ hai.
  Agar > target, to ghatane ka ikloota tareeka r-- hai. Har step gap ghatata hai, isliye zyada se zyada n−1 steps → **O(n)**.

📄 `p32_pair_sum.c` (jab koi pair na ho: 4,498,500 brute-force steps vs 2,999 two-pointer steps).

<a id="p33--find-a-duplicate"></a>
### P33 — duplicate dhoondho
| Tareeka | Time | Extra space |
|--------|------|-------------|
| Saare pairs | O(n²) | O(1) |
| Copy sort karo, padosi compare karo | O(n log n) | copy ke liye O(n) (input sort kar sakte ho to O(1)) |
| `seen[1..n]` flags | **O(n)** | O(n) |

Ye classic **time–space trade-off** hai. (Phase 6 ek O(n)-time, O(1)-space tareeka dikhata hai:
Floyd's cycle detection.) 📄 `p33_find_duplicate.c`

<a id="p34--count-primes--n"></a>
### P34 — N tak primes gino
| Tareeka | Complexity | N = 20,000 ke liye steps |
|--------|------------|----------------------|
| k−1 tak divisors | lagbhag O(N²/log N) | 21,267,570 |
| √k tak divisors | O(N√N) | 301,276 |
| Sieve of Eratosthenes | O(N log log N) | 35,485 |

π(20000) = 2262. 📄 `p34_count_primes.c`

### P35 — range sums
- Naive: har query l..r par loop karti hai, har query O(n), isliye kul **O(n·q)**.
- Prefix sums: P ko O(n) mein banao. Har query P[r+1] − P[l] hai, jo O(1) hai. Kul **O(n + q)**.

n = q = 10⁵ ke liye ye 10¹⁰ steps vs 2·10⁵ steps hai. 📄 `p35_range_sums.c`

<a id="p36--the-fast-power-that-isnt"></a>
### P36 — "tez" power jo tez nahi
Har call n/2 par **do** recursive calls karta hai, isliye T(n) = 2T(n/2) + O(1). Master Theorem case 1 se
(log₂ 2 = 1 > 0), ye **Θ(n)** hai, saadhe loop se behtar nahi.
**Hal:** `half = power(x, n/2)` **ek baar** nikaalo aur `half * half` return karo (n odd ho to x se guna).
Tab T(n) = T(n/2) + O(1) = **Θ(log n)**.
📄 `p36_fast_power_bug.c` (n = 2²⁰ ke liye bura version 4,194,303 calls karta hai aur achha 22).

### P37 — constraints → complexity
| n | Sabse mehngi jo chal sake | Jaanch |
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
