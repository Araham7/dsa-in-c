# Phase 13 — Practice Problems (38)

**Is aakhri phase ki practice kaise karein:**
1. Milta-julta README section dobara padho aur chhote input par **algorithm haath se trace karo** (`"aabaa"` ka prefix function, 4 vertices par ek Dinic phase, 6 points ka hull).
2. **Pehle brute force** likho: saare substrings, cuts ki tarah saare subsets, points ki saari jodiyan. Yeh tumhara safety net hai.
3. Tez version likho, phir `rnd.h` se hazaaron chhote random inputs par dono compare karo, jaise yahan har solution karta hai.
4. Classic jaal dekho: borders aur radii mein off-by-one, reverse edges bhoolna, cross products mein integer overflow (`long long` use karo), node ke andar dekhne se pehle lazy flags push na karna.
5. Dobara use hone wale helpers `solutions/` mein hain: `flow.h` (Dinic max flow), `sa.h` (suffix array + LCP) aur `geom.h` (integer points, cross product). Inhe ek baar padho; yeh chhote hain.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Strings | 1 – 9 |
| B. Flows aur matching | 10 – 15 |
| C. Geometry | 16 – 21 |
| D. Advanced data structures | 22 – 30 |
| E. Randomised, practical aur number theory | 31 – 38 |

```mermaid
flowchart TD
    A["Advanced problem"] --> B{"pattern / substring<br/>sawaal?"}
    B -- "ek pattern" --> B1["KMP ya Z"]
    B -- "kai patterns" --> B2["Aho-Corasick"]
    B -- "palindromes" --> B3["Manacher"]
    B -- "saare substrings" --> B4["suffix array + LCP"]
    A --> C{"capacities ke saath<br/>assign / route / cut?"}
    C -- Haan --> C1["max flow / min cut ki tarah model<br/>(bipartite: Kuhn)"]
    A --> D{"points, segments,<br/>polygons?"}
    D -- Haan --> D1["cross product, hull,<br/>sirf integers"]
    A --> E{"k-th, range reverse, versions<br/>wala ordered set?"}
    E -- Haan --> E1["treap / implicit treap /<br/>persistent segment tree"]
    A --> F{"offline range queries,<br/>koi achha merge nahi?"}
    F -- Haan --> F1["Mo's ya sqrt decomposition"]
    A --> G{"bahut badi stream, randomness,<br/>primes, bits ke subsets?"}
    G -- Haan --> G1["reservoir, Miller-Rabin,<br/>CRT, SOS DP"]
```

---

## A. Strings

<a id="p01--kmp-all-matches-and-how-often-every-prefix-of-the-pattern-occurs"></a>
### P01 🟢 KMP: saare matches, aur pattern ka har prefix kitni baar aata hai
<details><summary>Hint</summary>Text position i par matched lambai j kehti hai "prefix j yahan khatam hota hai", aur uske saare borders pi[j−1], pi[pi[j−1]−1], … bhi. j ko seedhe gino, phir aakhir mein ek baar counts ko border chain mein neeche bhejo, lambe prefixes pehle.</details>

📄 `solutions/p01_kmp_all_matches.c`

<a id="p02--shortest-palindrome-by-adding-characters-only-in-front"></a>
### P02 🟡 Sirf aage characters jodkar sabse chhota palindrome
<details><summary>Hint</summary>Tumhe sabse lamba palindromic prefix chahiye. s + '#' + reverse(s) banao; uske prefix function ki aakhri value wahi lambai hai.</details>

📄 `solutions/p02_shortest_palindrome.c`

<a id="p03--smallest-period-of-a-string-and-is-it-a-repeated-block"></a>
### P03 🟢 String ka sabse chhota period, aur "kya yeh dohraaya block hai?"
<details><summary>Hint</summary>Sabse chhota period p = n − pi[n−1]. String apne pehle p characters ki poori copies hai sirf agar p n ko divide kare aur p &lt; n.</details>

📄 `solutions/p03_string_period.c`

<a id="p04--longest-palindrome-ending-at-every-position-manacher"></a>
### P04 🔴 Har position par khatam sabse lamba palindrome (Manacher)
<details><summary>Hint</summary>"#a#b#" string ki position i par radius d original index (i + d)/2 − 1 par khatam lambai d ka palindrome hai. Unhe record karo, phir right se left sweep: best[e−1] ≥ best[e] − 2.</details>

