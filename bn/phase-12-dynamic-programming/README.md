# Phase 12 — Dynamic Programming

> **এই phase-এর লক্ষ্য:** সেই সমস্যা সমাধান শেখা যা greedy পারে না আর brute force-এ খুব ধীর।
> **Dynamic programming (DP)** = recursion + memory: সমস্যাকে **overlapping** subproblem-এ ভাঙো, প্রতিটি
> **একবার** সমাধান করো, আর উত্তর store করো। তুমি একটি নির্দিষ্ট **5-step recipe** শিখবে, দুই ধরন (memoization আর tabulation),
> মেমরি কীভাবে কমাবে, আসল solution কীভাবে পুনর্গঠন করবে (শুধু মান নয়), আর বড় DP family:
> 1-D, knapsack, sequence (LIS, LCS, edit distance), grid, interval, bitmask, digit, tree, state machine
> আর probability।
>
> **আনুমানিক সময়:** 3 সপ্তাহ। এই phase-ই "DSA জানে" আর "কঠিন সমস্যা সমাধান করতে পারে"-কে আলাদা করে।
>
> **পূর্বশর্ত:** Phase 4 (recursion), Phase 11 (greedy, D&C: আর কেন মাঝে মাঝে fail করে)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-12-dynamic-programming/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি solution, প্রতিটি brute force দিয়ে যাচাই
└── Makefile             <- make / make test / make clean
```

প্রতিটি program তার DP-কে ছোট random input-এ একটি **exhaustive search**-এর সাথে তুলনা করে।
সেই brute force আগে লেখাই DP খোঁজার সেরা উপায়: brute force **নিজেই** recursion,
আর DP হলো সেই recursion সাথে memory।

---

<a id="table-of-contents"></a>
## সূচিপত্র

**অংশ A — ভাবনা**
1. [Dynamic programming কী?](#1-what-is-dp)
2. [5-step DP recipe](#2-the-recipe)
3. [Memoization বনাম tabulation](#3-memo-vs-table)
4. [Solution পুনর্গঠন](#4-rebuilding)
5. [মেমরি বাঁচানো](#5-saving-memory)

**অংশ B — DP family**

6. [1-D DP আর counting](#6-one-d-dp)
7. [Coin change: min, combination, sequence](#7-coin-change)
8. [0/1 knapsack](#8-knapsack)
9. [Unbounded আর bounded knapsack](#9-unbounded-knapsack)
10. [Longest increasing subsequence](#10-lis)
11. [LCS আর edit distance](#11-lcs-and-edit-distance)
12. [Grid DP](#12-grid-dp)
13. [Interval DP](#13-interval-dp)
14. [Bitmask DP](#14-bitmask-dp)
15. [Digit DP](#15-digit-dp)
16. [Tree DP](#16-tree-dp)
17. [State-machine DP](#17-state-machine-dp)
18. [State বদলানো: egg drop](#18-changing-the-state)
19. [Probability আর expected value](#19-probability)

**অংশ C — সব একসাথে জোড়া**

20. [State কীভাবে খুঁজবে](#20-finding-the-state)
21. [DP বনাম greedy বনাম D&C বনাম backtracking](#21-dp-vs-others)
22. [সারসংক্ষেপ আর সাধারণ bug](#22-summary-and-common-bugs)
23. [Phase 12 checklist](#23-phase-12-checklist)

---

# অংশ A — ভাবনা

<a id="1-what-is-dp"></a>
## 1. DP কী?

📄 উদাহরণ: `examples/01_fibonacci_four_ways.c`

```c
long long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
```

`fib(32)` **7,049,155**টি call করে। কেন? `fib(30)` `fib(31)`-এর ভেতরে বের হয় আর আবার সরাসরি `fib(32)` থেকেও।
একই ছোট প্রশ্ন বারবার জিজ্ঞাসা করা হয়।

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

প্রতিটি উত্তর প্রথমবার লিখে রাখো, তাহলে `fib(32)` **63**টি call নেয়। এটাই dynamic programming।

DP কাজ করে যখন সমস্যায় এই **দুটোই** থাকে:

| বৈশিষ্ট্য | অর্থ |
|----------|---------|
| **Optimal substructure** | সেরা উত্তর ছোট subproblem-এর সেরা উত্তর থেকে তৈরি |
| **Overlapping subproblems** | একই subproblem বারবার আসে (নইলে সাধারণ D&C যথেষ্ট) |

> 🏠 **বাস্তব জীবনের উদাহরণ:** লম্বা অঙ্কের পেপার সমাধান করা ছাত্র প্রতিটি sub-question-এর উত্তর margin-এ লেখে।
> পরের প্রশ্নে "question 3(b)-এর মান" লাগলে সে আবার সমাধান না করে পড়ে নেয়।

---

<a id="2-the-recipe"></a>
## 2. Recipe

📄 উদাহরণ: `examples/02_climbing_stairs.c`

**প্রতিটি** DP সমস্যায় এই পাঁচটি ধাপ ব্যবহার করো। Coding-এর আগে লিখে নাও।

```mermaid
flowchart LR
    S["1. STATE<br/>dp[...]-এর মানে কী?"] --> T["2. TRANSITION<br/>ছোট state থেকে dp"]
    T --> B["3. BASE CASES<br/>ক্ষুদ্রতম state"]
    B --> O["4. ORDER<br/>dependency আগে বের করো"]
    O --> A["5. ANSWER<br/>কোন state?"]
