# Phase 10 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. कोई भी code लिखने से पहले **बताएँ graph क्या है**: vertex क्या है, edge क्या है, क्या यह directed है, और क्या weighted है?
   इनमें से आधे प्रश्न graph छिपाते हैं (grid cells, शब्द, lock combinations, buses, currencies)।
2. तय करें क्या पूछा जा रहा है, फिर नीचे के chart (या README §21 वाले) से एल्गोरिदम चुनें।
3. Edge cases जाँचें: एक vertex, कोई edges नहीं, disconnected graph, self-loops, parallel edges।
4. हर समाधान एक धीमे पर साफ़ सही तरीके (Floyd-Warshall, subsets पर brute force,
   या हर जोड़ी पर BFS) के विरुद्ध ख़ुद को जाँचता है। साझा helpers `graph.h`, `heap.h`, `dsu.h` और `rnd.h` में हैं।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. Traversal (BFS/DFS, grids, states) | 1 – 8 |
| B. Cycles, topological order, bipartite | 9 – 14 |
| C. Union-find | 15 – 19 |
| D. Shortest paths | 20 – 27 |
| E. Minimum spanning trees | 28 – 31 |
| F. Graph structure और विशेष walks | 32 – 38 |

```mermaid
flowchart TD
    A["graph प्रश्न"] --> B{"सबसे कम कदम?"}
    B -- हाँ --> B1["BFS / multi-source BFS<br/>/ states पर BFS"]
    A --> C{"सबसे सस्ता / weighted?"}
    C -- हाँ --> C1["Dijkstra, 0-1 BFS,<br/>Bellman-Ford, Floyd"]
    A --> D{"prerequisites के साथ क्रम?"}
    D -- हाँ --> D1["topological sort (Kahn)"]
    A --> E{"groups जो सिर्फ़ merge होते हैं?"}
    E -- हाँ --> E1["union-find"]
    A --> F{"सब कुछ सस्ते में जोड़ें?"}
    F -- हाँ --> F1["MST (Kruskal / Prim)"]
    A --> G{"कमज़ोर points / आपस में पहुँच?"}
    G -- हाँ --> G1["low-link: bridges, articulation, SCC"]
```

---

## A. Traversal

<a id="p01--number-of-islands-dfs-bfs-and-dsu-plus-the-largest-island"></a>
### P01 🟢 Islands की संख्या (DFS, BFS और DSU), साथ में सबसे बड़ा island
<details><summary>संकेत</summary>DFS के लिए explicit stack इस्तेमाल करें। पूरी ज़मीन वाला 300×300 grid recursive DFS को overflow कर देगा।</details>

📄 `solutions/p01_number_of_islands.c`

<a id="p02--flood-fill-and-count-closed-islands"></a>
### P02 🟢 Flood fill, और बंद islands गिनें
<details><summary>संकेत</summary>Flood fill के लिए: अगर नया रंग पुराने के बराबर है, तुरंत लौटें। बंद islands के लिए: पहले border को छूने वाली सारी ज़मीन flood-fill करें, फिर बचा हुआ गिनें।</details>

📄 `solutions/p02_max_area_and_flood_fill.c`

<a id="p03--number-of-provinces-from-an-adjacency-matrix-plus-the-count-of-unreachable-pairs"></a>
### P03 🟢 Adjacency matrix से provinces की संख्या, साथ में न पहुँचने वाली जोड़ियों की गिनती
<details><summary>संकेत</summary>न पहुँचने वाली जोड़ियाँ = Σ size × (n − size) / 2, components पर जोड़कर।</details>

📄 `solutions/p03_count_components.c`

### P04 🔴 Word ladder
<details><summary>संकेत</summary>शब्दों पर BFS चलाएँ। पड़ोसी खोजने के लिए, एक बार में एक अक्षर बदलें और परिणाम dictionary में देखें। हर दूसरे शब्द से compare न करें।</details>

📄 `solutions/p04_word_ladder.c`

