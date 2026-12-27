# Phase 1 — Complexity Analysis
<!-- visual-update-v1 -->

> **Is phase ka goal:** kisi bhi code ko dekhkar, use chalane se *pehle*, batana seekhna ki input badhne par
> uska running time aur memory kaise badhte hain. Ye baaki course ki bhasha hai.
> Phase 2 se aage har data structure aur algorithm isi se describe hota hai
> ("insert O(log n) hai", "ye DP O(n²) time, O(n) space hai").
>
> **Andaazit samay:** 1 hafta
>
> **Pehle se zaruri:** Phase 0. School ka basic algebra bhi chahiye: powers, logarithms, aur jod
> 1 + 2 + … + n. Ye sab neeche dohraya gaya hai.

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-01-complexity/
├── README.md            <- theory (ye file)
├── examples/            <- complexity NAAPNE wale 14 programs (steps ginna & timing)
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 37 problems
├── solutions/
│   ├── SOLUTIONS.md     <- saare 37 problems ke poore hal kiye jawab
│   └── pXX_*.c          <- ginti karke jawab VERIFY karne wale C programs
└── Makefile             <- make / make test / make clean
```

Is phase ka zyadatar hissa kaagaz par analysis hai. C programs isliye hain taaki aap **apna kaagaz-kalam wala
jawab prayog se check kar sako**: iterations gino aur apne formula se milao. Ise aadat bana lo.

---

<a id="table-of-contents"></a>
## Vishay suchi

1. [Algorithms ka analysis kyun?](#1-why-analyse-algorithms)
2. [Zaruri ganit (dohrav)](#2-maths-you-need)
3. [Operations ginna](#3-counting-operations)
4. [Order of growth](#4-order-of-growth)
5. [Asymptotic notation: O, Ω, Θ, o, ω](#5-asymptotic-notation)
6. [Saral karne ke niyam](#6-simplification-rules)
7. [Loops ka analysis: 12 patterns](#7-analysing-loops)
8. [Best, average aur worst case](#8-best-average-and-worst-case)
9. [Space complexity](#9-space-complexity)
10. [Recursion ka analysis: recurrence relations](#10-analysing-recursion)
11. [Recurrences hal karna: substitution, iteration, recursion tree](#11-solving-recurrences)
12. [Master Theorem](#12-the-master-theorem)
13. [Amortised analysis](#13-amortised-analysis)
14. [C mein asli samay naapna](#14-measuring-real-time)
15. [Constraints se complexity tak](#15-from-constraints-to-complexity)
16. [Aam galtiyan aur chhupe kharche](#16-common-mistakes-and-hidden-costs)
17. [Complexity cheat sheet](#17-complexity-cheat-sheet)
18. [Phase 1 checklist](#18-phase-1-checklist)

---

<a id="1-why-analyse-algorithms"></a>
## 1. Algorithms ka analysis kyun?

📄 Udaharan: `examples/07_max_subarray_three_ways.c`

> 🏠 **Asli zindagi ka udaharan:** aapko Durgapur se Kolkata jaana hai (lagbhag 170 km). Tez joote kharidne se
> (tez computer) paidal chalna shayad 20% tez hoga. Train lena (behtar algorithm) 20× tez hai.
> Complexity analysis paidal aur train ke beech chunne ke baare mein hai, behtar joote kharidne ke baare mein nahi.

*Maximum subarray sum* problem array ke kisi lagatar hisse ka sabse bada jod maangta hai.
Ise teen tareekon se hal kar sakte hain:

| Algorithm | Complexity | n = 1500 ke liye samay (naapa gaya) |
|-----------|------------|------------------------------|
| Saare (i, j) try karo, har ek ka sum shuru se | O(n³) | ~1.3 s |
| Saare (i, j) try karo, sum aage badhao | O(n²) | ~0.002 s |
| Kadane ka algorithm | O(n) | ~0.000005 s |

Teeno same jawab dete hain. O(n) version O(n³) wale se lagbhag **250,000× tez** hai,
aur n badhne ke saath ye fark badhta jaata hai. Tez computer shayad 2–10× deta hai. Behtar algorithm
laakhon guna de sakta hai.

<a id="why-not-just-measure-seconds"></a>
### Seedha seconds kyun nahi naapte?

Running time CPU, compiler, optimisation flags, doosre programs aur cache par nirbhar karta hai.
Hamein aisa maap chahiye jo **sirf algorithm aur input size** par nirbhar ho. Isliye hum:

1. ek **input size n** chunte hain (elements ki sankhya, characters ki sankhya, vertices ki sankhya …),
2. **basic operations** (comparisons, additions, assignments, array accesses) ko n ke function ki tarah ginte hain,
3. sirf ye rakhte hain ki **wo function kitni tezi se badhta hai** (uska *order of growth*).

<a id="the-ram-model"></a>
### RAM model

Hum ek aadarsh machine maante hain jahan har basic operation (`+`, `-`, `*`, `/`, `%`, comparison,
assignment, array index, function call, `return`) **ek unit time** leta hai, aur memory access har jagah
barabar tez hai. Asli machines bilkul aisi nahi hoti, par ye model growth ka andaaza
bahut achhe se lagata hai.

---

<a id="2-maths-you-need"></a>
## 2. Zaruri ganit

> 🏠 **log₂ n ke liye asli zindagi ka udaharan:** 1024 teams ka knockout tournament. Har round mein teams
> aadhi hoti hain: 1024 → 512 → … → 1. Rounds ki sankhya log₂ 1024 = **10** hai. Das lakh teams ke saath bhi sirf
> lagbhag 20 rounds. Jab bhi koi cheez **baar baar aadhi** hoti hai, logarithm aata hai.

### Powers

| Niyam | Example |
|------|---------|
| aᵐ · aⁿ = aᵐ⁺ⁿ | 2³ · 2⁴ = 2⁷ |
| (aᵐ)ⁿ = aᵐⁿ | (2³)² = 2⁶ |
| a⁰ = 1 | |

Yaad karo: 2¹⁰ = 1024 ≈ 10³, isliye 2²⁰ ≈ 10⁶ aur 2³⁰ ≈ 10⁹.

### Logarithms

**log₂ n = "n ko 1 tak pahunchne tak kitni baar aadha kar sakte hain?"** (yaani 1 ko n tak pahunchane ke liye kitni baar double karna padega).

| n | 2 | 8 | 1024 | 10⁶ | 10⁹ |
|---|---|---|---|---|---|
| log₂ n | 1 | 3 | 10 | ≈ 20 | ≈ 30 |

| Niyam | |
|------|---|
| log(ab) = log a + log b | |
| log(a/b) = log a − log b | |
| log(aᵏ) = k · log a | isliye log(n²) = 2 log n |
| logₐ n = log_b n / log_b a | **base badalna** |
| a^(log_a n) = n | |

**Base badalne ke niyam ki wajah se Big-O mein base maayne nahi rakhta**: log₂ n aur log₁₀ n mein
sirf constant factor log₂ 10 ≈ 3.32 ka fark hai. Hum bas O(log n) likhte hain.

`log² n` ka matlab (log n)². `log log n` ka matlab log(log n), jo bahut hi dheere badhta hai (n = 2³² ke liye ye 5 hai).

### Sums (series)

| Sum | Closed form | Order |
|-----|-------------|-------|
| 1 + 1 + … + 1 (n baar) | n | Θ(n) |
| 1 + 2 + 3 + … + n | n(n+1)/2 | Θ(n²) |
| 1² + 2² + … + n² | n(n+1)(2n+1)/6 | Θ(n³) |
| 1 + 2 + 4 + … + 2ᵏ | 2ᵏ⁺¹ − 1 | Θ(2ᵏ) — **aakhri term haavi** |
| n + n/2 + n/4 + … + 1 | < 2n | Θ(n) — **pehla term haavi** |
| 1 + 1/2 + 1/3 + … + 1/n (harmonic, Hₙ) | ≈ ln n + 0.577 | Θ(log n) |
| log 1 + log 2 + … + log n = log(n!) | ≈ n log n − n | Θ(n log n) |

**Geometric-series ki samajh:** jab terms ek constant se guna hote rehte hain, to sum
sabse bade term se haavi hota hai. Badhte (×2) → aakhri term. Ghatte (÷2) → pehla term.

---

<a id="3-counting-operations"></a>
## 3. Operations ginna

📄 Udaharan: `examples/01_counting_operations.c`

> 🏠 **Asli zindagi ka udaharan:** ek teacher n answer sheets check karti hai.
> - Har sheet ek baar padhne mein n units kaam → **O(n)**.
> - Nakal pakadne ke liye **har sheet ko har doosri sheet se** milane mein lagbhag n²/2 comparisons → **O(n²)**.
>   40 students ke saath 780 comparisons. 400 students ke saath 79,800. Das guna students matlab
>   100 guna kaam.

Chalo ek baar theek-theek ginte hain, taaki dikhe ki Big-O kahan se aata hai.

```c
int sum(const int *a, int n) {
    int s = 0;                    // 1
    for (int i = 0; i < n; i++)   // init 1, compare n+1, increment n
        s += a[i];                // n
    return s;                     // 1
}
```

Kul = 1 + 1 + (n+1) + n + n + 1 = **3n + 4**.

n = 1,000,000 ke liye ye 3,000,004 hai. `+4` bematlab hai, aur `3` is par nirbhar hai ki humne kise
"ek operation" kaha. Maayne ye rakhta hai ki **n double karne se kaam double hota hai**. Ye linear growth hai: **O(n)**.

```c
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (a[i] + a[j] == target) c++;
```

Andar ki body (n−1) + (n−2) + … + 1 + 0 = **n(n−1)/2 = 0.5n² − 0.5n** baar chalti hai.
n double karne se kaam lagbhag 4 guna hota hai. Ye quadratic growth hai: **O(n²)**.

> Asal mein hum kabhi har operation nahi ginte. Hum **sabse andar ka, sabse zyada chalne wala statement** dhoondhte hain
> aur ginte hain wo kitni baar chalta hai. Wahi ginti complexity *hai*.

---

## 4. Order of growth

📄 Udaharan: `examples/02_growth_table.c`

> 🏠 **Asli zindagi ka udaharan:** 10 lakh naamon wali chhapi hui telephone directory mein ek naam dhoondhna.
> - **O(n):** page 1 se padhte jao jab tak na mile. Ye 10 lakh naam tak ho sakta hai.
> - **O(log n):** beech mein kholo aur tay karo naam left half mein hai ya right mein, phir dohrao.
>   Lagbhag 20 baar dekhna.
> - **O(1):** kisi ne pehle hi bata diya "page 734, line 12".

Sabse tez (best) se sabse dheeme (worst) tak:

| Order | Naam | Example | n = 10⁶, 10⁹ ops/s par |
|-------|------|---------|----------------------|
| O(1) | constant | array index, stack par push | turant |
| O(log log n) | double log | interpolation search (average) | turant |
| O(log n) | logarithmic | binary search, balanced BST operations | turant |
| O(√n) | square root | trial division se prime check | turant |
| O(n) | linear | linear search, array par ek pass | 1 ms |
| O(n log n) | linearithmic | merge sort, heap sort | 20 ms |
| O(n²) | quadratic | bubble sort, saare pairs | ~17 minute |
| O(n³) | cubic | naive matrix multiplication, Floyd-Warshall | ~31 saal |
| O(2ⁿ) | exponential | saare subsets, naive Fibonacci | n ≈ 40–50 ke baad namumkin |
| O(n!) | factorial | saare permutations | n ≈ 12 ke baad namumkin |

```
n 10 se 1000 hone par kaam kaise badhta hai (100x bada input):

  O(1)        1          ->  1               (koi badlav nahi)
  O(log n)    3.3        ->  10              (x3)
  O(n)        10         ->  1,000           (x100)
  O(n log n)  33         ->  10,000          (x300)
  O(n²)       100        ->  1,000,000       (x10,000)
  O(2ⁿ)       1,024      ->  1e301           (namumkin)