📄 `solutions/p04_palindromes_manacher.c`

<a id="p05--banned-words-total-occurrences-and-the-first-hit-in-one-pass"></a>
### P05 🟡 Banned words: kul occurrences aur pehla hit, ek pass mein
<details><summary>Hint</summary>Aho-Corasick BFS ke dauraan, fail[v] ka word count v mein jodo. Uske baad har text character O(1) hai; tum kabhi output chains par nahi chalte.</details>

📄 `solutions/p05_aho_corasick_count.c`

<a id="p06--number-of-distinct-substrings-and-the-k-th-smallest-one"></a>
### P06 🟡 Alag substrings ki sankhya, aur k-th sabse chhota
<details><summary>Hint</summary>Ginti n(n+1)/2 − ΣLCP hai. Suffix-array kram mein, suffix sa[i] lambai lcp[i]+1 … n−sa[i] ke naye prefixes laata hai.</details>

📄 `solutions/p06_distinct_substrings_sa.c`

<a id="p07--longest-substring-that-appears-at-least-k-times"></a>
### P07 🟡 Kam se kam K baar aane wala sabse lamba substring
<details><summary>Hint</summary>K occurrences matlab SA mein K padosi suffixes. K−1 LCP values ki har window par minimum lo, phir saari windows par maximum.</details>

📄 `solutions/p07_longest_repeated_sa.c`

<a id="p08--longest-common-substring-of-two-strings-suffix-array"></a>
### P08 🔴 Do strings ka longest common substring (suffix array)
<details><summary>Hint</summary>a + '#' + b ka SA use karo. Alag strings mein shuru hone wale padosi suffixes ke beech best LCP lo.</details>

📄 `solutions/p08_longest_common_substring_sa.c`

<a id="p09--z-function-sum-of-scores-and-counting-distinct-substrings-incrementally"></a>
### P09 🟡 Z-function: scores ka sum, aur alag substrings ko incrementally ginna
<details><summary>Hint</summary>Jab tum ek character jodte ho, naye alag substrings woh suffixes hain jo ulti string ke max(z) se lambe hain.</details>

📄 `solutions/p09_z_sum_of_scores.c`

---

<a id="b-flows-and-matching"></a>
## B. Flows aur matching

<a id="p10--max-flow-with-many-sources-and-many-sinks"></a>
### P10 🟡 Kai sources aur kai sinks ke saath max flow
<details><summary>Hint</summary>Infinite edges ke saath ek super source aur super sink jodo. Teen tareeke sahmat hone chahiye: Dinic, Edmonds-Karp aur brute-force min cut.</details>

📄 `solutions/p10_max_flow_compare.c`

### P11 🟢 Job assignment (maximum bipartite matching)
<details><summary>Hint</summary>Kuhn: har worker ke liye har job try karo. Agar job le li gayi hai, uske current worker ko kahin aur bhejne ki koshish karo, recursively.</details>

📄 `solutions/p11_job_assignment.c`

<a id="p12--edge-disjoint-paths-and-printing-them"></a>
### P12 🟡 Edge-disjoint paths aur unhe print karna
<details><summary>Hint</summary>Har edge ko capacity 1 do. Paths print karne ke liye, s se un edges par chalo jinki residual capacity 0 ho gayi, har edge ko used mark karte hue.</details>

📄 `solutions/p12_edge_disjoint_paths.c`

<a id="p13--minimum-vertex-cover-of-a-bipartite-graph-könig"></a>
### P13 🔴 Bipartite graph ka minimum vertex cover (König)
<details><summary>Hint</summary>Unmatched left vertices se alternating paths par chalo; visited set ko Z kaho. Cover = (left jo Z mein nahi) ∪ (right jo Z mein).</details>

📄 `solutions/p13_konig_vertex_cover.c`

### P14 🔴 Project selection (maximum-weight closure)
<details><summary>Hint</summary>Edges: S→profit, cost→T, "needs" ke liye INF. Jawab = Σ positive − min cut, aur chuna set cut ki S side hai.</details>

📄 `solutions/p14_project_selection.c`

