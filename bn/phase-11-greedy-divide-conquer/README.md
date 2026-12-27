# Phase 11 — Greedy & Divide and Conquer

> **এই phase-এর লক্ষ্য:** দুটি বড় **algorithm design paradigm**-এ দক্ষ হও।
> **Greedy:** প্রতিটি ধাপে locally best পছন্দ করো আর কখনো পেছনে তাকিও না। এটি সরল আর দ্রুত, কিন্তু সঠিক
> **শুধু** তখন যখন তুমি প্রমাণ করতে পারো। **Divide and conquer:** সমস্যা ভাগ করো, অংশগুলো recursively সমাধান করো,
> ফল জোড়ো। তুমি greedy পছন্দ *প্রমাণ* করতে শিখবে (exchange argument), দেখবে greedy কখন ব্যর্থ হয়, আর
> **master theorem** দিয়ে recursive অ্যালগরিদম বিশ্লেষণ করবে। পথে: Huffman coding, interval scheduling, closest pair,
> Karatsuba, Strassen, median of medians আর fast exponentiation।
>
> **আনুমানিক সময়:** 1.5–2 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 4 (recursion), Phase 5 (sorting, binary search, merge sort), Phase 9 (heap), Phase 10 (DSU, MST)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-11-greedy-divide-conquer/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 17টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান + heap.h, dsu.h, rnd.h, সব brute force দিয়ে যাচাই
└── Makefile             <- make / make test / make clean
```

এই phase-এর প্রতিটি greedy সমাধান ছোট random input-এ একটি **exhaustive search** দিয়ে যাচাই।
এই phase-এর সবচেয়ে জরুরি অভ্যাস: **greedy ভাবনা নির্দোষ প্রমাণ না হওয়া পর্যন্ত দোষী।**

---

<a id="table-of-contents"></a>
## সূচিপত্র

**অংশ A — Greedy**
1. [Greedy অ্যালগরিদম কী?](#1-what-is-greedy)
2. [Greedy কখন কাজ করে?](#2-when-does-greedy-work)
3. [Greedy পছন্দ প্রমাণ করা](#3-proving-greedy)
4. [Coin change: greedy ব্যর্থ হতে পারে](#4-coin-change)
5. [Activity selection](#5-activity-selection)
6. [Interval patterns](#6-interval-patterns)
7. [Fractional বনাম 0/1 knapsack](#7-knapsack)
8. [Scheduling](#8-scheduling)
9. [Huffman coding](#9-huffman-coding)
10. ["সবচেয়ে দূরে পৌঁছানো" greedy](#10-farthest-reach)
11. [Sorting, heap আর two pointer-সহ greedy](#11-greedy-toolbox)
12. [Greedy নাকি DP?](#12-greedy-or-dp)

**অংশ B — Divide and conquer**

13. [তিনটি ধাপ](#13-three-steps)
14. [Recurrence আর master theorem](#14-master-theorem)
15. [Fast exponentiation](#15-fast-exponentiation)
16. [Closest pair of points](#16-closest-pair)
17. [Karatsuba আর Strassen](#17-karatsuba-and-strassen)
18. [Median of medians](#18-median-of-medians)
19. [Skyline আর majority](#19-skyline-and-majority)
20. [D&C যা তুমি আগেই জানো](#20-dc-you-already-know)
21. [সারাংশ আর সাধারণ bug](#21-summary-and-common-bugs)
22. [Phase 11 চেকলিস্ট](#22-phase-11-checklist)

---

# অংশ A — Greedy

<a id="1-what-is-greedy"></a>
## 1. Greedy কী?

> **Greedy অ্যালগরিদম** ধাপে ধাপে সমাধান বানায়। প্রতিটি ধাপে সেই পছন্দ নেয় যা **এখন সেরা** মনে হয়
> আর **কখনো মত বদলায় না**।

> 🏠 **বাস্তব জীবনের উদাহরণ:** দোকানদার খুচরো ফেরত দেয়। ₹2888-এর জন্য সে দেয় 2000, 500, 200, 100, 50, 20, 10, 5, 2, 1:
> সবসময় সবচেয়ে বড় নোট যা এখনো আঁটে। আগাম পরিকল্পনা নেই, নোট ফেরত নেওয়া নেই।

```mermaid
flowchart TD
    S["ফাঁকা সমাধান দিয়ে শুরু"] --> C{"পছন্দ বাকি?"}
    C -- না --> D["শেষ"]
    C -- হ্যাঁ --> B["এখন সেরা মনে হওয়া পছন্দ বাছো<br/>(কোনো নিয়মে: ক্ষুদ্রতম, সবচেয়ে আগের, সবচেয়ে সস্তা...)"]
    B --> F{"এখনো সম্ভব?"}
    F -- হ্যাঁ --> A["যোগ করো - চিরতরে"]
    F -- না --> X["বাদ দাও - চিরতরে"]
    A --> C
    X --> C