```

Chhote n ke liye constants ek "bure" algorithm ko tez bana sakte hain (n < 100 ke liye 100n vs n²). Isi liye
asli libraries chhote sub-arrays ke liye insertion sort par switch karti hain. **Bade n ke liye growth hamesha jeetti hai.**

---

## 5. Asymptotic notation

> 🏠 **Asli zindagi ka udaharan:** office jaane ka aapka roz ka safar.
> - **Big-O** (upper bound): "isme kabhi 60 minute se **zyada** nahi lagta". Sabse bure ke baare mein vaada.
> - **Big-Ω** (lower bound): "isme kabhi 20 minute se **kam** nahi lagta, khaali sadak par bhi".
> - **Big-Θ** (tight bound): "hamesha **lagbhag** 40 minute lagte hain, ek constant factor upar-neeche".
>
> Teeno *growth* batate hain, isliye constant factors (20% tez bus) ignore kiye jaate hain.

```mermaid
flowchart LR
    F["aapka function f(n)"] --> Q{"bade n ke liye<br/>g(n) se tulna"}
    Q -- "f c·g(n) se NEECHE rehta hai" --> O["f = O(g)<br/>upper bound"]
    Q -- "f c·g(n) se UPAR rehta hai" --> W["f = Ω(g)<br/>lower bound"]
    Q -- "f c1·g(n) aur c2·g(n) ke BEECH hai" --> T["f = Θ(g)<br/>tight bound"]
