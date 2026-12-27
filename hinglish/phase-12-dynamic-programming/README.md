# Phase 12 — Dynamic Programming

> **Is phase ka lakshya:** woh problems hal karna seekhna jo greedy nahi kar sakta aur brute force ke liye bahut dheemi hain.
> **Dynamic programming (DP)** = recursion + memory: problem ko **overlapping** subproblems mein todo, har ek ko
> **ek baar** hal karo, aur jawab store karo. Tum ek fixed **5-step recipe** seekhoge, dono style (memoization aur tabulation),
> memory kaise kam karein, asli solution kaise dobara banayein (sirf uski value nahi), aur bade DP families:
> 1-D, knapsack, sequences (LIS, LCS, edit distance), grids, intervals, bitmasks, digits, trees, state machines
> aur probability.
>
> **Andaazit samay:** 3 hafte. Yahi woh phase hai jo "DSA jaanta hai" ko "kathin problems hal kar sakta hai" se alag karta hai.
>
> **Pehle se zaroori:** Phase 4 (recursion), Phase 11 (greedy, D&C: aur woh kabhi-kabhi kyun fail hote hain).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-12-dynamic-programming/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions, har ek brute force se jaancha gaya
└── Makefile             <- make / make test / make clean
```

Har program apne DP ko chhote random inputs par ek **exhaustive search** se compare karta hai.
Woh brute force pehle likhna DP dhoondhne ka sabse achha tareeka hai: brute force **hi** recursion hai,
aur DP woh recursion plus memory hai.

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Idea**
1. [Dynamic programming kya hai?](#1-what-is-dp)
2. [5-step DP recipe](#2-the-recipe)
3. [Memoization vs tabulation](#3-memo-vs-table)
4. [Solution dobara banana](#4-rebuilding)
5. [Memory bachana](#5-saving-memory)

**Part B — DP families**

6. [1-D DP aur counting](#6-one-d-dp)
7. [Coin change: min, combinations, sequences](#7-coin-change)
8. [0/1 knapsack](#8-knapsack)
9. [Unbounded aur bounded knapsack](#9-unbounded-knapsack)
10. [Longest increasing subsequence](#10-lis)
11. [LCS aur edit distance](#11-lcs-and-edit-distance)
12. [Grid DP](#12-grid-dp)
13. [Interval DP](#13-interval-dp)
14. [Bitmask DP](#14-bitmask-dp)
15. [Digit DP](#15-digit-dp)
16. [Tree DP](#16-tree-dp)
17. [State-machine DP](#17-state-machine-dp)
18. [State badalna: egg drop](#18-changing-the-state)
19. [Probability aur expected value](#19-probability)

**Part C — Sab kuch saath jodna**

20. [State kaise dhoondhein](#20-finding-the-state)
21. [DP vs greedy vs D&C vs backtracking](#21-dp-vs-others)
22. [Saaraansh aur aam bugs](#22-summary-and-common-bugs)
23. [Phase 12 checklist](#23-phase-12-checklist)

---

# Part A — Idea

<a id="1-what-is-dp"></a>
## 1. DP kya hai?

📄 Udaharan: `examples/01_fibonacci_four_ways.c`

```c
long long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
```

`fib(32)` **7,049,155** calls karta hai. Kyun? `fib(30)` `fib(31)` ke andar nikalta hai aur phir seedhe `fib(32)` se bhi.
Wahi chhote sawaal baar-baar puchhe jaate hain.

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

Har jawab pehli baar likh lo, aur `fib(32)` **63** calls leta hai. Yahi dynamic programming hai.

DP tab kaam karta hai jab problem mein yeh **dono** hon:

| Property | Matlab |
|----------|---------|
| **Optimal substructure** | best jawab chhote subproblems ke best jawabon se banta hai |
| **Overlapping subproblems** | wahi subproblems baar-baar aate hain (warna saada D&C kaafi hai) |

> 🏠 **Asli zindagi ka udaharan:** lamba maths paper hal karta student har sub-question ka jawab margin mein likhta hai.
> Jab baad ke sawaal ko "question 3(b) ki value" chahiye, woh use dobara hal karne ki jagah padh leta hai.

---

<a id="2-the-recipe"></a>
## 2. Recipe

📄 Udaharan: `examples/02_climbing_stairs.c`

**Har** DP problem ke liye yeh paanch kadam use karo. Coding se pehle unhe likh lo.

```mermaid
flowchart LR
    S["1. STATE<br/>dp[...] ka matlab kya hai?"] --> T["2. TRANSITION<br/>chhote states se dp"]
    T --> B["3. BASE CASES<br/>sabse chhote states"]
    B --> O["4. ORDER<br/>dependencies pehle nikaalo"]
    O --> A["5. ANSWER<br/>kaun sa state?"]
