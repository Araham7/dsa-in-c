# Phase 10 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. কোনো code লেখার আগে **বলো graph কী**: vertex কী, edge কী, এটি কি directed, আর weighted কি?
   এর অর্ধেক সমস্যা graph লুকায় (grid ঘর, শব্দ, lock combination, bus, currency)।
2. ঠিক করো কী জিজ্ঞেস করা হচ্ছে, তারপর নিচের chart (বা README §21-এর) থেকে অ্যালগরিদম বাছো।
3. Edge case পরীক্ষা করো: একটি vertex, কোনো edge নেই, বিচ্ছিন্ন graph, self-loop, parallel edge।
4. প্রতিটি সমাধান একটি ধীর কিন্তু স্পষ্টত সঠিক পদ্ধতির (Floyd-Warshall, subset-এ brute force,
   বা প্রতিটি জোড়ায় BFS) সাথে নিজেকে যাচাই করে। ভাগ করা helper আছে `graph.h`, `heap.h`, `dsu.h` আর `rnd.h`-এ।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. Traversal (BFS/DFS, grid, state) | 1 – 8 |
| B. Cycle, topological order, bipartite | 9 – 14 |
| C. Union-find | 15 – 19 |
| D. Shortest paths | 20 – 27 |
| E. Minimum spanning trees | 28 – 31 |
| F. Graph-এর গঠন আর বিশেষ walk | 32 – 38 |

```mermaid
flowchart TD
    A["graph সমস্যা"] --> B{"সবচেয়ে কম ধাপ?"}
    B -- হ্যাঁ --> B1["BFS / multi-source BFS<br/>/ state-এ BFS"]
    A --> C{"সবচেয়ে সস্তা / weighted?"}
    C -- হ্যাঁ --> C1["Dijkstra, 0-1 BFS,<br/>Bellman-Ford, Floyd"]
    A --> D{"prerequisite-সহ ক্রম?"}
    D -- হ্যাঁ --> D1["topological sort (Kahn)"]
    A --> E{"group যা শুধু merge হয়?"}
    E -- হ্যাঁ --> E1["union-find"]
    A --> F{"সবকিছু সস্তায় জোড়ো?"}
    F -- হ্যাঁ --> F1["MST (Kruskal / Prim)"]
    A --> G{"দুর্বল বিন্দু / পারস্পরিক পৌঁছানো?"}
    G -- হ্যাঁ --> G1["low-link: bridges, articulation, SCC"]
```

---

## A. Traversal

<a id="p01--number-of-islands-dfs-bfs-and-dsu-plus-the-largest-island"></a>
### P01 🟢 Island-এর সংখ্যা (DFS, BFS আর DSU), সাথে বৃহত্তম island
<details><summary>ইঙ্গিত</summary>DFS-এর জন্য explicit stack ব্যবহার করো। সম্পূর্ণ ভূমির 300×300 grid recursive DFS-কে overflow করাবে।</details>

📄 `solutions/p01_number_of_islands.c`

<a id="p02--flood-fill-and-count-closed-islands"></a>
### P02 🟢 Flood fill, আর বন্ধ island গোনো
<details><summary>ইঙ্গিত</summary>Flood fill-এ: নতুন রং পুরোনোর সমান হলে সঙ্গে সঙ্গে ফেরো। বন্ধ island-এ: আগে border ছোঁয়া সব ভূমি flood-fill করো, তারপর বাকিটা গোনো।</details>

📄 `solutions/p02_max_area_and_flood_fill.c`

<a id="p03--number-of-provinces-from-an-adjacency-matrix-plus-the-count-of-unreachable-pairs"></a>
### P03 🟢 Adjacency matrix থেকে province-এর সংখ্যা, সাথে অপৌঁছনীয় জোড়ার গণনা
<details><summary>ইঙ্গিত</summary>অপৌঁছনীয় জোড়া = Σ size × (n − size) / 2, component-গুলোর যোগফল।</details>

📄 `solutions/p03_count_components.c`

### P04 🔴 Word ladder
<details><summary>ইঙ্গিত</summary>শব্দে BFS চালাও। প্রতিবেশী খুঁজতে একবারে একটি অক্ষর বদলে ফল dictionary-তে দেখো। প্রতিটি অন্য শব্দের সাথে তুলনা কোরো না।</details>

📄 `solutions/p04_word_ladder.c`