```

1 বা 2 ধাপে সিঁড়ি ওঠা:

| ধাপ | Climbing stairs |
|------|-----------------|
| state | `dp[i]` = step i-তে দাঁড়ানোর উপায়ের সংখ্যা |
| transition | `dp[i] = dp[i-1] + dp[i-2]` (**শেষ move** 1-step বা 2-step ছিল) |
| base | `dp[0] = 1` (নিচে থাকার একটি উপায়: কিছু না করা) |
| order | i = 1, 2, …, n |
| answer | `dp[n]` |

> 💡 Transition প্রায় সবসময় এই প্রশ্ন থেকে আসে **"শেষ সিদ্ধান্ত কী ছিল?"** বা **"প্রথম item নিয়ে
> আমি কী করব?"**। তারপর সেই প্রশ্নের প্রতিটি সম্ভাব্য উত্তর cover করো।

---

<a id="3-memo-vs-table"></a>
## 3. Memo বনাম table

| | Memoization (top-down) | Tabulation (bottom-up) |
|--|-------------------------|------------------------|
| কীভাবে | সাধারণ recursion সাথে একটি `memo[]` যাচাই | loop যা `dp[]` dependency ক্রমে ভরে |
| লেখা | সবচেয়ে সহজ: brute force-এ শুধু memory যোগ করো | fill order বের করতে হয় |
| গণনা করা state | শুধু যা সত্যিই লাগে | সবগুলো |
| recursion depth | stack overflow হতে পারে (গভীর chain) | নেই |
| memory trick (rolling row) | কঠিন | সহজ |
| গতি | function-call overhead | সাধারণত দ্রুত, cache-friendly |

**সাধারণ workflow:** brute-force recursion লেখো, memoization যোগ করো, test করো, তারপর গতি বা কম মেমরি
লাগলে table-এ বদলাও। এখানে প্রতিটি উদাহরণ testing-এর জন্য একটি brute force রাখে।

> ⚠️ Memo array এমন মানে initialise করো যা **কখনো** আসল উত্তর হতে পারে না, যেমন −1 (`memset(memo, -1, ...)`),
> আর 0 দিয়ে নয় যদি 0 বৈধ উত্তর হয়।

---

<a id="4-rebuilding"></a>
## 4. পুনর্গঠন

Table **মান** দেয়, কিন্তু মানুষের সাধারণত **solution** লাগে: কোন item, কোন path, কোন edit।
দুটি standard উপায়:
1. **Table-এ উল্টো চলো:** প্রতিটি state-এ যাচাই করো কোন transition তার মান তৈরি করেছে।
   Knapsack-এ, যদি `dp[i][c] != dp[i-1][c]`, item i নেওয়া হয়েছিল।
2. **পছন্দ store করো** (`choice[a]`, `split[i][j]`, `parent[]`) ভরার সময়, তারপর অনুসরণ করো।

উদাহরণ 03 (ব্যবহৃত coin), 04 (knapsack item), 05 (rod piece), 06 (একটি আসল LIS), 07 (একটি আসল LCS),
08 (edit script), 11 (bracketing) আর 13 (TSP tour) সবাই তাদের solution পুনর্গঠন করে।

> 💡 Space-optimised table (§5) থেকে পুনর্গঠন করা যায় না, কারণ পুরোনো row চলে গেছে। পুরো table রাখো, বা
> পছন্দ store করো, যখন solution নিজেই লাগে।

---

<a id="5-saving-memory"></a>
## 5. মেমরি বাঁচানো

যদি row i শুধু row i−1 ব্যবহার করে, **দুটি row** রাখো, বা এমনকি **একটি row**:

```mermaid
flowchart TD
    Q{"dp[i][c] শুধু row i-1 ব্যবহার করে?"} -- হ্যাঁ --> R["2টি row রাখো: prev, cur"]
    R --> O{"শুধু dp[i-1][c] আর dp[i-1][c - w] ব্যবহার করে?"}
    O -- হ্যাঁ --> One["একটি row:<br/>0/1 knapsack -> c নিচের দিকে loop<br/>unbounded -> c ওপরের দিকে loop"]
    Q -- না --> K["পুরো table রাখো"]
