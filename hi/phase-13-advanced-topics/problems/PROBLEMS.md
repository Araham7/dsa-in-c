# Phase 13 — अभ्यास प्रश्न (38)

**इस आख़िरी phase का अभ्यास कैसे करें:**
1. मिलता-जुलता README section दोबारा पढ़ें और छोटे input पर **एल्गोरिदम हाथ से trace करें** (`"aabaa"` का prefix function, 4 vertices पर एक Dinic phase, 6 बिंदुओं का hull)।
2. **पहले brute force** लिखें: सभी substrings, cuts की तरह सभी subsets, बिंदुओं की सभी जोड़ियाँ। यह आपका safety net है।
3. तेज़ version लिखें, फिर `rnd.h` से हज़ारों छोटे random inputs पर दोनों compare करें, जैसे यहाँ हर solution करता है।
4. Classic जाल देखें: borders और radii में off-by-one, reverse edges भूलना, cross products में integer overflow (`long long` इस्तेमाल करें), node के अंदर देखने से पहले lazy flags push न करना।
5. दोबारा इस्तेमाल होने वाले helpers `solutions/` में हैं: `flow.h` (Dinic max flow), `sa.h` (suffix array + LCP) और `geom.h` (integer points, cross product)। इन्हें एक बार पढ़ें; ये छोटे हैं।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. Strings | 1 – 9 |
| B. Flows और matching | 10 – 15 |
| C. Geometry | 16 – 21 |
| D. Advanced data structures | 22 – 30 |
| E. Randomised, practical और number theory | 31 – 38 |

```mermaid
flowchart TD
    A["Advanced प्रश्न"] --> B{"pattern / substring<br/>सवाल?"}
    B -- "एक pattern" --> B1["KMP या Z"]
    B -- "कई patterns" --> B2["Aho-Corasick"]
    B -- "palindromes" --> B3["Manacher"]
    B -- "सभी substrings" --> B4["suffix array + LCP"]
    A --> C{"capacities के साथ<br/>assign / route / cut?"}
    C -- हाँ --> C1["max flow / min cut की तरह model<br/>(bipartite: Kuhn)"]
    A --> D{"बिंदु, segments,<br/>polygons?"}
    D -- हाँ --> D1["cross product, hull,<br/>सिर्फ़ integers"]
    A --> E{"k-वाँ, range reverse, versions<br/>वाला ordered set?"}
    E -- हाँ --> E1["treap / implicit treap /<br/>persistent segment tree"]
    A --> F{"offline range queries,<br/>कोई अच्छा merge नहीं?"}
    F -- हाँ --> F1["Mo's या sqrt decomposition"]
    A --> G{"बहुत बड़ी stream, randomness,<br/>primes, bits के subsets?"}
    G -- हाँ --> G1["reservoir, Miller-Rabin,<br/>CRT, SOS DP"]
```

---

## A. Strings

<a id="p01--kmp-all-matches-and-how-often-every-prefix-of-the-pattern-occurs"></a>
### P01 🟢 KMP: सभी matches, और pattern का हर prefix कितनी बार आता है
<details><summary>संकेत</summary>Text position i पर matched लंबाई j कहती है "prefix j यहाँ ख़त्म होता है", और उसके सभी borders pi[j−1], pi[pi[j−1]−1], … भी। j को सीधे गिनें, फिर आख़िर में एक बार counts को border chain में नीचे भेजें, लंबे prefixes पहले।</details>

📄 `solutions/p01_kmp_all_matches.c`

<a id="p02--shortest-palindrome-by-adding-characters-only-in-front"></a>
### P02 🟡 सिर्फ़ आगे अक्षर जोड़कर सबसे छोटा palindrome
<details><summary>संकेत</summary>आपको सबसे लंबा palindromic prefix चाहिए। s + '#' + reverse(s) बनाएँ; उसके prefix function का आख़िरी मान वही लंबाई है।</details>

📄 `solutions/p02_shortest_palindrome.c`

<a id="p03--smallest-period-of-a-string-and-is-it-a-repeated-block"></a>
### P03 🟢 String का सबसे छोटा period, और "क्या यह दोहराया block है?"
<details><summary>संकेत</summary>सबसे छोटा period p = n − pi[n−1]। String अपने पहले p अक्षरों की पूरी copies है सिर्फ़ अगर p n को divide करे और p &lt; n।</details>

📄 `solutions/p03_string_period.c`