```

Greedy অ্যালগরিদম সাধারণত **sort + এক pass** (O(n log n)) বা **heap + এক pass**। এটি দ্রুত আর ছোট,
আর এটি **প্রায়ই ভুল**।

---

<a id="2-when-does-greedy-work"></a>
## 2. Greedy কখন কাজ করে?

Greedy সঠিক যখন সমস্যায় দুটোই থাকে:

| বৈশিষ্ট্য | অর্থ |
|----------|---------|
| **Greedy-choice property** | কোনো optimal সমাধান greedy পছন্দ দিয়ে **শুরু হয়** |
| **Optimal substructure** | সেই পছন্দের পর যা থাকে তা একই সমস্যার ছোট copy, আর সেটি optimally সমাধান করলে কাজ শেষ |

শুধু optimal substructure থাকলে সাধারণত **dynamic programming** (Phase 12) লাগে। DP সব পছন্দ চেষ্টা করে;
greedy একটিতে স্থির হয়।

---

<a id="3-proving-greedy"></a>
## 3. Greedy প্রমাণ করা

<a id="the-exchange-argument-the-most-used-proof"></a>
### Exchange argument (সবচেয়ে বেশি ব্যবহৃত প্রমাণ)

```mermaid
flowchart LR
    O["যেকোনো optimal সমাধান OPT নাও"] --> D{"OPT কি greedy-র<br/>প্রথম পছন্দের সাথে মেলে?"}
    D -- হ্যাঁ --> R["বাকিতে recurse"]
    D -- না --> S["OPT-এর পছন্দ greedy-র পছন্দের সাথে SWAP করো"]
    S --> N["দেখাও ফল এখনো বৈধ<br/>আর খারাপ নয়"]
    N --> R