```

| সমস্যা | পুরো table | Optimised |
|---------|-----------|-----------|
| Fibonacci | O(n) | O(1): দুটি variable |
| knapsack | O(nW) | O(W): একটি row |
| LCS দৈর্ঘ্য | O(mn) | O(min(m, n)): দুটি row |
| grid path | O(RC) | O(C): একটি row |

---

# অংশ B — DP family

## 6. One-D DP

`dp[i]` আগের কয়েকটি মানের ওপর নির্ভর করে:

| সমস্যা | Transition |
|---------|-----------|
| climbing stairs | `dp[i] = dp[i-1] + dp[i-2]` |
| house robber (পাশাপাশি দুটি বাড়ি নয়) | `dp[i] = max(dp[i-1], dp[i-2] + money[i])` |
| decode ways ("12" → AB বা L) | `dp[i] = (one digit valid ? dp[i-1]) + (two digits valid ? dp[i-2])` |
| word break | `dp[i] = OR over j < i of (dp[j] && s[j..i) in dict)` |
| max subarray (Kadane) | `best_end[i] = max(a[i], best_end[i-1] + a[i])` |
| max product subarray | max আর min **দুটোই** track করো (ঋণাত্মক তাদের উল্টে দেয়) |

---

## 7. Coin change

📄 উদাহরণ: `examples/03_coin_change_dp.c`

Phase 11 দেখিয়েছিল coin {1, 3, 4}-এ greedy fail করে। DP যেকোনো coin set সামলায়:

| প্রশ্ন | Transition | Loop ক্রম |
|----------|-----------|-----------|
| সবচেয়ে কম coin | `best[a] = 1 + min(best[a - c])` | যেকোনো |
| **combination**-এর সংখ্যা (1+2 = 2+1) | `dp[a] += dp[a - c]` | **coin বাইরে**, amount ভেতরে |
| **sequence**-এর সংখ্যা (1+2 ≠ 2+1) | `dp[a] += dp[a - c]` | **amount বাইরে**, coin ভেতরে |

> ⚠️ Code-এর লাইন একই। শুধু দুটি loop-এর ক্রম আলাদা, আর উত্তর আলাদা: {1, 2, 5}-সহ amount 5-এ
> 4টি combination আর 9টি sequence। এটি একটি চিরাচরিত interview ফাঁদ।

---

## 8. Knapsack

📄 উদাহরণ: `examples/04_knapsack_01.c`

**0/1 knapsack:** (weight, value)-সহ n-টি item, capacity W, প্রতিটি item সর্বোচ্চ একবার।

```
dp[i][c] = max( dp[i-1][c],                       // item i বাদ দাও
                dp[i-1][c - w[i]] + v[i] )        // item i নাও (যদি w[i] <= c)
