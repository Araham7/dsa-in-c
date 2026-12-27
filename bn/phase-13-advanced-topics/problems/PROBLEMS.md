# Phase 13 — অনুশীলনী সমস্যা (38)

**এই শেষ phase কীভাবে অনুশীলন করবে:**
1. মিলিয়ে README অংশ আবার পড়ো আর ছোট input-এ **অ্যালগরিদম হাতে trace করো** (`"aabaa"`-এর prefix function, 4টি vertex-এ একটি Dinic phase, 6টি বিন্দুর hull)।
2. **আগে brute force** লেখো: সব substring, cut হিসেবে সব subset, বিন্দুর সব জোড়া। এটি তোমার safety net।
3. দ্রুত সংস্করণ লেখো, তারপর `rnd.h` দিয়ে হাজার হাজার ছোট random input-এ দুটো তুলনা করো, যেমন এখানে প্রতিটি solution করে।
4. চিরাচরিত ফাঁদ দেখো: border আর radius-এ off-by-one, reverse edge ভুলে যাওয়া, cross product-এ integer overflow (`long long` ব্যবহার করো), node-এর ভেতরে দেখার আগে lazy flag push না করা।
5. পুনর্ব্যবহারযোগ্য helper `solutions/`-এ: `flow.h` (Dinic max flow), `sa.h` (suffix array + LCP) আর `geom.h` (integer point, cross product)। একবার পড়ো; এগুলো ছোট।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. String | 1 – 9 |
| B. Flow আর matching | 10 – 15 |
| C. Geometry | 16 – 21 |
| D. Advanced data structures | 22 – 30 |
| E. Randomised, practical আর number theory | 31 – 38 |

```mermaid
flowchart TD
    A["Advanced সমস্যা"] --> B{"pattern / substring<br/>প্রশ্ন?"}
    B -- "একটি pattern" --> B1["KMP বা Z"]
    B -- "অনেক pattern" --> B2["Aho-Corasick"]
    B -- "palindromes" --> B3["Manacher"]
    B -- "সব substring" --> B4["suffix array + LCP"]
    A --> C{"capacity-সহ<br/>assign / route / cut?"}
    C -- হ্যাঁ --> C1["max flow / min cut হিসেবে model<br/>(bipartite: Kuhn)"]
    A --> D{"বিন্দু, segment,<br/>polygon?"}
    D -- হ্যাঁ --> D1["cross product, hull,<br/>শুধু integer"]
    A --> E{"k-তম, range reverse, version<br/>সহ ordered set?"}
    E -- হ্যাঁ --> E1["treap / implicit treap /<br/>persistent segment tree"]
    A --> F{"offline range query,<br/>ভালো merge নেই?"}
    F -- হ্যাঁ --> F1["Mo's বা sqrt decomposition"]
    A --> G{"বিশাল stream, randomness,<br/>prime, bit-এর subset?"}
    G -- হ্যাঁ --> G1["reservoir, Miller-Rabin,<br/>CRT, SOS DP"]
```

---

<a id="a-strings"></a>
## A. String

<a id="p01--kmp-all-matches-and-how-often-every-prefix-of-the-pattern-occurs"></a>
### P01 🟢 KMP: সব match, আর pattern-এর প্রতিটি prefix কতবার আসে
<details><summary>ইঙ্গিত</summary>Text অবস্থান i-তে মেলা দৈর্ঘ্য j বলে "prefix j এখানে শেষ", আর তার সব border pi[j−1], pi[pi[j−1]−1], …-ও। j সরাসরি গোনো, তারপর শেষে একবার count-গুলো border chain ধরে নিচে পাঠাও, লম্বা prefix আগে।</details>

📄 `solutions/p01_kmp_all_matches.c`

<a id="p02--shortest-palindrome-by-adding-characters-only-in-front"></a>
### P02 🟡 শুধু সামনে অক্ষর যোগ করে ক্ষুদ্রতম palindrome
<details><summary>ইঙ্গিত</summary>দীর্ঘতম palindromic prefix লাগবে। s + '#' + reverse(s) বানাও; তার prefix function-এর শেষ মানই সেই দৈর্ঘ্য।</details>