```

যেমন activity selection-এ OPT-এর প্রথম activity-কে সেটির সাথে swap করো যা **সবচেয়ে আগে শেষ** হয়। সেটি পরে শেষ হয় না,
তাই OPT-এর রাখা কিছুর সাথে সংঘর্ষ হয় না। গণনা একই থাকে।

<a id="greedy-stays-ahead"></a>
### "Greedy এগিয়ে থাকে"

Induction দিয়ে দেখাও প্রতিটি ধাপের পর greedy-র আংশিক সমাধান অন্য যেকোনো অ্যালগরিদমের সমান ধাপের পরের
সমাধানের মতোই ভালো। উদাহরণ: k-টি বাছাইয়ের পর greedy-র k-তম activity OPT-এর k-তমের পরে শেষ হয় না।

<a id="the-practical-check"></a>
### ব্যবহারিক যাচাই

একটি **brute force** লেখো (সব subset বা সব ক্রম চেষ্টা করো) আর হাজার হাজার ছোট random input-এ তুলনা করো।
এখানে প্রতিটি সমাধান তাই করে। উদাহরণ 02 দেখায় "earliest start" আর "shortest first" যুক্তিসঙ্গত মনে হলেও
শত শত random ক্ষেত্রে ব্যর্থ হয়।

---

## 4. Coin change

📄 উদাহরণ: `examples/01_coin_change_greedy.c`

| Coin | পরিমাণ | Greedy | সেরা |
|-------|--------|--------|------|
| ভারতীয় ₹ {1,2,5,10,20,50,100,200,500,2000} | যেকোনো | optimal (0..3000 যাচাই) | একই |
| {1, 3, 4} | 6 | 4+1+1 = **3 coins** | 3+3 = **2 coins** |

যেসব coin system-এ greedy সবসময় optimal তাদের **canonical** বলে। আসল currency canonical হওয়ার জন্য নকশা করা হয়।
যেকোনো coin set-এ DP লাগে (Phase 12)।

> ⚠️ **শিক্ষা:** একই অ্যালগরিদম এক input পরিবারে সঠিক আর অন্যটিতে ভুল হতে পারে।
> শুধু প্রশ্নের উদাহরণে চলেছে বলে greedy ভাবনায় ভরসা কোরো না।

---

## 5. Activity selection

📄 উদাহরণ: `examples/02_activity_selection.c`

সমস্যা: activity `[start, end)`। Overlap না করা **সর্বোচ্চ সংখ্যক** বাছো।

**Greedy: END time অনুযায়ী sort করো, আর প্রতিটি activity নাও যা আগের নেওয়াটি শেষ হওয়ার পর শুরু হয়।**

```
time   0    2    4    6    8    10   12   14
A      [=======)                               ends 4  ✓ take
B           [====)                             ends 5  ✗ overlaps A
C         [===========)                        ends 6  ✗
D                  [===)                       ends 7  ✓ take (starts 5 ≥ 4)
E                          [=======)           ends 11 ✓ take
```

| নিয়ম | Optimal? | Counter-example ভাবনা |
|------|----------|----------------------|
| সবচেয়ে আগে **end** | ✅ | (নেই, এটি প্রমাণিত) |
| সবচেয়ে আগে start | ❌ | আগে শুরু হওয়া একটি লম্বা activity অনেক ছোটকে আটকায় |
| সবচেয়ে ছোট আগে | ❌ | একটি ছোট activity যা দুটি compatible লম্বার সাথে overlap করে |
| সবচেয়ে কম সংঘাত | ❌ | চতুর গঠন আছে |

> 🏠 **বাস্তব জীবনের উদাহরণ:** একটি seminar hall-এ সর্বোচ্চ সংখ্যক বক্তৃতা আঁটানো।

---

<a id="6-interval-patterns"></a>
## 6. Interval pattern

📄 উদাহরণ: `examples/04_interval_patterns.c`

| প্রশ্ন | কী দিয়ে sort | Sweep |
|----------|---------|-------|
| overlapping interval **merge** করো | start | শেষ merged interval বাড়াও বা নতুন শুরু করো |
| সবচেয়ে কম **সরানো** যাতে overlap না থাকে | end | n − (activity selection) |
| প্রতিটি interval বিদ্ধ করা সবচেয়ে কম **বিন্দু** | end | প্রতিটি অবিদ্ধ interval-এর শেষে বিন্দু রাখো |
| সব meeting-এর জন্য সবচেয়ে কম **ঘর** | start আর end আলাদা | start-এ +1, end-এ −1; উত্তর সর্বোচ্চ গণনা |
| নতুন interval **insert** করো | (আগেই sorted) | আগেরগুলো copy, overlap merge, পরেরগুলো copy |

```mermaid
flowchart TD
    Q{"interval প্রশ্ন"} -- "overlapping জোড়ো" --> M["START দিয়ে sort, merge"]
    Q -- "রাখো / বিদ্ধ করো / সরাও" --> E["END দিয়ে sort, greedy"]
    Q -- "একসাথে কতগুলো" --> W["event: +1 start, -1 end<br/>sort, running max"]