```

```mermaid
flowchart LR
    S["dp[i][c]"] --> K["item i বাদ দাও<br/>dp[i-1][c]"]
    S --> T["item i নাও<br/>dp[i-1][c - w] + v"]
    K --> M["max"]
    T --> M
```

- সময় O(nW)। এটি **pseudo-polynomial**: W = 10⁵-এ ঠিক, W = 10¹⁸-এ অচল।
- **একটি row:** `c` W থেকে w[i] পর্যন্ত **নিচে** loop করো, যাতে `dp[c - w]`-এ এখনও আগের row-এর মান থাকে।
- Knapsack pattern প্রত্যাশার চেয়ে বেশি ঢাকে: subset sum (value = weight, প্রশ্ন হ্যাঁ/না),
  সমান অর্ধেকে partition, +/− চিহ্নসহ target sum, আর 2-D capacity (ones-and-zeroes)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** 7 kg cabin bag-এ সবচেয়ে দরকারি জিনিস ভরা; নির্দিষ্ট budget-এ project বাছা।

**Bitset-সহ subset sum** (উদাহরণ 10): পৌঁছনীয় sum bit হিসেবে রাখো আর `bits |= bits << x` করো।
এটি প্রতি CPU operation-এ 64টি sum process করে, যা C-তে বড় speed-up।

---

## 9. Unbounded knapsack

📄 উদাহরণ: `examples/05_unbounded_knapsack_rod.c`

| Variant | প্রতিটি item | c-তে one-row loop |
|---------|-----------|---------------------|
| 0/1 | সর্বোচ্চ একবার | **নিচের দিকে** |
| unbounded | যতবার খুশি | **ওপরের দিকে** (dp[c − w]-এ আগেই item i থাকতে পারে) |
| bounded (k copy) | সর্বোচ্চ k[i] বার | 1, 2, 4, … copy-তে ভাঙো ("binary splitting"), তারপর 0/1 |

**Rod cutting** হলো unbounded knapsack: L দৈর্ঘ্যের টুকরো price[L]-এ বিক্রি হয়, তাই
`best[n] = max over L of price[L] + best[n − L]`।

---

## 10. LIS

📄 উদাহরণ: `examples/06_lis.c`

**Longest increasing subsequence।** এটি contiguous হওয়া জরুরি নয়।

| পদ্ধতি | ভাবনা | সময় |
|--------|------|------|
| DP | `dp[i]` = **i-তে শেষ** হওয়া LIS = 1 + max dp[j] যেখানে j < i আর a[j] < a[i]; উত্তর = সব dp[i]-এর **max** | O(n²) |
| patience sorting | `tails[k]` = k+1 দৈর্ঘ্যের increasing subsequence-এর ক্ষুদ্রতম সম্ভাব্য শেষ মান; প্রতিটি x তাতে binary-search করো | O(n log n) |

```
x:      10   9   2   5   3   7   101  18
tails:  10 → 9 → 2 → 2,5 → 2,3 → 2,3,7 → 2,3,7,101 → 2,3,7,18      দৈর্ঘ্য 4
```

`tails` নিজে LIS **নয়**। আসলটি পুনর্গঠনে parent link (index) রাখো।
সম্পর্কিত সমস্যা: Russian-doll envelope (চতুরভাবে sort, তারপর LIS), LIS-এর সংখ্যা, pair-এর দীর্ঘতম chain,
আর non-decreasing subsequence (`upper_bound` ব্যবহার করো)।

---

<a id="11-lcs-and-edit-distance"></a>
## 11. LCS আর edit distance

📄 উদাহরণ: `examples/07_lcs.c`, `examples/08_edit_distance.c`

দুটি স্ট্রিং মানে **prefix** দিয়ে indexed একটি 2-D table: `dp[i][j]` `a[0..i)` আর `b[0..j)` নিয়ে।

```mermaid
flowchart TD
    Q{"a[i-1] == b[j-1]?"} -- হ্যাঁ --> D["dp[i-1][j-1] ব্যবহার করো<br/>(LCS: +1, edit: +0)"]
    Q -- না --> C["তিন প্রতিবেশী মেলাও:<br/>dp[i-1][j] (a থেকে বাদ)<br/>dp[i][j-1] (b থেকে বাদ)<br/>dp[i-1][j-1] (replace)"]