📄 `solutions/p02_shortest_palindrome.c`

<a id="p03--smallest-period-of-a-string-and-is-it-a-repeated-block"></a>
### P03 🟢 স্ট্রিংয়ের ক্ষুদ্রতম period, আর "এটি কি পুনরাবৃত্ত block?"
<details><summary>ইঙ্গিত</summary>ক্ষুদ্রতম period p = n − pi[n−1]। স্ট্রিং তার প্রথম p অক্ষরের পূর্ণ copy শুধু যদি p, n-কে ভাগ করে আর p &lt; n।</details>

📄 `solutions/p03_string_period.c`

<a id="p04--longest-palindrome-ending-at-every-position-manacher"></a>
### P04 🔴 প্রতিটি অবস্থানে শেষ দীর্ঘতম palindrome (Manacher)
<details><summary>ইঙ্গিত</summary>"#a#b#" স্ট্রিংয়ের অবস্থান i-তে radius d হলো মূল index (i + d)/2 − 1-এ শেষ d দৈর্ঘ্যের palindrome। সেগুলো রেকর্ড করো, তারপর ডান থেকে বাঁয়ে sweep: best[e−1] ≥ best[e] − 2।</details>

📄 `solutions/p04_palindromes_manacher.c`

<a id="p05--banned-words-total-occurrences-and-the-first-hit-in-one-pass"></a>
### P05 🟡 নিষিদ্ধ শব্দ: মোট occurrence আর প্রথম hit, এক pass-এ
<details><summary>ইঙ্গিত</summary>Aho-Corasick BFS চলাকালীন fail[v]-এর word count v-তে যোগ করো। তারপর প্রতিটি text অক্ষর O(1); কখনো output chain ধরে হাঁটতে হয় না।</details>

📄 `solutions/p05_aho_corasick_count.c`

<a id="p06--number-of-distinct-substrings-and-the-k-th-smallest-one"></a>
### P06 🟡 আলাদা substring-এর সংখ্যা, আর k-তম ক্ষুদ্রতম
<details><summary>ইঙ্গিত</summary>সংখ্যা n(n+1)/2 − ΣLCP। Suffix-array ক্রমে suffix sa[i] দৈর্ঘ্য lcp[i]+1 … n−sa[i]-এর নতুন prefix আনে।</details>

📄 `solutions/p06_distinct_substrings_sa.c`

<a id="p07--longest-substring-that-appears-at-least-k-times"></a>
### P07 🟡 অন্তত K বার আসা দীর্ঘতম substring
<details><summary>ইঙ্গিত</summary>K occurrence মানে SA-তে K-টি প্রতিবেশী suffix। K−1টি LCP মানের প্রতিটি window-এ ন্যূনতম নাও, তারপর সব window-এর ওপর সর্বোচ্চ।</details>

📄 `solutions/p07_longest_repeated_sa.c`

<a id="p08--longest-common-substring-of-two-strings-suffix-array"></a>
### P08 🔴 দুটি স্ট্রিংয়ের longest common substring (suffix array)
<details><summary>ইঙ্গিত</summary>a + '#' + b-এর SA ব্যবহার করো। আলাদা স্ট্রিংয়ে শুরু হওয়া প্রতিবেশী suffix-এর মধ্যে সেরা LCP নাও।</details>

📄 `solutions/p08_longest_common_substring_sa.c`

<a id="p09--z-function-sum-of-scores-and-counting-distinct-substrings-incrementally"></a>
### P09 🟡 Z-function: score-এর যোগফল, আর আলাদা substring ধাপে ধাপে গোনা
<details><summary>ইঙ্গিত</summary>একটি অক্ষর যোগ করলে নতুন আলাদা substring হলো সেই suffix যা উল্টো স্ট্রিংয়ের max(z)-এর চেয়ে লম্বা।</details>

📄 `solutions/p09_z_sum_of_scores.c`

---

<a id="b-flows-and-matching"></a>
## B. Flow আর matching