```

1 ya 2 ke steps se seedhiyan chadhna:

| Kadam | Climbing stairs |
|------|-----------------|
| state | `dp[i]` = step i par khade hone ke tareekon ki sankhya |
| transition | `dp[i] = dp[i-1] + dp[i-2]` (**aakhri move** 1-step tha ya 2-step) |
| base | `dp[0] = 1` (neeche hone ka ek tareeka: kuch mat karo) |
| order | i = 1, 2, …, n |
| answer | `dp[n]` |

> 💡 Transition lagbhag hamesha yeh puchhne se aata hai **"aakhri decision kya tha?"** ya **"pehle item ke saath
> main kya karun?"**. Phir us sawaal ke har sambhav jawab ko cover karo.

---

## 3. Memo vs table

| | Memoization (top-down) | Tabulation (bottom-up) |
|--|-------------------------|------------------------|
| kaise | saada recursion plus ek `memo[]` check | loops jo `dp[]` ko dependency kram mein bharte hain |
| likhna | sabse aasaan: brute force mein bas memory jodo | tumhe fill order nikaalna padta hai |
| nikaale gaye states | sirf jo sach mein chahiye | saare |
| recursion depth | stack overflow kar sakta hai (gehri chains) | koi nahi |
| memory tricks (rolling rows) | mushkil | aasaan |
| speed | function-call overhead | aam taur par tez, cache-friendly |

**Aam workflow:** brute-force recursion likho, memoization jodo, test karo, phir agar speed ya kam memory
chahiye to table mein badlo. Yahan har udaharan testing ke liye ek brute force rakhta hai.

> ⚠️ Memo arrays ko aisi value se initialise karo jo **kabhi** asli jawab na ho sake, jaise −1 (`memset(memo, -1, ...)`),
> aur 0 se nahi agar 0 ek valid jawab hai.

---

<a id="4-rebuilding"></a>
## 4. Dobara banana

Table **value** deta hai, par logon ko aam taur par **solution** chahiye: kaun se items, kaun sa path, kaun se edits.
Do standard tareeke hain:
1. **Table par ulta chalo:** har state par check karo kis transition ne uski value banayi.
   Knapsack mein, agar `dp[i][c] != dp[i-1][c]`, item i liya gaya tha.
2. **Choice store karo** (`choice[a]`, `split[i][j]`, `parent[]`) bharte samay, phir use follow karo.

Udaharan 03 (use hue coins), 04 (knapsack items), 05 (rod pieces), 06 (ek asli LIS), 07 (ek asli LCS),
08 (edit script), 11 (bracketing) aur 13 (TSP tour) sab apne solutions dobara banate hain.

> 💡 Space-optimised table (§5) se dobara nahi bana sakte, kyunki purani rows chali gayi. Poora table rakho, ya
> choices store karo, jab tumhe khud solution chahiye.

---

<a id="5-saving-memory"></a>
## 5. Memory bachana

Agar row i sirf row i−1 use karti hai, **do rows** rakho, ya **ek row** bhi:

```mermaid
flowchart TD
    Q{"dp[i][c] sirf row i-1 use karta hai?"} -- Haan --> R["2 rows rakho: prev, cur"]
    R --> O{"sirf dp[i-1][c] aur dp[i-1][c - w] use karta hai?"}
    O -- Haan --> One["EK row:<br/>0/1 knapsack -> c NEECHE ki taraf loop<br/>unbounded -> c UPAR ki taraf loop"]
    Q -- Nahi --> K["poora table rakho"]