<a id="p05--open-the-lock-bfs-over-10⁴-states-plus-bidirectional-bfs"></a>
### P05 🟡 Lock खोलें (10⁴ states पर BFS), साथ में bidirectional BFS
<details><summary>संकेत</summary>Combination को 0 से 9999 तक की संख्या की तरह encode करें। हर state के 8 पड़ोसी हैं।</details>

📄 `solutions/p05_open_the_lock.c`

<a id="p06--surrounded-regions"></a>
### P06 🟡 घिरे हुए regions
<details><summary>संकेत</summary>उल्टा सोचें: खोजें क्या <b>सुरक्षित</b> है। वह हर O है जो border के O से पहुँचा जा सके।</details>

📄 `solutions/p06_surrounded_regions.c`

<a id="p07--pacificatlantic-water-flow"></a>
### P07 🟡 Pacific–Atlantic पानी का बहाव
<details><summary>संकेत</summary>हर समुद्र के किनारों से <b>चढ़ाई पर</b> BFS चलाएँ, फिर cells के दो sets का intersection लें।</details>

📄 `solutions/p07_pacific_atlantic.c`

<a id="p08--do-these-edges-form-a-valid-tree"></a>
### P08 🟢 क्या ये edges एक valid tree बनाती हैं?
<details><summary>संकेत</summary>Tree में ठीक n − 1 edges <b>और</b> कोई cycle नहीं होता। DSU इस्तेमाल करें।</details>

📄 `solutions/p08_valid_tree.c`

---

## B. Cycles, topological order, bipartite

<a id="p09--course-schedule-can-you-finish-kahn-and-3-colour-dfs"></a>
### P09 🟡 Course schedule: क्या आप ख़त्म कर सकते हैं? (Kahn और 3-colour DFS)
📄 `solutions/p09_course_schedule.c`

<a id="p10--course-order-plus-the-minimum-number-of-semesters"></a>
### P10 🟡 Course क्रम, साथ में semesters की न्यूनतम संख्या
<details><summary>संकेत</summary>Kahn का एल्गोरिदम level दर level चलाएँ। Levels की संख्या semesters की संख्या है।</details>

📄 `solutions/p10_course_order.c`

### P11 🔴 Alien dictionary
<details><summary>संकेत</summary><b>पास के</b> शब्द compare करें; पहला अक्षर जहाँ वे अलग हैं एक edge देता है। ऐसे शब्द पर ध्यान दें जिसके बाद उसका अपना prefix आए ("abc" फिर "ab"), जो invalid है।</details>

📄 `solutions/p11_alien_dictionary.c`

<a id="p12--possible-bipartition-bfs-colouring-and-dsu-of-enemies"></a>
### P12 🟡 Possible bipartition (BFS colouring, और दुश्मनों का DSU)
📄 `solutions/p12_possible_bipartition.c`

### P13 🟡 Eventual safe states
<details><summary>संकेत</summary>Graph उलटें और out-degrees पर Kahn का एल्गोरिदम चलाएँ। Terminal nodes पहले safe हैं।</details>

📄 `solutions/p13_eventual_safe_states.c`

<a id="p14--parallel-courses-with-durations-critical-path-plus-the-number-of-critical-courses"></a>
### P14 🔴 Durations वाले parallel courses (critical path), साथ में critical courses की संख्या
<details><summary>संकेत</summary>finish[v] = time[v] + उसके prerequisites का max finish, topological order में निकाला गया। Course critical है जब उसका earliest finish उसके latest finish के बराबर हो।</details>

📄 `solutions/p14_parallel_courses_time.c`

---

## C. Union-find

### P15 🟡 Redundant connection
📄 `solutions/p15_redundant_connection.c`

<a id="p16--lexicographically-smallest-equivalent-string"></a>
### P16 🟡 Lexicographically सबसे छोटी equivalent स्ट्रिंग
<details><summary>संकेत</summary>Unite करते समय, हमेशा <b>छोटे अक्षर</b> को root बनाएँ।</details>

📄 `solutions/p16_smallest_equivalent_string.c`