```

"Asymptotic" ka matlab "jab n bahut bada ho jaaye tab kya hota hai". Hum paanch notations use karte hain.

<a id="big-o-upper-bound-grows-at-most-as-fast-as"></a>
### Big-O: upper bound ("zyada se zyada itni tezi se badhta hai")

> **f(n) = O(g(n))** agar aise constants **c > 0** aur **n₀ ≥ 1** hon ki
> **saare n ≥ n₀ ke liye f(n) ≤ c · g(n)**.

Shabdon mein: kisi point n₀ ke baad, f kabhi g ke ek constant guna se aage nahi jaata.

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
         n₀   (n₀ ke baad, f c·g ke neeche rehta hai)
```

**Example proof:** f(n) = 3n² + 5n + 2. Dikhao f(n) = O(n²).
n ≥ 1 ke liye: 5n ≤ 5n² aur 2 ≤ 2n². Isliye 3n² + 5n + 2 ≤ 3n² + 5n² + 2n² = **10n²**.
**c = 10, n₀ = 1** chuno. ∎

**Galat saabit karne ka example:** n³ = O(n²)? Hamein n³ ≤ c·n² chahiye, yaani saare bade n ke liye n ≤ c.
Ye kisi bhi constant c ke liye galat hai (n = c + 1 lo). Isliye **n³ ≠ O(n²)**.

Big-O ek *upper bound* hai, isliye ye sab sach hain: n = O(n), n = O(n²), n = O(2ⁿ).
Riwaaz ke hisaab se hum hamesha **sabse kasi** bound batate hain, wahi kaam ki hai.

<a id="big-ω-omega-lower-bound-grows-at-least-as-fast-as"></a>
### Big-Ω (Omega): lower bound ("kam se kam itni tezi se badhta hai")

> **f(n) = Ω(g(n))** agar aise c > 0 aur n₀ hon ki **saare n ≥ n₀ ke liye f(n) ≥ c · g(n)**.

Example: saare n ≥ 1 ke liye 3n² + 5n + 2 ≥ 3n², isliye ye Ω(n²) hai (c = 3).

Ek mashhoor tathya: **comparison par adharit koi bhi sorting algorithm worst case mein Ω(n log n) comparisons leta hai**
(Phase 5 samjhata hai kyun).

<a id="big-θ-theta-tight-bound-grows-exactly-as-fast-as"></a>
### Big-Θ (Theta): tight bound ("bilkul itni hi tezi se badhta hai")

> **f(n) = Θ(g(n))** agar f(n) = O(g(n)) **aur** f(n) = Ω(g(n)).
> Doosre shabdon mein, n ≥ n₀ ke liye c₁·g(n) ≤ f(n) ≤ c₂·g(n).

3n² + 5n + 2 = Θ(n²), kyunki n ≥ 1 ke liye 3n² ≤ f(n) ≤ 10n².

> **Note:** roz ki baatchit (aur interviews) mein log "O(n²)" bolte hain jab unka matlab Θ(n²) hota hai.
> Ye course bhi yahi karta hai. Exams mein sahi wala use karo.

<a id="little-o-and-little-ω-strict-bounds"></a>
### Little-o aur little-ω: sakht bounds

- **f = o(g)**: f g se **sakhti se dheere** badhta hai, yaani f(n)/g(n) → 0. Example: n = o(n²), par n² ≠ o(n²).
- **f = ω(g)**: f **sakhti se tez** badhta hai, yaani f(n)/g(n) → ∞. Example: n² = ω(n).

<a id="limit-test-quick-way-to-compare-two-functions"></a>
### Limit test (do functions compare karne ka tez tareeka)

L = lim (n→∞) f(n)/g(n) nikaalo:

| L | Nateeja |
|---|------------|
| 0 | f = o(g), isliye f = O(g) par Θ nahi |
| constant, 0 < L < ∞ | f = Θ(g) |
| ∞ | f = ω(g), isliye f = Ω(g) par Θ nahi |

Example: f = n log n, g = n² → (n log n)/n² = (log n)/n → 0, isliye n log n = o(n²).

<a id="analogy"></a>
### Upma

| Notation | Numbers compare karne jaisa |
|----------|------------------------|
| f = O(g) | f ≤ g |
| f = Ω(g) | f ≥ g |
| f = Θ(g) | f = g |
| f = o(g) | f < g |
| f = ω(g) | f > g |

---

<a id="6-simplification-rules"></a>
## 6. Saral karne ke niyam

1. **Constant factors hatao:** 5n² → n², n/2 → n, 100 → 1.
2. **Sirf haavi term rakho:** n³ + 1000n² + n log n → n³.
3. **Ek ke baad ek code jodta hai:** O(f) phir O(g) ka kharcha O(f + g) = O(max(f, g)).
   n ka loop aur uske baad n² ka loop O(n²) hai.
4. **Nested code guna hota hai:** O(f) loop jiski body O(g) ki ho, wo O(f · g) hai.
5. **Log ke base maayne nahi rakhte:** O(log₂ n) = O(log₁₀ n) = O(log n).
6. **Exponential base MAAYNE rakhte hain:** 2ⁿ = O(3ⁿ), par **3ⁿ ≠ O(2ⁿ)**, kyunki 3ⁿ/2ⁿ = 1.5ⁿ → ∞.
   Isi tarah 2²ⁿ = 4ⁿ ≠ O(2ⁿ), jabki 2ⁿ⁺¹ = 2·2ⁿ = O(2ⁿ).
7. **Polynomial powers maayne rakhte hain:** n² ≠ O(n^1.99).
8. **Kai input sizes alag rehte hain:** n rows aur m columns par loop O(n·m) hai, O(n²) nahi.