```

> ⚠️ ঠিক করো `[1, 3]` আর `[3, 5]` overlap করে কি না। Closed interval-এ তারা বিন্দু 3 ভাগ করে। Meeting
> `[s, e)`-এ 10:00-এ শেষ হওয়াটি 10:00-এ শুরু হওয়াটির জন্য ঘর খালি করে। বেশিরভাগ interval bug হলো `<` বনাম `<=`।

> 🏠 **বাস্তব জীবনের উদাহরণ:** কলেজের কতগুলো lecture hall লাগবে (rooms); ডাক্তারের booked slot merge করা (merge);
> সবচেয়ে কম security guard রাখা যাতে প্রতিটি shift-এ একজন থাকে (stabbing points)।

---

## 7. Knapsack

📄 উদাহরণ: `examples/03_fractional_knapsack.c`

ক্ষমতা W-এর একটি ব্যাগ আর (weight, value)-এর বস্তু:

| ধরন | বস্তুর অংশ নেওয়া যায়? | অ্যালগরিদম |
|---------|------------------------|-----------|
| **fractional** (চাল, চিনি, সোনার গুঁড়ো) | হ্যাঁ | value/weight অনুযায়ী **greedy**, শেষ বস্তু আংশিক |
| **0/1** (laptop, camera) | না | **DP** (Phase 12)। Greedy ব্যর্থ: W=50, item (10,60), (20,100), (30,120) → greedy 160, সেরা 220 |

> 💡 অনুপাত `v1/w1` আর `v2/w2` integer দিয়ে তুলনা করো: `v1 * w2` বনাম `v2 * w1`। floating-point rounding নেই।

---

## 8. Scheduling

📄 উদাহরণ: `examples/07_scheduling_exchange.c`, `examples/05_job_sequencing.c`

| লক্ষ্য (একটি machine) | Greedy নিয়ম | কেন (exchange argument) |
|--------------------|-------------|-------------------------|
| **মোট / গড় completion time** minimise করো | **shortest job first** | লম্বা job ছোটটির আগে swap করলে ছোটটিকে অপেক্ষা করতে হয় |
| **maximum lateness** minimise করো | **earliest deadline first** (দৈর্ঘ্য উপেক্ষা!) | ভুল ক্রমের জোড়া swap করলে সবচেয়ে খারাপ lateness কখনো বাড়ে না |
| deadline-সহ unit job, **profit** maximise করো | সর্বোচ্চ profit আগে, deadline-এর ≤ **শেষ ফাঁকা slot**-এ | কড়া deadline-এর job-এর জন্য আগের slot রাখো |
| deadline-এর আগে শেষ job-এর সংখ্যা maximise করো (দৈর্ঘ্য ভিন্ন) | deadline অনুযায়ী, **max-heap**-সহ; দেরি হলে দীর্ঘতম বাদ | সমস্যা 14 |

> 🏠 **বাস্তব জীবনের উদাহরণ:** photocopy-র দোকান। আগে 300-পাতার thesis করলে সব customer মোট 1217 মিনিট অপেক্ষা করে;
> আগে ছোট job করলে তা 320 (উদাহরণ 07)।

**Union-find দিয়ে job sequencing:** "d-এর ≤ শেষ ফাঁকা slot" খুঁজতে `parent[t]`-কে t-এর ≤ শেষ ফাঁকা slot-এর দিকে নির্দেশ করতে দাও।
Slot t ব্যবহার করলে তা t−1-এ যুক্ত হয়। পেছনে scan-এর বদলে প্রতি job প্রায় O(1) (উদাহরণ 05)।

---

## 9. Huffman coding

📄 উদাহরণ: `examples/06_huffman_coding.c`

**লক্ষ্য:** প্রতিটি symbol-এর binary code, যেখানে ঘনঘন symbol **ছোট** code পায়, আর **কোনো code অন্যটির
prefix নয়**। তখন bit stream separator ছাড়াই decode করা যায়।

**Greedy:** বারবার **দুটি সবচেয়ে কম আসা** node merge করো (min-heap দিয়ে)।

```mermaid
flowchart TD
    R["35"] -->|0| X["15"]
    R -->|1| A["a: 20"]
    X -->|0| Y["7"]
    X -->|1| B["b: 8"]
    Y -->|0| C["c: 3"]
    Y -->|1| D["d: 4"]