<a id="p17--satisfiability-of-equality-equations"></a>
### P17 🟡 Equality equations की satisfiability
<details><summary>संकेत</summary>पहले हर "==" लगाएँ, फिर हर "!=" जाँचें।</details>

📄 `solutions/p17_equality_equations.c`

<a id="p18--number-of-islands-ii-land-is-added-online"></a>
### P18 🔴 Number of islands II (ज़मीन online जोड़ी जाती है)
<details><summary>संकेत</summary>हर नया cell गिनती में 1 जोड़ता है; ज़मीन पड़ोसी के साथ हर सफल union 1 घटाता है। समान cell दो बार जोड़ने से कुछ नहीं बदलता।</details>

📄 `solutions/p18_islands_online.c`

### P19 🔴 Evaluate division (weighted union-find)
<details><summary>संकेत</summary>weight[x] = x / parent(x) रखें। find() के दौरान, path compress करते समय उस पर weights गुणा करें।</details>

📄 `solutions/p19_evaluate_division.c`

---

## D. Shortest paths

<a id="p20--network-delay-time-dijkstra-plus-the-route-to-the-last-node-reached"></a>
### P20 🟢 Network delay time (Dijkstra), साथ में आख़िरी पहुँचे node तक का route
📄 `solutions/p20_network_delay.c`

<a id="p21--cheapest-flights-with-at-most-k-stops"></a>
### P21 🟡 अधिकतम k stops वाली सबसे सस्ती flights
<details><summary>संकेत</summary>k+1 rounds के लिए Bellman-Ford चलाएँ। हर round को पिछले round की कीमतों की <b>copy</b> से पढ़ना चाहिए।</details>

📄 `solutions/p21_cheapest_flights_k_stops.c`

<a id="p22--path-with-minimum-effort-dijkstra-on-max-binary-search-and-dsu"></a>
### P22 🟡 Minimum effort वाला path (max पर Dijkstra, binary search, और DSU)
📄 `solutions/p22_min_effort_path.c`

<a id="p23--currency-arbitrage-detect-a-negative-cycle-and-print-it"></a>
### P23 🔴 Currency arbitrage (ऋणात्मक cycle पकड़ें और print करें)
<details><summary>संकेत</summary>weight = −log(rate) इस्तेमाल करें। हर दूरी 0 से शुरू करें (virtual source)। पक्का करने के लिए कि आप cycle पर हैं, इकट्ठा करने से पहले parent links पर n कदम पीछे चलें।</details>

📄 `solutions/p23_negative_cycle_arbitrage.c`

<a id="p24--the-city-with-the-fewest-neighbours-within-a-threshold-floyd-warshall"></a>
### P24 🟡 Threshold के अंदर सबसे कम पड़ोसियों वाला शहर (Floyd-Warshall)
📄 `solutions/p24_city_fewest_neighbours.c`

<a id="p25--minimum-cost-to-make-at-least-one-valid-path-in-a-grid-of-arrows-0-1-bfs"></a>
### P25 🔴 Arrows के grid में कम से कम एक valid path बनाने की न्यूनतम लागत (0-1 BFS)
📄 `solutions/p25_grid_arrows_01bfs.c`

<a id="p26--number-of-shortest-paths-mod-10⁹7"></a>
### P26 🟡 Shortest paths की संख्या (mod 10⁹+7)
<details><summary>संकेत</summary>Dijkstra में: strictly छोटा रास्ता ways[v] reset करता है; बराबर छोटा रास्ता उसमें जोड़ता है।</details>

📄 `solutions/p26_count_shortest_paths.c`

<a id="p27--second-shortest-path-length-strictly-greater-than-the-shortest"></a>
### P27 🔴 Second-shortest path की लंबाई (shortest से strictly बड़ी)
<details><summary>संकेत</summary>हर vertex पर दो मान रखें, d1 और d2, और हर vertex को दो बार तक expand होने दें।</details>

📄 `solutions/p27_second_shortest_path.c`

---

## E. Minimum spanning trees