Yaad karne ka kram (har ek agle ka o() hai):

```
1 < log log n < log n < log² n < √n < n < n log n < n² < n³ < 2ⁿ < 3ⁿ < n! < nⁿ
```

---

<a id="7-analysing-loops"></a>
## 7. Loops ka analysis

📄 Udaharan: `examples/03_loop_patterns.c` (har pattern ginta hai aur formula print karta hai)

**Kisi bhi loop ke liye kadam-dar-kadam tareeka:**

```mermaid
flowchart TD
    A["Sabse andar ka statement dhoondho"] --> B{"Loop variable<br/>kaise badalta hai?"}
    B -- "i++ ya i += c" --> C["lagbhag n/c iterations<br/>O(n)"]
    B -- "i *= c ya i /= c" --> D["lagbhag log n iterations<br/>O(log n)"]
    B -- "i*i n tak" --> E["lagbhag √n iterations<br/>O(√n)"]
    B -- "i = i*i" --> F["lagbhag log log n<br/>O(log log n)"]
    C --> G{"Kya ye loop kisi<br/>doosre loop ke andar hai?"}
    D --> G
    E --> G
    F --> G
    G -- Nahi --> H["Ek ke baad ek loops: JODO,<br/>sabse bada rakho"]
    G -- Haan --> I{"Kya andar ki ginti<br/>bahar ke variable par nirbhar hai?"}
    I -- Nahi --> J["Gintiyan GUNA karo"]
    I -- Haan --> K["Bahar ke loop par JOD likho<br/>aur saral karo<br/>(triangular, geometric, harmonic)"]
```

> 🏠 **Pattern 9 (O(n) jaal) ke liye asli zindagi ka udaharan:** aapke paas n kaam hain. Din 1 par saare n karte ho, din 2 par
> unmein se aadhe, din 3 par chauthai, aur aage. Kul n + n/2 + n/4 + … < 2n hai, jo n × (dinon ki sankhya) *nahi* hai.

Niyam hai: **pata karo sabse andar ka statement kitni baar chalta hai.**

| # | Pattern | Ginti | Complexity |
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

<a id="how-to-derive-pattern-5-i--2"></a>
### Pattern 5 (`i *= 2`) kaise nikaalein

k iterations ke baad i = 2ᵏ. Loop tab rukta hai jab 2ᵏ ≥ n, yaani k ≥ log₂ n. Isliye ye lagbhag log₂ n baar chalta hai.
**Koi bhi loop jismein variable ek constant se guna ya bhaag hota hai, O(log n) baar chalta hai.**

<a id="how-to-derive-pattern-9-the-classic-trap"></a>
### Pattern 9 (classic jaal) kaise nikaalein

Bahar ka loop log n baar chalta hai, isliye "log n × n = n log n" jawab dene ka mann karta hai. Par andar ka
loop *i* baar chalta hai, aur i ghatta hai: n + n/2 + n/4 + … + 1 < 2n. Ghatti geometric series
apne pehle term se haavi hoti hai, isliye kul **O(n)** hai.

<a id="how-to-derive-pattern-10-harmonic"></a>
### Pattern 10 (harmonic) kaise nikaalein

Har i ke liye andar ka loop n/i baar chalta hai: n(1 + 1/2 + 1/3 + … + 1/n) = n · Hₙ ≈ n ln n → **O(n log n)**.
Ye pattern Sieve of Eratosthenes (Phase 2) mein aata hai, jo aur bhi behtar hai: O(n log log n).

<a id="how-to-derive-pattern-12-i--i--i"></a>
### Pattern 12 (`i = i * i`) kaise nikaalein

i ki values 2, 2², 2⁴, 2⁸, …, 2^(2ᵏ) hoti hain. Ye tab rukta hai jab 2^(2ᵏ) ≥ n → 2ᵏ ≥ log n → k ≥ log log n.

### While loops

Poochho: **har iteration mein kaunsi maatra badalti hai, aur kitni?**

```c
int l = 0, r = n - 1;
while (l < r) {
    if (cond) l++; else r--;
}
```

Har iteration gap r − l ko theek 1 se ghatata hai, aur ye n − 1 se shuru hota hai. Isliye zyada se zyada n
iterations → O(n). Ye *two-pointer* technique hai (Phase 3).

<a id="dependent-loops-write-the-sum"></a>
### Dependent loops: jod likho

Jab bounds ek doosre par nirbhar hon, ginti ko jod ki tarah likho aur saral karo:

```c
for (i = 0; i < n; i++)
    for (j = 0; j < i * i; j++)   // i² iterations
        work();
```

Σ i² (i 0 se n−1 tak) ≈ n³/3 → **O(n³)**.

<a id="loops-with-break"></a>
### `break` wale loops

`break` sirf kaam ghata sakta hai, isliye loop ki poori ginti phir bhi ek valid **upper bound** hai. Kasi
bound ke liye worst-case input ka analysis karo, yaani wo jismein break jitna ho sake der se ho.

---

<a id="8-best-average-and-worst-case"></a>
## 8. Best, average aur worst case

📄 Udaharan: `examples/05_best_avg_worst.c`

> 🏠 **Asli zindagi ka udaharan:** bag ki 10 jebon mein apni chaabi dhoondhna, ek-ek jeb karke.
> - **Best case:** pehli hi jeb mein mil gayi. 1 check.
> - **Worst case:** aakhri jeb mein hai, ya ghar par chhod aaye. 10 checks.
> - **Average case:** agar har jeb ki sambhavna barabar ho, to lagbhag 5.5 checks.
>
> Jab aap kisi se vaada karte ho "10 checks mein dhoondh lunga", to aap **worst case** bata rahe ho. Wahi
> number hum aam taur par batate hain.

*Same n* ke liye, alag inputs alag samay le sakte hain. n elements mein `key` ka linear search:

| Case | Input | Comparisons | Complexity |
|------|-------|-------------|------------|
| **Best** | key index 0 par | 1 | O(1) |
| **Worst** | key aakhri ya gayab | n | O(n) |
| **Average** | key kisi bhi index par barabar sambhav | (1 + 2 + … + n)/n = (n+1)/2 | O(n) |