<a id="p10--max-flow-with-many-sources-and-many-sinks"></a>
### P10 🟡 অনেক source আর অনেক sink-সহ max flow
<details><summary>ইঙ্গিত</summary>অসীম edge-সহ একটি super source আর super sink যোগ করো। তিনটি পদ্ধতি মিলতে হবে: Dinic, Edmonds-Karp আর brute-force min cut।</details>

📄 `solutions/p10_max_flow_compare.c`

### P11 🟢 Job assignment (maximum bipartite matching)
<details><summary>ইঙ্গিত</summary>Kuhn: প্রতিটি worker-এর জন্য প্রতিটি job চেষ্টা করো। Job নেওয়া থাকলে তার বর্তমান worker-কে অন্যত্র সরানোর চেষ্টা করো, recursively।</details>

📄 `solutions/p11_job_assignment.c`

<a id="p12--edge-disjoint-paths-and-printing-them"></a>
### P12 🟡 Edge-disjoint path আর সেগুলো print করা
<details><summary>ইঙ্গিত</summary>প্রতিটি edge-কে capacity 1 দাও। Path print করতে s থেকে সেই edge ধরে চলো যার residual capacity 0 হয়েছে, প্রতিটি edge used চিহ্নিত করে।</details>

📄 `solutions/p12_edge_disjoint_paths.c`

<a id="p13--minimum-vertex-cover-of-a-bipartite-graph-könig"></a>
### P13 🔴 Bipartite graph-এর minimum vertex cover (König)
<details><summary>ইঙ্গিত</summary>Unmatched left vertex থেকে alternating path ধরে চলো; visited set-কে Z বলো। Cover = (Z-এ নেই এমন left) ∪ (Z-এ থাকা right)।</details>

📄 `solutions/p13_konig_vertex_cover.c`

### P14 🔴 Project selection (maximum-weight closure)
<details><summary>ইঙ্গিত</summary>Edge: S→profit, cost→T, "needs"-এর জন্য INF। উত্তর = Σ positive − min cut, আর বাছা set হলো cut-এর S দিক।</details>

📄 `solutions/p14_project_selection.c`

<a id="p15--most-dominoes-on-a-grid-with-blocked-cells"></a>
### P15 🟡 Blocked cell-সহ grid-এ সর্বাধিক domino
<details><summary>ইঙ্গিত</summary>দাবার বোর্ডের রং: domino সবসময় একটি কালো আর একটি সাদা cell ঢাকে, তাই উত্তর কালো আর সাদা cell-এর মধ্যে একটি matching।</details>

📄 `solutions/p15_domino_tiling_matching.c`

---

## C. Geometry

<a id="p16--segment-intersection-touching-and-collinear-cases-included"></a>
### P16 🟡 Segment intersection, স্পর্শ আর collinear ক্ষেত্র সহ
<details><summary>ইঙ্গিত</summary>দুই দিকেই বিপরীত orientation test করো। Orientation 0 হলে dot product-এর চিহ্ন দিয়ে যাচাই করো সেই endpoint অন্য segment-এ আছে কি না।</details>

📄 `solutions/p16_segment_intersection.c`

<a id="p17--convex-hull-area-and-perimeter"></a>
### P17 🟡 Convex hull: area আর perimeter
<details><summary>ইঙ্গিত</summary>Brute force যাচাই: (i, j) hull edge যখন প্রতিটি অন্য বিন্দু তার বাঁয়ে থাকে, বা তাদের মাঝের segment-এ।</details>

📄 `solutions/p17_hull_area_perimeter.c`

<a id="p18--point-in-polygon-ray-casting-vs-winding-number"></a>
### P18 🟡 Point in polygon: ray casting বনাম winding number
<details><summary>ইঙ্গিত</summary>Half-open নিয়ম (a.y ≤ py) != (b.y ≤ py) vertex দুবার গোনা আটকায়। আগে সীমানা যাচাই করো।</details>

📄 `solutions/p18_point_in_polygon.c`