```

| Problem | Poora table | Optimised |
|---------|-----------|-----------|
| Fibonacci | O(n) | O(1): do variables |
| knapsack | O(nW) | O(W): ek row |
| LCS lambai | O(mn) | O(min(m, n)): do rows |
| grid paths | O(RC) | O(C): ek row |

---

# Part B — DP families

## 6. One-D DP

`dp[i]` kuch pehle ki values par nirbhar karta hai:

| Problem | Transition |
|---------|-----------|
| climbing stairs | `dp[i] = dp[i-1] + dp[i-2]` |
| house robber (koi do paas ke ghar nahi) | `dp[i] = max(dp[i-1], dp[i-2] + money[i])` |
| decode ways ("12" → AB ya L) | `dp[i] = (one digit valid ? dp[i-1]) + (two digits valid ? dp[i-2])` |
| word break | `dp[i] = OR over j < i of (dp[j] && s[j..i) in dict)` |
| max subarray (Kadane) | `best_end[i] = max(a[i], best_end[i-1] + a[i])` |
| max product subarray | max aur min **dono** track karo (negative unhe palat deta hai) |

---

## 7. Coin change

📄 Udaharan: `examples/03_coin_change_dp.c`

Phase 11 ne coins {1, 3, 4} ke liye greedy ko fail hote dikhaya. DP koi bhi coin set sambhaal leta hai:

| Sawaal | Transition | Loop kram |
|----------|-----------|-----------|
| sabse kam coins | `best[a] = 1 + min(best[a - c])` | koi bhi |
| **combinations** ki sankhya (1+2 = 2+1) | `dp[a] += dp[a - c]` | **coins bahar**, amounts andar |
| **sequences** ki sankhya (1+2 ≠ 2+1) | `dp[a] += dp[a - c]` | **amounts bahar**, coins andar |

> ⚠️ Code ki line wahi hai. Sirf do loops ka kram alag hai, aur jawab alag hain: {1, 2, 5} ke saath amount 5 ke liye
> 4 combinations aur 9 sequences hain. Yeh ek classic interview jaal hai.

---

## 8. Knapsack

📄 Udaharan: `examples/04_knapsack_01.c`

**0/1 knapsack:** (weight, value) wale n items, capacity W, har item zyada se zyada ek baar.

```
dp[i][c] = max( dp[i-1][c],                       // item i chhodo
                dp[i-1][c - w[i]] + v[i] )        // item i lo (agar w[i] <= c)
```

```mermaid
flowchart LR
    S["dp[i][c]"] --> K["item i chhodo<br/>dp[i-1][c]"]
    S --> T["item i lo<br/>dp[i-1][c - w] + v"]
    K --> M["max"]
    T --> M