- **Worst case** wahi hai jo hum aam taur par batate hain. Ye ek *guarantee* hai: isse dheema kabhi nahi ho sakta.
- **Average case** ke liye ek maanyata chahiye ki inputs kaise bante hain (jaise "saare kram barabar sambhav").
- **Best case** akele kam hi kaam ka hai. Already-sorted input par insertion sort ka O(n) hona ek mashhoor apvaad hai.

> ⚠️ Do ideas ko mat milao. Best/worst/average batate hain hum **kaunsa input** dekh rahe hain.
> O/Ω/Θ batate hain hum **kis tarah ka bound** de rahe hain. Aap worst case ke liye Θ bound bata sakte ho
> ("linear search ka worst case Θ(n) hai"), ya average case ke liye O bound, waghaira.

**Quick sort** (Phase 5) classic case hai jahan ye alag hote hain: average O(n log n), worst O(n²).

---

## 9. Space complexity

📄 Udaharan: `examples/09_recursion_space.c`

> 🏠 **Asli zindagi ka udaharan:** recursion logon ki ek chain se madad maangne jaisa hai. Aap A se poochhte ho, A B se poochhta hai,
> B C se… Chain mein har koi jawab wapas aane tak **intezaar** karta hai (ek kursi gherta hai).
> Chain mein 10,000 log hon to 10,000 kursiyan chahiye, bhale hi har koi bahut kam kaam kare. Wo kursiyan
> **stack frames** hain, aur kursiyan khatam ho jaana **stack overflow** hai.

Space complexity = algorithm ko n ke function ki tarah kitni **extra memory** chahiye.

- **Auxiliary space:** input ke alawa memory. Ye hum aam taur par batate hain.
- **Total space:** input + auxiliary.

| Code | Auxiliary space |
|------|-----------------|
| kuch variables (`int i, sum`) | O(1) |
| `malloc(n * sizeof(int))` | O(n) |
| `malloc(n * n * sizeof(int))` | O(n²) |
| depth d ka recursion, har frame O(1) | **O(d)** (call stack!) |

<a id="recursion-uses-stack-space"></a>
### Recursion stack space use karta hai

Har pending call return hone tak apna stack frame zinda rakhta hai:

```c
long long sum_rec(int n) { return n == 0 ? 0 : n + sum_rec(n - 1); }
```

```
sum_rec(4) intezaar mein
  sum_rec(3) intezaar mein
    sum_rec(2) intezaar mein
      sum_rec(1) intezaar mein
        sum_rec(0) 0 return karta hai      <- max depth = n + 1 frames
```

Ye **O(n) space** hai, bhale hi koi `malloc` na dikhe. Iterative loop version O(1) hai.
Linux par default stack lagbhag 8 MB hai, isliye kuch laakh frames ki recursion depth crash kar sakti hai
**stack overflow** (segfault) ke saath.

| Recursion | Depth | Space |
|-----------|-------|-------|
| linear (n → n−1) | n | O(n) |
| aadha karna (n → n/2) | log n | O(log n) |
| naive Fibonacci (do calls) | n (ek samay par sirf ek branch active) | O(n), bhale hi time O(2ⁿ) hai |

**Time–space trade-off:** hum aksar samay bachane ke liye memory kharch karte hain. Memoised Fibonacci O(n) space se
O(2ⁿ) time se O(n) par aata hai. Hash tables O(1) lookups ke liye extra memory use karte hain.

---

<a id="10-analysing-recursion"></a>
## 10. Recursion ka analysis

📄 Udaharan: `examples/08_recursion_counting.c`, `examples/14_hanoi_exponential.c`

**Naive `fib(4)` ka recursion tree.** Dohraya kaam dekho: `fib(2)` do baar aur `fib(1)` teen baar nikala jaata hai.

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

Is tree ke nodes ginne se calls ki sankhya milti hai. Jo tree baar baar 2 mein bant-ta hai wo exponentially badhta hai.

Recursive function ke liye hum ek **recurrence relation** likhte hain: ek equation jo T(n) ko
chhote inputs par T ke roop mein batata hai.

**Nuskha:**
1. T(n) = (recursive calls ki sankhya) × T(har call ka size) + (calls ke bahar kiya kaam).
2. Ek base case jodo: T(chhota) = O(1).

| Code ka roop | Recurrence |
|------------|------------|
| `f(n) { work O(1); f(n-1); }` | T(n) = T(n−1) + O(1) |
| `f(n) { loop O(n); f(n-1); }` | T(n) = T(n−1) + O(n) |
| `f(n) { O(1); f(n/2); }` (binary search) | T(n) = T(n/2) + O(1) |
| `f(n) { f(n/2); f(n/2); merge O(n); }` (merge sort) | T(n) = 2T(n/2) + O(n) |
| `f(n) { f(n-1); f(n-1); }` (Hanoi) | T(n) = 2T(n−1) + O(1) |
| `fib(n) = fib(n-1) + fib(n-2)` | T(n) = T(n−1) + T(n−2) + O(1) |

<a id="common-recurrences--memorise-this-table"></a>
### Aam recurrences — ye table yaad karo

| Recurrence | Hal | Example algorithm |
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

<a id="11-solving-recurrences"></a>
## 11. Recurrences hal karna

<a id="method-1-iteration-unrolling--back-substitution"></a>
### Tareeka 1: Iteration (kholna / back-substitution)

Tab tak substitute karte raho jab tak pattern na dikhe, phir base case daalo.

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

<a id="method-2-recursion-tree"></a>
### Tareeka 2: Recursion tree

Calls ko tree ki tarah banao, har node par kiya kaam likho, har level jodo, phir levels jodo.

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

