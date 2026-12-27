# Phase 4 — Recursion আর Backtracking

> **এই ধাপের লক্ষ্য:** আত্মবিশ্বাসের সাথে recursive ভাবা, আর **backtracking** দিয়ে
> সব সম্ভাবনায় (উপসেট, বিন্যাস, সমাবেশ, ধাঁধা) খোঁজা, আর অচল পথ আগেভাগে ছেঁটে ফেলা।
> Recursion হলো trees (Phase 9), graphs/DFS (Phase 10), divide and conquer
> (Phases 5 আর 11) আর dynamic programming (Phase 12)-এর ভিত্তি।
>
> **আনুমানিক সময়:** 1.5–2 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 0 (stack frames, পয়েন্টার), Phase 1 (recurrences, recursion trees), Phase 2 (bitmasks)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-04-recursion-backtracking/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি উদাহরণ প্রোগ্রাম (প্রতিটি assert দিয়ে নিজে যাচাই করে)
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান, brute force বা জানা গণনা দিয়ে যাচাই
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## সূচিপত্র

**ভাগ A — Recursion**
1. [Recursion কী?](#1-what-is-recursion)
2. [Call stack: আসলে কী হয়](#2-the-call-stack)
3. [Recursive ভাবে কীভাবে ভাববে (leap of faith)](#3-how-to-think-recursively)
4. [Call-এর আগে বনাম পরের কাজ](#4-work-before-vs-after-the-call)
5. [অ্যারে আর স্ট্রিংয়ে recursion](#5-recursion-on-arrays-and-strings)
6. [গাণিতিক recursion](#6-mathematical-recursion)
7. [Recursion-এর প্রকার](#7-types-of-recursion)
8. [Tree recursion আর memoization](#8-tree-recursion-and-memoization)
9. [Tower of Hanoi](#9-tower-of-hanoi)
10. [Recursion বনাম iteration](#10-recursion-vs-iteration)

**ভাগ B — Backtracking**

11. [Pick / not-pick pattern: উপসেট](#11-pick--not-pick-subsets)
12. [Backtracking কী?](#12-what-is-backtracking)
13. [Backtracking template](#13-the-backtracking-template)
14. [বিন্যাস (Permutations)](#14-permutations)
15. [সমাবেশ আর combination sum](#15-combinations)
16. [ডুপ্লিকেট সামলানো](#16-handling-duplicates)
17. [Constraint সমস্যা: N-Queens আর Sudoku](#17-n-queens-and-sudoku)
18. [Grid backtracking: গোলকধাঁধা আর word search](#18-grid-backtracking)
19. [String backtracking: বন্ধনী, partitions](#19-string-backtracking)
20. [Pruning: backtracking দ্রুত করা](#20-pruning)
21. [Recursive অ্যালগরিদমের complexity](#21-complexity)
22. [সাধারণ ভুল](#22-common-mistakes)
23. [Phase 4 চেকলিস্ট](#23-phase-4-checklist)

---

# ভাগ A — Recursion

<a id="1-what-is-recursion"></a>
## 1. Recursion কী?

📄 উদাহরণ: `examples/01_factorial_trace.c`

> **Recursion** = এমন ফাংশন যা একই সমস্যার **ছোট** সংস্করণে **নিজেকে** ডেকে সমস্যা সমাধান করে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** তুমি রেলের টিকিট কাউন্টারের লম্বা লাইনে দাঁড়িয়ে নিজের
> অবস্থান জানতে চাও। সামনে দেখা যায় না। তাই সামনের জনকে জিজ্ঞেস করো: "তোমার অবস্থান কত?" সে-ও জানে না,
> তাই সে তার সামনের জনকে জিজ্ঞেস করে, এভাবেই। একদম সামনের জন বলে "1" (**base case**)।
> তারপর প্রত্যেকে পাওয়া উত্তরে 1 যোগ করে পেছনে পাঠায়। শেষে তুমি নিজের অবস্থান জানতে পারো।
> কাউকে পুরো লাইন দেখতে হয়নি। প্রত্যেকে একটু ছোট সমস্যা সমাধান করেছে।

প্রতিটি recursive ফাংশনের দুটি অংশ:

| অংশ | অর্থ | Factorial |
|------|---------|-----------|
| **Base case** | ক্ষুদ্রতম ইনপুট, সরাসরি উত্তর, আর কোনো call নয় | `fact(1) = 1` |
| **Recursive case** | ছোট ইনপুটে নিয়ে যাও আর তার উত্তর ব্যবহার করো | `fact(n) = n × fact(n−1)` |

```mermaid
flowchart TD
    A["f(input)"] --> B{"ইনপুট কি এত ছোট<br/>যে সরাসরি উত্তর দেওয়া যায়?"}
    B -- "হ্যাঁ (base case)" --> C["উত্তর ফেরত দাও"]
    B -- "না" --> D["ইনপুট ছোট করো"]
    D --> E["f(ছোট ইনপুট) ডাকো<br/>ভরসা রাখো সঠিক উত্তর দেবে"]
    E --> F["সেই উত্তর<br/>নিজের অংশের সাথে মেলাও"]
    F --> G["ফল ফেরত দাও"]
```

**Base case ছাড়া** (বা এমন ইনপুটে যা কখনো ছোট হয় না), ফাংশন নিজেকে ডাকতেই থাকে যতক্ষণ না
stack ফুরিয়ে যায়: একটি **stack overflow** (segmentation fault)।

---

<a id="2-the-call-stack"></a>
## 2. Call stack

📄 উদাহরণ: `examples/01_factorial_trace.c` (call-গুলো indentation সহ প্রিন্ট করে)

প্রতিটি call নিজের **stack frame** পায়, যাতে প্যারামিটার আর local variable-এর নিজস্ব কপি থাকে (Phase 0, অংশ 2)।
Call-গুলো base case পর্যন্ত **নিচে** যায়, তারপর উত্তর **ওপরে** ফিরে আসে:

```mermaid
sequenceDiagram
    participant M as main
    participant F4 as fact(4)
    participant F3 as fact(3)
    participant F2 as fact(2)
    participant F1 as fact(1)
    M->>F4: call
    F4->>F3: fact(3) দরকার
    F3->>F2: fact(2) দরকার
    F2->>F1: fact(1) দরকার
    F1-->>F2: base case: 1
    F2-->>F3: 2 × 1 = 2
    F3-->>F4: 3 × 2 = 6
    F4-->>M: 4 × 6 = 24
```

উদাহরণের আউটপুট:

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

যখন `fact(1)` চলে, stack-এ **চারটি frame** থাকে। সর্বোচ্চ গভীরতাই recursion-এর **space complexity**:
এখানে O(n)।

---

<a id="3-how-to-think-recursively"></a>
## 3. Recursive ভাবে কীভাবে ভাববে

নতুনদের সবচেয়ে সাধারণ ভুল প্রতিটি call মাথায় trace করার চেষ্টা। কোরো না। ব্যবহার করো
**leap of faith (বিশ্বাসের লাফ)**:

> **ধরে নাও ফাংশন ছোট ইনপুটে আগে থেকেই ঠিক কাজ করে।** শুধু জিজ্ঞেস করো: "কেউ যদি আমাকে
> ছোট সমস্যার উত্তর দেয়, আমি নিজেরটা কীভাবে বানাব?"

> 🏠 **বাস্তব জীবনের উদাহরণ:** 100টি দোকানের মোট বিক্রি চাওয়া ম্যানেজার সব 100টিতে যান না। তিনি
> দোকান 1 নিজে গোনেন আর একজন সহকারীর কাছে "বাকি 99-এর মোট" চান। তিনি সহকারীর ওপর ভরসা রাখেন
> (যে নিজের সহকারীর সাথে একই কাজ করে)। তাঁকে শুধু দুটি সংখ্যা যোগ করতে হয়।

**3-প্রশ্নের রেসিপি:**

```mermaid
flowchart TD
    Q1["1. ক্ষুদ্রতম ইনপুট কী<br/>যার সরাসরি উত্তর দিতে পারি?"] --> Q2["2. ইনপুট ছোট করব কীভাবে?<br/>(n−1, n/2, array+1, lo+1..hi−1)"]
    Q2 --> Q3["3. ছোট উত্তরকে বর্তমান উপাদানের সাথে<br/>কীভাবে মেলাব?"]
    Q3 --> W["লেখো: base হলে উত্তর ফেরত<br/>নইলে return combine(অংশ, f(ছোট))"]
```

**উদাহরণ: অ্যারের যোগফল**
1. ক্ষুদ্রতম: ফাঁকা অ্যারের যোগফল 0।
2. ছোট: প্রথম উপাদান ছাড়া অ্যারে, `n − 1` উপাদানসহ `a + 1`।
3. মেলাও: `a[0] + sum(বাকি)`।

```c
long long sum(const int *a, int n) {
    if (n == 0) return 0;
    return a[0] + sum(a + 1, n - 1);
}
```

---

<a id="4-work-before-vs-after-the-call"></a>
## 4. Call-এর আগে বনাম পরের কাজ

📄 উদাহরণ: `examples/02_head_vs_tail.c`

Recursive call-এর সাপেক্ষে কাজ কোথায় রাখো, তাতে আউটপুটের **ক্রম** বদলায়:

```c
void print_down(int n) { if (n == 0) return; printf("%d ", n); print_down(n - 1); }  // 5 4 3 2 1
void print_up(int n)   { if (n == 0) return; print_up(n - 1); printf("%d ", n); }    // 1 2 3 4 5
```

```mermaid
flowchart LR
    subgraph BEFORE["call-এর আগে কাজ"]
        direction TB
        a1["print 3"] --> a2["call(2)"] --> a3["print 2"] --> a4["call(1)"] --> a5["print 1"]
    end
    subgraph AFTER["call-এর পরে কাজ"]
        direction TB
        b1["call(2)"] --> b2["call(1)"] --> b3["print 1<br/>(ফেরার পথে)"] --> b4["print 2"] --> b5["print 3"]
    end
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** সিঁড়ি নামতে নামতে প্রতিটি ধাপের নম্বর বললে
> "5, 4, 3, 2, 1" হয়। নামার সময় চুপ থেকে **ফিরে ওঠার** সময় প্রতিটি নম্বর বললে হয়
> "1, 2, 3, 4, 5"। "ফেরার পথে" করা কাজই সেই উপায় যাতে recursion জিনিস **উল্টে** দেয়: স্ট্রিং
> উল্টো প্রিন্ট করা, বা linked list শেষ থেকে (Phase 6)।

---

<a id="5-recursion-on-arrays-and-strings"></a>
## 5. অ্যারে আর স্ট্রিংয়ে recursion

📄 উদাহরণ: `examples/03_arrays_strings_recursive.c`

অ্যারে ছোট করার দুই উপায়:

| দৃষ্টিভঙ্গি | কীভাবে ছোট | উদাহরণ |
|------|-----------|----------|
| **প্রথম + বাকি** | `a + 1, n − 1` | sum, max, count, is_sorted, linear search |
| **পরিসর lo..hi** | `lo + 1, hi − 1` বা অর্ধেক করা | reverse, palindrome, binary search |

```c
int is_palindrome(const char *s, int lo, int hi) {
    if (lo >= hi) return 1;                   // 0 বা 1টি অক্ষর
    if (s[lo] != s[hi]) return 0;             // mismatch: আগেই থামো
    return is_palindrome(s, lo + 1, hi - 1);  // ভেতরটা যাচাই করো
}
```

---

<a id="6-mathematical-recursion"></a>
## 6. গাণিতিক recursion

📄 উদাহরণ: `examples/04_math_recursive.c`, `examples/05_binary_search_recursive.c`

| ফাংশন | Recurrence | সময় |
|----------|------------|------|
| factorial | n · f(n−1) | O(n) |
| power (দ্রুত) | half = p(x, n/2); half² (n বিজোড় হলে · x) | O(log n) |
| gcd | gcd(b, a mod b) | O(log n) |
| অঙ্কের যোগফল | n % 10 + f(n / 10) | O(অঙ্ক) |
| বাইনারি রূপ | f(n / 2), তারপর n % 2 প্রিন্ট করো | O(log n) |
| binary search | এক অর্ধেকে খোঁজ | O(log n) |

> ⚠️ Fast power-এ `power(x, n/2)` **একবার** বের করে রেখে দাও। দুবার ডাকলে
> T(n) = 2T(n/2) + 1 = O(n) হয় (Phase 1, সমস্যা 36)।

---

<a id="7-types-of-recursion"></a>
## 7. Recursion-এর প্রকার

📄 উদাহরণ: `examples/08_mutual_recursion.c`

| প্রকার | আকার | উদাহরণ |
|------|-------|---------|
| **Linear** | একটি recursive call | factorial, sum |
| **Tail** | recursive call **শেষ** কাজ | gcd, print_down |
| **Head** | recursive call আগে, কাজ পরে | print_up |
| **Tree / multiple** | দুই বা বেশি call | Fibonacci, Hanoi, subsets |
| **Indirect / mutual** | A ডাকে B-কে, B ডাকে A-কে | is_even/is_odd, expression parser |
| **Nested** | argument নিজেই একটি recursive call | Ackermann: A(m−1, A(m, n−1)) |

**Mutual recursion** parsing-এ স্বাভাবিকভাবে আসে। উদাহরণের ক্যালকুলেটরে `expr` ডাকে `term`-কে,
`term` ডাকে `factor`-কে, আর `factor` বন্ধনীর sub-expression-এর জন্য আবার `expr`-কে:

```mermaid
flowchart LR
    E["expr<br/>+ আর − সামলায়"] --> T["term<br/>* আর / সামলায়"]
    T --> F["factor<br/>একটি সংখ্যা বা ( expr )"]
    F -- "'(' দেখে" --> E
```

C-তে প্রথম ফাংশনের আগে prototype (`int is_odd(int n);`) ঘোষণা করো, যাতে compiler জানে অন্যটি আছে।

---

<a id="8-tree-recursion-and-memoization"></a>
## 8. Tree recursion আর memoization

📄 উদাহরণ: `examples/06_climbing_stairs_memo.c`

**সিঁড়ি ওঠা:** একবারে 1 বা 2 ধাপ নেওয়া যায়। n ধাপ ওঠার কত উপায়?
শেষ ধাপ হয় 1 নয় 2, তাই ways(n) = ways(n−1) + ways(n−2)।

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

একই subproblem (চিহ্নিত) বারবার সমাধান হয়, তাই call-এর সংখ্যা সূচকীয়ভাবে বাড়ে (≈ 1.618ⁿ)।

**Memoization:** প্রতিটি উত্তর প্রথমবার বের করে রেখে দাও, পরে রাখা উত্তর ফেরত দাও।

```c
long long memo[100];               // শুরুতে -1 দিয়ে ভরা
long long ways(int n) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];            // আগেই সমাধান
    return memo[n] = ways(n - 1) + ways(n - 2);   // একবার সমাধান করো, রেখে দাও
}
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** অঙ্কের হোমওয়ার্ক করা ছাত্র প্রতিটি উত্তর খাতায় লেখে। পরের
> প্রশ্নে আগের ফল লাগলে আবার সমাধান না করে দেখে নেয়। সেই খাতাটাই memo table।

উদাহরণে মাপা: n = 35-এ সাধারণ recursion **29,860,703**টি call করে আর memoized সংস্করণ **69**টি।
এই ভাবনা Phase 12-এ **Dynamic Programming** হয়ে ওঠে।

---

## 9. Tower of Hanoi

📄 উদাহরণ: `examples/07_tower_of_hanoi.c`

n-টি ডিস্ক দণ্ড A থেকে দণ্ড C-তে নাও। একবারে একটি ডিস্ক সরানো যায়, আর বড় ডিস্ক কখনো ছোটর ওপর নয়।

```mermaid
flowchart TD
    S["hanoi(n, A থেকে C, B ব্যবহার করে)"] --> B{"n == 0 ?"}
    B -- হ্যাঁ --> R["কিছু করার নেই"]
    B -- না --> S1["1. hanoi(n−1, A থেকে B, C ব্যবহার করে)<br/>ছোট টাওয়ার পথ থেকে সরাও"]
    S1 --> S2["2. ডিস্ক n A থেকে C-তে নাও<br/>বৃহত্তম ডিস্ক চূড়ান্ত জায়গায় পৌঁছায়"]
    S2 --> S3["3. hanoi(n−1, B থেকে C, A ব্যবহার করে)<br/>ছোট টাওয়ার তার ওপর রাখো"]
```

তোমাকে কখনো আলাদা চাল পরিকল্পনা করতে হয় না। ভরসা রাখো `hanoi(n−1, …)` ছোট টাওয়ার সরাতে পারে, আর
পুরো সমাধান আপনিই বেরিয়ে আসে। চাল: T(n) = 2T(n−1) + 1 = **2ⁿ − 1**।

উদাহরণ দণ্ডগুলোকে অ্যারে হিসেবে অনুকরণ করে, আর 1 থেকে 16 পর্যন্ত প্রতিটি n-এ **প্রতি চালের পর assert** করে যে কোনো নিয়ম ভাঙেনি।

---

<a id="10-recursion-vs-iteration"></a>
## 10. Recursion বনাম iteration

📄 উদাহরণ: `examples/09_recursion_to_iteration.c`

| | Recursion | Iteration |
|---|---|---|
| Trees, graphs, backtracking-এ কোডের স্পষ্টতা | ✅ স্বাভাবিক | ❌ আলাদা stack লাগে |
| অতিরিক্ত মেমরি | O(depth) stack | সাধারণত O(1) |
| ঝুঁকি | depth ≈ 10⁵ বা বেশি হলে stack overflow | নেই |
| গতি | সামান্য function-call overhead | একটু দ্রুত |

- **Tail recursion** সরাসরি লুপে বদলায় (gcd → `while (b) {...}`)। Compiler প্রায়ই `-O2`-তে এটা নিজেই করে।
- **যেকোনো** recursion "বাকি কাজ" নিজের **stack**-এ (একটি অ্যারে) push করে বদলানো যায়।
  উদাহরণ এটা divide-and-conquer sum-এ করে। Phase 10 DFS-এ করে।

**মোটা দাগের নিয়ম:** recursion ব্যবহার করো যখন সমস্যা স্বাভাবিকভাবে recursive (trees, backtracking, divide and conquer)
আর depth পরিমিত (কয়েক হাজার পর্যন্ত)। বড় n-এ সরল linear প্রক্রিয়ায় লুপ ব্যবহার করো।

---

# ভাগ B — Backtracking

<a id="11-pick--not-pick-subsets"></a>
## 11. Pick / not-pick (উপসেট)

📄 উদাহরণ: `examples/10_subsets_pick_not_pick.c`

n-টি বস্তুর **সব উপসেট** বানাতে প্রতিটি বস্তুতে একটি হ্যাঁ/না সিদ্ধান্ত নাও:

```mermaid
flowchart TD
    R["শুরু: {}<br/>বস্তু 1 ঠিক করো"] -- 1 নাও --> A["{1}<br/>বস্তু 2 ঠিক করো"]
    R -- 1 বাদ --> B["{}<br/>বস্তু 2 ঠিক করো"]
    A -- 2 নাও --> C["{1,2}"]
    A -- 2 বাদ --> D["{1}"]
    B -- 2 নাও --> E["{2}"]
    B -- 2 বাদ --> F["{}"]
    C -- 3 নাও --> G["{1,2,3}"]
    C -- 3 বাদ --> H["{1,2}"]
    D -- 3 নাও --> I["{1,3}"]
    D -- 3 বাদ --> J["{1}"]
    E -- 3 নাও --> K["{2,3}"]
    E -- 3 বাদ --> L["{2}"]
    F -- 3 নাও --> M["{3}"]
    F -- 3 বাদ --> N["{}"]
```

```c
void subsets(int i) {
    if (i == n) { print(chosen); return; }   // সব n সিদ্ধান্ত নেওয়া হয়েছে
    chosen[k++] = a[i];  subsets(i + 1);     // a[i] নাও
    k--;                 subsets(i + 1);     // নিও না (আগে নেওয়াটা ফিরিয়ে নাও)
}
```

**2ⁿটি পাতা**, তাই সময় O(2ⁿ · n)। এটি Phase 2-এর bitmask লুপের recursive সংস্করণ।
একই tree "কতগুলো উপসেটের যোগফল k?", "কোনো উপসেটের যোগফল কি k?", আর আরও অনেক প্রশ্নের উত্তর দেয়।

---

<a id="12-what-is-backtracking"></a>
## 12. Backtracking কী?

> **Backtracking** = সমাধান **ধাপে ধাপে** গড়ো। যখন একটি অসম্পূর্ণ সমাধান আর কোনো
> বৈধ উত্তরে পৌঁছাতে পারে না, **শেষ ধাপ ফিরিয়ে নাও** আর পরের বিকল্প চেষ্টা করো।

> 🏠 **বাস্তব জীবনের উদাহরণ:** গোলকধাঁধায় ঘোরা। প্রতিটি মোড়ে একটি পথ বাছো। কানাগলিতে পৌঁছালে
> শেষ মোড় পর্যন্ত **ফিরে** গিয়ে সেখানে অন্য পথ চেষ্টা করো। আগে থেকে বন্ধ পথ কখনো
> খোঁজো না। এটাই backtracking, আর দেখা করিডরে চকের দাগ হলো `visited` অ্যারে।

সব অসম্পূর্ণ সমাধান মিলে একটি **state-space tree** গড়ে। Backtracking এই tree-তে depth-first হাঁটা
যা সফল হতে পারবে না এমন শাখা **ছেঁটে (prune)** দেয়:

```mermaid
flowchart TD
    R["ফাঁকা সমাধান"] --> A["বিকল্প 1"]
    R --> B["বিকল্প 2"]
    R --> C["বিকল্প 3"]
    A --> A1["এ পর্যন্ত বৈধ"]
    A --> A2["নিয়ম ভাঙে<br/>PRUNED"]
    A1 --> S1["পূর্ণ সমাধান ✔"]
    B --> B1["নিয়ম ভাঙে<br/>PRUNED"]
    C --> C1["এ পর্যন্ত বৈধ"]
    C1 --> C2["কানাগলি<br/>ফিরে যাও"]
    style A2 fill:#ffd6d6
    style B1 fill:#ffd6d6
    style C2 fill:#ffd6d6
    style S1 fill:#d6f5d6
```

---

<a id="13-the-backtracking-template"></a>
## 13. Backtracking template

প্রায় প্রতিটি backtracking সমাধানের আকার এটাই:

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
    A["backtrack(state)"] --> B{"পূর্ণ সমাধান?"}
    B -- হ্যাঁ --> C["লিখে রাখো, return"]
    B -- না --> D["প্রতিটি সম্ভাব্য বিকল্পে"]
    D --> E{"এটা কি নিয়ম ভাঙে?"}
    E -- হ্যাঁ --> D
    E -- না --> F["CHOOSE: state-এ প্রয়োগ করো"]
    F --> G["EXPLORE: backtrack(নতুন state)"]
    G --> H["UN-CHOOSE: state হুবহু ফিরিয়ে দাও"]
    H --> D
    D -- "কোনো বিকল্প বাকি নেই" --> I["কলারের কাছে ফেরো"]
```

**যেকোনো backtracking সমাধান নকশার তিন প্রশ্ন:**
1. প্রতি ধাপে **বিকল্প** কী? (কোন বস্তু, কোন কলাম, কোন অঙ্ক, কোন দিক)
2. কী বিকল্পকে **অবৈধ** করে? (সেটাই তোমার pruning)
3. সমাধান কখন **পূর্ণ** হয়?

---

<a id="14-permutations"></a>
## 14. বিন্যাস (Permutations)

📄 উদাহরণ: `examples/11_permutations.c`

সব n!-টি ক্রম। দুটি প্রচলিত পদ্ধতি:

| পদ্ধতি | ভাবনা | ফেরানোর ধাপ |
|--------|------|-----------|
| `used[]` অ্যারে | অবস্থান `pos` এখনো-অব্যবহৃত যেকোনো বস্তু দিয়ে ভরো | `used[i] = 0` |
| swapping | `a[pos]`-কে প্রতিটি `a[i]` (i ≥ pos)-এর সাথে অদলবদল, তারপর `pos + 1`-এ recurse | আবার অদলবদল |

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

> 🏠 **বাস্তব জীবনের উদাহরণ:** 3 অতিথিকে 3টি চেয়ারে বসানো। চেয়ার 1-এর 3টি বিকল্প, তারপর চেয়ার 2-এর বাকি
> অতিথিদের 2 জন, আর চেয়ার 3 পায় যে বাকি: 3 × 2 × 1 = 6টি বিন্যাস।

সময়: O(n · n!)। শুধু মোটামুটি n ≤ 10-এ ব্যবহার করো।

---

<a id="15-combinations"></a>
## 15. সমাবেশ (Combinations)

📄 উদাহরণ: `examples/12_combinations.c`, `examples/13_combination_sum.c`

n থেকে k বাছতে যেখানে **ক্রম গুরুত্বহীন**, {1,2} আর {2,1} দুটোই বানানো এড়াতে
**সবসময় ঊর্ধ্বক্রমে বাছো**: x বাছার পর পরের বাছাই x + 1 থেকে শুরু।

| সমস্যা | পরের শুরুর index | কেন |
|---------|------------------|-----|
| সমাবেশ (প্রতিটি বস্তু একবার) | `i + 1` | বস্তু পুনরাবৃত্ত হয় না |
| combination sum (অসীম পুনর্ব্যবহার) | `i` | একই বস্তু আবার বাছা যায় |
| ডুপ্লিকেটসহ উপসেট / comb. sum II | `i + 1`, আর সমান প্রতিবেশী বাদ | দেখো অংশ 16 |

**Combination sum-এ pruning:** আগে প্রার্থী sort করো। যখন `c[i] > remaining`, পরের প্রতিটি
প্রার্থীও খুব বড়, তাই `continue`-এর বদলে `break` করো।

---

<a id="16-handling-duplicates"></a>
## 16. ডুপ্লিকেট সামলানো

ইনপুটে ডুপ্লিকেট থাকলে (যেমন `[1, 2, 2]`), সাধারণ অ্যালগরিদম পুনরাবৃত্ত উত্তর দেয় ({1,2} দুবার)।
সমাধান:

1. ইনপুট **sort** করো যাতে সমান মান পাশাপাশি থাকে।
2. একই স্তরের বিকল্প-লুপে **একই স্তরে আগের মানের সমান মান বাদ দাও**:

```c
for (int i = start; i < n; i++) {
    if (i > start && a[i] == a[i - 1]) continue;   // এই স্তরে একই মান আগেই চেষ্টা হয়েছে
    ...
}
```

```mermaid
flowchart TD
    R["স্তর: পরের উপাদান বাছো<br/>1, 2, 2' থেকে"] --> A["1"]
    R --> B["2"]
    R --> C["2' (একই স্তরে 2-এর সমান মান)<br/>বাদ"]
    B --> B1["2, 2'<br/>(চলবে: গভীর স্তর)"]
    style C fill:#ffd6d6
```

নিয়মটি ডুপ্লিকেট বাদ দেয় **ভাইবোনদের মধ্যে** (একই স্তরে), পথ বরাবর নয়। তাই [2, 2] এখনো একবার তৈরি হয়।
ডুপ্লিকেটসহ বিন্যাসে: `a[i]` বাদ দাও যদি তা `a[i−1]`-এর সমান আর `a[i−1]` এখন ব্যবহৃত **না** হয়।

---

<a id="17-n-queens-and-sudoku"></a>
## 17. N-Queens আর Sudoku

📄 উদাহরণ: `examples/14_n_queens.c`, `examples/15_sudoku_solver.c`

### N-Queens

N × N বোর্ডে N-টি রানি এমনভাবে রাখো যাতে কোনো দুটি পরস্পরকে আক্রমণ না করে।
**প্রতি সারিতে একটি রানি** রাখো, প্রতিটি কলাম চেষ্টা করে। অবস্থান নিরাপদ যদি তার কলাম আর দুই কর্ণ খালি:

| রেখা | তার বরাবর ধ্রুব | অ্যারে |
|------|------------------|-------|
| কলাম | c | `col[c]` |
| "/" কর্ণ | r + c | `diag1[r + c]` |
| "\\" কর্ণ | r − c (N−1 সরাও যাতে ≥ 0 হয়) | `diag2[r − c + N − 1]` |

এই তিনটি অ্যারে প্রতিটি নিরাপত্তা যাচাই **O(1)** করে। সমাধানের সংখ্যা: N=4 → 2, N=8 → 92, N=10 → 724 (উদাহরণে যাচাই)।

```
 . Q . .        4-Queens, 2টি সমাধানের একটি
 . . . Q
 Q . . .
 . . Q .
```

### Sudoku

একটি ফাঁকা ঘর খোঁজো, তার সারি, কলাম আর box-এ অনুমত প্রতিটি অঙ্ক চেষ্টা করো, recurse করো, ব্যর্থ হলে মুছে দাও।

```mermaid
flowchart TD
    A["solve()"] --> B{"কোনো ফাঁকা ঘর?"}
    B -- না --> C["সমাধান হয়েছে: true ফেরত"]
    B -- হ্যাঁ --> D["সবচেয়ে কম অনুমত অঙ্কের<br/>ফাঁকা ঘর বাছো"]
    D --> E["প্রতিটি অনুমত অঙ্ক d-এ"]
    E --> F["d বসাও"]
    F --> G{"solve() সফল?"}
    G -- হ্যাঁ --> C
    G -- না --> H["d মোছো"] --> E
    E -- "কোনো অঙ্ক বাকি নেই" --> I["false ফেরত<br/>(কলার পরের অঙ্ক চেষ্টা করে)"]
```

উদাহরণে ব্যবহৃত দুটি গতিবর্ধক:
- **bitmasks** `row_used[r]`, `col_used[c]`, `box_used[b]` "d কি চলবে?"-কে একটি বিট পরীক্ষা বানায় (Phase 2)।
- **সবচেয়ে সীমাবদ্ধ ঘর আগে** (MRV heuristic): শুধু 1টি বিকল্পের ঘর বাধ্য। বাধ্য ঘর আগে ভরলে
  tree লক্ষ node থেকে কয়েকশোতে নেমে আসে।

---

## 18. Grid backtracking

📄 উদাহরণ: `examples/16_rat_in_maze.c`, `examples/18_flood_fill.c`

গ্রিডে বিকল্প হলো **4টি দিক**। দিক-অ্যারে (Phase 3) আর একটি `visited` অ্যারে ব্যবহার করো:

```c
visited[r][c] = 1;                          // বাছো
for (d = 0; d < 4; d++) { ... explore(nr, nc); }
visited[r][c] = 0;                          // un-choose: অন্য পথ এই ঘর ব্যবহার করতে পারে
```

| কাজ | Explore-এর পর unmark করবে? |
|------|-------------------------|
| **সব পথ** তালিকা করো (rat in a maze, word search) | **হ্যাঁ**, কারণ ঘরটি অন্য পথের অংশ হতে পারে |
| **flood fill** / দ্বীপ গোনা / reachability | **না**, কারণ প্রতিটি ঘর মোট একবারই দেখতে হয় |

দ্বিতীয় ধরন সাধারণ DFS (Phase 10), O(R·C)-এ চলে। প্রথম ধরন সূচকীয় হতে পারে।

> 🏠 **Flood fill-এর বাস্তব উদাহরণ:** MS Paint-এর paint-bucket tool। কোনো অংশে ক্লিক করলে
> একই রঙের প্রতিটি সংযুক্ত pixel নতুন রঙ পায়। প্রতিটি pixel প্রতিবেশীকে রাঙায়, তারা তাদের প্রতিবেশীকে, যতক্ষণ না
> কোনো সীমানা ছড়ানো থামায়।

---

## 19. String backtracking

📄 উদাহরণ: `examples/17_generate_parentheses.c`

| সমস্যা | প্রতি ধাপে বিকল্প | বৈধতা যাচাই |
|---------|--------------------|----------------|
| বন্ধনী বানাও | `(` বা `)` যোগ | open < n; close < open |
| ফোন অক্ষর সমাবেশ | বর্তমান অঙ্কের জন্য একটি অক্ষর | নেই |
| প্যালিনড্রোম partitioning | পরের টুকরো কোথায় শেষ | টুকরো প্যালিনড্রোম হতে হবে |
| IP address পুনর্গঠন | পরের অংশে 1, 2 বা 3 অঙ্ক | মান ≤ 255, সামনে শূন্য নয় |
| word break (সব বাক্য) | পরের কোন অভিধান-শব্দ আসে | শব্দটি এখানে মিলতে হবে |

**বন্ধনী বানাও (n = 2):**

```mermaid
flowchart TD
    R["(ফাঁকা)<br/>open=0 close=0"] --> A["(<br/>1,0"]
    A --> B["((<br/>2,0"]
    A --> C["()<br/>1,1"]
    B --> D["(()<br/>2,1"] --> E["(())  ✔"]
    C --> F["()(<br/>2,1"] --> G["()()  ✔"]
```

শুরুতে `)`-এর মতো শাখা কখনো তৈরিই হয় না, কারণ শর্ত সেগুলোকে আগেই ছেঁটে দেয়।
ফলের সংখ্যা **Catalan সংখ্যা**: 1, 1, 2, 5, 14, 42, 132, …

---

## 20. Pruning

Backtracking সূচকীয় হতে পারে, আর **pruning**-ই একে কাজের করে। Prune করার উপায়:

| কৌশল | উদাহরণ |
|-----------|---------|
| শর্ত recurse-এর **আগে** যাচাই করো, leaf-এ নয় | N-Queens: বসানোর আগে কলাম/কর্ণ পরীক্ষা করো |
| **Sort** করো আর বিকল্প সীমা ছাড়ালে `break` | combination sum |
| বাকিটা গোনো: বাকি বস্তু বাকি জায়গা ভরতে না পারলে থামো | combinations: `x ≤ n − (k − size) + 1` |
| সীমা: সেরা ক্ষেত্রও বর্তমান সেরাকে হারাতে না পারলে থামো | সমান উপসেটে partition: bucket উপচে পড়লে থামো |
| সবচেয়ে সীমাবদ্ধ বিকল্প আগে | Sudoku MRV, graph colouring |
| প্রতিসাম্য | N-Queens: শুধু প্রথম সারির বাম অর্ধেক সমাধান করো, তারপর গণনা দ্বিগুণ করো |

> 🏠 **বাস্তব জীবনের উদাহরণ:** 4-অঙ্কের তালার কোড খোঁজা যেখানে জানো অঙ্কগুলোর যোগফল 10। যেই
> প্রথম দুই অঙ্কের যোগফল 12 হয়, শেষ দুটো চেষ্টার মানে নেই। এক ধাপে 100টি সমাবেশ prune হয়ে গেল।

---

## 21. Complexity

| অ্যালগরিদম | সময় | অতিরিক্ত জায়গা (stack) |
|-----------|------|---------------------|
| linear recursion (factorial, sum) | O(n) | O(n) |
| halving recursion (binary search, power) | O(log n) | O(log n) |
| Tower of Hanoi | O(2ⁿ) | O(n) |
| naive Fibonacci / stairs | O(φⁿ) ≈ O(1.618ⁿ) | O(n) |
| memoized Fibonacci / stairs | O(n) | O(n) |
| সব উপসেট | O(2ⁿ · n) | O(n) |
| সব বিন্যাস | O(n! · n) | O(n) |
| combinations C(n, k) | O(C(n,k) · k) | O(k) |
| N-Queens | ≤ O(n!) (pruning-এ অনেক কম) | O(n) |
| Sudoku | সবচেয়ে খারাপ সূচকীয়, pruning-এ বাস্তবে খুব ছোট | O(81) |
| flood fill | O(R · C) | O(R · C) সবচেয়ে খারাপ গভীরতা |

**Backtracking অ্যালগরিদমের অনুমান কীভাবে:** (পাতা বা সমাধানের সংখ্যা) × (প্রতি পাতায় কাজ), যেখানে
পাতার সংখ্যা মোটামুটি (প্রতি ধাপের বিকল্প)^(গভীরতা)।

---

<a id="22-common-mistakes"></a>
## 22. সাধারণ ভুল

| ভুল | লক্ষণ | সমাধান |
|---------|---------|-----|
| base case নেই বা ভুল | stack overflow / segfault | ক্ষুদ্রতম ইনপুট আগে সামলাও |
| ইনপুট ছোট হয় না | অসীম recursion | প্রতিটি call base case-এর দিকে এগোতে হবে |
| বিকল্প **ফেরাতে** ভুলে যাওয়া | ভুল বা অনুপস্থিত উত্তর | প্রতিটি "choose"-এর একটি মিলানো "un-choose" |
| ভুল ক্রমে ফেরানো | নষ্ট state | যা করেছ ঠিক তার উল্টো ক্রমে ফেরাও |
| শেয়ার করা buffer-এর **পয়েন্টার** উত্তর হিসেবে রাখা | সব রাখা উত্তর একই দেখায় | লেখার সময় বর্তমান সমাধানের **কপি** রাখো |
| একই subproblem-এ দুবার recurse | সূচকীয় সময় | memoize করো, বা একবার বের করে রাখো |
| বড় ইনপুটে গভীর recursion (n = 10⁶) | ক্র্যাশ | iterative সংস্করণ বা আলাদা stack ব্যবহার করো |
| পরীক্ষার মাঝে global কাউন্টার reset নয় | ভুল মোট | প্রতি call-এর আগে state reset করো |
| আউটপুটে ডুপ্লিকেট | পুনরাবৃত্ত উত্তর | sort + সমান sibling বাদ (অংশ 16) |

**Debugging টিপ:** একটি `depth` প্যারামিটার যোগ করে `"%*s"` indentation প্রিন্ট করো (উদাহরণ 01-এর মতো) যাতে call-এর tree দেখা যায়।

---

<a id="23-phase-4-checklist"></a>
## 23. Phase 4 চেকলিস্ট

- [ ] যেকোনো recursive ফাংশনের base case আর recursive case চেনো
- [ ] `fact(4)`-এর call stack আঁকো আর বলো প্রতিটি frame-এ কী আছে
- [ ] Leap of faith ব্যবহার করো: sum/max/reverse/palindrome trace না করে recursively লেখো
- [ ] কাজ call-এর আগে বনাম পরে হলে আউটপুটের ক্রম অনুমান করো
- [ ] Fast power, gcd আর binary search recursively লেখো
- [ ] Mutual recursion ব্যাখ্যা করো আর expression evaluator লেখো
- [ ] fib(5)-এর recursion tree আঁকো আর memoization যোগ করো
- [ ] Tower of Hanoi সমাধান করো আর 2ⁿ − 1 চাল প্রমাণ করো
- [ ] আলাদা stack দিয়ে recursion-কে লুপে বদলাও
- [ ] উপসেট (pick/not-pick), বিন্যাস (দুভাবে) আর সমাবেশ বানাও
- [ ] Backtracking template মুখস্থ লেখো: choose → explore → un-choose
- [ ] Sort + skip-equal-siblings দিয়ে ডুপ্লিকেট উত্তর সরাও
- [ ] O(1) নিরাপত্তা যাচাইসহ N-Queens, আর bitmask দিয়ে Sudoku সমাধান করো
- [ ] Grid backtracking করো আর জানো visited ঘর কখন unmark করতে হয়
- [ ] অন্তত তিনটি pruning কৌশল প্রয়োগ করো
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 5 — Searching আর Sorting।