```

Code edge থেকে পড়া হয়: a = `1`, b = `01`, d = `001`, c = `000`।

- মোট encoded bit = সব **internal** node-এর weight-এর যোগফল (merge খরচ)। উদাহরণ 06 এটি assert করে।
- উদাহরণ 06 35-অক্ষরের message **113 bit**-এ encode করে, স্থির 8-bit code-এর 280 bit-এর তুলনায়।
- একই "দুটি ক্ষুদ্রতম merge করো" greedy **"ন্যূনতম খরচে দড়ি জোড়ো"** আর **sorted file-এর optimal merge** সমাধান করে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ZIP/gzip, PNG, JPEG আর MP3 সবাই Huffman coding একটি ধাপ হিসেবে ব্যবহার করে। Morse code-ও একই ভাবনা মানে:
> E (সবচেয়ে সাধারণ অক্ষর) একটি মাত্র dot।

---

<a id="10-farthest-reach"></a>
## 10. সবচেয়ে দূরে পৌঁছানো

📄 উদাহরণ: `examples/08_jump_game_reach.c`

কিছু greedy অ্যালগরিদম শুধু track করে **তুমি কতদূর যেতে পারো**:

| সমস্যা | Greedy state |
|---------|--------------|
| jump game: শেষে পৌঁছানো যাবে? | প্রতিটি i ≤ reach-এ `reach = max(reach, i + a[i])` |
| সবচেয়ে কম jump | queue ছাড়া level ধরে BFS: k-টি jump-এ পৌঁছনীয় index-এর window [l, r] |
| gas station circuit | tank i-তে ঋণাত্মক হলে i-এর আগের কোনো start কাজ করে না, তাই i+1 থেকে শুরু করো |
| [0, T] ঢাকতে সবচেয়ে কম tap / video clip | start অনুযায়ী sort, প্রতিবার সবচেয়ে দূরের end পর্যন্ত বাড়াও |
| refuelling stop (সমস্যা 22) | station পেরোও, max-heap-এ মনে রাখো, আর দরকার হলেই **সবচেয়ে বড়**টি থেকে refuel করো |

> 🏠 **বাস্তব জীবনের উদাহরণ:** truck চালক ঠিক করে কোন petrol pump-এ থামবে। যতদূর পারো চালাও,
> আর থামতেই হলে ভাবো পেরিয়ে আসা সবচেয়ে বড় pump-এ ভরলে ভালো হতো।

---

## 11. Greedy toolbox

| Tool | সাধারণ greedy |
|------|----------------|
| একটি key দিয়ে **sort** | interval, scheduling, assign cookies, boats |
| custom **comparator** | "অঙ্ক থেকে বৃহত্তম সংখ্যা": a, b-কে concatenation `ab` আর `ba` তুলনা করে সাজাও |
| **heap** | সবসময় পরের সবচেয়ে জরুরি / সস্তা / ঘনঘন আসাটি process করো (Huffman, task scheduler, IPO) |
| sort-এর পর **two pointers** | সবচেয়ে ভারীকে সবচেয়ে হালকার সাথে জোড়ো (boats), ক্ষুদ্রতমকে ক্ষুদ্রতমের সাথে মেলাও (cookies) |
| **monotonic stack** | delete-এর পর lexicographically ক্ষুদ্রতম ফল (remove k digits, remove duplicate letters) |
| **counting** | স্ট্রিং এমনভাবে সাজাও যাতে দুই প্রতিবেশী না মেলে: সবচেয়ে বেশি আসা অক্ষর আগে রাখো |

---

<a id="12-greedy-or-dp"></a>
## 12. Greedy নাকি DP?

```mermaid
flowchart TD
    P["optimisation সমস্যা"] --> Q{"কোনো স্বাভাবিক 'best first' নিয়ম আছে?"}
    Q -- না --> DP["DP চেষ্টা করো (Phase 12)"]
    Q -- হ্যাঁ --> E{"তুমি কি প্রমাণ করতে পারো?<br/>(exchange argument)"}
    E -- হ্যাঁ --> G["GREEDY: sort/heap + এক pass"]
    E -- "নিশ্চিত নই" --> B["brute force লেখো,<br/>random input-এ তুলনা করো"]
    B -- "সবসময় মেলে" --> G
    B -- "counter-example পাওয়া গেছে" --> DP
```

| সমস্যা | Greedy? |
|---------|---------|
| fractional knapsack / 0-1 knapsack | ✅ / ❌ (DP) |
| activity selection / weighted activity selection (প্রতিটির মান আছে) | ✅ / ❌ (DP) |
| coin change, canonical / যেকোনো coin | ✅ / ❌ (DP) |
| MST (Kruskal, Prim), Dijkstra | ✅ (দুটোই greedy!) |
| ঋণাত্মক edge-এ shortest path | ❌ (Bellman-Ford DP-র মতো) |
| longest increasing subsequence | ❌ (DP, বা patience sorting) |

---

# অংশ B — Divide and conquer

<a id="13-three-steps"></a>
## 13. তিনটি ধাপ

📄 উদাহরণ: `examples/09_dc_max_subarray.c`

```mermaid
flowchart TD
    P["আকার n-এর সমস্যা"] --> D["DIVIDE<br/>আকার n/b-এর a-টি subproblem-এ"]
    D --> C1["CONQUER<br/>প্রত্যেকটি recursively সমাধান করো"]
    D --> C2["..."]
    C1 --> M["COMBINE<br/>sub-answer f(n) সময়ে"]
    C2 --> M
    M --> A["উত্তর"]