levels = log₂ n + 1, har ek ka kharcha n  →  T(n) = Θ(n log n)
```

**T(n) = T(n/3) + T(2n/3) + n:** har poora level ab bhi n jodta hai. Sabse lamba raasta
(hamesha 2n/3 wali branch) mein log₃/₂ n levels hain → **Θ(n log n)**. (Master Theorem ise
nahi sambhal sakta kyunki subproblems alag size ke hain.)

**Tree kya batata hai:**
- Level ke kharche **barabar** → kul = (har level ka kharcha) × (levels ki sankhya).
- Level ke kharche **geometrically ghatte** → root haavi.
- Level ke kharche **geometrically badhte** → leaves haavi.

Ye teen sthitiyan bilkul Master Theorem ke teen cases hain.

<a id="method-3-substitution-guess-and-prove-by-induction"></a>
### Tareeka 3: Substitution (andaaza lagao aur induction se saabit karo)

Roop ka andaaza lagao, phir induction se saabit karo. Example: T(n) = 2T(n/2) + n. Andaaza T(n) ≤ c·n log₂ n.
Maano ye n/2 ke liye sahi hai:
T(n) ≤ 2·c(n/2)log₂(n/2) + n = c·n(log₂ n − 1) + n = c·n log₂ n − cn + n ≤ c·n log₂ n jab c ≥ 1. ∎

<a id="change-of-variables"></a>
### Variables badalna

T(n) = 2T(√n) + log n. Maano m = log₂ n, to n = 2ᵐ aur √n = 2^(m/2). S(m) = T(2ᵐ) define karo:
S(m) = 2S(m/2) + m → S(m) = Θ(m log m) → **T(n) = Θ(log n · log log n)**.

---

<a id="12-the-master-theorem"></a>
## 12. Master Theorem

> 🏠 **Asli zindagi ka udaharan:** ek manager project ko team mein baant-ta hai. Har sub-team apna hissa phir baant-ti hai, aur
> aage. Kul mehnat ya to **sabse neeche ke workers** se haavi hoti hai (case 1: wo bahut saare hain),
> **har level par barabar** bat-ti hai (case 2), ya **top manager** ke apne baantne aur jodne ke kaam
> se haavi hoti hai (case 3).

```mermaid
flowchart TD
    A["T(n) = a·T(n/b) + f(n)"] --> B{"Kya saare subproblems<br/>same size n/b ke hain,<br/>a aur b constants?"}
    B -- Nahi --> X["Master Theorem lagu NAHI hota<br/>recursion tree / iteration use karo"]
    B -- Haan --> C["c* = log_b(a) nikaalo<br/>f(n) ko n^c* se compare karo"]
    C --> D{"f(n) vs n^c*"}
    D -- "f polynomially CHHOTA hai" --> E["Case 1<br/>T(n) = Θ(n^c*)"]
    D -- "f barabar n^c* · log^k n" --> F["Case 2<br/>T(n) = Θ(n^c* · log^(k+1) n)"]
    D -- "f polynomially BADA hai<br/>(aur regularity sahi hai)" --> G["Case 3<br/>T(n) = Θ(f(n))"]
```

Is roop ke divide-and-conquer recurrences ke liye

> **T(n) = a · T(n/b) + f(n)**, jahan a ≥ 1 aur b > 1

- **a** = subproblems ki sankhya
- **n/b** = har subproblem ka size
- **f(n)** = recursive calls ke bahar ka kaam (baantna + jodna)

**Critical exponent** **c\* = log_b a** nikaalo, aur f(n) ko **n^(c\*)** se compare karo (jo recursion tree ki leaves ki sankhya hai):

| Case | Shart | Result | Matlab |
|------|-----------|--------|---------|
| 1 | kisi ε > 0 ke liye f(n) = O(n^(c\* − ε)) (f polynomially chhota) | **T(n) = Θ(n^(c\*))** | leaves haavi |
| 2 | f(n) = Θ(n^(c\*) · logᵏ n), k ≥ 0 | **T(n) = Θ(n^(c\*) · logᵏ⁺¹ n)** | har level barabar |
| 3 | f(n) = Ω(n^(c\* + ε)) **aur** kisi k < 1 ke liye a·f(n/b) ≤ k·f(n) (regularity) | **T(n) = Θ(f(n))** | root haavi |

<a id="simplified-version-when-fn--θnᵈ"></a>
### Saral version (jab f(n) = Θ(nᵈ))

d ko log_b a se compare karo:

| | Result |
|---|---|
| d < log_b a | Θ(n^(log_b a)) |
| d = log_b a | Θ(nᵈ log n) |
| d > log_b a | Θ(nᵈ) |

<a id="worked-examples"></a>
### Hal kiye examples

| Recurrence | a, b, f | log_b a | Case | Jawab |
|------------|---------|---------|------|--------|
| T(n) = 2T(n/2) + n | 2, 2, n | 1 | 2 (d = 1) | Θ(n log n) |
| T(n) = T(n/2) + 1 | 1, 2, 1 | 0 | 2 (d = 0) | Θ(log n) |
| T(n) = 4T(n/2) + n | 4, 2, n | 2 | 1 (1 < 2) | Θ(n²) |
| T(n) = 4T(n/2) + n² | 4, 2, n² | 2 | 2 | Θ(n² log n) |
| T(n) = 4T(n/2) + n³ | 4, 2, n³ | 2 | 3 (3 > 2) | Θ(n³) |
| T(n) = 8T(n/2) + n² | 8, 2, n² | 3 | 1 | Θ(n³) (naive matrix multiplication) |
| T(n) = 7T(n/2) + n² | 7, 2, n² | ≈ 2.81 | 1 | Θ(n^2.81) (Strassen) |
| T(n) = 3T(n/2) + n | 3, 2, n | ≈ 1.585 | 1 | Θ(n^1.585) (Karatsuba) |
| T(n) = 2T(n/2) + n log n | 2, 2, n log n | 1 | 2, k = 1 ke saath | Θ(n log² n) |
| T(n) = 3T(n/4) + n log n | 3, 4, n log n | ≈ 0.79 | 3 | Θ(n log n) |
| T(n) = 2T(n/4) + √n | 2, 4, √n | 0.5 | 2 | Θ(√n log n) |

<a id="when-the-master-theorem-does-not-apply"></a>
### Master Theorem kab lagu NAHI hota

- **Ghatane wale recurrences:** T(n) = T(n−1) + n. Subproblem n/b nahi hai. Iteration use karo.
- **Asamaan bantwara:** T(n) = T(n/3) + T(2n/3) + n. Recursion tree use karo.
- **a < 1**, ya a jo constant nahi (jaise T(n) = n·T(n/2)).
- **f(n) cases ke beech ke gap mein aata hai:** jaise T(n) = 2T(n/2) + n/log n. Ye n se polynomially chhota nahi aur k ≥ 0 wale case 2 mein fit nahi hota. (Jawab: Θ(n log log n), recursion tree se mila.)

<a id="master-theorem-for-decreasing-functions-bonus"></a>
### Ghatte functions ke liye master theorem (bonus)

T(n) = a·T(n − b) + f(n), jahan f(n) = O(nᵏ):

| a | Result |
|---|--------|
| a < 1 | O(nᵏ) |
| a = 1 | O(nᵏ⁺¹) |
| a > 1 | O(nᵏ · a^(n/b)) |

Jaanch: T(n) = T(n−1) + n → a = 1, k = 1 → O(n²) ✓. T(n) = 2T(n−1) + 1 → a = 2, k = 0 → O(2ⁿ) ✓.

---

## 13. Amortised analysis

📄 Udaharan: `examples/10_amortized_vector.c`

> 🏠 **Asli zindagi ka udaharan:** ek ghar bijli ke ₹500 mahina bharta hai, par saal mein ek baar ₹6,000 ka bada
> maintenance bill bhi bharta hai. Sirf us ek mahine ko dekho to kharcha bahut lagta hai. Saal bhar mein baantein to ye
> sirf ₹500 mahina jodta hai: yahi **amortised** kharcha hai. Dynamic array ka kabhi-kabhi mehnga resize wahi saalana bill hai.

```mermaid
flowchart LR
    P1["push: kharcha 1"] --> P2["push: kharcha 1"] --> P3["push: BHARA<br/>n elements copy<br/>(mehnga, par kabhi-kabhi)"] --> P4["push: kharcha 1"] --> P5["push: kharcha 1"] --> P6["... agla resize sirf<br/>n aur pushes ke baad"]