```

- Time O(nW). Yeh **pseudo-polynomial** hai: W = 10⁵ ke liye theek, W = 10¹⁸ ke liye bekaar.
- **Ek row:** `c` ko W se w[i] tak **neeche** loop karo, taaki `dp[c - w]` mein ab bhi pichhli row ki value ho.
- Knapsack pattern ummeed se zyada cover karta hai: subset sum (value = weight, sawaal haan/nahi hai),
  barabar aadhon mein partition, +/− signs ke saath target sum, aur 2-D capacities (ones-and-zeroes).

> 🏠 **Asli zindagi ka udaharan:** 7 kg cabin bag mein sabse kaam ki cheezein bharna; fixed budget mein projects chunna.

**Bitsets ke saath subset sum** (udaharan 10): pahunchne laayak sums ko bits ki tarah rakho aur `bits |= bits << x` karo.
Yeh har CPU operation mein 64 sums process karta hai, jo C mein bada speed-up hai.

---

## 9. Unbounded knapsack

📄 Udaharan: `examples/05_unbounded_knapsack_rod.c`

| Variant | Har item | c par one-row loop |
|---------|-----------|---------------------|
| 0/1 | zyada se zyada ek baar | **neeche ki taraf** |
| unbounded | kitni bhi baar | **upar ki taraf** (dp[c − w] mein pehle se item i ho sakta hai) |
| bounded (k copies) | zyada se zyada k[i] baar | 1, 2, 4, … copies mein todo ("binary splitting"), phir 0/1 |

**Rod cutting** unbounded knapsack hai: lambai L ka tukda price[L] mein bikta hai, isliye
`best[n] = max over L of price[L] + best[n − L]`.

---

## 10. LIS

📄 Udaharan: `examples/06_lis.c`

**Longest increasing subsequence.** Iska contiguous hona zaroori nahi.

| Tareeka | Idea | Time |
|--------|------|------|
| DP | `dp[i]` = **i par khatam** hone wala LIS = 1 + max dp[j] jahan j < i aur a[j] < a[i]; jawab = saare dp[i] ka **max** | O(n²) |
| patience sorting | `tails[k]` = lambai k+1 ke increasing subsequence ki sabse chhoti sambhav aakhri value; har x ko usmein binary-search karo | O(n log n) |

```
x:      10   9   2   5   3   7   101  18
tails:  10 → 9 → 2 → 2,5 → 2,3 → 2,3,7 → 2,3,7,101 → 2,3,7,18      lambai 4
```

`tails` khud LIS **nahi** hai. Asli wala dobara banane ke liye parent links (indices) rakho.
Sambandhit problems: Russian-doll envelopes (chaalaaki se sort, phir LIS), LIS ki sankhya, pairs ki sabse lambi chain,
aur non-decreasing subsequences (`upper_bound` use karo).

---

<a id="11-lcs-and-edit-distance"></a>
## 11. LCS aur edit distance

📄 Udaharan: `examples/07_lcs.c`, `examples/08_edit_distance.c`

Do strings ka matlab **prefixes** se indexed ek 2-D table: `dp[i][j]` `a[0..i)` aur `b[0..j)` ke baare mein hai.

```mermaid
flowchart TD
    Q{"a[i-1] == b[j-1]?"} -- Haan --> D["dp[i-1][j-1] use karo<br/>(LCS: +1, edit: +0)"]
    Q -- Nahi --> C["teen padosiyon ko jodo:<br/>dp[i-1][j] (a se hatao)<br/>dp[i][j-1] (b se hatao)<br/>dp[i-1][j-1] (replace)"]
```

| Problem | Characters match | Characters alag | Base |
|---------|---------|---------|------|
| **LCS** | `dp[i-1][j-1] + 1` | `max(dp[i-1][j], dp[i][j-1])` | 0 |
| **edit distance** | `dp[i-1][j-1]` | `1 + min(replace, delete, insert)` | `dp[i][0] = i`, `dp[0][j] = j` |
| shortest common supersequence | LCS se: m + n − LCS | — | — |
| distinct subsequences (ginti) | `dp[i-1][j-1] + dp[i-1][j]` | `dp[i-1][j]` | `dp[i][0] = 1` |
| wildcard / regex matching | (text prefix, pattern prefix) par boolean dp | — | khaali pattern sirf khaali text se match karta hai |

> 🏠 **Asli zindagi ka udaharan:** `git diff` (do files ki lines ka LCS), "kya aapka matlab tha…?" sujhaane wale spell-checkers
> (edit distance), aur DNA comparison.

---

## 12. Grid DP

📄 Udaharan: `examples/09_grid_paths.c`

Sirf right ya neeche chalte hue, har cell upar wale aur left wale cell par nirbhar karta hai:

```
ways[r][c] = ways[r-1][c] + ways[r][c-1]       (obstacle par 0)
cost[r][c] = grid[r][c] + min(cost[r-1][c], cost[r][c-1])
```

Jaanch: bina obstacles ke, ways = C(R+C−2, R−1). Doosre grid DPs mein 1s ka sabse bada square
(`1 + min(left, up, diagonal)`), dungeon game (exit se **ulta** bharo), aur cherry pickup
(do walkers ek saath chalte hain, isliye state (step, r1, r2) hai) shaamil hain.

---

## 13. Interval DP

📄 Udaharan: `examples/11_matrix_chain.c`, `examples/12_palindrome_dp.c`

**State:** `dp[i][j]` = range i..j ka best jawab. **Transition:** range ke andar split point k, ya **aakhir** mein
sambhala jaane wala element, chuno. **Order:** interval **lambai** se, sabse chhota pehle.

```mermaid
flowchart TD
    A["dp[i][j]"] --> K["i..j-1 mein har split k try karo"]
    K --> L["dp[i][k]"]
    K --> R["dp[k+1][j]"]
    K --> C["+ unhe jodne ki cost"]
    L --> M["k par min / max lo"]
    R --> M
    C --> M
