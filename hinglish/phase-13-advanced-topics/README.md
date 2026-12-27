# Phase 13 — Advanced Topics

> **Is phase ka lakshya:** course ko un techniques ke saath khatam karna jo kathin interviews, competitive
> programming aur asli systems mein aati hain:
>
> - **string algorithms:** KMP, Z, Manacher, Aho-Corasick, suffix arrays
> - **network flow aur matching**
> - exact integer arithmetic ke saath **computational geometry**
> - **advanced data structures:** skip list, treap, persistent segment tree, sqrt decomposition aur Mo's algorithm
> - **practical engineering topics:** randomised algorithms, firmware ke liye fixed-block memory pool, O(1) LFU cache,
>   advanced bit tricks, aur number theory (Miller-Rabin, CRT, linear sieve)
>
> Har topic pichhle phases par banta hai. Yahi mudda hai: ab tak tum tools jodte ho.
>
> **Andaazit samay:** 3 hafte. Jo hisse chahiye woh chuno; woh kaafi had tak independent hain.
>
> **Pehle se zaroori:** saare pichhle phases, khaas taur par 9 (trees), 10 (graphs) aur 12 (DP).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-13-advanced-topics/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions + helpers: flow.h (Dinic max flow), sa.h (suffix array + LCP), geom.h (integer geometry), rnd.h; sab verified
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — String algorithms**
1. [Khaas string algorithms kyun?](#1-why-string-algorithms)
2. [KMP aur prefix function](#2-kmp)
3. [Z-algorithm](#3-z-algorithm)
4. [Manacher (saare palindromes)](#4-manacher)
5. [Aho-Corasick (kai patterns)](#5-aho-corasick)
6. [Suffix array aur LCP](#6-suffix-array)

**Part B — Flows aur matching**

7. [Maximum flow](#7-maximum-flow)
8. [Minimum cut aur flows se modelling](#8-minimum-cut)
9. [Bipartite matching](#9-bipartite-matching)

**Part C — Computational geometry**

10. [Cross product](#10-cross-product)
11. [Segments aur polygons](#11-segments-and-polygons)
12. [Convex hull](#12-convex-hull)

**Part D — Advanced data structures**

13. [Skip list](#13-skip-list)
14. [Treap (aur implicit treap)](#14-treap)
15. [Persistent data structures](#15-persistent)
16. [Sqrt decomposition aur Mo's algorithm](#16-sqrt-and-mo)

**Part E — Practical engineering**

17. [Randomised algorithms](#17-randomised-algorithms)
18. [Memory pools (embedded)](#18-memory-pools)
19. [LFU cache](#19-lfu-cache)
20. [Advanced bit tricks](#20-bit-tricks)
21. [Number theory toolkit](#21-number-theory)
22. [Aage kahan jaayein](#22-where-next)
23. [Saaraansh aur aam bugs](#23-summary-and-common-bugs)
24. [Phase 13 checklist aur course poora](#24-checklist)

---

# Part A — String algorithms

<a id="1-why-string-algorithms"></a>
## 1. String algorithms kyun?

Naive pattern search har position par pattern compare karta hai: **O(n·m)**. "aaaa…a" jaise text par pattern
"aaa…ab" ke saath, yeh worst case hai. Udaharan 01 naive search ke liye **19,001,000** comparisons aur same input par KMP ke liye **59,000**
maapta hai.

| Zaroorat | Algorithm | Time |
|------|-----------|------|
| ek pattern, saari occurrences | KMP ya Z | O(n + m) |
| hashing-based matching | Rabin-Karp (Phase 8) | O(n + m) expected |
| ek saath har palindrome | Manacher | O(n) |
| ek saath kai patterns | Aho-Corasick | O(n + Σm + matches) |
| ek fixed text par kai queries | suffix array (+ LCP) | O(n log n) build |

---

## 2. KMP

📄 Udaharan: `examples/01_kmp.c`

**Prefix function** `pi[i]` `p[0..i]` ke sabse lambe **proper prefix** ki lambai hai jo uska
**suffix** bhi hai (ek "border").

```
p  =  a  b  a  b  a  c  a
pi =  0  0  1  2  3  0  1        pi[4] = 3: "aba" "ababa" ka prefix aur suffix dono hai
```

j matched characters ke baad mismatch hone par, pattern ko khiskao taaki uske pehle `pi[j−1]` characters
abhi padhe gaye se line up ho jaayein. Tum text mein kabhi peeche nahi jaate.

```mermaid
flowchart TD
    S["i = agla text char, j = ab tak matched"] --> M{"t[i] == p[j]?"}
    M -- Haan --> J["j++"]
    J --> F{"j == m?"}
    F -- Haan --> R["i-m+1 par match report karo<br/>j = pi[j-1]"]
    F -- Nahi --> S
    R --> S
    M -- Nahi --> Z{"j > 0?"}
    Z -- Haan --> B["j = pi[j-1]<br/>(chhote border par wapas)"]
    B --> M
    Z -- Nahi --> S
```

Prefix function akele bhi kaam ka hai:
- string ka **period**: n − pi[n−1] (problem 3)
- **aage characters jodkar sabse chhota palindrome:** s + '#' + reverse(s) ka prefix function use karo (problem 2)
- har prefix kitni baar aata hai ginna

> 🔧 **Embedded:** KMP O(m) state ke saath ek baar mein ek byte process karta hai, isliye yeh UART/CAN byte stream mein
> sync pattern stream ko buffer kiye bina scan kar sakta hai.

---

## 3. Z-algorithm

📄 Udaharan: `examples/02_z_algorithm.c`

`z[i]` = i se shuru hone wale sabse lambe substring ki lambai jo s ke ek **prefix** ke barabar ho.

```
s = a a b x a a b
z = - 1 0 0 3 1 0
```

Yeh window [l, r) rakhkar O(n) mein chalta hai: sabse right segment jo prefix se match karta hai.
Pattern search ke liye, `pattern + "$" + text` par z nikaalo; z ≥ |pattern| wali har position ek match hai.
Z aur KMP same problems hal karte hain. Jo yaad rakhna aasaan lage woh use karo.

---

## 4. Manacher

📄 Udaharan: `examples/03_manacher.c`

Separators daalo taaki har palindrome ki lambai odd ho (`"abba"` → `"#a#b#b#a#"`). Phir `d[i]` = i par palindrome radius.
Ab tak mile sabse right palindrome ke andar, position i ka ek **mirror** 2c − i par hai jiska radius tumhe pata hai,
isliye wahan se shuru karo. Isse kul O(n) milta hai, aur usse:
- sabse lamba palindromic substring
- palindromic substrings ki sankhya: Σ (d[i]+1)/2

---

## 5. Aho-Corasick

📄 Udaharan: `examples/04_aho_corasick.c`

Ek pass mein **kai** patterns search karne ke liye:
1. Patterns ka ek **trie** banao (Phase 9).
2. BFS se **failure links** jodo. fail[v] v ki string ke us sabse lambe proper suffix ko point karta hai jo trie mein bhi ho.
   Yeh KMP ka prefix function hai, trie tak badhaaya hua.
3. Har node aur letter ke liye `go[v][c]` pehle se nikaalo, taaki har text character O(1) ho.
4. Current position par khatam hone wale har pattern ko report karne ke liye output links use karo, chhote walon samet.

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

Jab tum "she" par ho aur 'r' dekho, fail link se "he" jao, phir "her" jao. Isliye "ushers" mein "she" aur "hers" dono milte hain.

> 🏠 **Asli zindagi ka udaharan:** antivirus signature scanning, network intrusion detection (Snort, Suricata), bad-word filters,
> aur DNA mein kai gene motifs dhoondhna.

---

## 6. Suffix array

📄 Udaharan: `examples/05_suffix_array.c`

**Suffix array** saare suffixes ki start positions sorted kram mein list karta hai.

```
s = banana
SA     suffix      upar wale ke saath LCP
5      a           -
3      ana         1
1      anana       3
0      banana      0
4      na          0
2      nana        2
```

- Prefix doubling se **build** karo: pair (rank[i], rank[i+k]) use karke pehle 1, 2, 4, … characters se sort karo.
  qsort ke saath yeh O(n log² n) hai.
- **Kasai's algorithm** se O(n) mein **LCP**: text kram mein suffixes par chalte hue, LCP har kadam zyada se zyada 1 girta hai.

| Sawaal | SA + LCP se jawab |
|----------|----------------------|
| kya p aata hai, aur kahan? | SA par binary search: O(m log n) |
| alag substrings ki sankhya | n(n+1)/2 − Σ LCP |
| sabse lamba dohraaya substring | max LCP |
| a aur b ka longest common substring | a + '#' + b ka SA; alag strings ke padosiyon ke beech max LCP |

> 🏠 **Asli zindagi ka udaharan:** genome search tools, full-text indexes, aur `bzip2` ke andar Burrows-Wheeler transform.

---

# Part B — Flows aur matching

## 7. Maximum flow

📄 Udaharan: `examples/06_max_flow.c` aur shared header `solutions/flow.h`

Setup ek directed network hai jismein **capacities**, ek source s aur ek sink t hai. Sawaal yeh hai ki s se t tak
har second kitna beh sakta hai.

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

Yahan maximum flow 23 hai.

- **Residual graph:** har edge ko ek **reverse** edge bhi milta hai. Edge par flow bhejna uske reverse mein capacity jodta hai,
  taaki algorithm baad mein galat choice ko "undo" kar sake.
- **Ford-Fulkerson idea:** jab tak s se t tak spare capacity wala augmenting path hai, uska bottleneck bhejo.
- **Edmonds-Karp:** sabse chhota augmenting path (BFS) use karo. O(V E²).
- **Dinic** (`flow.h`): BFS levels banata hai, phir DFS level-badhte edges par ek saath kai paths bhejta hai,
  dead edges ko chhodte hue ("current arc" trick). O(V² E), aur vyavhaar mein bahut tez.

> 🏠 **Asli zindagi ka udaharan:** paani ke pipes, oil pipelines, data centres ke beech network bandwidth, aur evacuation planning
> (stadium se har minute kitne log nikal sakte hain).

---

## 8. Minimum cut

**Max-flow min-cut theorem:** maximum flow un edges ki sabse chhoti kul capacity ke barabar hai jinhe s ko t se alag karne ke liye
hatana padta hai. Algorithm khatam hone ke baad, residual graph mein s se ab bhi pahunchne laayak vertices minimum cut ki source side
banate hain. Udaharan 06 ise vertices ke har subset par brute force se check karta hai.

Kai problems flow problems ban jaate hain:

| Problem | Network |
|---------|---------|
| maximum bipartite matching | s → left (cap 1), left → right (cap 1), right → t (cap 1) |
| edge-disjoint paths s → t | har edge ki capacity 1; max flow = paths ki sankhya (Menger) |
| vertex-disjoint paths | har vertex v ko capacity 1 wale v_in → v_out mein todo |
| **project selection** (munaafe wale projects lo, unke prerequisites ka paisa do) | s → project (profit), tool → t (cost), project → tool (∞); jawab = Σ profits − min cut |
| image segmentation (foreground vs background) | pixel likelihoods ke liye s/t edges, smoothness ke liye padosi edges |

---

## 9. Bipartite matching

📄 Udaharan: `examples/07_bipartite_matching.c`

```mermaid
flowchart LR
    W1["worker 1"] --- J1["job A"]
    W1 --- J2["job B"]
    W2["worker 2"] --- J1
    W3["worker 3"] --- J2
    W3 --- J3["job C"]
```

**Kuhn's algorithm** DFS se har free worker ke liye augmenting path dhoondhta hai: free job lo, ya job wale worker se
doosri job par jaane ko kaho (recursively). Yeh O(V·E) hai, aur saral.

**König's theorem:** bipartite graph mein, **minimum vertex cover** ka size **maximum matching** jitna hai.
Maximum independent set ka size V − matching hai (problem 13).

> 🏠 **Asli zindagi ka udaharan:** students ko projects, riders ko taxis, interns ko mentors, aur tasks ko machines assign karna.

---

# Part C — Computational geometry

## 10. Cross product

📄 Udaharan: `examples/08_geometry_basics.c`

Lagbhag saari 2-D geometry ek formula par tiki hai:

```
cross(O, A, B) = (A.x − O.x)(B.y − O.y) − (A.y − O.y)(B.x − O.x)
```

| Value | Matlab |
|-------|---------|
| > 0 | O → A → B **left** mudta hai (counter-clockwise) |
| < 0 | **right** mudta hai (clockwise) |
| = 0 | teeno points **collinear** hain |
| \|value\| | triangle OAB ka **do guna area** |

> ⚠️ **Jab bhi input integral ho, integers (`long long`) use karo.** Floating-point "kya yeh 0 hai?" tests ko epsilons chahiye aur
> phir bhi near-degenerate inputs par fail hote hain. Is phase ka har geometry program exact hai.

---

<a id="11-segments-and-polygons"></a>
## 11. Segments aur polygons

| Kaam | Tareeka |
|------|--------|
| kya segments AB aur CD intersect karte hain? | C aur D AB ke ulti taraf **aur** A aur B CD ke ulti taraf, plus collinear endpoint cases |
| polygon area | **shoelace formula**: 2·Area = \|Σ (xᵢ yᵢ₊₁ − xᵢ₊₁ yᵢ)\| |
| point polygon ke andar? | right ki taraf ek ray chalao aur crossings gino (odd = andar); pehle "boundary par" check karo |
| polygon ke andar lattice points | **Pick's theorem**: A = I + B/2 − 1, jahan har edge par B = gcd(\|dx\|, \|dy\|) |
| kya polygon convex hai? | saare lagaatar cross products ka sign same hai |

> 🏠 **Asli zindagi ka udaharan:** "Kya yeh GPS point city limits / geofence ke andar hai?" (point in polygon), surveyed konon se zameen ke plot ka area
> (shoelace), PCB design-rule checks (kya do traces intersect karte hain?).

---

## 12. Convex hull

📄 Udaharan: `examples/09_convex_hull.c`

**Convex hull** saare points ko samaane wala sabse chhota convex polygon hai: keelon ke chaaron taraf kheencha rubber band.

**Andrew's monotone chain**, O(n log n):
1. Points ko (x, y) se sort karo.
2. **Lower hull**, left se right: jab tak aakhri do points aur naya point left turn nahi banate, pop karo.
3. **Upper hull**, right se left, usi tarah.

```mermaid
flowchart TD
    A["points ko x, phir y se sort karo"] --> B["har point p ke liye (left se right)"]
    B --> C{"aakhri do hull points + p<br/>left turn? (cross > 0)"}
    C -- Nahi --> D["aakhri hull point pop karo"]
    D --> C
    C -- Haan --> E["p push karo"]
    E --> B
    B -- "ho gaya" --> F["upper hull ke liye right se left dohraao"]
```

Hull ke saath, **rotating calipers** O(n) mein sabse door points ki jodi (diameter) deta hai (problem 21).

---

# Part D — Advanced data structures

## 13. Skip list

📄 Udaharan: `examples/10_skip_list.c`

**Skip list** express lanes wali ek sorted linked list hai. Har node probability ½ se level 1 tak bhi jaata hai,
probability ¼ se level 2 tak, aur aise hi.

```
level 3:  head ----------------------------> 40 ---------------> NULL
level 2:  head ----------> 17 -------------> 40 ------> 55 ----> NULL
level 1:  head ---> 8 ---> 17 ---> 25 -----> 40 ------> 55 ----> NULL
level 0:  head > 3 > 8 > 12 > 17 > 21 > 25 > 33 > 40 > 47 > 55 > NULL
```

Search karne ke liye, top level se shuru karo aur jab bhi agla node aage nikal jaaye ek level neeche utro.
Har operation expected O(log n) hai, bina rotations ke. Skip lists ko **concurrent** banana aasaan hai, isliye
**Redis** sorted sets aur **LevelDB/RocksDB** memtables inhe use karte hain.

> 🏠 **Asli zindagi ka udaharan:** express train wali metro line. Apne stop ke paas tak express lo, phir
> slow train mein badlo.

---

## 14. Treap

📄 Udaharan: `examples/11_treap.c`

**Treap** key se BST aur random **priority** se heap hai. Random priorities shape ko random BST banati hain,
isliye expected depth O(log n) hai, bina rotation case analysis ke. Sab kuch do operations se banta hai:

```mermaid
flowchart LR
    T["treap"] -- "split(k)" --> L["keys < k"]
    T -- "split(k)" --> R["keys >= k"]
    L -- "merge" --> M["treap<br/>(zyada priority<br/>root jeet-ta hai)"]
    R -- "merge" --> M
```

- insert = split, phir merge(merge(L, node), R)
- erase = do baar split, phir beech wala hatao
- k-th smallest aur rank subtree sizes se aate hain

**Implicit treap:** key ki jagah **position** se split karo. Tumhe ek sequence milta hai jo position i par insert,
delete, aur **range reverse** (lazy "flip" flag se) O(log n) mein support karta hai. Yeh ek powerful "rope" structure hai (problem 24).

---

## 15. Persistent

📄 Udaharan: `examples/12_persistent_segment_tree.c`

Ek update ek path par sirf O(log n) nodes badalta hai. **Un nodes ko copy karo** aur baaki sab share karo:
har purana version uplabdh rehta hai, har update par O(log n) extra memory mein.

```mermaid
flowchart TD
    R1["root v1"] --> A["left (shared)"]
    R1 --> B1["right v1"]
    R2["root v2"] --> A
    R2 --> B2["right v2 (copy kiya)"]
    B1 --> C["... shared ..."]
    B2 --> C
```

**Classic use:** a[l..r] mein k-th smallest value. Version i a[0..i−1] ki values ke counts rakhta hai.
Version r+1 aur version l par saath chalo, unke counts ka **antar** use karke.

> 🏠 **Asli zindagi ka udaharan:** "undo" history, databases mein time-travel queries ("subah 10 baje ke hisaab se"), aur Git ke commit snapshots
> jo bina badli files share karte hain.

---

<a id="16-sqrt-and-mo"></a>
## 16. Sqrt aur Mo

📄 Udaharan: `examples/13_mo_algorithm.c`

- **Sqrt decomposition:** lagbhag √n elements ke blocks, har ek ka summary. Query ki cost partial blocks plus poore blocks,
  O(√n). Yeh saral aur lachila hai, aur aksar kaafi hai jab segment tree ka merge jatil ho.
- **Mo's algorithm (offline):** queries ko (l ka block, r) se sort karo. Do pointers khiskao, **ek baar mein ek element**
  jodte ya hataate hue. Kul O((n + q)·√n). Yeh un cheezon ke liye kaam karta hai jinhe merge karna mushkil par update karna aasaan ho, jaise
  range mein **alag values ki sankhya**.

---

# Part E — Practical engineering

## 17. Randomised algorithms

📄 Udaharan: `examples/14_random_sampling.c`

| Algorithm | Idea |
|-----------|------|
| **Fisher-Yates shuffle** | `for i = n−1..1: swap(a[i], a[rand(0..i)])`: har permutation barabar sambhav hai |
| ❌ "rand(0..n−1) se swap" | **biased**. 3 elements ke saath, udaharan 14 600k mein se 89k vs 111k permutation frequencies maapta hai |
| **reservoir sampling** | anjaan lambai ki stream se k items chuno: item i probability k/(i+1) se ek random slot badalta hai |
| randomised quicksort/quickselect | random pivot worst case ko behad asambhav bana deta hai |
| **Karger's min cut** | random edges contract karo; zyada probability se minimum cut paane ke liye kaafi baar dohraao (problem 38) |
| Monte Carlo | random sampling se andaza; error 1/√N ki tarah ghatta hai |

**Las Vegas** algorithms hamesha sahi hote hain, random running time ke saath (randomised quicksort).
**Monte Carlo** algorithms ka running time fixed hai aur woh shayad sahi hote hain (Karger, random bases ke saath Miller-Rabin).

---

## 18. Memory pools

📄 Udaharan: `examples/15_memory_pool.c`

Firmware `malloc` se kyun bachta hai: timing deterministic nahi, dinon chalne ke baad **fragmentation** badhta hai, aur
MISRA C jaise safety standards initialisation ke baad dynamic allocation mana karte hain.

**Fixed-block pool** ek static array hai jo barabar blocks mein bata hai. Free blocks ek linked list banate hain jo
**khud free blocks ke andar se piroyi** hoti hai:

```mermaid
flowchart LR
    FL["free_list"] --> B3["block 3"]
    B3 --> B7["block 7"]
    B7 --> B1["block 1"]
    B1 --> N["NULL"]
```

- alloc = head pop karo, free = wapas push karo. Dono **O(1)** hain, bina fragmentation aur bina chhipe headers ke.
- Udaharan 15 **double frees aur foreign pointers bhi pakadta hai** (debug checks jo development builds mein rakhne chahiye).
- FreeRTOS/Zephyr memory slabs, network packet buffers, aur game engines (bullets, particles) mein use hota hai.

> 🔧 Alag sizes ke liye, kai pools rakho (32, 64, 128, 256 bytes) aur fit hone wala sabse chhota block chuno.
> Yeh "size-class allocator" hai, modern mallocs ke peeche ka idea.

---

## 19. LFU cache

📄 Udaharan: `examples/16_lfu_cache.c`

**Least-frequently-used** eviction (barabari least recently used se tooti), O(1) get aur put ke saath:
- key → node lookup
- **har frequency** ke liye ek doubly linked list, sabse naya node head par
- `min_freq` = abhi maujood sabse chhoti frequency. Naye key ki frequency hamesha 1 hoti hai, isliye insert ke baad
  `min_freq = 1`. Jab node min list se agli par jaata hai aur use khaali chhod deta hai, `min_freq++`.

LRU (Phase 6) haal ke items rakhta hai; LFU lokpriya items rakhta hai. Asli caches (CDNs, databases) aksar dono milaate hain.

---

## 20. Bit tricks

📄 Udaharan: `examples/17_bit_tricks_sos.c`

| Trick | Code |
|-------|------|
| m ke saare submasks | `for (s = m; s; s = (s − 1) & m)`: saare masks par 3ⁿ jodiyan |
| sabse neecha set bit / use clear karo | `x & −x` / `x & (x − 1)` |
| **Gray code** (har kadam ek bit badalta hai) | `g = i ^ (i >> 1)`; inverse = prefix XOR |
| kram mein saare k-subsets (Gosper's hack) | `c = x & −x; r = x + c; x = (((r ^ x) >> 2) / c) \| r;` |
| **SOS DP**: har mask ke liye, saare submasks ka sum | har bit b ke liye, bit b wale har mask ke liye: `F[mask] += F[mask ^ (1 << b)]`: O(3ⁿ) ki jagah O(n 2ⁿ) |

> 🔧 **Embedded:** rotary encoders aur absolute position sensors Gray code output karte hain, isliye transition ke beech li gayi reading
> zyada se zyada ek step galat hoti hai.

---

## 21. Number theory

📄 Udaharan: `examples/18_number_theory_advanced.c`

| Tool | Use |
|------|-----|
| bases {2, …, 37} ke saath **Miller-Rabin** | **har 64-bit number** ke liye deterministic primality test, a·b mod n ke liye `__int128` use karke |
| **extended Euclid** | ax + by = gcd(a, b) wale x, y dhoondho, jo **modular inverse** deta hai |
| **Chinese remainder theorem** | x ≡ a₁ (mod m₁) aur x ≡ a₂ (mod m₂) ko ek congruence mein jodo, ya pakdo ki koi nahi hai |
| **linear sieve** | ≤ N saare primes plus har number ka sabse chhota prime factor O(N) mein, isliye koi bhi n ≤ N O(log n) mein factorise hota hai |

> 🏠 **Asli zindagi ka udaharan:** "Har 6 aur 10 minute wale timers har 30 minute par saath chalte hain" (CRT/lcm). RSA key generation
> ko bade primes (Miller-Rabin) aur inverses (extended Euclid) chahiye.

---

<a id="22-where-next"></a>
## 22. Aage kahan?

Ab tum DSA ka core jaante ho. Agar aur aage jaana ho to yeh swabhavik agle kadam hain:

| Topic | Kya jodta hai |
|-------|--------------|
| FFT / NTT | polynomials aur bade integers ka O(n log n) mein guna; DSP mein convolutions bhi, jo ECE background ke liye sahi hai |
| heavy-light decomposition, centroid decomposition | trees par path aur distance queries |
| link-cut trees, Euler-tour trees | trees jinka shape badalta hai |
| min-cost max-flow, Hungarian algorithm | weighted matching aur transport problems |
| suffix automaton, palindromic tree | sabse mazboot string structures |
| B-trees, LSM-trees | databases aur file systems asal mein kya use karte hain |
| lock-free data structures | ISRs/threads ke beech bina locks ke share hone wale ring buffers aur queues |
| practice | LeetCode (patterns), Codeforces/CodeChef (speed aur depth), aur sab kuch yaad se C mein dobara implement karna |

---

<a id="23-summary-and-common-bugs"></a>
## 23. Saaraansh aur aam bugs

| Topic | Mukhya complexity | Mukhya idea |
|-------|----------------|----------|
| KMP / Z | O(n + m) | jo pehle match ho chuka use dobara use karo |
| Manacher | O(n) | sabse right palindrome ke andar mirror |
| Aho-Corasick | O(n + Σm + matches) | trie + failure links |
| suffix array + LCP | O(n log² n) + O(n) | doubling, phir Kasai |
| Dinic | O(V² E) | level graph + blocking flow |
| Kuhn matching | O(V E) | augmenting paths |
| convex hull | O(n log n) | sort + sirf left turns |
| skip list / treap | O(log n) expected | rotations ki jagah randomness |
| persistent segment tree | O(log n) per version | sirf badla path copy karo |
| Mo's algorithm | O((n + q)√n) | offline queries ka kram badlo |
| memory pool | O(1) | free blocks ke andar free list |

| Bug | Sudhaar |
|-----|-----|
| KMP: poore match ke baad `j = pi[j−1]` bhoolna | overlapping matches dhoondhne ke liye zaroori |
| text mein aane wale separator ke saath Z search | aisa character chuno jo aa hi na sake |
| Aho-Corasick lambe patterns ke andar chhote miss karta hai | har position par output/fail links follow karo |
| i + k ≥ n ke liye galat rank use karta suffix array comparator | use −1 maano (sabse chhota) |
| reverse edges ke bina flow | har edge e ko ek partner e^1 chahiye |
| current-arc pointer ke bina Dinic | bahut dheema ho jaata hai; `it[u]` rakho |
| floating point ke saath geometry | integer cross products (`long long`) use karo |
| galti se collinear points rakhta hull | cross ≤ 0 tak pop karo (ya < 0 agar unhe rakhna ho) |
| treap: split/merge ke baad subtree sizes update karna bhoolna | har chhue node par `upd()` call karo |
| biased shuffle | rand(0..i) ke saath Fisher-Yates use karo |
| memory pool: pointer se chhota block | BLOCK_SIZE ≥ sizeof(void *), aur aligned rakho |
| a*b mod n mein Miller-Rabin overflow | `unsigned __int128` use karo |

---

## 24. Checklist

- [ ] KMP (prefix function) aur Z-algorithm, plus period aur shortest-palindrome tricks
- [ ] Manacher: sabse lamba palindrome aur palindromic substrings ki ginti
- [ ] Kai patterns ke liye Aho-Corasick
- [ ] Suffix array + LCP: alag substrings, longest repeated/common substring
- [ ] Max flow (Edmonds-Karp, Dinic), min cut, aur problems ko flows ki tarah model karna
- [ ] Bipartite matching (Kuhn, aur flow se), König's theorem
- [ ] Integer geometry: cross product, segment intersection, shoelace, point in polygon, convex hull
- [ ] Skip list, treap (aur implicit treap), persistent segment tree, sqrt decomposition, Mo's algorithm
- [ ] Fisher-Yates, reservoir sampling, Karger; Las Vegas vs Monte Carlo
- [ ] Double-free detection ke saath fixed-block memory pool
- [ ] O(1) LFU cache
- [ ] Submask enumeration, Gray code, Gosper's hack, SOS DP
- [ ] Miller-Rabin, extended Euclid / inverse, CRT, linear sieve
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

---

<a id="-course-complete"></a>
### 🎓 Course poora

Tum C pointers (Phase 0) se complexity, arrays, recursion, sorting, linked structures, hashing,
trees, graphs, greedy, divide and conquer, aur DP se hote hue yahan advanced topics tak aa gaye ho. Har phase mein tumne sab kuch
pure C mein implement kiya aur **brute force se test kiya**. Yeh aadat kisi bhi ek algorithm se zyada keemti hai.

Ab kya karein:
1. Core structures yaad se dobara implement karke **revise** karo (heap, DSU, segment tree, Dijkstra, KMP, knapsack)
   bina dekhe.
2. LeetCode aur Codeforces par **patterns practise** karo. Atak jaao to har README ke decision flowcharts par wapas aao.
3. **Apne projects mein use karo.** Ring buffers, memory pools, CRC, state machines aur priority queues roz ke
   firmware tools hain.