```

| সমস্যা | অক্ষর মেলে | অক্ষর আলাদা | Base |
|---------|---------|---------|------|
| **LCS** | `dp[i-1][j-1] + 1` | `max(dp[i-1][j], dp[i][j-1])` | 0 |
| **edit distance** | `dp[i-1][j-1]` | `1 + min(replace, delete, insert)` | `dp[i][0] = i`, `dp[0][j] = j` |
| shortest common supersequence | LCS থেকে: m + n − LCS | — | — |
| distinct subsequence (গণনা) | `dp[i-1][j-1] + dp[i-1][j]` | `dp[i-1][j]` | `dp[i][0] = 1` |
| wildcard / regex matching | (text prefix, pattern prefix)-এর ওপর boolean dp | — | ফাঁকা pattern শুধু ফাঁকা text-এ মেলে |

> 🏠 **বাস্তব জীবনের উদাহরণ:** `git diff` (দুটি file-এর লাইনের LCS), "আপনি কি বোঝাতে চেয়েছিলেন…?" প্রস্তাব করা spell-checker
> (edit distance), আর DNA তুলনা।

---

## 12. Grid DP

📄 উদাহরণ: `examples/09_grid_paths.c`

শুধু ডানে বা নিচে চললে প্রতিটি cell ওপরের আর বাঁয়ের cell-এর ওপর নির্ভর করে:

```
ways[r][c] = ways[r-1][c] + ways[r][c-1]       (obstacle-এ 0)
cost[r][c] = grid[r][c] + min(cost[r-1][c], cost[r][c-1])
```

যাচাই: obstacle ছাড়া ways = C(R+C−2, R−1)। অন্য grid DP-র মধ্যে 1-এর বৃহত্তম square
(`1 + min(left, up, diagonal)`), dungeon game (exit থেকে **উল্টো** ভরো), আর cherry pickup
(দুজন walker একসাথে চলে, তাই state (step, r1, r2)) আছে।

---

## 13. Interval DP

📄 উদাহরণ: `examples/11_matrix_chain.c`, `examples/12_palindrome_dp.c`

**State:** `dp[i][j]` = পরিসর i..j-এর সেরা উত্তর। **Transition:** পরিসরের ভেতরে split point k, বা **শেষে**
সামলানো উপাদান, বাছো। **Order:** interval **দৈর্ঘ্য** অনুযায়ী, ছোটটি আগে।

```mermaid
flowchart TD
    A["dp[i][j]"] --> K["i..j-1-এ প্রতিটি split k চেষ্টা করো"]
    K --> L["dp[i][k]"]
    K --> R["dp[k+1][j]"]
    K --> C["+ তাদের জোড়ার খরচ"]
    L --> M["k-এর ওপর min / max নাও"]
    R --> M
    C --> M