<a id="p19--lattice-points-picks-theorem"></a>
### P19 🟢 Lattice point: Pick's theorem
<details><summary>ইঙ্গিত</summary>Edge-গুলোর ওপর B = Σ gcd(|dx|, |dy|)। তারপর I = (2A − B + 2) / 2।</details>

📄 `solutions/p19_shoelace_pick.c`

<a id="p20--is-a-polygon-convex-watch-out-for-the-pentagram"></a>
### P20 🟡 Polygon কি convex? (pentagram থেকে সাবধান)
<details><summary>ইঙ্গিত</summary>সব turn-এর একই চিহ্ন যথেষ্ট নয়। Edge-এর দিককেও ঠিক একবার ঘুরতে হবে।</details>

📄 `solutions/p20_polygon_convexity.c`

<a id="p21--farthest-pair-of-points-rotating-calipers"></a>
### P21 🔴 সবচেয়ে দূরের বিন্দুজোড়া (rotating calipers)
<details><summary>ইঙ্গিত</summary>প্রতিটি hull edge-এর জন্য ত্রিভুজের area বাড়া পর্যন্ত far pointer এগোও। Pointer কখনো পিছোয় না।</details>

📄 `solutions/p21_diameter_calipers.c`

---

## D. Advanced data structures

### P22 🟡 Skip list ordered set: insert, erase, contains, successor
<details><summary>ইঙ্গিত</summary>find_prev update[i]-কে level i-এর সেই শেষ node দিয়ে ভরে যার key &lt; x। তারপর insert আর erase সেই node-গুলোতে splice করে।</details>

📄 `solutions/p22_skip_list_set.c`

<a id="p23--treap-multiset-k-th-smallest-and-rank"></a>
### P23 🟡 Treap multiset: k-তম ক্ষুদ্রতম আর rank
📄 `solutions/p23_treap_order_stats.c`

<a id="p24--implicit-treap-reverse-a-range-move-a-range-to-the-front-range-sum"></a>
### P24 🔴 Implicit treap: range reverse, range সামনে সরানো, range sum
<details><summary>ইঙ্গিত</summary>Count দিয়ে তিন টুকরোয় split করো, মাঝেরটিতে কাজ করো, তারপর merge। Node-এ নামার আগে সবসময় reverse flag push করো।</details>

📄 `solutions/p24_implicit_treap_reverse.c`

<a id="p25--k-th-smallest-in-a-range-persistent-segment-tree"></a>
### P25 🔴 পরিসরে K-তম ক্ষুদ্রতম (persistent segment tree)
<details><summary>ইঙ্গিত</summary>Version i a[0..i−1]-এর মানের count রাখে। Version r+1 আর l একসাথে নিচে নামো, left = C[L[b]] − C[L[a]] ব্যবহার করে।</details>

📄 `solutions/p25_kth_in_range_persistent.c`

<a id="p26--mos-algorithm-distinct-values-and-values-that-appear-exactly-twice"></a>
### P26 🟡 Mo's algorithm: আলাদা মান, আর ঠিক দুবার আসা মান
📄 `solutions/p26_mo_distinct.c`

<a id="p27--sqrt-decomposition-range-add-and-count--x"></a>
### P27 🔴 Sqrt decomposition: range add আর "count ≥ x"
<details><summary>ইঙ্গিত</summary>প্রতিটি block একটি sorted copy আর একটি lazy add রাখে। পুরো block binary search ব্যবহার করে; প্রান্তের আংশিক block সরাসরি update হয়ে আবার sort হয়।</details>

📄 `solutions/p27_sqrt_decomposition.c`

<a id="p28--lfu-cache-in-o1"></a>
### P28 🟡 O(1)-এ LFU cache
<details><summary>ইঙ্গিত</summary>প্রতিটি frequency-র জন্য একটি list রাখো, নতুনটি সামনে, সাথে min_freq। নতুন key-র put সবসময় min_freq-কে 1-এ reset করে।</details>

📄 `solutions/p28_lfu_cache.c`

<a id="p29--union-find-with-rollback"></a>
### P29 🔴 Rollback-সহ Union-Find
<details><summary>ইঙ্গিত</summary>Union by size ব্যবহার করো আর path compression নয়। প্রতিটি union যুক্ত root stack-এ push করে, আর rollback সেগুলো pop করে।</details>