<a id="p15--most-dominoes-on-a-grid-with-blocked-cells"></a>
### P15 🟡 Blocked cells wale grid par sabse zyada dominoes
<details><summary>Hint</summary>Chess-board colouring: domino hamesha ek kaali aur ek safed cell dhakta hai, isliye jawab kaali aur safed cells ke beech ek matching hai.</details>

📄 `solutions/p15_domino_tiling_matching.c`

---

## C. Geometry

<a id="p16--segment-intersection-touching-and-collinear-cases-included"></a>
### P16 🟡 Segment intersection, touching aur collinear cases samet
<details><summary>Hint</summary>Dono taraf ulti orientations test karo. Agar orientation 0 hai, dot product sign se check karo ki woh endpoint doosre segment par hai ya nahi.</details>

📄 `solutions/p16_segment_intersection.c`

<a id="p17--convex-hull-area-and-perimeter"></a>
### P17 🟡 Convex hull: area aur perimeter
<details><summary>Hint</summary>Brute force check: (i, j) hull edge hai jab har doosra point uske left par ho, ya unke beech segment par.</details>

📄 `solutions/p17_hull_area_perimeter.c`

### P18 🟡 Point in polygon: ray casting vs winding number
<details><summary>Hint</summary>Half-open niyam (a.y ≤ py) != (b.y ≤ py) vertex ko do baar ginne se rokta hai. Pehle boundary check karo.</details>

📄 `solutions/p18_point_in_polygon.c`

### P19 🟢 Lattice points: Pick's theorem
<details><summary>Hint</summary>Edges par B = Σ gcd(|dx|, |dy|). Phir I = (2A − B + 2) / 2.</details>

📄 `solutions/p19_shoelace_pick.c`

<a id="p20--is-a-polygon-convex-watch-out-for-the-pentagram"></a>
### P20 🟡 Kya polygon convex hai? (pentagram se saavdhaan)
<details><summary>Hint</summary>Saare turns ka same sign hona kaafi nahi. Edge direction ko bhi exact ek baar ghoomna chahiye.</details>

📄 `solutions/p20_polygon_convexity.c`

<a id="p21--farthest-pair-of-points-rotating-calipers"></a>
### P21 🔴 Sabse door points ki jodi (rotating calipers)
<details><summary>Hint</summary>Har hull edge ke liye, far pointer ko aage badhao jab tak triangle area badhta hai. Pointer kabhi peeche nahi jaata.</details>

📄 `solutions/p21_diameter_calipers.c`

---

## D. Advanced data structures

### P22 🟡 Skip list ordered set: insert, erase, contains, successor
<details><summary>Hint</summary>find_prev update[i] ko level i ke us aakhri node se bharta hai jiski key &lt; x ho. Insert aur erase phir un nodes par splice karte hain.</details>

📄 `solutions/p22_skip_list_set.c`

<a id="p23--treap-multiset-k-th-smallest-and-rank"></a>
### P23 🟡 Treap multiset: k-th smallest aur rank
📄 `solutions/p23_treap_order_stats.c`

<a id="p24--implicit-treap-reverse-a-range-move-a-range-to-the-front-range-sum"></a>
### P24 🔴 Implicit treap: range reverse, range ko aage le jaana, range sum
<details><summary>Hint</summary>Count se teen tukdon mein split karo, beech wale par kaam karo, phir merge. Node mein neeche jaane se pehle hamesha reverse flag push karo.</details>

📄 `solutions/p24_implicit_treap_reverse.c`

<a id="p25--k-th-smallest-in-a-range-persistent-segment-tree"></a>
### P25 🔴 Range mein K-th smallest (persistent segment tree)
<details><summary>Hint</summary>Version i a[0..i−1] ki values ke counts rakhta hai. Versions r+1 aur l par saath neeche chalo, left = C[L[b]] − C[L[a]] use karke.</details>

📄 `solutions/p25_kth_in_range_persistent.c`

<a id="p26--mos-algorithm-distinct-values-and-values-that-appear-exactly-twice"></a>
### P26 🟡 Mo's algorithm: alag values, aur exact do baar aane wali values
📄 `solutions/p26_mo_distinct.c`

<a id="p27--sqrt-decomposition-range-add-and-count--x"></a>
### P27 🔴 Sqrt decomposition: range add aur "count ≥ x"
<details><summary>Hint</summary>Har block ek sorted copy aur ek lazy add rakhta hai. Poore blocks binary search use karte hain; ends ke partial blocks seedhe update hokar dobara sort hote hain.</details>