<a id="p05--open-the-lock-bfs-over-10⁴-states-plus-bidirectional-bfs"></a>
### P05 🟡 Lock খোলো (10⁴টি state-এ BFS), সাথে bidirectional BFS
<details><summary>ইঙ্গিত</summary>Combination 0 থেকে 9999-এর সংখ্যা হিসেবে encode করো। প্রতিটি state-এর 8টি প্রতিবেশী।</details>

📄 `solutions/p05_open_the_lock.c`

<a id="p06--surrounded-regions"></a>
### P06 🟡 ঘেরা অঞ্চল
<details><summary>ইঙ্গিত</summary>উল্টো ভাবো: কী <b>নিরাপদ</b> খোঁজো। তা হলো border-এর O থেকে পৌঁছানো যায় এমন প্রতিটি O।</details>

📄 `solutions/p06_surrounded_regions.c`

<a id="p07--pacificatlantic-water-flow"></a>
### P07 🟡 Pacific–Atlantic জলপ্রবাহ
<details><summary>ইঙ্গিত</summary>প্রতিটি সমুদ্রের প্রান্ত থেকে <b>উজানে</b> BFS চালাও, তারপর ঘরের দুটি set-এর intersection নাও।</details>

📄 `solutions/p07_pacific_atlantic.c`

<a id="p08--do-these-edges-form-a-valid-tree"></a>
### P08 🟢 এই edge কি একটি valid tree বানায়?
<details><summary>ইঙ্গিত</summary>Tree-তে ঠিক n − 1টি edge <b>আর</b> কোনো cycle নেই। DSU ব্যবহার করো।</details>

📄 `solutions/p08_valid_tree.c`

---

<a id="b-cycles-topological-order-bipartite"></a>
## B. Cycle, topological order, bipartite

<a id="p09--course-schedule-can-you-finish-kahn-and-3-colour-dfs"></a>
### P09 🟡 Course schedule: তুমি কি শেষ করতে পারবে? (Kahn আর 3-colour DFS)
📄 `solutions/p09_course_schedule.c`

<a id="p10--course-order-plus-the-minimum-number-of-semesters"></a>
### P10 🟡 Course ক্রম, সাথে ন্যূনতম semester সংখ্যা
<details><summary>ইঙ্গিত</summary>Kahn-এর অ্যালগরিদম level ধরে চালাও। Level-এর সংখ্যাই semester-এর সংখ্যা।</details>

📄 `solutions/p10_course_order.c`

### P11 🔴 Alien dictionary
<details><summary>ইঙ্গিত</summary><b>পাশাপাশি</b> শব্দ তুলনা করো; প্রথম যে অক্ষরে আলাদা তা একটি edge দেয়। এমন শব্দে সাবধান যার পরে তার নিজের prefix আসে ("abc"-এর পর "ab"), যা অবৈধ।</details>

📄 `solutions/p11_alien_dictionary.c`

<a id="p12--possible-bipartition-bfs-colouring-and-dsu-of-enemies"></a>
### P12 🟡 Possible bipartition (BFS colouring, আর শত্রুদের DSU)
📄 `solutions/p12_possible_bipartition.c`

<a id="p13--eventual-safe-states"></a>
### P13 🟡 Eventual safe state
<details><summary>ইঙ্গিত</summary>Graph উল্টে out-degree-তে Kahn-এর অ্যালগরিদম চালাও। Terminal node আগে নিরাপদ।</details>

📄 `solutions/p13_eventual_safe_states.c`

<a id="p14--parallel-courses-with-durations-critical-path-plus-the-number-of-critical-courses"></a>
### P14 🔴 সময়কাল-সহ parallel course (critical path), সাথে critical course-এর সংখ্যা
<details><summary>ইঙ্গিত</summary>finish[v] = time[v] + তার prerequisite-গুলোর max finish, topological order-এ বের করা। Course critical যখন তার earliest finish latest finish-এর সমান।</details>

📄 `solutions/p14_parallel_courses_time.c`

---

## C. Union-find

### P15 🟡 Redundant connection
📄 `solutions/p15_redundant_connection.c`

<a id="p16--lexicographically-smallest-equivalent-string"></a>
### P16 🟡 Lexicographically ক্ষুদ্রতম equivalent স্ট্রিং
<details><summary>ইঙ্গিত</summary>Unite করার সময় সবসময় <b>ছোট অক্ষরকে</b> root বানাও।</details>

📄 `solutions/p16_smallest_equivalent_string.c`