<a id="p28--minimum-cost-to-connect-points-manhattan-distance-prim-in-on²"></a>
### P28 🟡 बिंदु जोड़ने की न्यूनतम लागत (Manhattan distance, O(n²) में Prim)
📄 `solutions/p28_connect_points.c`

<a id="p29--connecting-cities-with-minimum-cost-1-if-impossible-plus-the-maximum-spanning-tree"></a>
### P29 🟢 न्यूनतम लागत से शहर जोड़ना (असंभव हो तो −1), साथ में maximum spanning tree
📄 `solutions/p29_connecting_cities.c`

### P30 🔴 Minimax (bottleneck) path queries
<details><summary>संकेत</summary>किन्हीं दो vertices के बीच best bottleneck path हमेशा MST में होता है।</details>

📄 `solutions/p30_bottleneck_queries.c`

<a id="p31--optimise-water-distribution-wells-or-pipes"></a>
### P31 🔴 पानी वितरण optimise करें (कुएँ या pipes)
<details><summary>संकेत</summary>एक virtual "पानी का स्रोत" vertex जोड़ें, हर घर तक उस घर के कुएँ की कीमत वाली edge के साथ। फिर MST खोजें।</details>

📄 `solutions/p31_water_distribution.c`

---

<a id="f-graph-structure-and-special-walks"></a>
## F. Graph structure और विशेष walks

<a id="p32--critical-connections-bridges-with-an-iterative-dfs"></a>
### P32 🔴 Critical connections (bridges), iterative DFS के साथ
📄 `solutions/p32_critical_connections.c`

<a id="p33--number-of-components-after-removing-each-vertex"></a>
### P33 🔴 हर vertex हटाने के बाद components की संख्या
<details><summary>संकेत</summary>Low-link इस्तेमाल करें। u हटाने से u के component के (low ≥ tin[u] वाले children) + (1 अगर u root नहीं है) टुकड़े बनते हैं।</details>

📄 `solutions/p33_articulation_points.c`

<a id="p34--minimum-number-of-edges-to-make-a-graph-strongly-connected"></a>
### P34 🔴 Graph को strongly connected बनाने के लिए न्यूनतम edges
<details><summary>संकेत</summary>Graph को उसके SCCs में condense करें। उत्तर max(#source SCCs, #sink SCCs) है, या अगर सिर्फ़ एक SCC हो तो 0।</details>

📄 `solutions/p34_make_strongly_connected.c`

<a id="p35--reconstruct-itinerary-lexicographically-smallest-euler-path"></a>
### P35 🔴 Itinerary दोबारा बनाएँ (lexicographically सबसे छोटा Euler path)
<details><summary>संकेत</summary>Hierholzer का एल्गोरिदम चलाएँ, हर airport के tickets sorted क्रम में लेते हुए।</details>

📄 `solutions/p35_reconstruct_itinerary.c`

<a id="p36--bus-routes-the-fewest-buses-from-s-to-t"></a>
### P36 🔴 Bus routes: S से T तक सबसे कम buses
<details><summary>संकेत</summary><b>Buses</b> को BFS के vertices बनाएँ, और पड़ोसी खोजने के लिए stop → buses index इस्तेमाल करें।</details>

📄 `solutions/p36_bus_routes.c`

<a id="p37--minimum-height-trees-the-centres-of-a-tree"></a>
### P37 🟡 Minimum height trees (tree के centres)
<details><summary>संकेत</summary>Leaves को layer दर layer छीलें जब तक 1 या 2 nodes न बचें।</details>

📄 `solutions/p37_minimum_height_trees.c`

<a id="p38--the-shortest-path-that-visits-every-node"></a>
### P38 🔴 हर node visit करने वाला shortest path
<details><summary>संकेत</summary>States (node, visited bitmask) पर BFS चलाएँ, हर node से एक साथ शुरू करके।</details>

📄 `solutions/p38_visit_all_nodes.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30 या ज़्यादा हल करें, P04, P11, P19, P23 और P35 समेत, फिर **Phase 11 — Greedy & divide and conquer** पर जाएँ।