📄 `solutions/p27_sqrt_decomposition.c`

<a id="p28--lfu-cache-in-o1"></a>
### P28 🟡 O(1) mein LFU cache
<details><summary>Hint</summary>Har frequency ke liye ek list rakho, sabse naya aage, plus min_freq. Naye key ka put hamesha min_freq ko 1 par reset karta hai.</details>

📄 `solutions/p28_lfu_cache.c`

<a id="p29--union-find-with-rollback"></a>
### P29 🔴 Rollback ke saath Union-Find
<details><summary>Hint</summary>Union by size use karo aur path compression nahi. Har union jode gaye root ko stack par push karta hai, aur rollback unhe pop karta hai.</details>

📄 `solutions/p29_dsu_rollback.c`

<a id="p30--lca-in-o1-euler-tour--sparse-table"></a>
### P30 🟡 O(1) mein LCA: Euler tour + sparse table
📄 `solutions/p30_lca_euler_sparse.c`

---

<a id="e-randomised-practical-and-number-theory"></a>
## E. Randomised, practical aur number theory

<a id="p31--reservoir-sampling-and-a-uniformity-test"></a>
### P31 🟢 Reservoir sampling aur uniformity test
📄 `solutions/p31_reservoir_sampling.c`

<a id="p32--fisher-yates-vs-the-biased-obvious-shuffle"></a>
### P32 🟢 Fisher-Yates vs biased "obvious" shuffle
<details><summary>Hint</summary>Naive shuffle n^n barabar sambhav swap sequences banata hai. n = 3 ke liye yeh 27 sequences hain, jo 6 permutations mein barabar nahi bat sakte.</details>

📄 `solutions/p32_shuffle_bias.c`

<a id="p33--fixed-block-memory-pool-and-a-stack-built-on-it"></a>
### P33 🟡 Fixed-block memory pool, aur uspar bana stack
📄 `solutions/p33_memory_pool.c`

<a id="p34--deterministic-miller-rabin-for-64-bit-numbers"></a>
### P34 🟡 64-bit numbers ke liye deterministic Miller-Rabin
<details><summary>Hint</summary>n − 1 = d·2^s likho. Pehle 12 primes bases ki tarah aur mulmod ke liye unsigned __int128 use karo.</details>

📄 `solutions/p34_miller_rabin.c`

<a id="p35--general-crt-moduli-need-not-be-coprime"></a>
### P35 🔴 General CRT (moduli ka coprime hona zaroori nahi)
<details><summary>Hint</summary>Ek baar mein do congruences merge karo. Solution tabhi hai jab g = gcd(m1, m2) r2 − r1 ko divide kare. Naya modulus lcm(m1, m2) hai.</details>

📄 `solutions/p35_crt.c`

<a id="p36--compatible-pairs-x--y--0-with-sos-dp"></a>
### P36 🔴 SOS DP ke saath compatible pairs (x & y == 0)
<details><summary>Hint</summary>y x ke saath compatible hai bilkul tab jab y ~x ka submask ho. Saare masks ke liye submasks par sums O(B·2^B) mein nikaalo.</details>

📄 `solutions/p36_sos_dp.c`

### P37 🟡 Gray code, Gosper's hack, submask enumeration
📄 `solutions/p37_gray_gosper_submasks.c`

### P38 🔴 Global minimum cut (Karger)
<details><summary>Hint</summary>Ek contraction run kam se kam 2/(n(n−1)) probability se safal hota hai. Lagbhag n² ln n baar dohraao aur best cut rakho.</details>

📄 `solutions/p38_karger_min_cut.c`

---

<a id="-done-"></a>
### ✅ Ho gaya? 🎉
Inmein se 30 ya zyada hal karo, P04, P08, P13, P14, P21, P24 aur P25 samet. Isse **poora course, Phase 0 se Phase 13** poora hota hai. Aage:
- **Revise**: har phase se ek problem solution dekhe bina dobara karo.
- **Practise**: online judge par roz 2–3 problems ka lakshya rakho, us phase se topic chunkar jismein tum sabse kamzor ho.
- **Build**: in data structures ko apne C projects mein use karo, jaise firmware mein memory pool, commands ke liye trie, ya routing ke liye Dijkstra.