```

Kuch operations aam taur par saste hote hain par **kabhi-kabhi mehnge**. Amortised analysis
**worst case mein, operations ke poore sequence par har operation ka ausat kharcha** deta hai. Koi
probability shaamil nahi: ye har sequence ke liye guarantee hai.

<a id="the-dynamic-array-from-phase-0"></a>
### Dynamic array (Phase 0 se)

Jab array bhar jaata hai, `push` double jagah allocate karke sab copy karta hai. Wo ek push
O(n) leta hai. Par ye kitni baar hota hai?

Capacity 1 se shuru karke, copies size 1, 2, 4, 8, …, n tak par hoti hain:
```
kul copies = 1 + 2 + 4 + ... + n/2 + n  <  2n
n pushes ka kul kaam  <  n (writes) + 2n (copies) = 3n
har push ka amortised kharcha  <  3  =  O(1)
```

Example mein naapa gaya (n = 100,000):

| Badhne ki policy | Har push par copies | Amortised kharcha |
|---------------|-----------------|----------------|
| har baar +1 | ~50,000 | O(n) ❌ |
| har baar +100 | ~500 | O(n) ❌ (sirf 100× behtar) |
| ×2 | ~1.3 | **O(1)** ✅ |
| ×1.5 | ~2.8 | **O(1)** ✅ |

**Mukhya sabak:** capacity mein constant jodna har push par O(n) hai. Constant se **guna** karna
O(1) amortised hai.

<a id="three-formal-methods-overview"></a>
### Teen formal tareeke (jhalak)

1. **Aggregate method:** n operations ka kul kharcha T(n) nikaalo aur n se bhaag do. (Jo upar kiya.)
2. **Accounting (banker's) method:** har saste operation se thoda extra charge karo (jaise push ke 3 sikke:
   1 write ke liye, aur 2 bachaye jaate hain). Bache sikke baad mein mehngi copies ka bhugtan karte hain.
   Jab tak bank balance kabhi negative na ho, charge ek valid amortised kharcha hai.
3. **Potential method:** data structure ki ek "potential energy" Φ define karo (jaise Φ = 2·size − capacity).
   Amortised kharcha = asli kharcha + ΔΦ. Mehnge operations potential chhodte hain, aur saste use banate hain.

**Ek aur classic, binary counter:** binary counter badhane par kuch peeche ke 1 → 0 palat-te hain
aur ek 0 → 1. Ek increment log n bits palat sakta hai, par n increments par bit 0 n baar palat-ta hai,
bit 1 n/2 baar, bit 2 n/4 baar, aur aage, kul 2n se kam. Isliye ye O(1) amortised hai.
(Problem 31 dekho.)

Baad ke upyog: multi-pop wala stack, path compression wala Union-Find (Phase 10), splay trees (Phase 13).

---

<a id="14-measuring-real-time"></a>
## 14. Asli samay naapna

📄 Udaharan: `examples/06_timing_clock.c`, `examples/04_linear_vs_binary_search.c`

**Doubling experiment ek prakriya ki tarah:**

```mermaid
flowchart TD
    A["n itna bada chuno ki<br/>run kam se kam 0.1 s le"] --> B["time(n) naapo"]
    B --> C["time(2n) naapo"]
    C --> D["ratio = time(2n) / time(n)"]
    D --> E{"ratio lagbhag kitna?"}
    E -- "1" --> F["O(1) ya O(log n)"]
    E -- "2" --> G["O(n)<br/>(2 se thoda zyada: O(n log n))"]
    E -- "4" --> H["O(n²)"]
    E -- "8" --> I["O(n³)"]
```

```c
#include <time.h>
clock_t start = clock();
algorithm(n);
double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;
```

<a id="the-doubling-experiment"></a>
### Doubling experiment

Code ko n, 2n, 4n, 8n ke liye chalao aur **ratio** time(2n)/time(n) dekho:

| Ratio | Complexity shayad |
|-------|------------------------|
| ≈ 1 | O(1) ya O(log n) |
| ≈ 2 | O(n) |
| 2 se thoda upar (≈ 2.1–2.2) | O(n log n) |
| ≈ 4 | O(n²) |
| ≈ 8 | O(n³) |
| n +1 badhne par badhta hai | exponential |

(Aam taur par, 2ᵏ ka ratio matlab O(nᵏ).) Example ka naapa gaya output:

```
O(n) loop:     ratios 1.69  2.00  1.99  1.93
O(n^2) loop:   ratios 3.74  3.79  3.78  4.15
```

<a id="tips-for-reliable-timing"></a>
### Bharosemand timing ke tips

- Input sizes itne bade lo ki run kam se kam 0.1 s le. Chhoti timings zyadatar shor hain.
- Timing ke waqt `-O2` se compile karo, par pakka karo ki compiler bina use ka kaam delete na kare (results ek `volatile` variable mein rakho).
- Naap dohrao aur minimum ya median lo.
- Fixed random seed (`srand(42)`) use karo taaki har run same data use kare.

---

<a id="15-from-constraints-to-complexity"></a>
## 15. Constraints se complexity tak

```mermaid
flowchart TD
    A["Constraints mein sabse bada n<br/>padho"] --> B{"n kitne tak?"}
    B -- "lagbhag 10" --> C["O(n!)<br/>saare kram try karo"]
    B -- "lagbhag 20" --> D["O(2^n)<br/>saare subsets try karo"]
    B -- "lagbhag 500" --> E["O(n³)"]
    B -- "lagbhag 5,000" --> F["O(n²)"]
    B -- "lagbhag 10^6" --> G["O(n log n)<br/>sort, heap, binary search"]
    B -- "lagbhag 10^8" --> H["O(n)<br/>ek pass"]
    B -- "10^12 ya zyada" --> I["O(√n), O(log n), O(1)<br/>ganit, binary search"]