```

| Problem | "k" ka matlab |
|---------|----------------|
| matrix-chain order | aakhri multiplication k par baantta hai |
| burst balloons | balloon k (i, j) mein **aakhir** mein phoota |
| stick kaatne ki minimum cost | range mein pehla cut |
| longest palindromic subsequence | dono ends match karo, ya ek chhodo |
| palindrome partitioning (min cuts) | aakhri palindrome tukda i par shuru hota hai |
| stone game (do players) | left ya right end lo |

Cost aam taur par O(n³) hai. Matrix chain ke liye kram bahut maayne rakhta hai: ((A1 A2) A3) ki cost 4500 hai, aur A1(A2 A3) ki 27000.

---

## 14. Bitmask DP

📄 Udaharan: `examples/13_bitmask_tsp.c`

Jab n ≤ ~20, items ka ek **set** ek integer mein aa jaata hai: bit i set matlab item i set mein hai.

**Travelling salesman (Held-Karp):** `dp[mask][v]` = city 0 se sabse chhota path jo exact `mask` ki cities
visit karta hai aur v par khatam hota hai.

```
dp[mask | 1<<u][u] = min(dp[mask][v] + d[v][u])     har u ke liye jo mask mein nahi
```

Cost O(2ⁿ · n²) hai. 15 cities ke liye yeh lagbhag 7 million steps hai, brute force ke 87 billion orders ke mukaable.
Doosre bitmask problems: assignment problem (n workers, n jobs), "saare nodes visit karo" (Phase 10),
aur k barabar-sum groups mein baantna.

> 🔧 Phase 2 ki bit tricks yahan zaroori hain: `mask >> i & 1`, `mask | 1 << i`, `mask & (mask − 1)`, `__builtin_popcount`.

---

## 15. Digit DP

📄 Udaharan: `examples/14_digit_dp.c`

Sawaal: "[0, N] mein kitne numbers mein property P hai?" jahan N 10¹⁸ tak, isliye tum un par loop nahi kar sakte.
N ke digits par **left se** chalo state **(position, ab tak ki jaankari, tight)** ke saath:
- `tight` = ab tak ke saare digits N ke digits ke barabar, isliye agla digit zyada se zyada N ka digit ho sakta hai
- ek baar chhota digit rakh diya to tum **free** ho: tab se 0–9
- kuch problems ko `started` bhi chahiye, kyunki leading zeros asli digits nahi hain

Sirf non-tight states memoise karo (tight path ek single path hai). Range [L, R] ke liye count(R) − count(L − 1) nikaalo.

> 🏠 **Asli zindagi ka udaharan:** ek range mein kisi niyam ko satisfy karne wale valid registration numbers ya meter readings ginna.

---

## 16. Tree DP

📄 Udaharan: `examples/15_tree_dp.c`

Har node ko uske children se nikaalo (post-order), aksar **har node par do values** ke saath:

```
take[v] = w[v] + Σ skip[child]                 (v chuna: children nahi ho sakte)
skip[v] = Σ max(take[child], skip[child])      (v nahi chuna: children free hain)
```

> 🏠 **Asli zindagi ka udaharan:** "company party". Kul maza maximise karne ke liye employees ko bulao, par koi bhi
> apne direct boss ke saath nahi aata. Yeh org-chart tree mein maximum-weight independent set hai.

Doosre tree DPs: minimum vertex cover, tree diameter (Phase 9), aur **rerooting** (har node se distances ka sum,
problem 34): ek pass neeche aur ek pass upar.

---

## 17. State-machine DP

📄 Udaharan: `examples/16_stock_state_machine.c`

Har din tum kuch **states** mein se ek mein hote ho, aur DP har state ke liye best value rakhta hai:

```mermaid
flowchart LR
    F["FREE<br/>(koi share nahi)"] -- "buy: -price" --> H["HOLD"]
    H -- "sell: +price - fee" --> C["COOL<br/>(abhi becha)"]
    C -- "agle din" --> F
    F -- "aaram" --> F
    H -- "aaram" --> H