<a id="p04--longest-palindrome-ending-at-every-position-manacher"></a>
### P04 🔴 हर position पर ख़त्म सबसे लंबा palindrome (Manacher)
<details><summary>संकेत</summary>"#a#b#" string की position i पर radius d original index (i + d)/2 − 1 पर ख़त्म लंबाई d का palindrome है। उन्हें record करें, फिर दाएँ से बाएँ sweep: best[e−1] ≥ best[e] − 2।</details>

📄 `solutions/p04_palindromes_manacher.c`

<a id="p05--banned-words-total-occurrences-and-the-first-hit-in-one-pass"></a>
### P05 🟡 Banned words: कुल occurrences और पहला hit, एक pass में
<details><summary>संकेत</summary>Aho-Corasick BFS के दौरान, fail[v] का word count v में जोड़ें। उसके बाद हर text अक्षर O(1) है; आप कभी output chains पर नहीं चलते।</details>

📄 `solutions/p05_aho_corasick_count.c`

<a id="p06--number-of-distinct-substrings-and-the-k-th-smallest-one"></a>
### P06 🟡 अलग substrings की संख्या, और k-वाँ सबसे छोटा
<details><summary>संकेत</summary>गिनती n(n+1)/2 − ΣLCP है। Suffix-array क्रम में, suffix sa[i] लंबाई lcp[i]+1 … n−sa[i] के नए prefixes लाता है।</details>

📄 `solutions/p06_distinct_substrings_sa.c`

<a id="p07--longest-substring-that-appears-at-least-k-times"></a>
### P07 🟡 कम से कम K बार आने वाला सबसे लंबा substring
<details><summary>संकेत</summary>K occurrences मतलब SA में K पड़ोसी suffixes। K−1 LCP मानों की हर window पर न्यूनतम लें, फिर सभी windows पर अधिकतम।</details>

📄 `solutions/p07_longest_repeated_sa.c`

<a id="p08--longest-common-substring-of-two-strings-suffix-array"></a>
### P08 🔴 दो strings का longest common substring (suffix array)
<details><summary>संकेत</summary>a + '#' + b का SA इस्तेमाल करें। अलग strings में शुरू होने वाले पड़ोसी suffixes के बीच best LCP लें।</details>

📄 `solutions/p08_longest_common_substring_sa.c`

<a id="p09--z-function-sum-of-scores-and-counting-distinct-substrings-incrementally"></a>
### P09 🟡 Z-function: scores का sum, और अलग substrings को incrementally गिनना
<details><summary>संकेत</summary>जब आप एक अक्षर जोड़ते हैं, नए अलग substrings वे suffixes हैं जो उल्टी string के max(z) से लंबे हैं।</details>

📄 `solutions/p09_z_sum_of_scores.c`

---

<a id="b-flows-and-matching"></a>
## B. Flows और matching

<a id="p10--max-flow-with-many-sources-and-many-sinks"></a>
### P10 🟡 कई sources और कई sinks के साथ max flow
<details><summary>संकेत</summary>Infinite edges के साथ एक super source और super sink जोड़ें। तीन तरीके सहमत होने चाहिए: Dinic, Edmonds-Karp और brute-force min cut।</details>

📄 `solutions/p10_max_flow_compare.c`

### P11 🟢 Job assignment (maximum bipartite matching)
<details><summary>संकेत</summary>Kuhn: हर worker के लिए हर job आज़माएँ। अगर job ले ली गई है, उसके current worker को कहीं और भेजने की कोशिश करें, recursively।</details>

📄 `solutions/p11_job_assignment.c`

<a id="p12--edge-disjoint-paths-and-printing-them"></a>
### P12 🟡 Edge-disjoint paths और उन्हें print करना
<details><summary>संकेत</summary>हर edge को capacity 1 दें। Paths print करने के लिए, s से उन edges पर चलें जिनकी residual capacity 0 हो गई, हर edge को used mark करते हुए।</details>

📄 `solutions/p12_edge_disjoint_paths.c`

<a id="p13--minimum-vertex-cover-of-a-bipartite-graph-könig"></a>
### P13 🔴 Bipartite graph का minimum vertex cover (König)
<details><summary>संकेत</summary>Unmatched left vertices से alternating paths पर चलें; visited set को Z कहें। Cover = (left जो Z में नहीं) ∪ (right जो Z में)।</details>

📄 `solutions/p13_konig_vertex_cover.c`

### P14 🔴 Project selection (maximum-weight closure)
<details><summary>संकेत</summary>Edges: S→profit, cost→T, "needs" के लिए INF। उत्तर = Σ positive − min cut, और चुना set cut की S side है।</details>

📄 `solutions/p14_project_selection.c`