<a id="p17--satisfiability-of-equality-equations"></a>
### P17 🟡 Equality equation-এর satisfiability
<details><summary>ইঙ্গিত</summary>আগে প্রতিটি "==" প্রয়োগ করো, তারপর প্রতিটি "!=" যাচাই করো।</details>

📄 `solutions/p17_equality_equations.c`

<a id="p18--number-of-islands-ii-land-is-added-online"></a>
### P18 🔴 Number of islands II (ভূমি online যোগ হয়)
<details><summary>ইঙ্গিত</summary>প্রতিটি নতুন ঘর গণনায় 1 যোগ করে; ভূমি প্রতিবেশীর সাথে প্রতিটি সফল union 1 কমায়। একই ঘর দুবার যোগ করলে কিছু বদলায় না।</details>

📄 `solutions/p18_islands_online.c`

### P19 🔴 Evaluate division (weighted union-find)
<details><summary>ইঙ্গিত</summary>weight[x] = x / parent(x) রাখো। find()-এর সময় path compress করার সাথে weight গুণ করো।</details>

📄 `solutions/p19_evaluate_division.c`

---

<a id="d-shortest-paths"></a>
## D. Shortest path

<a id="p20--network-delay-time-dijkstra-plus-the-route-to-the-last-node-reached"></a>
### P20 🟢 Network delay time (Dijkstra), সাথে শেষে পৌঁছানো node-এর পথ
📄 `solutions/p20_network_delay.c`

<a id="p21--cheapest-flights-with-at-most-k-stops"></a>
### P21 🟡 সর্বোচ্চ k stop-এর সবচেয়ে সস্তা flight
<details><summary>ইঙ্গিত</summary>k+1 round Bellman-Ford চালাও। প্রতিটি round আগের round-এর দামের <b>copy</b> থেকে পড়বে।</details>

📄 `solutions/p21_cheapest_flights_k_stops.c`

<a id="p22--path-with-minimum-effort-dijkstra-on-max-binary-search-and-dsu"></a>
### P22 🟡 Minimum effort-এর path (max-এ Dijkstra, binary search, আর DSU)
📄 `solutions/p22_min_effort_path.c`

<a id="p23--currency-arbitrage-detect-a-negative-cycle-and-print-it"></a>
### P23 🔴 Currency arbitrage (ঋণাত্মক cycle ধরো আর print করো)
<details><summary>ইঙ্গিত</summary>weight = −log(rate) ব্যবহার করো। প্রতিটি দূরত্ব 0 থেকে শুরু (virtual source)। Cycle-এ আছ নিশ্চিত করতে জড়ো করার আগে parent link ধরে n ধাপ পেছনে যাও।</details>

📄 `solutions/p23_negative_cycle_arbitrage.c`

<a id="p24--the-city-with-the-fewest-neighbours-within-a-threshold-floyd-warshall"></a>
### P24 🟡 Threshold-এর মধ্যে সবচেয়ে কম প্রতিবেশীর শহর (Floyd-Warshall)
📄 `solutions/p24_city_fewest_neighbours.c`

<a id="p25--minimum-cost-to-make-at-least-one-valid-path-in-a-grid-of-arrows-0-1-bfs"></a>
### P25 🔴 তীরের grid-এ অন্তত একটি valid path বানানোর ন্যূনতম খরচ (0-1 BFS)
📄 `solutions/p25_grid_arrows_01bfs.c`

<a id="p26--number-of-shortest-paths-mod-10⁹7"></a>
### P26 🟡 Shortest path-এর সংখ্যা (mod 10⁹+7)
<details><summary>ইঙ্গিত</summary>Dijkstra-তে: strictly ছোট পথ ways[v] reset করে; সমান ছোট পথ তাতে যোগ করে।</details>

📄 `solutions/p26_count_shortest_paths.c`

<a id="p27--second-shortest-path-length-strictly-greater-than-the-shortest"></a>
### P27 🔴 Second-shortest path-এর দৈর্ঘ্য (shortest-এর চেয়ে strictly বড়)
<details><summary>ইঙ্গিত</summary>প্রতি vertex-এ দুটি মান রাখো, d1 আর d2, আর প্রতিটি vertex দুবার পর্যন্ত expand হতে দাও।</details>

📄 `solutions/p27_second_shortest_path.c`

---

<a id="e-minimum-spanning-trees"></a>
## E. Minimum spanning tree