```

| অ্যালগরিদম | Divide | Combine |
|-----------|--------|---------|
| merge sort | মাঝে ভাঙো | **merge**: O(n) |
| quick sort | **partition**: O(n) | কিছু নয় |
| binary search | মাঝ দেখো, একটি অর্ধেক রাখো | কিছু নয় |
| max subarray | মাঝে ভাঙো | মাঝ **পেরোনো** সেরা উত্তর |
| closest pair | x দিয়ে ভাঙো | রেখার কাছের **strip** যাচাই করো |
| Karatsuba | অঙ্ক ভাঙো | 3টি গুণফল আর যোগ |

> 🏠 **বাস্তব জীবনের উদাহরণ:** stadium-এর ভিড় গোনা। 4 জন supervisor-এর প্রত্যেককে stand-এর এক চতুর্থাংশ দাও; প্রত্যেকে নিজেরটা
> section leader-দের মধ্যে ভাগ করে, এভাবে; তারপর ফেরার পথে গণনা যোগ হয়।

**কৌশল: বাড়তি তথ্য ফেরত দাও।** প্রতিটি অর্ধেক (sum, best prefix, best suffix, best) ফেরত দিলে max-subarray combine
O(1) হয় আর পুরো অ্যালগরিদম O(n)। ঠিক এটাই segment-tree node রাখে (Phase 9, সমস্যা 36)।

---

## 14. Master theorem

📄 উদাহরণ: `examples/15_master_theorem.c`

**T(n) = a·T(n/b) + O(n^d)**-এর জন্য:

```mermaid
flowchart TD
    T["T(n) = a T(n/b) + n^d"] --> C{"a-কে b^d-এর সাথে তুলনা করো"}
    C -- "a < b^d" --> R1["Theta(n^d)<br/>top level প্রধান"]
    C -- "a = b^d" --> R2["Theta(n^d log n)<br/>প্রতিটি level সমান"]
    C -- "a > b^d" --> R3["Theta(n^(log_b a))<br/>leaf প্রধান"]
```

| অ্যালগরিদম | a, b, d | ফল |
|-----------|---------|--------|
| binary search | 1, 2, 0 | Θ(log n) |
| merge sort | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (simple combine) | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (4-value combine) | 2, 2, 0 | Θ(n) |
| Karatsuba | 3, 2, 1 | Θ(n^1.585) |
| Strassen | 7, 2, 2 | Θ(n^2.807) |
| naive block matrix multiply | 8, 2, 2 | Θ(n³) |

**Recursion-tree অন্তর্দৃষ্টি:** level k-তে aᵏ-টি subproblem, প্রতিটি আকার n/bᵏ, (n/bᵏ)^d কাজ করে। তাই প্রতি level-এর কাজ
জ্যামিতিকভাবে বাড়ে, একই থাকে, বা কমে, যা তিনটি ক্ষেত্র দেয়।

সরল রূপে **ঢাকা হয় না**: অসম ভাগ যেমন median of medians, T(n) = T(n/5) + T(7n/10) + n। সেখানে recursion
tree ব্যবহার করো: ভগ্নাংশ মিলিয়ে 9/10 < 1, তাই প্রতিটি level ছোট হয় আর মোট O(n)।

---

## 15. Fast exponentiation

📄 উদাহরণ: `examples/10_fast_power.c`

```c
u64 power(u64 x, u64 n, u64 m) {        // O(log n)
    u64 r = 1 % m; x %= m;
    while (n) { if (n & 1) r = r * x % m; x = x * x % m; n >>= 1; }
    return r;
}
```

- Recursive রূপ: `xⁿ = (x^(n/2))²` (n বিজোড় হলে x দিয়ে গুণ)। **একটি** recursive call করো আর আবার ব্যবহার করো।
  দুটি call O(n) ফিরিয়ে আনবে।
- **Matrix exponentiation:** যেকোনো linear recurrence (Fibonacci, tribonacci, দৈর্ঘ্য k-এর path গোনা) matrix power হয়ে যায়।
  উদাহরণ 10 প্রায় 60টি matrix গুণে F(10¹⁸) mod 10⁹+7 বের করে।
- `uint64_t`-এ গুণের আগে দুটি factor 2³²-এর নিচে রাখো, নইলে গুণফল overflow করে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** যখনই তুমি `https://` page খোলো, RSA encryption mod n বিশাল ঘাত বের করে।