<a id="p15--most-dominoes-on-a-grid-with-blocked-cells"></a>
### P15 🟡 Blocked cells वाले grid पर सबसे ज़्यादा dominoes
<details><summary>संकेत</summary>Chess-board colouring: domino हमेशा एक काली और एक सफ़ेद cell ढकता है, इसलिए उत्तर काली और सफ़ेद cells के बीच एक matching है।</details>

📄 `solutions/p15_domino_tiling_matching.c`

---

## C. Geometry

<a id="p16--segment-intersection-touching-and-collinear-cases-included"></a>
### P16 🟡 Segment intersection, touching और collinear cases समेत
<details><summary>संकेत</summary>दोनों ओर उल्टी orientations test करें। अगर orientation 0 है, dot product sign से जाँचें कि वह endpoint दूसरे segment पर है या नहीं।</details>

📄 `solutions/p16_segment_intersection.c`

<a id="p17--convex-hull-area-and-perimeter"></a>
### P17 🟡 Convex hull: area और perimeter
<details><summary>संकेत</summary>Brute force जाँच: (i, j) hull edge है जब हर दूसरा बिंदु उसके बाएँ हो, या उनके बीच segment पर।</details>

📄 `solutions/p17_hull_area_perimeter.c`

<a id="p18--point-in-polygon-ray-casting-vs-winding-number"></a>
### P18 🟡 Point in polygon: ray casting बनाम winding number
<details><summary>संकेत</summary>Half-open नियम (a.y ≤ py) != (b.y ≤ py) vertex को दो बार गिनने से रोकता है। पहले boundary जाँचें।</details>

📄 `solutions/p18_point_in_polygon.c`

### P19 🟢 Lattice points: Pick's theorem
<details><summary>संकेत</summary>Edges पर B = Σ gcd(|dx|, |dy|)। फिर I = (2A − B + 2) / 2।</details>

📄 `solutions/p19_shoelace_pick.c`

<a id="p20--is-a-polygon-convex-watch-out-for-the-pentagram"></a>
### P20 🟡 क्या polygon convex है? (pentagram से सावधान)
<details><summary>संकेत</summary>सभी turns का समान sign होना काफ़ी नहीं। Edge direction को भी ठीक एक बार घूमना चाहिए।</details>

📄 `solutions/p20_polygon_convexity.c`

<a id="p21--farthest-pair-of-points-rotating-calipers"></a>
### P21 🔴 सबसे दूर बिंदुओं की जोड़ी (rotating calipers)
<details><summary>संकेत</summary>हर hull edge के लिए, far pointer को आगे बढ़ाएँ जब तक triangle area बढ़ता है। Pointer कभी पीछे नहीं जाता।</details>

📄 `solutions/p21_diameter_calipers.c`

---

## D. Advanced data structures

### P22 🟡 Skip list ordered set: insert, erase, contains, successor
<details><summary>संकेत</summary>find_prev update[i] को level i के उस आख़िरी node से भरता है जिसकी key &lt; x हो। Insert और erase फिर उन nodes पर splice करते हैं।</details>

📄 `solutions/p22_skip_list_set.c`

<a id="p23--treap-multiset-k-th-smallest-and-rank"></a>
### P23 🟡 Treap multiset: k-वाँ सबसे छोटा और rank
📄 `solutions/p23_treap_order_stats.c`

<a id="p24--implicit-treap-reverse-a-range-move-a-range-to-the-front-range-sum"></a>
### P24 🔴 Implicit treap: range reverse, range को आगे ले जाना, range sum
<details><summary>संकेत</summary>Count से तीन टुकड़ों में split करें, बीच वाले पर काम करें, फिर merge। Node में नीचे जाने से पहले हमेशा reverse flag push करें।</details>

📄 `solutions/p24_implicit_treap_reverse.c`

<a id="p25--k-th-smallest-in-a-range-persistent-segment-tree"></a>
### P25 🔴 Range में K-वाँ सबसे छोटा (persistent segment tree)
<details><summary>संकेत</summary>Version i a[0..i−1] के मानों के counts रखता है। Versions r+1 और l पर साथ नीचे चलें, left = C[L[b]] − C[L[a]] इस्तेमाल करके।</details>

📄 `solutions/p25_kth_in_range_persistent.c`

<a id="p26--mos-algorithm-distinct-values-and-values-that-appear-exactly-twice"></a>
### P26 🟡 Mo's algorithm: अलग मान, और ठीक दो बार आने वाले मान
📄 `solutions/p26_mo_distinct.c`