```

Programming problems n par seemayein dete hain. Ek aam computer lagbhag **10⁸ simple operations per
second** karta hai, aur aam time limit 1–2 second hoti hai. Isliye constraint batata hai ki aapko kaunsi complexity
chahiye, **kuch bhi design karne se pehle**:

| Max n | Chalne layak complexity | Aam techniques |
|-------|----------------------|--------------------|
| n ≤ 10–12 | O(n!), O(n · n!) | saare permutations, backtracking |
| n ≤ 20–25 | O(2ⁿ), O(n · 2ⁿ) | saare subsets, bitmask DP |
| n ≤ 100 | O(n⁴) | |
| n ≤ 500 | O(n³) | Floyd-Warshall, interval DP |
| n ≤ 5,000 | O(n²) | 2D DP, saare pairs |
| n ≤ 10⁶ | O(n log n) | sorting, heaps, binary search, segment trees |
| n ≤ 10⁸ | O(n) | ek pass, two pointers, prefix sums |
| n ≤ 10¹⁸ | O(log n), O(√n), O(1) | jawab par binary search, fast power, ganit |

**Example:** "n ≤ 2 × 10⁵". O(n²) = 4 × 10¹⁰ operations, jo bahut hi dheema hai. Aapko O(n log n)
ya behtar chahiye, isliye sorting, binary search, heap ya hashing ke baare mein socho.

---

<a id="16-common-mistakes-and-hidden-costs"></a>
## 16. Aam galtiyan aur chhupe kharche

📄 Udaharan: `examples/12_hidden_costs.c`, `examples/13_prime_check_sqrt.c`

1. **Loops ke andar library calls.** `for (i = 0; i < strlen(s); i++)` har iteration par O(n) `strlen` bulata hai,
   isliye loop O(n²) hai. Aur jaal: loop mein `strcat`, array ke aage insert karna,
   loops ke andar bade structs by value bhejna.
2. **"Do loops matlab O(n²)".** Sirf *nested* loops guna hote hain. Ek ke baad ek loops jodte hain.
3. **"Loop ke andar loop matlab O(n²)".** Tab nahi jab andar ka loop log n ho (pattern 7), ya jab
   andar ka kul kaam seemit ho (pattern 9, two pointers).
4. **Ginne wala variable n nahi hai.** `for (i = 1; i < n; i *= 2)` mein loop log n baar chalta hai, n nahi.
5. **Space complexity batate waqt recursion stack bhool jaana.**
6. **Recursive function ko same argument se do baar bulana.** `power(x, n/2) * power(x, n/2)` deta hai
   T(n) = 2T(n/2) + 1 = O(n), O(log n) ki jagah. Result ek variable mein rakho (example 11).
7. **Input ki value vs size.** Trial division `is_prime(n)` *value* n mein O(√n) hai. Par input
   size digits ki sankhya hai, lagbhag log n, isliye algorithm input size mein exponential hai.
   Aise algorithms **pseudo-polynomial** kehlate hain. Ye phir knapsack DP (O(n·W)) mein milega.
8. **Bahut badi sankhyaon par arithmetic ka kharcha ignore karna.** C mein `int` aur `long long` operations O(1) hain.
   Big-number arithmetic (64 bits mein na aane jitne digits) nahi.
9. **Input size ke naam milana.** V vertices aur E edges wale graph ke liye O(V + E) likho, O(n) nahi.

---

## 17. Complexity cheat sheet

| Operation / Algorithm | Time | Space |
|-----------------------|------|-------|
| Index se array access | O(1) | — |
| Linear search | O(n) | O(1) |
| Binary search (sorted) | O(log n) | O(1) iterative |
| Dynamic array push (amortised) | O(1) | — |
| Array ke aage insert/delete | O(n) | — |
| Linked list head par insert | O(1) | — |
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
| Graph par BFS / DFS | O(V + E) | O(V) |
| Binary heap ke saath Dijkstra | O((V + E) log V) | O(V) |
| Floyd-Warshall | O(V³) | O(V²) |
| n items ke saare subsets | O(2ⁿ) | |
| n items ke saare permutations | O(n!) | |

Course ke end tak aap har row samajh jaoge. Is table par baar baar wapas aao.

---

## 18. Phase 1 checklist

- [ ] Samjhao hum seconds naapne ki jagah operations kyun ginte hain
- [ ] 1 se nⁿ tak growth hierarchy bolo
- [ ] O, Ω aur Θ ki formal definitions do, aur spasht c aur n₀ ke saath 3n² + 5n + 2 = Θ(n²) saabit karo
- [ ] Saabit karo ki n³ ≠ O(n²) aur 3ⁿ ≠ O(2ⁿ)
- [ ] Samjhao log ke base kyun maayne nahi rakhte par exponential base kyun rakhte hain
- [ ] Saare 12 loop patterns ek nazar mein pehchano, geometric (O(n)) aur harmonic (O(n log n)) jaal samet
- [ ] Linear search ka best, average aur worst case batao
- [ ] Recursive function ki max depth se uski space complexity nikaalo
- [ ] Kisi bhi recursive function ka recurrence likho
- [ ] Recurrences ko iteration aur recursion tree se hal karo
- [ ] Master Theorem ke teeno cases lagao, aur jaano kab ye lagu nahi hota
- [ ] Samjhao ×2 growth O(1) amortised kyun hai par +k growth kyun nahi
- [ ] Timings se complexity ka andaaza lagane ke liye doubling experiment use karo
- [ ] n ≤ 10⁵ jaise constraint ko target complexity mein badlo
- [ ] Loops ke andar chhupi O(n) calls pakdo
- [ ] `problems/PROBLEMS.md` ke 37 mein se kam se kam 30 problems hal karo

**Agla:** Phase 2 — Math & Bit Manipulation.