<a id="p28--minimum-cost-to-connect-points-manhattan-distance-prim-in-on²"></a>
### P28 🟡 বিন্দু জোড়ার ন্যূনতম খরচ (Manhattan distance, O(n²)-এ Prim)
📄 `solutions/p28_connect_points.c`

<a id="p29--connecting-cities-with-minimum-cost-1-if-impossible-plus-the-maximum-spanning-tree"></a>
### P29 🟢 ন্যূনতম খরচে শহর জোড়া (অসম্ভব হলে −1), সাথে maximum spanning tree
📄 `solutions/p29_connecting_cities.c`

<a id="p30--minimax-bottleneck-path-queries"></a>
### P30 🔴 Minimax (bottleneck) path query
<details><summary>ইঙ্গিত</summary>যেকোনো দুটি vertex-এর মধ্যে best bottleneck path সবসময় MST-তে থাকে।</details>

📄 `solutions/p30_bottleneck_queries.c`

<a id="p31--optimise-water-distribution-wells-or-pipes"></a>
### P31 🔴 জল বিতরণ optimise করো (কুয়ো বা পাইপ)
<details><summary>ইঙ্গিত</summary>একটি virtual "জলের উৎস" vertex যোগ করো, প্রতিটি বাড়িতে সেই বাড়ির কুয়োর দামের edge-সহ। তারপর MST খোঁজো।</details>

📄 `solutions/p31_water_distribution.c`

---

<a id="f-graph-structure-and-special-walks"></a>
## F. Graph-এর গঠন আর বিশেষ walk

<a id="p32--critical-connections-bridges-with-an-iterative-dfs"></a>
### P32 🔴 Critical connection (bridge), iterative DFS দিয়ে
📄 `solutions/p32_critical_connections.c`

<a id="p33--number-of-components-after-removing-each-vertex"></a>
### P33 🔴 প্রতিটি vertex সরানোর পর component-এর সংখ্যা
<details><summary>ইঙ্গিত</summary>Low-link ব্যবহার করো। u সরালে u-এর component-এর (low ≥ tin[u]-এর child) + (u root না হলে 1)টি টুকরো হয়।</details>

📄 `solutions/p33_articulation_points.c`

<a id="p34--minimum-number-of-edges-to-make-a-graph-strongly-connected"></a>
### P34 🔴 Graph strongly connected করতে ন্যূনতম edge
<details><summary>ইঙ্গিত</summary>Graph-কে তার SCC-তে condense করো। উত্তর max(#source SCC, #sink SCC), বা একটিই SCC হলে 0।</details>

📄 `solutions/p34_make_strongly_connected.c`

<a id="p35--reconstruct-itinerary-lexicographically-smallest-euler-path"></a>
### P35 🔴 Itinerary আবার বানাও (lexicographically ক্ষুদ্রতম Euler path)
<details><summary>ইঙ্গিত</summary>Hierholzer-এর অ্যালগরিদম চালাও, প্রতিটি airport-এর ticket sorted ক্রমে নিয়ে।</details>

📄 `solutions/p35_reconstruct_itinerary.c`

<a id="p36--bus-routes-the-fewest-buses-from-s-to-t"></a>
### P36 🔴 Bus route: S থেকে T পর্যন্ত সবচেয়ে কম bus
<details><summary>ইঙ্গিত</summary><b>Bus</b>-কে BFS-এর vertex বানাও, আর প্রতিবেশী খুঁজতে stop → bus index ব্যবহার করো।</details>

📄 `solutions/p36_bus_routes.c`

<a id="p37--minimum-height-trees-the-centres-of-a-tree"></a>
### P37 🟡 Minimum height tree (tree-এর কেন্দ্র)
<details><summary>ইঙ্গিত</summary>Leaf স্তরে স্তরে ছাড়াও যতক্ষণ না 1 বা 2টি node থাকে।</details>

📄 `solutions/p37_minimum_height_trees.c`

<a id="p38--the-shortest-path-that-visits-every-node"></a>
### P38 🔴 প্রতিটি node visit করা shortest path
<details><summary>ইঙ্গিত</summary>State (node, visited bitmask)-এ BFS চালাও, একসাথে প্রতিটি node থেকে শুরু করে।</details>

📄 `solutions/p38_visit_all_nodes.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30 বা বেশি সমাধান করো, P04, P11, P19, P23 আর P35 সহ, তারপর **Phase 11 — Greedy & divide and conquer**-এ যাও।