<a id="p27--sqrt-decomposition-range-add-and-count--x"></a>
### P27 🔴 Sqrt decomposition: range add और "count ≥ x"
<details><summary>संकेत</summary>हर block एक sorted copy और एक lazy add रखता है। पूरे blocks binary search इस्तेमाल करते हैं; ends के partial blocks सीधे update होकर दोबारा sort होते हैं।</details>

📄 `solutions/p27_sqrt_decomposition.c`

<a id="p28--lfu-cache-in-o1"></a>
### P28 🟡 O(1) में LFU cache
<details><summary>संकेत</summary>हर frequency के लिए एक list रखें, सबसे नया आगे, साथ में min_freq। नए key का put हमेशा min_freq को 1 पर reset करता है।</details>

📄 `solutions/p28_lfu_cache.c`

<a id="p29--union-find-with-rollback"></a>
### P29 🔴 Rollback के साथ Union-Find
<details><summary>संकेत</summary>Union by size इस्तेमाल करें और path compression नहीं। हर union जोड़े गए root को stack पर push करता है, और rollback उन्हें pop करता है।</details>

📄 `solutions/p29_dsu_rollback.c`

<a id="p30--lca-in-o1-euler-tour--sparse-table"></a>
### P30 🟡 O(1) में LCA: Euler tour + sparse table
📄 `solutions/p30_lca_euler_sparse.c`

---

<a id="e-randomised-practical-and-number-theory"></a>
## E. Randomised, practical और number theory

<a id="p31--reservoir-sampling-and-a-uniformity-test"></a>
### P31 🟢 Reservoir sampling और uniformity test
📄 `solutions/p31_reservoir_sampling.c`

<a id="p32--fisher-yates-vs-the-biased-obvious-shuffle"></a>
### P32 🟢 Fisher-Yates बनाम biased "obvious" shuffle
<details><summary>संकेत</summary>Naive shuffle n^n बराबर संभव swap sequences बनाता है। n = 3 के लिए यह 27 sequences हैं, जो 6 permutations में बराबर नहीं बँट सकते।</details>

📄 `solutions/p32_shuffle_bias.c`

<a id="p33--fixed-block-memory-pool-and-a-stack-built-on-it"></a>
### P33 🟡 Fixed-block memory pool, और उस पर बना stack
📄 `solutions/p33_memory_pool.c`

<a id="p34--deterministic-miller-rabin-for-64-bit-numbers"></a>
### P34 🟡 64-bit संख्याओं के लिए deterministic Miller-Rabin
<details><summary>संकेत</summary>n − 1 = d·2^s लिखें। पहले 12 primes bases की तरह और mulmod के लिए unsigned __int128 इस्तेमाल करें।</details>

📄 `solutions/p34_miller_rabin.c`

<a id="p35--general-crt-moduli-need-not-be-coprime"></a>
### P35 🔴 General CRT (moduli का coprime होना ज़रूरी नहीं)
<details><summary>संकेत</summary>एक बार में दो congruences merge करें। Solution तभी है जब g = gcd(m1, m2) r2 − r1 को divide करे। नया modulus lcm(m1, m2) है।</details>

📄 `solutions/p35_crt.c`

<a id="p36--compatible-pairs-x--y--0-with-sos-dp"></a>
### P36 🔴 SOS DP के साथ compatible pairs (x & y == 0)
<details><summary>संकेत</summary>y x के साथ compatible है ठीक तब जब y ~x का submask हो। सभी masks के लिए submasks पर sums O(B·2^B) में निकालें।</details>

📄 `solutions/p36_sos_dp.c`

### P37 🟡 Gray code, Gosper's hack, submask enumeration
📄 `solutions/p37_gray_gosper_submasks.c`

### P38 🔴 Global minimum cut (Karger)
<details><summary>संकेत</summary>एक contraction run कम से कम 2/(n(n−1)) probability से सफल होता है। लगभग n² ln n बार दोहराएँ और best cut रखें।</details>

📄 `solutions/p38_karger_min_cut.c`

---

<a id="-done-"></a>
### ✅ हो गया? 🎉
इनमें से 30 या ज़्यादा हल करें, P04, P08, P13, P14, P21, P24 और P25 समेत। इससे **पूरा course, Phase 0 से Phase 13** पूरा होता है। आगे:
- **Revise**: हर phase से एक प्रश्न solution देखे बिना दोबारा करें।
- **Practise**: online judge पर रोज़ 2–3 प्रश्नों का लक्ष्य रखें, उस phase से topic चुनकर जिसमें आप सबसे कमज़ोर हैं।
- **Build**: इन data structures को अपने C projects में इस्तेमाल करें, जैसे firmware में memory pool, commands के लिए trie, या routing के लिए Dijkstra।