📄 `solutions/p29_dsu_rollback.c`

<a id="p30--lca-in-o1-euler-tour--sparse-table"></a>
### P30 🟡 O(1)-এ LCA: Euler tour + sparse table
📄 `solutions/p30_lca_euler_sparse.c`

---

<a id="e-randomised-practical-and-number-theory"></a>
## E. Randomised, practical আর number theory

<a id="p31--reservoir-sampling-and-a-uniformity-test"></a>
### P31 🟢 Reservoir sampling আর uniformity test
📄 `solutions/p31_reservoir_sampling.c`

<a id="p32--fisher-yates-vs-the-biased-obvious-shuffle"></a>
### P32 🟢 Fisher-Yates বনাম biased "obvious" shuffle
<details><summary>ইঙ্গিত</summary>Naive shuffle n^n-টি সমান সম্ভাব্য swap sequence বানায়। n = 3-এ তা 27টি sequence, যা 6টি permutation-এ সমানভাবে ভাগ হয় না।</details>

📄 `solutions/p32_shuffle_bias.c`

<a id="p33--fixed-block-memory-pool-and-a-stack-built-on-it"></a>
### P33 🟡 Fixed-block memory pool, আর তার ওপর তৈরি stack
📄 `solutions/p33_memory_pool.c`

<a id="p34--deterministic-miller-rabin-for-64-bit-numbers"></a>
### P34 🟡 64-bit সংখ্যার জন্য নির্ধারিত Miller-Rabin
<details><summary>ইঙ্গিত</summary>n − 1 = d·2^s লেখো। প্রথম 12টি prime base হিসেবে আর mulmod-এর জন্য unsigned __int128 ব্যবহার করো।</details>

📄 `solutions/p34_miller_rabin.c`

<a id="p35--general-crt-moduli-need-not-be-coprime"></a>
### P35 🔴 General CRT (moduli coprime হওয়া জরুরি নয়)
<details><summary>ইঙ্গিত</summary>একবারে দুটি congruence merge করো। Solution আছে শুধু যদি g = gcd(m1, m2) r2 − r1-কে ভাগ করে। নতুন modulus lcm(m1, m2)।</details>

📄 `solutions/p35_crt.c`

<a id="p36--compatible-pairs-x--y--0-with-sos-dp"></a>
### P36 🔴 SOS DP-সহ compatible pair (x & y == 0)
<details><summary>ইঙ্গিত</summary>y x-এর সাথে compatible ঠিক তখন যখন y ~x-এর submask। সব mask-এর জন্য submask-এর যোগফল O(B·2^B)-এ বের করো।</details>

📄 `solutions/p36_sos_dp.c`

### P37 🟡 Gray code, Gosper's hack, submask enumeration
📄 `solutions/p37_gray_gosper_submasks.c`

### P38 🔴 Global minimum cut (Karger)
<details><summary>ইঙ্গিত</summary>একটি contraction run অন্তত 2/(n(n−1)) probability-তে সফল হয়। প্রায় n² ln n বার পুনরাবৃত্তি করো আর সেরা cut রাখো।</details>

📄 `solutions/p38_karger_min_cut.c`

---

<a id="-done-"></a>
### ✅ শেষ? 🎉
এর মধ্যে 30টি বা বেশি সমাধান করো, P04, P08, P13, P14, P21, P24 আর P25 সহ। এতে **পুরো course, Phase 0 থেকে Phase 13** সম্পূর্ণ হয়। এরপর:
- **Revise**: প্রতিটি phase থেকে একটি সমস্যা solution না দেখে আবার করো।
- **অনুশীলন**: online judge-এ রোজ 2–3টি সমস্যার লক্ষ্য রাখো, যে phase-এ সবচেয়ে দুর্বল সেখান থেকে topic বেছে।
- **Build**: এই data structure নিজের C project-এ ব্যবহার করো, যেমন firmware-এ memory pool, command-এর জন্য trie, বা routing-এর জন্য Dijkstra।