```

| সমস্যা | "k"-এর মানে |
|---------|----------------|
| matrix-chain order | শেষ গুণ k-তে ভাগ করে |
| burst balloons | বেলুন k (i, j)-তে **শেষে** ফাটে |
| লাঠি কাটার ন্যূনতম খরচ | পরিসরে প্রথম cut |
| longest palindromic subsequence | দুই প্রান্ত মেলাও, বা একটি বাদ দাও |
| palindrome partitioning (min cut) | শেষ palindrome টুকরো i-তে শুরু |
| stone game (দুজন খেলোয়াড়) | বাঁ বা ডান প্রান্ত নাও |

খরচ সাধারণত O(n³)। Matrix chain-এ ক্রম খুব গুরুত্বপূর্ণ: ((A1 A2) A3)-এর খরচ 4500, আর A1(A2 A3)-এর 27000।

---

## 14. Bitmask DP

📄 উদাহরণ: `examples/13_bitmask_tsp.c`

যখন n ≤ ~20, item-এর একটি **set** একটি integer-এ ধরে: bit i set মানে item i set-এ আছে।

**Travelling salesman (Held-Karp):** `dp[mask][v]` = city 0 থেকে সবচেয়ে ছোট path যা ঠিক `mask`-এর city
ঘুরে v-তে শেষ হয়।

```
dp[mask | 1<<u][u] = min(dp[mask][v] + d[v][u])     mask-এ নেই এমন প্রতিটি u-এর জন্য
```

খরচ O(2ⁿ · n²)। 15টি city-তে প্রায় 7 million ধাপ, brute force-এর 87 billion ক্রমের তুলনায়।
অন্য bitmask সমস্যা: assignment problem (n worker, n job), "সব node ঘোরো" (Phase 10),
আর k-টি সমান-যোগফল group-এ ভাগ।

> 🔧 Phase 2-এর bit trick এখানে জরুরি: `mask >> i & 1`, `mask | 1 << i`, `mask & (mask − 1)`, `__builtin_popcount`।

---

## 15. Digit DP

📄 উদাহরণ: `examples/14_digit_dp.c`

প্রশ্ন: "[0, N]-এ কতগুলো সংখ্যার গুণ P আছে?" যেখানে N 10¹⁸ পর্যন্ত, তাই তাদের ওপর loop চালানো যায় না।
N-এর অঙ্কে **বাঁ থেকে** চলো state **(position, এখন পর্যন্ত তথ্য, tight)** নিয়ে:
- `tight` = এখন পর্যন্ত সব অঙ্ক N-এর অঙ্কের সমান, তাই পরের অঙ্ক সর্বোচ্চ N-এর অঙ্ক হতে পারে
- একবার ছোট অঙ্ক বসালে তুমি **free**: তারপর থেকে 0–9
- কিছু সমস্যায় `started`-ও লাগে, কারণ শুরুর শূন্য আসল অঙ্ক নয়

শুধু non-tight state memoise করো (tight path একটিই path)। পরিসর [L, R]-এর জন্য count(R) − count(L − 1) বের করো।

> 🏠 **বাস্তব জীবনের উদাহরণ:** একটি পরিসরে কোনো নিয়ম মানা বৈধ registration number বা meter reading গোনা।

---

## 16. Tree DP

📄 উদাহরণ: `examples/15_tree_dp.c`

প্রতিটি node তার children থেকে বের করো (post-order), প্রায়ই **প্রতি node-এ দুটি মান** নিয়ে:

```
take[v] = w[v] + Σ skip[child]                 (v বাছা: children হতে পারে না)
skip[v] = Σ max(take[child], skip[child])      (v বাছা হয়নি: children free)
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** "company party"। মোট মজা maximise করতে employee ডাকো, কিন্তু কেউ
> তার সরাসরি boss-এর সাথে আসে না। এটি org-chart tree-তে maximum-weight independent set।

অন্য tree DP: minimum vertex cover, tree diameter (Phase 9), আর **rerooting** (প্রতিটি node থেকে দূরত্বের যোগফল,
problem 34): এক pass নিচে আর এক pass ওপরে।

---

## 17. State-machine DP

📄 উদাহরণ: `examples/16_stock_state_machine.c`

প্রতিদিন তুমি কয়েকটি **state**-এর একটিতে থাকো, আর DP প্রতিটি state-এর সেরা মান রাখে:

```mermaid
flowchart LR
    F["FREE<br/>(কোনো share নেই)"] -- "buy: -price" --> H["HOLD"]
    H -- "sell: +price - fee" --> C["COOL<br/>(সদ্য বিক্রি)"]
    C -- "পরের দিন" --> F
    F -- "বিশ্রাম" --> F
    H -- "বিশ্রাম" --> H
```

Stock সমস্যা (unlimited trade, একটি fee, একটি cooldown, সর্বোচ্চ K trade) শুধু **state আর arrow**-তে আলাদা।

> 🔧 **Embedded দৃষ্টিভঙ্গি:** এটি একটি finite state machine (firmware-এ যেমন লেখো) যার প্রতিটি state-এ একটি "এখন পর্যন্ত সেরা খরচ"
> যুক্ত। Communication receiver-এ Viterbi decoder-ও এভাবেই কাজ করে।

---

<a id="18-changing-the-state"></a>
## 18. State বদলানো