```

Stock problems (unlimited trades, ek fee, ek cooldown, zyada se zyada K trades) sirf **states aur arrows** mein alag hain.

> 🔧 **Embedded nazariya:** yeh ek finite state machine hai (jaisi tum firmware mein likhte ho) jiske har state se ek "ab tak ki best cost"
> judi hai. Communication receivers mein Viterbi decoder bhi aise hi kaam karta hai.

---

<a id="18-changing-the-state"></a>
## 18. State badalna

📄 Udaharan: `examples/17_egg_drop.c`

**Egg drop:** k ande aur n floors ke saath, sabse ooncha safe floor dhoondhne ke liye worst-case drops ki minimum sankhya nikaalo.

| State | Transition | Cost |
|-------|-----------|------|
| `E[k][n]` = zaroori drops | `1 + min over x of max(E[k-1][x-1], E[k][n-x])` | O(k n²) |
| `f[m][k]` = m drops ke saath sambhaale ja sakne wale floors | `f[m-1][k-1] + 1 + f[m-1][k]` | O(k · answer) |

Doosra version "3 ande, 10⁹ floors" (1818 drops) turant jawab deta hai. **Seekh:** agar DP bahut dheema hai, roles
badalkar dekho: jawab ko index banao aur kuch aur ko stored value.

---

## 19. Probability

📄 Udaharan: `examples/18_probability_dp.c`

- **Distributions:** `ways[i][s]` = i dice ka total s aane ke tareekon ki sankhya. Integers se gino, aakhir mein bhaag do.
- **Expected value:** E = Σ P(outcome) × (cost + E[next state]). Agar states ek DAG banate hain, use kram se bharo.
  Agar woh loop karte hain (random walk), tumhe equations ka system milta hai: use hal karo, ya converge hone tak iterate karo.
- Udaharan 18 har formula ko random numbers wale simulation se check karta hai.

---

# Part C — Sab kuch saath jodna

<a id="20-finding-the-state"></a>
## 20. State dhoondhna

```mermaid
flowchart TD
    P["problem"] --> A{"input ek array/string hai,<br/>decisions left se right?"}
    A -- Haan --> A1["dp[i] = prefix (ya suffix) i ka jawab<br/>chhota extra jodo: aakhri choice, use hua count..."]
    P --> B{"do strings/arrays?"}
    B -- Haan --> B1["dono ke prefixes par dp[i][j]"]
    P --> C{"capacity ke andar subset chunna?"}
    C -- Haan --> C1["dp[i][capacity]  (knapsack)"]
    P --> D{"sub-range ka jawab,<br/>use todkar?"}
    D -- Haan --> D1["intervals par dp[i][j]"]
    P --> E{"n <= 20, 'kaun se use hue'?"}
    E -- Haan --> E1["dp[mask][...]"]
    P --> F{"N tak numbers ginna?"}
    F -- Haan --> F1["digit DP (pos, tight, ...)"]
    P --> G{"tree?"}
    G -- Haan --> G1["dp[node][kuch states]"]
