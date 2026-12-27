# Phase 13 — Advanced Topics

> **এই phase-এর লক্ষ্য:** কঠিন interview, competitive
> programming আর বাস্তব system-এ আসা technique দিয়ে course শেষ করা:
>
> - **string algorithms:** KMP, Z, Manacher, Aho-Corasick, suffix arrays
> - **network flow আর matching**
> - নির্ভুল integer arithmetic-সহ **computational geometry**
> - **advanced data structures:** skip list, treap, persistent segment tree, sqrt decomposition আর Mo's algorithm
> - **practical engineering topics:** randomised algorithm, firmware-এর জন্য fixed-block memory pool, O(1) LFU cache,
>   advanced bit trick, আর number theory (Miller-Rabin, CRT, linear sieve)
>
> প্রতিটি topic আগের phase-এর ওপর গড়ে ওঠে। এটাই মূল কথা: এখন তুমি tool মেলাও।
>
> **আনুমানিক সময়:** 3 সপ্তাহ। যে অংশ লাগে বাছো; সেগুলো মোটামুটি স্বাধীন।
>
> **পূর্বশর্ত:** আগের সব phase, বিশেষত 9 (tree), 10 (graph) আর 12 (DP)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-13-advanced-topics/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি solution + helper: flow.h (Dinic max flow), sa.h (suffix array + LCP), geom.h (integer geometry), rnd.h; সব যাচাইকৃত
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## সূচিপত্র