📄 উদাহরণ: `examples/17_egg_drop.c`

**Egg drop:** k-টি ডিম আর n-টি তলায় সর্বোচ্চ নিরাপদ তলা খুঁজতে worst-case drop-এর ন্যূনতম সংখ্যা বের করো।

| State | Transition | খরচ |
|-------|-----------|------|
| `E[k][n]` = প্রয়োজনীয় drop | `1 + min over x of max(E[k-1][x-1], E[k][n-x])` | O(k n²) |
| `f[m][k]` = m-টি drop-এ সামলানো যায় এমন তলা | `f[m-1][k-1] + 1 + f[m-1][k]` | O(k · answer) |

দ্বিতীয় সংস্করণ "3টি ডিম, 10⁹ তলা" (1818 drop) সঙ্গে সঙ্গে উত্তর দেয়। **শিক্ষা:** DP খুব ধীর হলে ভূমিকা
বদলে দেখো: উত্তরকে index বানাও আর অন্য কিছুকে stored মান।

---

## 19. Probability

📄 উদাহরণ: `examples/18_probability_dp.c`

- **Distribution:** `ways[i][s]` = i-টি ছক্কার মোট s হওয়ার উপায়ের সংখ্যা। Integer দিয়ে গোনো, শেষে ভাগ করো।
- **Expected value:** E = Σ P(outcome) × (cost + E[next state])। State যদি DAG বানায়, ক্রমে ভরো।
  যদি loop করে (random walk), সমীকরণের system পাবে: সমাধান করো, বা converge না হওয়া পর্যন্ত iterate করো।
- উদাহরণ 18 প্রতিটি সূত্র random number-এর simulation দিয়ে যাচাই করে।

---

# অংশ C — সব একসাথে জোড়া

<a id="20-finding-the-state"></a>
## 20. State খোঁজা

```mermaid
flowchart TD
    P["সমস্যা"] --> A{"input একটি অ্যারে/স্ট্রিং,<br/>সিদ্ধান্ত বাঁ থেকে ডানে?"}
    A -- হ্যাঁ --> A1["dp[i] = prefix (বা suffix) i-এর উত্তর<br/>ছোট বাড়তি যোগ করো: শেষ পছন্দ, ব্যবহৃত count..."]
    P --> B{"দুটি স্ট্রিং/অ্যারে?"}
    B -- হ্যাঁ --> B1["দুটোর prefix-এ dp[i][j]"]
    P --> C{"capacity-র মধ্যে subset বাছা?"}
    C -- হ্যাঁ --> C1["dp[i][capacity]  (knapsack)"]
    P --> D{"sub-range-এর উত্তর,<br/>তাকে ভেঙে?"}
    D -- হ্যাঁ --> D1["interval-এ dp[i][j]"]
    P --> E{"n <= 20, 'কোনগুলো ব্যবহৃত'?"}
    E -- হ্যাঁ --> E1["dp[mask][...]"]
    P --> F{"N পর্যন্ত সংখ্যা গোনা?"}
    F -- হ্যাঁ --> F1["digit DP (pos, tight, ...)"]
    P --> G{"tree?"}
    G -- হ্যাঁ --> G1["dp[node][কয়েকটি state]"]
```

**State-এ সেই সব থাকতে হবে যার ওপর ভবিষ্যৎ নির্ভর করে, আর তার বেশি কিছু নয়।** যদি দুটি আলাদা ইতিহাস একই
state-এ নিয়ে যায় কিন্তু পরে আলাদা সিদ্ধান্ত লাগে, তবে তথ্য অসম্পূর্ণ। সেটা state-এ যোগ করো।
State space খুব বড় হলে আরও বুদ্ধিমান state খোঁজো (§18)।

---

<a id="21-dp-vs-others"></a>
## 21. DP বনাম অন্যরা

| Technique | কখন ব্যবহার | উদাহরণ |
|-----------|----------|---------|
| greedy | একটি locally best পছন্দ প্রমাণিতভাবে নিরাপদ | activity selection, Huffman |
| divide & conquer | subproblem **স্বাধীন** | merge sort, closest pair |
| **DP** | subproblem **overlap** করে আর সব পছন্দের ওপর best/count লাগে | knapsack, edit distance |
| backtracking | **সব** solution লাগে, বা শর্ত জটিল আর DP state খুব বড় হবে | N-queens, sudoku |