```

**State mein woh sab hona chahiye jis par bhavishya nirbhar karta hai, aur usse zyada kuch nahi.** Agar do alag histories ek hi
state tak le jaati hain par baad mein alag decisions chahiye, to tumhari jaankari adhoori hai. Use state mein jodo.
Agar state space bahut bada hai, ek samajhdaar state dhoondho (§18).

---

<a id="21-dp-vs-others"></a>
## 21. DP vs doosre

| Technique | Kab use karein | Udaharan |
|-----------|----------|---------|
| greedy | ek locally best choice saabit roop se surakshit hai | activity selection, Huffman |
| divide & conquer | subproblems **independent** hain | merge sort, closest pair |
| **DP** | subproblems **overlap** karte hain aur tumhe saare choices par best/count chahiye | knapsack, edit distance |
| backtracking | tumhe **saare** solutions chahiye, ya constraints jatil hain aur DP state bahut bada hoga | N-queens, sudoku |

| Phase 11 ka problem jahan greedy fail hota hai | Yahan DP solution |
|------------------------------|------------------|
| coin change, koi bhi coins | udaharan 03 |
| 0/1 knapsack | udaharan 04 |
| weighted activity selection | problem 38 |

---

<a id="22-summary-and-common-bugs"></a>
## 22. Saaraansh aur aam bugs

| Family | State | Time |
|--------|-------|------|
| 1-D | dp[i] | O(n)–O(n²) |
| knapsack | dp[i][c] → dp[c] | O(nW) |
| LIS | dp[i], ya tails[] | O(n²), O(n log n) |
| LCS / edit | dp[i][j] | O(mn) |
| grid | dp[r][c] | O(RC) |
| interval | dp[i][j] + ek split | O(n³) |
| bitmask | dp[mask][v] | O(2ⁿ n²) |
| digit | (pos, info, tight) | O(digits · info · 10) |
| tree | dp[v][k] | O(n) |

| Bug | Sudhaar |
|-----|-----|
| 0 valid jawab hone par bhi memo 0 se initialise | −1 ya alag "computed" flag use karo |
| galat base case (ginti mein 1 ki jagah dp[0] = 0) | "kuch na karne ke kitne tareeke?" 1 hai |
| galat kram mein bharna (bina bhari cell use karna) | check: kya har dependency pehle aati hai? |
| 0/1 knapsack loop upar ja raha hai | neeche jao (upar = unbounded) |
| combinations vs sequences ki gadbad | coins bahar = combinations |
| jab kahin bhi khatam ho sakta hai (LIS) tab dp[n−1] se jawab padhna | saare i par max lo |
| INF + cost overflow | jodne se pehle INF check karo; `long long` aur INF ≈ 10¹⁸ / 4 use karo |
| counting overflow | har addition par `% MOD` use karo |
| string index aur dp index ke beech off-by-one | dp[i] lambai i ke prefix ke baare mein hai, yaani character i−1 |
| state mein jaankari adhoori | use jodo (aakhri choice, use hua count, tight, ...) |
| state bahut bada | state badlo (egg drop), ya bitsets / rolling rows use karo |

---

## 23. Phase 12 checklist

- [ ] Overlapping subproblems aur optimal substructure samjhao; recursion ko memoization aur phir table mein badlo
- [ ] Naye problems par 5-step recipe (state, transition, base, order, answer) laagu karo
- [ ] Table ya stored choices se solution (items, path, edit script) dobara banao
- [ ] Rolling rows se memory kam karo; jaano kab loop ki disha maayne rakhti hai
- [ ] 1-D DP: stairs, house robber, decode ways, word break, max product
- [ ] Coin change: min, combinations, sequences (aur loop kram kyun maayne rakhta hai)
- [ ] 0/1, unbounded aur bounded knapsack; subset sum (bitsets ke saath) aur partition
- [ ] O(n²) aur O(n log n) mein LIS, reconstruction ke saath
- [ ] LCS, edit distance, distinct subsequences, wildcard/regex matching
- [ ] Grid DP, interval DP (matrix chain, burst balloons, palindromes)
- [ ] Bitmask DP (TSP), digit DP, tree DP (rerooting samet), state-machine DP
- [ ] State badalkar dheeme DP ko behtar karo (egg drop); probability aur expectation DPs
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 13 — Advanced topics.