---

## 16. Closest pair

📄 উদাহরণ: `examples/11_closest_pair.c`

1. x দিয়ে sort করো আর median x-এ ভাঙো।
2. d = বাঁ আর ডানের নিকটতম দূরত্বের মধ্যে ছোটটি।
3. শুধু বিভাজক রেখা থেকে d-এর মধ্যের বিন্দু (**strip**) উন্নত করতে পারে। y অনুযায়ী sorted, প্রতিটি strip বিন্দুকে
   শুধু সেই প্রতিবেশীর সাথে তুলনা করতে হয় যাদের y d-এর মধ্যে (সর্বোচ্চ প্রায় 7টি, packing argument)।

Recursion-এর সময় y দিয়ে merge করা (merge sort-এর মতো) এটিকে **O(n log n)** রাখে। Squared distance
`long long`-এ তুলনা করো, যাতে `sqrt` বা floating point লাগে না।

> 🏠 **বাস্তব জীবনের উদাহরণ:** দুটি বিমান খুব কাছে এলে air-traffic control-এর সতর্কতা; game-এ collision যাচাই।

---

<a id="17-karatsuba-and-strassen"></a>
## 17. Karatsuba আর Strassen

📄 উদাহরণ: `examples/12_karatsuba.c`, `examples/13_strassen.c`

মূল ভাবনা: **কম recursive call সস্তা combine-এর চেয়ে ভালো।**

**Karatsuba** (বড় সংখ্যার গুণ)। x = a·B + b আর y = c·B + d হলে:

```
ac,   bd,   (a+b)(c+d) − ac − bd = ad + bc      ← 3 multiplications instead of 4
T(n) = 3T(n/2) + O(n) = O(n^1.585)
```

**Strassen** (matrix): 8-এর বদলে 7টি block গুণফল, O(n^2.807) দেয়।

দুটোই একটি cutoff-এর (এখানে 32) নিচে সরল পদ্ধতিতে যায়, কারণ ছোট input-এ recursion overhead প্রধান।

> 🏠 **বাস্তব জীবনের উদাহরণ:** big-integer library (Python-এর `int`, GMP) কয়েকশো অঙ্কের সংখ্যায় Karatsuba ব্যবহার করে,
> আর তার ওপরে আরও দ্রুত FFT-based পদ্ধতি।

---

## 18. Median of medians

📄 উদাহরণ: `examples/14_median_of_medians.c`

Quickselect **গড়ে** O(n)। O(n) **নিশ্চিত** করতে এমন pivot বাছো যা প্রমাণিতভাবে মাঝের কাছে:

1. 5-এর group-এ ভাঙো আর প্রতিটি group-এর median নাও।
2. সেই median-গুলোর median **recursively** pivot হিসেবে নাও।
3. Three-way partition করো আর **একটি** দিকে recurse করো।

Pivot-এর প্রতিটি দিকে অন্তত ~3n/10টি উপাদান, তাই T(n) ≤ T(n/5) + T(7n/10) + O(n) = **O(n)**।

---

<a id="19-skyline-and-majority"></a>
## 19. Skyline আর majority

📄 উদাহরণ: `examples/16_skyline.c`, `examples/17_majority_vote.c`

- **Skyline:** প্রতিটি অর্ধেকের outline বের করো, তারপর দুটি outline দুটি sorted list-এর মতো **merge** করো,
  max(h₁, h₂) রেখে। O(n log n)।
- **Majority element** (n/2-এর বেশি উপস্থিতি):
  - D&C: পুরোটার majority অন্তত একটি অর্ধেকের majority হতে হবে।
  - **Boyer-Moore voting**: আলাদা উপাদানের জোড়া কাটাকাটি হয়; O(n) সময়, O(1) মেমরি।
    সবসময় দ্বিতীয় pass দিয়ে **যাচাই** করো, কারণ হয়তো কোনো majority নেই।

> 🏠 **বাস্তব জীবনের উদাহরণ:** বিমান আর মহাকাশযানে triple-redundant sensor সেই মান নেয় যাতে 3-এর মধ্যে অন্তত 2টি একমত।
> এটি majority voting।

---

<a id="20-dc-you-already-know"></a>
## 20. D&C যা তুমি আগেই জানো