| Phase 11-এর সমস্যা যেখানে greedy fail করে | এখানে DP solution |
|------------------------------|------------------|
| coin change, যেকোনো coin | উদাহরণ 03 |
| 0/1 knapsack | উদাহরণ 04 |
| weighted activity selection | সমস্যা 38 |

---

<a id="22-summary-and-common-bugs"></a>
## 22. সারসংক্ষেপ আর সাধারণ bug

| Family | State | সময় |
|--------|-------|------|
| 1-D | dp[i] | O(n)–O(n²) |
| knapsack | dp[i][c] → dp[c] | O(nW) |
| LIS | dp[i], বা tails[] | O(n²), O(n log n) |
| LCS / edit | dp[i][j] | O(mn) |
| grid | dp[r][c] | O(RC) |
| interval | dp[i][j] + একটি split | O(n³) |
| bitmask | dp[mask][v] | O(2ⁿ n²) |
| digit | (pos, info, tight) | O(digits · info · 10) |
| tree | dp[v][k] | O(n) |

| Bug | সমাধান |
|-----|-----|
| 0 বৈধ উত্তর হলেও memo 0 দিয়ে initialise | −1 বা আলাদা "computed" flag ব্যবহার করো |
| ভুল base case (গণনায় 1-এর বদলে dp[0] = 0) | "কিছু না করার কত উপায়?" 1 |
| ভুল ক্রমে ভরা (না-ভরা cell ব্যবহার) | যাচাই: প্রতিটি dependency কি আগে আসে? |
| 0/1 knapsack loop ওপরে যাচ্ছে | নিচে যাও (ওপরে = unbounded) |
| combination বনাম sequence গুলিয়ে ফেলা | coin বাইরে = combination |
| যেকোনো জায়গায় শেষ হতে পারলে (LIS) dp[n−1] থেকে উত্তর পড়া | সব i-এর ওপর max নাও |
| INF + cost overflow | যোগের আগে INF যাচাই করো; `long long` আর INF ≈ 10¹⁸ / 4 ব্যবহার করো |
| counting overflow | প্রতিটি যোগে `% MOD` ব্যবহার করো |
| string index আর dp index-এর মধ্যে off-by-one | dp[i] দৈর্ঘ্য i-এর prefix নিয়ে, অর্থাৎ অক্ষর i−1 |
| state-এ তথ্য অসম্পূর্ণ | যোগ করো (শেষ পছন্দ, ব্যবহৃত count, tight, ...) |
| state খুব বড় | state বদলাও (egg drop), বা bitset / rolling row ব্যবহার করো |

---

## 23. Phase 12 checklist

- [ ] Overlapping subproblem আর optimal substructure ব্যাখ্যা করো; recursion-কে memoization তারপর table-এ বদলাও
- [ ] নতুন সমস্যায় 5-step recipe (state, transition, base, order, answer) প্রয়োগ করো
- [ ] Table বা stored পছন্দ থেকে solution (item, path, edit script) পুনর্গঠন করো
- [ ] Rolling row দিয়ে মেমরি কমাও; জানো কখন loop-এর দিক গুরুত্বপূর্ণ
- [ ] 1-D DP: stairs, house robber, decode ways, word break, max product
- [ ] Coin change: min, combination, sequence (আর loop ক্রম কেন গুরুত্বপূর্ণ)
- [ ] 0/1, unbounded আর bounded knapsack; subset sum (bitset-সহ) আর partition
- [ ] O(n²) আর O(n log n)-এ LIS, পুনর্গঠনসহ
- [ ] LCS, edit distance, distinct subsequence, wildcard/regex matching
- [ ] Grid DP, interval DP (matrix chain, burst balloons, palindrome)
- [ ] Bitmask DP (TSP), digit DP, tree DP (rerooting সহ), state-machine DP
- [ ] State বদলে ধীর DP উন্নত করো (egg drop); probability আর expectation DP
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 13 — Advanced topics।
