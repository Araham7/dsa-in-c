# Phase 13 — Advanced Topics

> **Goal of this phase:** finish the course with the techniques that appear in hard interviews, competitive
> programming and real systems:
>
> - **string algorithms:** KMP, Z, Manacher, Aho-Corasick, suffix arrays
> - **network flow and matching**
> - **computational geometry** with exact integer arithmetic
> - **advanced data structures:** skip list, treap, persistent segment tree, sqrt decomposition and Mo's algorithm
> - **practical engineering topics:** randomised algorithms, a fixed-block memory pool for firmware, an O(1) LFU cache,
>   advanced bit tricks, and number theory (Miller-Rabin, CRT, linear sieve)
>
> Every topic builds on earlier phases. That's the point: by now you combine tools.
>
> **Estimated time:** 3 weeks. Pick the parts you need; they are fairly independent.
>
> **Prerequisites:** all earlier phases, especially 9 (trees), 10 (graphs) and 12 (DP).

---

## How to use this folder

```
phase-13-advanced-topics/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions + helpers: flow.h (Dinic max flow), sa.h (suffix array + LCP), geom.h (integer geometry), rnd.h; all verified
└── Makefile             <- make / make test / make clean
```

---

## Table of Contents

**Part A — String algorithms**
1. [Why special string algorithms?](#1-why-string-algorithms)
2. [KMP and the prefix function](#2-kmp)
3. [Z-algorithm](#3-z-algorithm)
4. [Manacher (all palindromes)](#4-manacher)
5. [Aho-Corasick (many patterns)](#5-aho-corasick)
6. [Suffix array and LCP](#6-suffix-array)

**Part B — Flows and matching**

7. [Maximum flow](#7-maximum-flow)
8. [Minimum cut and modelling with flows](#8-minimum-cut)
9. [Bipartite matching](#9-bipartite-matching)

**Part C — Computational geometry**

10. [The cross product](#10-cross-product)
11. [Segments and polygons](#11-segments-and-polygons)
12. [Convex hull](#12-convex-hull)

**Part D — Advanced data structures**

13. [Skip list](#13-skip-list)
14. [Treap (and the implicit treap)](#14-treap)
15. [Persistent data structures](#15-persistent)
16. [Sqrt decomposition and Mo's algorithm](#16-sqrt-and-mo)

**Part E — Practical engineering**

17. [Randomised algorithms](#17-randomised-algorithms)
18. [Memory pools (embedded)](#18-memory-pools)
19. [LFU cache](#19-lfu-cache)
20. [Advanced bit tricks](#20-bit-tricks)
21. [Number theory toolkit](#21-number-theory)
22. [Where to go next](#22-where-next)
23. [Summary and common bugs](#23-summary-and-common-bugs)
24. [Phase 13 checklist and course completion](#24-checklist)

---

# Part A — String algorithms

## 1. Why string algorithms?

Naive pattern search compares the pattern at every position: **O(n·m)**. On text like "aaaa…a" with the pattern
"aaa…ab", that's the worst case. Example 01 measures **19,001,000** comparisons for the naive search and **59,000**
for KMP on the same input.

| Need | Algorithm | Time |
|------|-----------|------|
| one pattern, all occurrences | KMP or Z | O(n + m) |
| hashing-based matching | Rabin-Karp (Phase 8) | O(n + m) expected |
| every palindrome at once | Manacher | O(n) |
| many patterns at once | Aho-Corasick | O(n + Σm + matches) |
| many queries on one fixed text | suffix array (+ LCP) | O(n log n) build |

---

## 2. KMP

📄 Example: `examples/01_kmp.c`

The **prefix function** `pi[i]` is the length of the longest **proper prefix** of `p[0..i]` that is also a
**suffix** of it (a "border").

```
p  =  a  b  a  b  a  c  a
pi =  0  0  1  2  3  0  1        pi[4] = 3: "aba" is both a prefix and a suffix of "ababa"
```

When a mismatch happens after j matched characters, slide the pattern so that its first `pi[j−1]` characters line up
with what you just read. You never move backwards in the text.

```mermaid
flowchart TD
    S["i = next text char, j = matched so far"] --> M{"t[i] == p[j]?"}
    M -- Yes --> J["j++"]
    J --> F{"j == m?"}
    F -- Yes --> R["report match at i-m+1<br/>j = pi[j-1]"]
    F -- No --> S
    R --> S
    M -- No --> Z{"j > 0?"}
    Z -- Yes --> B["j = pi[j-1]<br/>(fall back to a shorter border)"]
    B --> M
    Z -- No --> S
```

The prefix function is useful on its own:
- **period** of a string: n − pi[n−1] (problem 3)
- **shortest palindrome by adding characters in front:** use the prefix function of s + '#' + reverse(s) (problem 2)
- counting how often each prefix occurs

> 🔧 **Embedded:** KMP processes one byte at a time with O(m) state, so it can scan a UART/CAN byte stream for a
> sync pattern without buffering the stream.

---

## 3. Z-algorithm

📄 Example: `examples/02_z_algorithm.c`

`z[i]` = the length of the longest substring starting at i that equals a **prefix** of s.

```
s = a a b x a a b
z = - 1 0 0 3 1 0
```

It runs in O(n) by keeping the window [l, r): the rightmost segment known to match a prefix.
To search for a pattern, compute z over `pattern + "$" + text`; every position with z ≥ |pattern| is a match.
Z and KMP solve the same problems. Use whichever one you find easier to remember.

---

## 4. Manacher

📄 Example: `examples/03_manacher.c`

Insert separators so every palindrome has odd length (`"abba"` → `"#a#b#b#a#"`). Then `d[i]` = the palindrome radius at i.
Inside the rightmost palindrome found so far, position i has a **mirror** at 2c − i whose radius you already know,
so start from there. That gives O(n) in total, and from it:
- the longest palindromic substring
- the number of palindromic substrings: Σ (d[i]+1)/2

---

## 5. Aho-Corasick

📄 Example: `examples/04_aho_corasick.c`

To search for **many** patterns in one pass:
1. Build a **trie** of the patterns (Phase 9).
2. Add **failure links** with BFS. fail[v] points to the longest proper suffix of v's string that is also in the trie.
   This is KMP's prefix function, extended to a trie.
3. Precompute `go[v][c]` for every node and letter, so each text character costs O(1).
4. Use output links to report every pattern ending at the current position, including the shorter ones.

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

When you're at "she" and see 'r', follow the fail link to "he", then go to "her". So "ushers" finds both "she" and "hers".

> 🏠 **Real-life example:** antivirus signature scanning, network intrusion detection (Snort, Suricata), bad-word filters,
> and finding many gene motifs in DNA.

---

## 6. Suffix array

📄 Example: `examples/05_suffix_array.c`

The **suffix array** lists the start positions of all suffixes in sorted order.

```
s = banana
SA     suffix      LCP with the one above
5      a           -
3      ana         1
1      anana       3
0      banana      0
4      na          0
2      nana        2
```

- **Build** by prefix doubling: sort by the first 1, 2, 4, … characters using the pair (rank[i], rank[i+k]).
  That's O(n log² n) with qsort.
- **LCP** in O(n) with **Kasai's algorithm**: going through the suffixes in text order, the LCP drops by at most 1 each step.

| Question | Answer with SA + LCP |
|----------|----------------------|
| does p occur, and where? | binary search on SA: O(m log n) |
| number of distinct substrings | n(n+1)/2 − Σ LCP |
| longest repeated substring | max LCP |
| longest common substring of a and b | SA of a + '#' + b; the max LCP between neighbours from different strings |

> 🏠 **Real-life example:** genome search tools, full-text indexes, and the Burrows-Wheeler transform inside `bzip2`.

---

# Part B — Flows and matching

## 7. Maximum flow

📄 Example: `examples/06_max_flow.c` and the shared header `solutions/flow.h`

The setup is a directed network with **capacities**, a source s and a sink t. The question is how much can flow
from s to t per second.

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

The maximum flow here is 23.

- **Residual graph:** every edge also gets a **reverse** edge. Pushing flow on an edge adds capacity to its reverse,
  so the algorithm can later "undo" a bad choice.
- **Ford-Fulkerson idea:** while there is an augmenting path from s to t with spare capacity, push its bottleneck.
- **Edmonds-Karp:** use the shortest augmenting path (BFS). O(V E²).
- **Dinic** (`flow.h`): a BFS builds levels, then DFS pushes many paths at once along level-increasing edges, skipping
  dead edges (the "current arc" trick). O(V² E), and much faster in practice.

> 🏠 **Real-life example:** water pipes, oil pipelines, network bandwidth between data centres, and evacuation planning
> (how many people per minute can leave a stadium).

---

## 8. Minimum cut

**Max-flow min-cut theorem:** the maximum flow equals the smallest total capacity of edges you must remove to separate s
from t. After the algorithm finishes, the vertices still reachable from s in the residual graph form the source side
of a minimum cut. Example 06 checks this against a brute force over every subset of vertices.

Many problems become flow problems:

| Problem | Network |
|---------|---------|
| maximum bipartite matching | s → left (cap 1), left → right (cap 1), right → t (cap 1) |
| edge-disjoint paths s → t | every edge has capacity 1; max flow = number of paths (Menger) |
| vertex-disjoint paths | split each vertex v into v_in → v_out with capacity 1 |
| **project selection** (take profitable projects, pay for their prerequisites) | s → project (profit), tool → t (cost), project → tool (∞); answer = Σ profits − min cut |
| image segmentation (foreground vs background) | s/t edges for pixel likelihoods, neighbour edges for smoothness |

---

## 9. Bipartite matching

📄 Example: `examples/07_bipartite_matching.c`

```mermaid
flowchart LR
    W1["worker 1"] --- J1["job A"]
    W1 --- J2["job B"]
    W2["worker 2"] --- J1
    W3["worker 3"] --- J2
    W3 --- J3["job C"]
```

**Kuhn's algorithm** finds an augmenting path from each free worker using DFS: take a free job, or ask the worker who
holds a job to move to another one (recursively). That's O(V·E), and simple.

**König's theorem:** in a bipartite graph, the **minimum vertex cover** has the same size as the **maximum matching**.
The maximum independent set has size V − matching (problem 13).

> 🏠 **Real-life example:** assigning students to projects, riders to taxis, interns to mentors, and tasks to machines.

---

# Part C — Computational geometry

## 10. Cross product

📄 Example: `examples/08_geometry_basics.c`

Almost all of 2-D geometry rests on one formula:

```
cross(O, A, B) = (A.x − O.x)(B.y − O.y) − (A.y − O.y)(B.x − O.x)
```

| Value | Meaning |
|-------|---------|
| > 0 | O → A → B turns **left** (counter-clockwise) |
| < 0 | turns **right** (clockwise) |
| = 0 | the three points are **collinear** |
| \|value\| | **twice the area** of triangle OAB |

> ⚠️ **Use integers (`long long`) whenever the input is integral.** Floating-point "is it 0?" tests need epsilons and
> still fail on near-degenerate inputs. Every geometry program in this phase is exact.

---

## 11. Segments and polygons

| Task | Method |
|------|--------|
| do segments AB and CD intersect? | C and D on opposite sides of AB **and** A and B on opposite sides of CD, plus collinear endpoint cases |
| polygon area | **shoelace formula**: 2·Area = \|Σ (xᵢ yᵢ₊₁ − xᵢ₊₁ yᵢ)\| |
| point inside a polygon? | cast a ray to the right and count crossings (odd = inside); check "on the boundary" first |
| lattice points inside a polygon | **Pick's theorem**: A = I + B/2 − 1, where B on each edge = gcd(\|dx\|, \|dy\|) |
| is a polygon convex? | all consecutive cross products have the same sign |

> 🏠 **Real-life example:** "Is this GPS point inside the city limits / geofence?" (point in polygon), area of a land plot
> from surveyed corners (shoelace), PCB design-rule checks (do two traces intersect?).

---

## 12. Convex hull

📄 Example: `examples/09_convex_hull.c`

The **convex hull** is the smallest convex polygon containing all the points: a rubber band snapped around nails.

**Andrew's monotone chain**, O(n log n):
1. Sort the points by (x, y).
2. **Lower hull**, left to right: while the last two points and the new point don't make a left turn, pop.
3. **Upper hull**, right to left, the same way.

```mermaid
flowchart TD
    A["sort points by x, then y"] --> B["for each point p (left to right)"]
    B --> C{"last two hull points + p<br/>turn left? (cross > 0)"}
    C -- No --> D["pop the last hull point"]
    D --> C
    C -- Yes --> E["push p"]
    E --> B
    B -- "done" --> F["repeat right to left for the upper hull"]
```

With the hull, **rotating calipers** gives the farthest pair of points (the diameter) in O(n) (problem 21).

---

# Part D — Advanced data structures

## 13. Skip list

📄 Example: `examples/10_skip_list.c`

A **skip list** is a sorted linked list with express lanes. Each node also goes up to level 1 with probability ½,
to level 2 with probability ¼, and so on.

```
level 3:  head ----------------------------> 40 ---------------> NULL
level 2:  head ----------> 17 -------------> 40 ------> 55 ----> NULL
level 1:  head ---> 8 ---> 17 ---> 25 -----> 40 ------> 55 ----> NULL
level 0:  head > 3 > 8 > 12 > 17 > 21 > 25 > 33 > 40 > 47 > 55 > NULL
```

To search, start at the top level and drop down a level whenever the next node would overshoot.
Every operation is expected O(log n), with no rotations. Skip lists are easy to make **concurrent**, which is why
**Redis** sorted sets and **LevelDB/RocksDB** memtables use them.

> 🏠 **Real-life example:** a metro line with an express train. Ride the express to near your stop, then change to the
> slow train.

---

## 14. Treap

📄 Example: `examples/11_treap.c`

A **treap** is a BST by key and a heap by a random **priority**. The random priorities make the shape a random BST,
so the expected depth is O(log n), with no rotation case analysis. Everything is built from two operations:

```mermaid
flowchart LR
    T["treap"] -- "split(k)" --> L["keys < k"]
    T -- "split(k)" --> R["keys >= k"]
    L -- "merge" --> M["treap<br/>(higher priority<br/>root wins)"]
    R -- "merge" --> M
```

- insert = split, then merge(merge(L, node), R)
- erase = split twice, then drop the middle
- k-th smallest and rank come from subtree sizes

**Implicit treap:** split by **position** instead of key. You get a sequence that supports insert at position i,
delete, and **reverse a range** (using a lazy "flip" flag) in O(log n). That's a powerful "rope" structure (problem 24).

---

## 15. Persistent

📄 Example: `examples/12_persistent_segment_tree.c`

An update changes only O(log n) nodes on one path. **Copy those nodes** and share everything else:
every old version stays available, at O(log n) extra memory per update.

```mermaid
flowchart TD
    R1["root v1"] --> A["left (shared)"]
    R1 --> B1["right v1"]
    R2["root v2"] --> A
    R2 --> B2["right v2 (copied)"]
    B1 --> C["... shared ..."]
    B2 --> C
```

**Classic use:** the k-th smallest value in a[l..r]. Version i holds counts of the values in a[0..i−1].
Walk version r+1 and version l together, using the **difference** of their counts.

> 🏠 **Real-life example:** "undo" history, time-travel queries in databases ("as of 10 a.m."), and Git's commit snapshots
> sharing unchanged files.

---

## 16. Sqrt and Mo

📄 Example: `examples/13_mo_algorithm.c`

- **Sqrt decomposition:** blocks of about √n elements, each with a summary. A query costs partial blocks plus whole blocks,
  O(√n). It's simple and flexible, and often enough when a segment tree's merge would be complicated.
- **Mo's algorithm (offline):** sort the queries by (block of l, r). Move two pointers, adding or removing **one element
  at a time**. Total O((n + q)·√n). This works for things that are hard to merge but easy to update, like the
  **number of distinct values** in a range.

---

# Part E — Practical engineering

## 17. Randomised algorithms

📄 Example: `examples/14_random_sampling.c`

| Algorithm | Idea |
|-----------|------|
| **Fisher-Yates shuffle** | `for i = n−1..1: swap(a[i], a[rand(0..i)])`: every permutation is equally likely |
| ❌ "swap with rand(0..n−1)" | **biased**. With 3 elements, example 14 measures permutation frequencies of 89k vs 111k out of 600k |
| **reservoir sampling** | choose k items from a stream of unknown length: item i replaces a random slot with probability k/(i+1) |
| randomised quicksort/quickselect | a random pivot makes the worst case astronomically unlikely |
| **Karger's min cut** | contract random edges; repeat enough times to find a minimum cut with high probability (problem 38) |
| Monte Carlo | estimate by random sampling; the error shrinks like 1/√N |

**Las Vegas** algorithms are always correct, with random running time (randomised quicksort).
**Monte Carlo** algorithms have a fixed running time and are probably correct (Karger, Miller-Rabin with random bases).

---

## 18. Memory pools

📄 Example: `examples/15_memory_pool.c`

Why firmware avoids `malloc`: the timing isn't deterministic, **fragmentation** builds up after days of running, and
safety standards such as MISRA C forbid dynamic allocation after initialisation.

A **fixed-block pool** is one static array split into equal blocks. The free blocks form a linked list that is
**threaded through the free blocks themselves**:

```mermaid
flowchart LR
    FL["free_list"] --> B3["block 3"]
    B3 --> B7["block 7"]
    B7 --> B1["block 1"]
    B1 --> N["NULL"]
```

- alloc = pop the head, free = push it back. Both are **O(1)**, with no fragmentation and no hidden headers.
- Example 15 also **detects double frees and foreign pointers** (debug checks you should keep in development builds).
- Used in FreeRTOS/Zephyr memory slabs, network packet buffers, and game engines (bullets, particles).

> 🔧 For variable sizes, keep several pools (32, 64, 128, 256 bytes) and choose the smallest block that fits.
> That's a "size-class allocator", the idea behind modern mallocs.

---

## 19. LFU cache

📄 Example: `examples/16_lfu_cache.c`

**Least-frequently-used** eviction (ties broken by least recently used), with O(1) get and put:
- key → node lookup
- a doubly linked list for **each frequency**, with the most recent node at the head
- `min_freq` = the smallest frequency currently present. A new key always has frequency 1, so after an insert
  `min_freq = 1`. When a node moves from the min list to the next one and leaves it empty, `min_freq++`.

LRU (Phase 6) keeps recent items; LFU keeps popular items. Real caches (CDNs, databases) often mix the two.

---

## 20. Bit tricks

📄 Example: `examples/17_bit_tricks_sos.c`

| Trick | Code |
|-------|------|
| all submasks of m | `for (s = m; s; s = (s − 1) & m)`: 3ⁿ pairs over all masks |
| lowest set bit / clear it | `x & −x` / `x & (x − 1)` |
| **Gray code** (one bit changes per step) | `g = i ^ (i >> 1)`; inverse = prefix XOR |
| all k-subsets in order (Gosper's hack) | `c = x & −x; r = x + c; x = (((r ^ x) >> 2) / c) \| r;` |
| **SOS DP**: sum over all submasks, for every mask | for each bit b, for each mask with bit b: `F[mask] += F[mask ^ (1 << b)]`: O(n 2ⁿ) instead of O(3ⁿ) |

> 🔧 **Embedded:** rotary encoders and absolute position sensors output Gray code, so a reading taken mid-transition is
> off by at most one step.

---

## 21. Number theory

📄 Example: `examples/18_number_theory_advanced.c`

| Tool | Use |
|------|-----|
| **Miller-Rabin** with bases {2, …, 37} | deterministic primality test for **every 64-bit number**, using `__int128` for a·b mod n |
| **extended Euclid** | find x, y with ax + by = gcd(a, b), which gives the **modular inverse** |
| **Chinese remainder theorem** | combine x ≡ a₁ (mod m₁) and x ≡ a₂ (mod m₂) into one congruence, or detect that none exists |
| **linear sieve** | all primes ≤ N plus each number's smallest prime factor in O(N), so any n ≤ N factorises in O(log n) |

> 🏠 **Real-life example:** "Timers every 6 and 10 minutes fire together every 30 minutes" (CRT/lcm). RSA key generation
> needs large primes (Miller-Rabin) and inverses (extended Euclid).

---

## 22. Where next?

You now know the core of DSA. Here are natural next steps if you want to go further:

| Topic | What it adds |
|-------|--------------|
| FFT / NTT | multiply polynomials and big integers in O(n log n); also convolutions in DSP, which suits an ECE background |
| heavy-light decomposition, centroid decomposition | path and distance queries on trees |
| link-cut trees, Euler-tour trees | trees whose shape changes |
| min-cost max-flow, Hungarian algorithm | weighted matching and transport problems |
| suffix automaton, palindromic tree | the strongest string structures |
| B-trees, LSM-trees | what databases and file systems actually use |
| lock-free data structures | ring buffers and queues shared between ISRs/threads without locks |
| practice | LeetCode (patterns), Codeforces/CodeChef (speed and depth), and implementing everything in C again from memory |

---

## 23. Summary and common bugs

| Topic | Key complexity | Key idea |
|-------|----------------|----------|
| KMP / Z | O(n + m) | reuse what you have already matched |
| Manacher | O(n) | the mirror inside the rightmost palindrome |
| Aho-Corasick | O(n + Σm + matches) | trie + failure links |
| suffix array + LCP | O(n log² n) + O(n) | doubling, then Kasai |
| Dinic | O(V² E) | level graph + blocking flow |
| Kuhn matching | O(V E) | augmenting paths |
| convex hull | O(n log n) | sort + left turns only |
| skip list / treap | O(log n) expected | randomness instead of rotations |
| persistent segment tree | O(log n) per version | copy only the changed path |
| Mo's algorithm | O((n + q)√n) | reorder offline queries |
| memory pool | O(1) | free list inside free blocks |

| Bug | Fix |
|-----|-----|
| KMP: forgetting `j = pi[j−1]` after a full match | needed to find overlapping matches |
| Z search with a separator that appears in the text | choose a character that can't occur |
| Aho-Corasick misses short patterns inside long ones | follow output/fail links at every position |
| suffix array comparator using the wrong rank for i + k ≥ n | treat it as −1 (smaller than everything) |
| flow without reverse edges | every edge e needs a partner e^1 |
| Dinic without the current-arc pointer | it gets very slow; keep `it[u]` |
| geometry with floating point | use integer cross products (`long long`) |
| hull keeping collinear points by accident | pop while cross ≤ 0 (or < 0 if you want to keep them) |
| treap: forgetting to update subtree sizes after split/merge | call `upd()` at every node you touch |
| biased shuffle | use Fisher-Yates with rand(0..i) |
| memory pool: block smaller than a pointer | BLOCK_SIZE ≥ sizeof(void *), and keep it aligned |
| Miller-Rabin overflow in a*b mod n | use `unsigned __int128` |

---

## 24. Checklist

- [ ] KMP (prefix function) and the Z-algorithm, plus period and shortest-palindrome tricks
- [ ] Manacher: the longest palindrome and the count of palindromic substrings
- [ ] Aho-Corasick for many patterns
- [ ] Suffix array + LCP: distinct substrings, longest repeated/common substring
- [ ] Max flow (Edmonds-Karp, Dinic), min cut, and modelling problems as flows
- [ ] Bipartite matching (Kuhn, and via flow), König's theorem
- [ ] Integer geometry: cross product, segment intersection, shoelace, point in polygon, convex hull
- [ ] Skip list, treap (and the implicit treap), persistent segment tree, sqrt decomposition, Mo's algorithm
- [ ] Fisher-Yates, reservoir sampling, Karger; Las Vegas vs Monte Carlo
- [ ] A fixed-block memory pool with double-free detection
- [ ] O(1) LFU cache
- [ ] Submask enumeration, Gray code, Gosper's hack, SOS DP
- [ ] Miller-Rabin, extended Euclid / inverse, CRT, linear sieve
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

---

### 🎓 Course complete

You've gone from C pointers (Phase 0) through complexity, arrays, recursion, sorting, linked structures, hashing,
trees, graphs, greedy, divide and conquer, and DP to the advanced topics here. In each phase you implemented everything
in pure C and **tested it against brute force**. That habit is worth more than any single algorithm.

What to do now:
1. **Revise** by re-implementing the core structures from memory (heap, DSU, segment tree, Dijkstra, KMP, knapsack)
   without looking.
2. **Practise patterns** on LeetCode and Codeforces. When you're stuck, come back to the decision flowcharts in each README.
3. **Use it in your own projects.** Ring buffers, memory pools, CRC, state machines and priority queues are everyday
   firmware tools.