| Phase | অ্যালগরিদম | Divide and conquer? |
|-------|-----------|---------------------|
| 5 | binary search, merge sort, quick sort, quickselect | হ্যাঁ |
| 5 | counting inversions (merge sort-এর ভেতরে) | হ্যাঁ |
| 9 | segment tree build/query | হ্যাঁ, index পরিসরে |
| 9 | tree recursion (height, diameter) | হ্যাঁ, left আর right subtree |
| 11 | অংশ B-র সবকিছু | হ্যাঁ |
| 12 | dynamic programming | D&C **আর মেমরি**, যখন subproblem overlap করে |

> 💡 **D&C বনাম DP:** subproblem **স্বাধীন** হলে (অ্যারের দুই অর্ধেক) D&C ব্যবহার করো। একই subproblem
> বারবার এলে (fib(n−1) আর fib(n−2) দুটোরই fib(n−3) লাগে), সাধারণ D&C exponential। উত্তর রাখো।
> এটাই DP।

---

<a id="21-summary-and-common-bugs"></a>
## 21. সারাংশ আর সাধারণ bug

| কৌশল | সাধারণ খরচ | মূল ভাবনা |
|-----------|-------------|----------|
| greedy (sort + pass) | O(n log n) | একটি প্রমাণিত "best first" নিয়ম |
| greedy (heap) | O(n log n) | সবসময় সেরা বর্তমান বিকল্প process করো |
| interval sweep | O(n log n) | start (merge) বা end (select) অনুযায়ী sort |
| Huffman | O(n log n) | দুটি ক্ষুদ্রতম merge করো |
| O(n) combine-এর D&C | O(n log n) | merge sort pattern |
| fast power | O(log n) | square আর multiply |
| Karatsuba / Strassen | n^1.585 / n^2.807 | কম subproblem |
| median of medians | O(n) worst case | নিশ্চিত ভালো pivot |

| Bug | সমাধান |
|-----|-----|
| "উদাহরণে চলেছে" greedy | random ছোট input-এ brute force-এর সাথে তুলনা করো |
| ভুল key দিয়ে interval sort | merge: start; select/stab/remove: end |
| ছোঁয়া interval-এ `<` বনাম `<=` | আগে closed বনাম half-open ঠিক করো |
| float দিয়ে অনুপাত তুলনা | `long long`-এ cross-multiply করো |
| comparator `return a - b` overflow | `(a > b) - (a < b)` |
| fast power নিজেকে দুবার call করে | half একবার বের করো, তারপর square করো |
| `x * x % m`-এ overflow | x < 2³² রাখো, বা `__int128` ব্যবহার করো |
| D&C base case নেই বা ভুল (n = 1 বনাম n = 2) | আকার 0, 1, 2, 3 স্পষ্টভাবে পরীক্ষা করো |
| মেমরি ছাড়া overlapping subproblem-এ recurse | এটি DP (Phase 12) |
| Boyer-Moore ফল যাচাই করা হয়নি | সবসময় দ্বিতীয় counting pass করো |

---

<a id="22-phase-11-checklist"></a>
## 22. Phase 11 চেকলিস্ট

- [ ] Greedy-choice property আর optimal substructure ব্যাখ্যা করো
- [ ] Exchange argument দিয়ে greedy পছন্দ প্রমাণ করো, আর একটি brute force-এর সাথে পরীক্ষা করো
- [ ] এমন একটি coin system দেখাও যেখানে greedy ব্যর্থ হয়
- [ ] Activity selection, আর 4টি interval pattern (merge, remove, stab, rooms)
- [ ] Fractional knapsack, আর ব্যাখ্যা করো 0/1-এ কেন DP লাগে
- [ ] Scheduling: SPT, EDF, DSU দিয়ে job sequencing
- [ ] Huffman code বানাও; encode আর decode করো
- [ ] Farthest-reach greedy (jump game, gas station, refuelling)
- [ ] D&C: তিনটি ধাপ; D&C max subarray, আর 4-value combine কীভাবে এটিকে O(n) করে
- [ ] Master theorem দিয়ে recurrence সমাধান করো (তিনটি ক্ষেত্র)
- [ ] Fast exponentiation আর matrix exponentiation
- [ ] Closest pair, Karatsuba, Strassen, median of medians, skyline, majority vote
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 12 — Dynamic programming।