**অংশ A — String algorithms**
1. [বিশেষ string algorithm কেন?](#1-why-string-algorithms)
2. [KMP আর prefix function](#2-kmp)
3. [Z-algorithm](#3-z-algorithm)
4. [Manacher (সব palindrome)](#4-manacher)
5. [Aho-Corasick (অনেক pattern)](#5-aho-corasick)
6. [Suffix array আর LCP](#6-suffix-array)

**অংশ B — Flow আর matching**

7. [Maximum flow](#7-maximum-flow)
8. [Minimum cut আর flow দিয়ে modelling](#8-minimum-cut)
9. [Bipartite matching](#9-bipartite-matching)

**অংশ C — Computational geometry**

10. [Cross product](#10-cross-product)
11. [Segment আর polygon](#11-segments-and-polygons)
12. [Convex hull](#12-convex-hull)

**অংশ D — Advanced data structures**

13. [Skip list](#13-skip-list)
14. [Treap (আর implicit treap)](#14-treap)
15. [Persistent data structures](#15-persistent)
16. [Sqrt decomposition আর Mo's algorithm](#16-sqrt-and-mo)

**অংশ E — Practical engineering**

17. [Randomised algorithms](#17-randomised-algorithms)
18. [Memory pools (embedded)](#18-memory-pools)
19. [LFU cache](#19-lfu-cache)
20. [Advanced bit tricks](#20-bit-tricks)
21. [Number theory toolkit](#21-number-theory)
22. [এরপর কোথায় যাবে](#22-where-next)
23. [সারসংক্ষেপ আর সাধারণ bug](#23-summary-and-common-bugs)
24. [Phase 13 checklist আর course সমাপ্তি](#24-checklist)

---

# অংশ A — String algorithms

<a id="1-why-string-algorithms"></a>
## 1. String algorithm কেন?

Naive pattern search প্রতিটি অবস্থানে pattern তুলনা করে: **O(n·m)**। "aaaa…a"-র মতো text-এ pattern
"aaa…ab" হলে এটি worst case। উদাহরণ 01 naive search-এ **19,001,000**টি তুলনা আর একই input-এ KMP-তে **59,000**
মাপে।

| প্রয়োজন | অ্যালগরিদম | সময় |
|------|-----------|------|
| একটি pattern, সব occurrence | KMP বা Z | O(n + m) |
| hashing-based matching | Rabin-Karp (Phase 8) | O(n + m) প্রত্যাশিত |
| একসাথে প্রতিটি palindrome | Manacher | O(n) |
| একসাথে অনেক pattern | Aho-Corasick | O(n + Σm + matches) |
| একটি নির্দিষ্ট text-এ অনেক query | suffix array (+ LCP) | O(n log n) build |

---

## 2. KMP

📄 উদাহরণ: `examples/01_kmp.c`

**Prefix function** `pi[i]` হলো `p[0..i]`-এর দীর্ঘতম **proper prefix**-এর দৈর্ঘ্য যা তার
**suffix**-ও (একটি "border")।

```
p  =  a  b  a  b  a  c  a
pi =  0  0  1  2  3  0  1        pi[4] = 3: "aba" "ababa"-র prefix আর suffix দুটোই
```

j-টি মেলা অক্ষরের পর mismatch হলে pattern সরাও যাতে তার প্রথম `pi[j−1]`-টি অক্ষর
সদ্য পড়া অংশের সাথে মেলে। text-এ কখনো পিছনে যাও না।

```mermaid
flowchart TD
    S["i = পরের text char, j = এখন পর্যন্ত মেলা"] --> M{"t[i] == p[j]?"}
    M -- হ্যাঁ --> J["j++"]
    J --> F{"j == m?"}
    F -- হ্যাঁ --> R["i-m+1-এ match জানাও<br/>j = pi[j-1]"]
    F -- না --> S
    R --> S
    M -- না --> Z{"j > 0?"}
    Z -- হ্যাঁ --> B["j = pi[j-1]<br/>(ছোট border-এ ফেরো)"]
    B --> M
    Z -- না --> S
```

Prefix function একাই কাজের:
- স্ট্রিংয়ের **period**: n − pi[n−1] (সমস্যা 3)
- **সামনে অক্ষর যোগ করে ক্ষুদ্রতম palindrome:** s + '#' + reverse(s)-এর prefix function ব্যবহার করো (সমস্যা 2)
- প্রতিটি prefix কতবার আসে গোনা

> 🔧 **Embedded:** KMP O(m) state নিয়ে একবারে একটি byte process করে, তাই এটি UART/CAN byte stream-এ
> stream buffer না করেই sync pattern scan করতে পারে।

---

## 3. Z-algorithm

📄 উদাহরণ: `examples/02_z_algorithm.c`

`z[i]` = i থেকে শুরু দীর্ঘতম substring-এর দৈর্ঘ্য যা s-এর একটি **prefix**-এর সমান।

```
s = a a b x a a b
z = - 1 0 0 3 1 0
```

এটি window [l, r) রেখে O(n)-এ চলে: সবচেয়ে ডানের segment যা prefix-এর সাথে মেলে।
Pattern খুঁজতে `pattern + "$" + text`-এ z বের করো; z ≥ |pattern| এমন প্রতিটি অবস্থান একটি match।
Z আর KMP একই সমস্যা সমাধান করে। যেটা মনে রাখা সহজ সেটা ব্যবহার করো।

---

## 4. Manacher

📄 উদাহরণ: `examples/03_manacher.c`

Separator বসাও যাতে প্রতিটি palindrome-এর দৈর্ঘ্য বিজোড় হয় (`"abba"` → `"#a#b#b#a#"`)। তারপর `d[i]` = i-তে palindrome radius।
এখন পর্যন্ত পাওয়া সবচেয়ে ডানের palindrome-এর ভেতরে অবস্থান i-এর একটি **mirror** 2c − i-তে যার radius জানা,
তাই সেখান থেকে শুরু করো। এতে মোট O(n), আর তা থেকে:
- দীর্ঘতম palindromic substring
- palindromic substring-এর সংখ্যা: Σ (d[i]+1)/2

---

## 5. Aho-Corasick

📄 উদাহরণ: `examples/04_aho_corasick.c`

এক pass-এ **অনেক** pattern খুঁজতে:
1. Pattern-গুলোর একটি **trie** বানাও (Phase 9)।
2. BFS দিয়ে **failure link** যোগ করো। fail[v] v-এর স্ট্রিংয়ের দীর্ঘতম proper suffix-কে নির্দেশ করে যা trie-তেও আছে।
   এটি KMP-র prefix function, trie পর্যন্ত বাড়ানো।
3. প্রতিটি node আর অক্ষরের জন্য `go[v][c]` আগে বের করো, যাতে প্রতিটি text অক্ষর O(1) হয়।
4. বর্তমান অবস্থানে শেষ হওয়া প্রতিটি pattern জানাতে output link ব্যবহার করো, ছোটগুলো সহ।

```mermaid
flowchart LR
    R(("root")) -->|h| H(("h"))
    H -->|e| HE(("he ●"))
    HE -->|r| HER(("her"))
    HER -->|s| HERS(("hers ●"))
    R -->|s| S(("s"))
    S -->|h| SH(("sh"))
    SH -->|e| SHE(("she ●"))
    SHE -. "fail" .-> HE
    SH -. "fail" .-> H
```

যখন "she"-তে আছ আর 'r' দেখো, fail link ধরে "he"-তে যাও, তারপর "her"-এ। তাই "ushers"-এ "she" আর "hers" দুটোই পাওয়া যায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** antivirus signature scanning, network intrusion detection (Snort, Suricata), bad-word filter,
> আর DNA-তে অনেক gene motif খোঁজা।

---

## 6. Suffix array

📄 উদাহরণ: `examples/05_suffix_array.c`

**Suffix array** সব suffix-এর শুরুর অবস্থান sorted ক্রমে তালিকা করে।

```
s = banana
SA     suffix      ওপরেরটির সাথে LCP
5      a           -
3      ana         1
1      anana       3
0      banana      0
4      na          0
2      nana        2
```

- Prefix doubling দিয়ে **build** করো: pair (rank[i], rank[i+k]) ব্যবহার করে প্রথম 1, 2, 4, … অক্ষর অনুযায়ী sort করো।
  qsort-এ এটি O(n log² n)।
- **Kasai's algorithm** দিয়ে O(n)-এ **LCP**: text ক্রমে suffix ধরে চললে LCP প্রতি ধাপে সর্বোচ্চ 1 কমে।

| প্রশ্ন | SA + LCP দিয়ে উত্তর |
|----------|----------------------|
| p কি আছে, আর কোথায়? | SA-তে binary search: O(m log n) |
| আলাদা substring-এর সংখ্যা | n(n+1)/2 − Σ LCP |
| দীর্ঘতম পুনরাবৃত্ত substring | max LCP |
| a আর b-এর longest common substring | a + '#' + b-এর SA; আলাদা স্ট্রিংয়ের প্রতিবেশীদের মধ্যে max LCP |

> 🏠 **বাস্তব জীবনের উদাহরণ:** genome search tool, full-text index, আর `bzip2`-এর ভেতরে Burrows-Wheeler transform।

---

# অংশ B — Flow আর matching

## 7. Maximum flow

📄 উদাহরণ: `examples/06_max_flow.c` আর shared header `solutions/flow.h`

Setup হলো **capacity**-সহ একটি directed network, একটি source s আর একটি sink t। প্রশ্ন হলো s থেকে t-তে
প্রতি সেকেন্ডে কত প্রবাহিত হতে পারে।

```mermaid
flowchart LR
    S((s)) -- "16" --> A((1))
    S -- "13" --> B((2))
    A -- "10" --> B
    B -- "4" --> A
    A -- "12" --> C((3))
    C -- "9" --> B
    B -- "14" --> D((4))
    D -- "7" --> C
    C -- "20" --> T((t))
    D -- "4" --> T
```

এখানে maximum flow 23।

- **Residual graph:** প্রতিটি edge একটি **reverse** edge-ও পায়। Edge-এ flow পাঠালে তার reverse-এ capacity যোগ হয়,
  যাতে অ্যালগরিদম পরে ভুল পছন্দ "undo" করতে পারে।
- **Ford-Fulkerson ভাবনা:** যতক্ষণ s থেকে t-তে বাড়তি capacity-র augmenting path আছে, তার bottleneck পাঠাও।
- **Edmonds-Karp:** ক্ষুদ্রতম augmenting path (BFS) ব্যবহার করো। O(V E²)।
- **Dinic** (`flow.h`): BFS level বানায়, তারপর DFS level-বাড়া edge ধরে একসাথে অনেক path পাঠায়,
  dead edge বাদ দিয়ে ("current arc" কৌশল)। O(V² E), আর বাস্তবে অনেক দ্রুত।

> 🏠 **বাস্তব জীবনের উদাহরণ:** জলের পাইপ, তেলের pipeline, data centre-এর মধ্যে network bandwidth, আর evacuation পরিকল্পনা
> (stadium থেকে প্রতি মিনিটে কতজন বেরোতে পারে)।

---

## 8. Minimum cut

**Max-flow min-cut theorem:** maximum flow সেই edge-গুলোর ক্ষুদ্রতম মোট capacity-র সমান যা s-কে t থেকে আলাদা করতে
সরাতে হয়। অ্যালগরিদম শেষে residual graph-এ s থেকে এখনও পৌঁছনীয় vertex-গুলো minimum cut-এর source side
বানায়। উদাহরণ 06 এটি vertex-এর প্রতিটি subset-এ brute force দিয়ে যাচাই করে।

অনেক সমস্যা flow সমস্যা হয়ে যায়:

| সমস্যা | Network |
|---------|---------|
| maximum bipartite matching | s → left (cap 1), left → right (cap 1), right → t (cap 1) |
| edge-disjoint path s → t | প্রতিটি edge-এর capacity 1; max flow = path-এর সংখ্যা (Menger) |
| vertex-disjoint path | প্রতিটি vertex v-কে capacity 1-এর v_in → v_out-এ ভাঙো |
| **project selection** (লাভজনক project নাও, তাদের prerequisite-এর দাম দাও) | s → project (profit), tool → t (cost), project → tool (∞); উত্তর = Σ profits − min cut |
| image segmentation (foreground বনাম background) | pixel likelihood-এর জন্য s/t edge, মসৃণতার জন্য প্রতিবেশী edge |

---

## 9. Bipartite matching

📄 উদাহরণ: `examples/07_bipartite_matching.c`

```mermaid
flowchart LR
    W1["worker 1"] --- J1["job A"]
    W1 --- J2["job B"]
    W2["worker 2"] --- J1
    W3["worker 3"] --- J2
    W3 --- J3["job C"]
```

**Kuhn's algorithm** DFS দিয়ে প্রতিটি free worker-এর জন্য augmenting path খোঁজে: free job নাও, বা job-ধারী worker-কে
অন্য job-এ যেতে বলো (recursively)। এটি O(V·E), আর সহজ।

**König's theorem:** bipartite graph-এ **minimum vertex cover**-এর আকার **maximum matching**-এর সমান।
Maximum independent set-এর আকার V − matching (সমস্যা 13)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ছাত্রদের project, যাত্রীদের taxi, intern-দের mentor, আর task-গুলো machine-এ বরাদ্দ করা।

---

# অংশ C — Computational geometry

## 10. Cross product

📄 উদাহরণ: `examples/08_geometry_basics.c`

প্রায় সব 2-D geometry একটি সূত্রের ওপর দাঁড়িয়ে:

```
cross(O, A, B) = (A.x − O.x)(B.y − O.y) − (A.y − O.y)(B.x − O.x)
```

| মান | অর্থ |
|-------|---------|
| > 0 | O → A → B **বাঁয়ে** ঘোরে (counter-clockwise) |
| < 0 | **ডানে** ঘোরে (clockwise) |
| = 0 | তিনটি বিন্দু **collinear** |
| \|value\| | ত্রিভুজ OAB-এর **দ্বিগুণ area** |

> ⚠️ **Input integral হলেই integer (`long long`) ব্যবহার করো।** Floating-point "এটা কি 0?" test-এ epsilon লাগে আর
> তবুও near-degenerate input-এ fail করে। এই phase-এর প্রতিটি geometry program নির্ভুল।

---

<a id="11-segments-and-polygons"></a>
## 11. Segment আর polygon

| কাজ | পদ্ধতি |
|------|--------|
| segment AB আর CD কি ছেদ করে? | C আর D AB-এর বিপরীত দিকে **আর** A আর B CD-র বিপরীত দিকে, সাথে collinear endpoint ক্ষেত্র |
| polygon area | **shoelace formula**: 2·Area = \|Σ (xᵢ yᵢ₊₁ − xᵢ₊₁ yᵢ)\| |
| বিন্দু polygon-এর ভেতরে? | ডানে একটি ray চালাও আর crossing গোনো (বিজোড় = ভেতরে); আগে "সীমানায়" যাচাই করো |
| polygon-এর ভেতরে lattice point | **Pick's theorem**: A = I + B/2 − 1, যেখানে প্রতিটি edge-এ B = gcd(\|dx\|, \|dy\|) |
| polygon কি convex? | সব পরপর cross product-এর চিহ্ন একই |

> 🏠 **বাস্তব জীবনের উদাহরণ:** "এই GPS বিন্দু কি city limit / geofence-এর ভেতরে?" (point in polygon), জরিপ করা কোণ থেকে জমির plot-এর area
> (shoelace), PCB design-rule যাচাই (দুটি trace কি ছেদ করে?)।

---

## 12. Convex hull

📄 উদাহরণ: `examples/09_convex_hull.c`

**Convex hull** হলো সব বিন্দু ধারণকারী ক্ষুদ্রতম convex polygon: পেরেকের চারপাশে টানা রাবার ব্যান্ড।

**Andrew's monotone chain**, O(n log n):
1. বিন্দু (x, y) অনুযায়ী sort করো।
2. **Lower hull**, বাঁ থেকে ডানে: যতক্ষণ শেষ দুটি বিন্দু আর নতুন বিন্দু left turn না বানায়, pop করো।
3. **Upper hull**, ডান থেকে বাঁয়ে, একইভাবে।

```mermaid
flowchart TD
    A["বিন্দু x, তারপর y অনুযায়ী sort করো"] --> B["প্রতিটি বিন্দু p-এর জন্য (বাঁ থেকে ডানে)"]
    B --> C{"শেষ দুটি hull বিন্দু + p<br/>left turn? (cross > 0)"}
    C -- না --> D["শেষ hull বিন্দু pop করো"]
    D --> C
    C -- হ্যাঁ --> E["p push করো"]
    E --> B
    B -- "শেষ" --> F["upper hull-এর জন্য ডান থেকে বাঁয়ে পুনরাবৃত্তি"]
```

Hull-সহ **rotating calipers** O(n)-এ সবচেয়ে দূরের বিন্দুজোড়া (diameter) দেয় (সমস্যা 21)।

---

# অংশ D — Advanced data structures

## 13. Skip list

📄 উদাহরণ: `examples/10_skip_list.c`

**Skip list** হলো express lane-সহ একটি sorted linked list। প্রতিটি node probability ½-এ level 1-এও যায়,
probability ¼-এ level 2-এ, এভাবে।

```
level 3:  head ----------------------------> 40 ---------------> NULL
level 2:  head ----------> 17 -------------> 40 ------> 55 ----> NULL
level 1:  head ---> 8 ---> 17 ---> 25 -----> 40 ------> 55 ----> NULL
level 0:  head > 3 > 8 > 12 > 17 > 21 > 25 > 33 > 40 > 47 > 55 > NULL
```

খুঁজতে top level থেকে শুরু করো আর পরের node ছাড়িয়ে গেলে এক level নামো।
প্রতিটি operation প্রত্যাশিত O(log n), rotation ছাড়া। Skip list **concurrent** করা সহজ, তাই
**Redis** sorted set আর **LevelDB/RocksDB** memtable এগুলো ব্যবহার করে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** express ট্রেনসহ metro লাইন। নিজের stop-এর কাছাকাছি express-এ যাও, তারপর
> ধীর ট্রেনে বদলাও।

---

## 14. Treap

📄 উদাহরণ: `examples/11_treap.c`

**Treap** key অনুযায়ী BST আর random **priority** অনুযায়ী heap। Random priority আকারকে random BST বানায়,
তাই প্রত্যাশিত depth O(log n), rotation-এর ক্ষেত্র-বিশ্লেষণ ছাড়া। সবকিছু দুটি operation দিয়ে তৈরি:

```mermaid
flowchart LR
    T["treap"] -- "split(k)" --> L["keys < k"]
    T -- "split(k)" --> R["keys >= k"]
    L -- "merge" --> M["treap<br/>(বেশি priority<br/>root জেতে)"]
    R -- "merge" --> M
```

- insert = split, তারপর merge(merge(L, node), R)
- erase = দুবার split, তারপর মাঝেরটি বাদ দাও
- k-তম ক্ষুদ্রতম আর rank subtree size থেকে আসে

**Implicit treap:** key-র বদলে **অবস্থান** দিয়ে split করো। এমন একটি sequence পাবে যা অবস্থান i-তে insert,
delete, আর **range reverse** (lazy "flip" flag দিয়ে) O(log n)-এ সমর্থন করে। এটি একটি শক্তিশালী "rope" গঠন (সমস্যা 24)।

---

## 15. Persistent

📄 উদাহরণ: `examples/12_persistent_segment_tree.c`

একটি update একটি path-এ শুধু O(log n)-টি node বদলায়। **সেই node copy করো** আর বাকি সব share করো:
প্রতিটি পুরোনো version পাওয়া যায়, প্রতি update-এ O(log n) বাড়তি মেমরিতে।

```mermaid
flowchart TD
    R1["root v1"] --> A["left (shared)"]
    R1 --> B1["right v1"]
    R2["root v2"] --> A
    R2 --> B2["right v2 (copy করা)"]
    B1 --> C["... shared ..."]
    B2 --> C
```

**চিরাচরিত ব্যবহার:** a[l..r]-এ k-তম ক্ষুদ্রতম মান। Version i a[0..i−1]-এর মানের count রাখে।
Version r+1 আর version l একসাথে চলো, তাদের count-এর **পার্থক্য** ব্যবহার করে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** "undo" history, database-এ time-travel query ("সকাল 10টার হিসেবে"), আর Git-এর commit snapshot
> যা অপরিবর্তিত file share করে।

---

<a id="16-sqrt-and-mo"></a>
## 16. Sqrt আর Mo

📄 উদাহরণ: `examples/13_mo_algorithm.c`

- **Sqrt decomposition:** প্রায় √n উপাদানের block, প্রতিটির summary। Query-র খরচ আংশিক block সাথে পুরো block,
  O(√n)। এটি সহজ আর নমনীয়, আর segment tree-র merge জটিল হলে প্রায়ই যথেষ্ট।
- **Mo's algorithm (offline):** query-গুলো (l-এর block, r) অনুযায়ী sort করো। দুটি pointer সরাও, **একবারে একটি উপাদান**
  যোগ বা বাদ দিয়ে। মোট O((n + q)·√n)। যা merge করা কঠিন কিন্তু update সহজ তাতে কাজ করে, যেমন
  পরিসরে **আলাদা মানের সংখ্যা**।

---

# অংশ E — Practical engineering

## 17. Randomised algorithms

📄 উদাহরণ: `examples/14_random_sampling.c`

| অ্যালগরিদম | ভাবনা |
|-----------|------|
| **Fisher-Yates shuffle** | `for i = n−1..1: swap(a[i], a[rand(0..i)])`: প্রতিটি permutation সমান সম্ভাব্য |
| ❌ "rand(0..n−1) দিয়ে swap" | **biased**। 3টি উপাদানে উদাহরণ 14 600k-এর মধ্যে 89k বনাম 111k permutation frequency মাপে |
| **reservoir sampling** | অজানা দৈর্ঘ্যের stream থেকে k-টি item বাছো: item i probability k/(i+1)-এ একটি random slot বদলায় |
| randomised quicksort/quickselect | random pivot worst case-কে অত্যন্ত অসম্ভাব্য করে |
| **Karger's min cut** | random edge contract করো; উচ্চ probability-তে minimum cut পেতে যথেষ্ট বার পুনরাবৃত্তি করো (সমস্যা 38) |
| Monte Carlo | random sampling দিয়ে অনুমান; ত্রুটি 1/√N হারে কমে |

**Las Vegas** অ্যালগরিদম সবসময় সঠিক, random running time-সহ (randomised quicksort)।
**Monte Carlo** অ্যালগরিদমের running time নির্দিষ্ট আর সম্ভবত সঠিক (Karger, random base-সহ Miller-Rabin)।

---

## 18. Memory pools

📄 উদাহরণ: `examples/15_memory_pool.c`

Firmware কেন `malloc` এড়ায়: timing নির্ধারিত নয়, দিনের পর দিন চলার পর **fragmentation** জমে, আর
MISRA C-র মতো safety standard initialisation-এর পর dynamic allocation নিষিদ্ধ করে।

**Fixed-block pool** হলো সমান block-এ ভাগ করা একটি static অ্যারে। Free block-গুলো একটি linked list বানায় যা
**free block-গুলোর ভেতর দিয়েই গাঁথা**:

```mermaid
flowchart LR
    FL["free_list"] --> B3["block 3"]
    B3 --> B7["block 7"]
    B7 --> B1["block 1"]
    B1 --> N["NULL"]
```

- alloc = head pop করো, free = আবার push করো। দুটোই **O(1)**, fragmentation আর লুকানো header ছাড়া।
- উদাহরণ 15 **double free আর বাইরের pointer-ও ধরে** (debug যাচাই যা development build-এ রাখা উচিত)।
- FreeRTOS/Zephyr memory slab, network packet buffer, আর game engine-এ (bullet, particle) ব্যবহৃত।

> 🔧 আলাদা আকারের জন্য কয়েকটি pool রাখো (32, 64, 128, 256 byte) আর ধরে এমন ক্ষুদ্রতম block বাছো।
> এটি "size-class allocator", আধুনিক malloc-এর পেছনের ভাবনা।

---

## 19. LFU cache

📄 উদাহরণ: `examples/16_lfu_cache.c`

**Least-frequently-used** eviction (সমতা least recently used দিয়ে ভাঙা), O(1) get আর put-সহ:
- key → node lookup
- **প্রতিটি frequency**-র জন্য একটি doubly linked list, সবচেয়ে নতুন node head-এ
- `min_freq` = বর্তমানে থাকা ক্ষুদ্রতম frequency। নতুন key-র frequency সবসময় 1, তাই insert-এর পর
  `min_freq = 1`। Node min list থেকে পরেরটিতে গিয়ে তাকে ফাঁকা রাখলে `min_freq++`।

LRU (Phase 6) সাম্প্রতিক item রাখে; LFU জনপ্রিয় item রাখে। আসল cache (CDN, database) প্রায়ই দুটো মেশায়।

---

## 20. Bit tricks

📄 উদাহরণ: `examples/17_bit_tricks_sos.c`

| কৌশল | Code |
|-------|------|
| m-এর সব submask | `for (s = m; s; s = (s − 1) & m)`: সব mask-এ 3ⁿ জোড়া |
| সর্বনিম্ন set bit / clear করো | `x & −x` / `x & (x − 1)` |
| **Gray code** (প্রতি ধাপে একটি bit বদলায়) | `g = i ^ (i >> 1)`; inverse = prefix XOR |
| ক্রমে সব k-subset (Gosper's hack) | `c = x & −x; r = x + c; x = (((r ^ x) >> 2) / c) \| r;` |
| **SOS DP**: প্রতিটি mask-এর জন্য সব submask-এর যোগফল | প্রতিটি bit b-এর জন্য, bit b-সহ প্রতিটি mask-এ: `F[mask] += F[mask ^ (1 << b)]`: O(3ⁿ)-এর বদলে O(n 2ⁿ) |

> 🔧 **Embedded:** rotary encoder আর absolute position sensor Gray code output করে, তাই transition-এর মাঝে নেওয়া reading
> সর্বোচ্চ এক ধাপ ভুল হয়।

---

## 21. Number theory

📄 উদাহরণ: `examples/18_number_theory_advanced.c`

| Tool | ব্যবহার |
|------|-----|
| base {2, …, 37}-সহ **Miller-Rabin** | **প্রতিটি 64-bit সংখ্যার** জন্য নির্ধারিত primality test, a·b mod n-এর জন্য `__int128` ব্যবহার করে |
| **extended Euclid** | ax + by = gcd(a, b) এমন x, y খোঁজো, যা **modular inverse** দেয় |
| **Chinese remainder theorem** | x ≡ a₁ (mod m₁) আর x ≡ a₂ (mod m₂) একটি congruence-এ মেলাও, বা ধরো যে নেই |
| **linear sieve** | ≤ N সব prime সাথে প্রতিটি সংখ্যার ক্ষুদ্রতম prime factor O(N)-এ, তাই যেকোনো n ≤ N O(log n)-এ factorise হয় |

> 🏠 **বাস্তব জীবনের উদাহরণ:** "প্রতি 6 আর 10 মিনিটের timer প্রতি 30 মিনিটে একসাথে বাজে" (CRT/lcm)। RSA key তৈরিতে
> বড় prime (Miller-Rabin) আর inverse (extended Euclid) লাগে।

---

<a id="22-where-next"></a>
## 22. এরপর কোথায়?

এখন তুমি DSA-র মূল জানো। আরও এগোতে চাইলে এগুলো স্বাভাবিক পরের ধাপ:

| Topic | কী যোগ করে |
|-------|--------------|
| FFT / NTT | polynomial আর বড় integer-এর O(n log n)-এ গুণ; DSP-তে convolution-ও, যা ECE পটভূমির সাথে মানানসই |
| heavy-light decomposition, centroid decomposition | tree-তে path আর দূরত্বের query |
| link-cut tree, Euler-tour tree | যে tree-র আকার বদলায় |
| min-cost max-flow, Hungarian algorithm | weighted matching আর transport সমস্যা |
| suffix automaton, palindromic tree | সবচেয়ে শক্তিশালী string গঠন |
| B-tree, LSM-tree | database আর file system আসলে কী ব্যবহার করে |
| lock-free data structures | ISR/thread-এর মধ্যে lock ছাড়া share হওয়া ring buffer আর queue |
| অনুশীলন | LeetCode (pattern), Codeforces/CodeChef (গতি আর গভীরতা), আর সবকিছু স্মৃতি থেকে C-তে আবার implement করা |

---

<a id="23-summary-and-common-bugs"></a>
## 23. সারসংক্ষেপ আর সাধারণ bug

| Topic | মূল complexity | মূল ভাবনা |
|-------|----------------|----------|
| KMP / Z | O(n + m) | যা আগেই মিলেছে তা পুনর্ব্যবহার করো |
| Manacher | O(n) | সবচেয়ে ডানের palindrome-এর ভেতরে mirror |
| Aho-Corasick | O(n + Σm + matches) | trie + failure link |
| suffix array + LCP | O(n log² n) + O(n) | doubling, তারপর Kasai |
| Dinic | O(V² E) | level graph + blocking flow |
| Kuhn matching | O(V E) | augmenting path |
| convex hull | O(n log n) | sort + শুধু left turn |
| skip list / treap | O(log n) প্রত্যাশিত | rotation-এর বদলে randomness |
| persistent segment tree | প্রতি version O(log n) | শুধু বদলানো path copy করো |
| Mo's algorithm | O((n + q)√n) | offline query-র ক্রম বদলাও |
| memory pool | O(1) | free block-এর ভেতরে free list |

| Bug | সমাধান |
|-----|-----|
| KMP: পুরো match-এর পর `j = pi[j−1]` ভুলে যাওয়া | overlapping match খুঁজতে দরকার |
| text-এ থাকা separator দিয়ে Z search | এমন অক্ষর বাছো যা আসতেই পারে না |
| Aho-Corasick লম্বা pattern-এর ভেতরের ছোটগুলো miss করে | প্রতিটি অবস্থানে output/fail link অনুসরণ করো |
| i + k ≥ n-এ ভুল rank ব্যবহার করা suffix array comparator | −1 ধরো (সবচেয়ে ছোট) |
| reverse edge ছাড়া flow | প্রতিটি edge e-র একটি সঙ্গী e^1 লাগে |
| current-arc pointer ছাড়া Dinic | খুব ধীর হয়; `it[u]` রাখো |
| floating point দিয়ে geometry | integer cross product (`long long`) ব্যবহার করো |
| ভুল করে collinear বিন্দু রাখা hull | cross ≤ 0 হলে pop করো (বা < 0 যদি রাখতে চাও) |
| treap: split/merge-এর পর subtree size update ভুলে যাওয়া | প্রতিটি ছোঁয়া node-এ `upd()` call করো |
| biased shuffle | rand(0..i)-সহ Fisher-Yates ব্যবহার করো |
| memory pool: pointer-এর চেয়ে ছোট block | BLOCK_SIZE ≥ sizeof(void *), আর aligned রাখো |
| a*b mod n-এ Miller-Rabin overflow | `unsigned __int128` ব্যবহার করো |

---

## 24. Checklist

- [ ] KMP (prefix function) আর Z-algorithm, সাথে period আর shortest-palindrome কৌশল
- [ ] Manacher: দীর্ঘতম palindrome আর palindromic substring গণনা
- [ ] অনেক pattern-এর জন্য Aho-Corasick
- [ ] Suffix array + LCP: আলাদা substring, longest repeated/common substring
- [ ] Max flow (Edmonds-Karp, Dinic), min cut, আর সমস্যাকে flow হিসেবে model করা
- [ ] Bipartite matching (Kuhn, আর flow দিয়ে), König's theorem
- [ ] Integer geometry: cross product, segment intersection, shoelace, point in polygon, convex hull
- [ ] Skip list, treap (আর implicit treap), persistent segment tree, sqrt decomposition, Mo's algorithm
- [ ] Fisher-Yates, reservoir sampling, Karger; Las Vegas বনাম Monte Carlo
- [ ] Double-free detection-সহ fixed-block memory pool
- [ ] O(1) LFU cache
- [ ] Submask enumeration, Gray code, Gosper's hack, SOS DP
- [ ] Miller-Rabin, extended Euclid / inverse, CRT, linear sieve
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

---

<a id="-course-complete"></a>
### 🎓 Course সম্পূর্ণ

তুমি C pointer (Phase 0) থেকে complexity, array, recursion, sorting, linked structure, hashing,
tree, graph, greedy, divide and conquer আর DP হয়ে এখানে advanced topic-এ পৌঁছেছ। প্রতিটি phase-এ সবকিছু
pure C-তে implement করেছ আর **brute force দিয়ে test করেছ**। এই অভ্যাস যেকোনো একটি অ্যালগরিদমের চেয়ে মূল্যবান।

এখন কী করবে:
1. মূল structure স্মৃতি থেকে আবার implement করে **revise** করো (heap, DSU, segment tree, Dijkstra, KMP, knapsack)
   না দেখে।
2. LeetCode আর Codeforces-এ **pattern অনুশীলন** করো। আটকে গেলে প্রতিটি README-র decision flowchart-এ ফিরে এসো।
3. **নিজের project-এ ব্যবহার করো।** Ring buffer, memory pool, CRC, state machine আর priority queue রোজকার
   firmware tool।
