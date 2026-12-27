# Phase 10 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Koi bhi code likhne se pehle **batao graph kya hai**: vertex kya hai, edge kya hai, kya yeh directed hai, aur kya weighted hai?
   Inmein se aadhe problems graph chhupaate hain (grid cells, words, lock combinations, buses, currencies).
2. Tay karo kya poochha ja raha hai, phir neeche ke chart (ya README §21 wale) se algorithm chuno.
3. Edge cases test karo: ek vertex, koi edges nahi, disconnected graph, self-loops, parallel edges.
4. Har solution ek dheeme par saaf sahi tareeke (Floyd-Warshall, subsets par brute force,
   ya har jodi par BFS) ke khilaaf khud ko jaanchta hai. Shared helpers `graph.h`, `heap.h`, `dsu.h` aur `rnd.h` mein hain.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Traversal (BFS/DFS, grids, states) | 1 – 8 |
| B. Cycles, topological order, bipartite | 9 – 14 |
| C. Union-find | 15 – 19 |
| D. Shortest paths | 20 – 27 |
| E. Minimum spanning trees | 28 – 31 |
| F. Graph structure aur khaas walks | 32 – 38 |

```mermaid
flowchart TD
    A["graph problem"] --> B{"sabse kam kadam?"}
    B -- Haan --> B1["BFS / multi-source BFS<br/>/ states par BFS"]
    A --> C{"sabse sasta / weighted?"}
    C -- Haan --> C1["Dijkstra, 0-1 BFS,<br/>Bellman-Ford, Floyd"]
    A --> D{"prerequisites ke saath kram?"}
    D -- Haan --> D1["topological sort (Kahn)"]
    A --> E{"groups jo sirf merge hote hain?"}
    E -- Haan --> E1["union-find"]
    A --> F{"sab kuch saste mein jodo?"}
    F -- Haan --> F1["MST (Kruskal / Prim)"]
    A --> G{"kamzor points / aapas mein pahunch?"}
    G -- Haan --> G1["low-link: bridges, articulation, SCC"]
```

---

## A. Traversal

<a id="p01--number-of-islands-dfs-bfs-and-dsu-plus-the-largest-island"></a>
### P01 🟢 Islands ki sankhya (DFS, BFS aur DSU), plus sabse bada island
<details><summary>Hint</summary>DFS ke liye explicit stack use karo. Poori zameen wala 300×300 grid recursive DFS ko overflow kar dega.</details>

📄 `solutions/p01_number_of_islands.c`

<a id="p02--flood-fill-and-count-closed-islands"></a>
### P02 🟢 Flood fill, aur band islands gino
<details><summary>Hint</summary>Flood fill ke liye: agar naya rang purane ke barabar hai, turant return karo. Band islands ke liye: pehle border ko chhoone wali saari zameen flood-fill karo, phir bacha hua gino.</details>

📄 `solutions/p02_max_area_and_flood_fill.c`

<a id="p03--number-of-provinces-from-an-adjacency-matrix-plus-the-count-of-unreachable-pairs"></a>
### P03 🟢 Adjacency matrix se provinces ki sankhya, plus na pahunchne wali jodiyon ki ginti
<details><summary>Hint</summary>Na pahunchne wali jodiyan = Σ size × (n − size) / 2, components par jodkar.</details>

📄 `solutions/p03_count_components.c`

### P04 🔴 Word ladder
<details><summary>Hint</summary>Words par BFS chalao. Padosi dhoondhne ke liye, ek baar mein ek letter badlo aur result dictionary mein dekho. Har doosre word se compare mat karo.</details>

📄 `solutions/p04_word_ladder.c`

<a id="p05--open-the-lock-bfs-over-10⁴-states-plus-bidirectional-bfs"></a>
### P05 🟡 Lock kholo (10⁴ states par BFS), plus bidirectional BFS
<details><summary>Hint</summary>Combination ko 0 se 9999 tak ke number ki tarah encode karo. Har state ke 8 padosi hain.</details>

📄 `solutions/p05_open_the_lock.c`

<a id="p06--surrounded-regions"></a>
### P06 🟡 Ghire hue regions
<details><summary>Hint</summary>Ulta socho: dhoondho kya <b>surakshit</b> hai. Woh har O hai jo border ke O se pahuncha ja sake.</details>

📄 `solutions/p06_surrounded_regions.c`

<a id="p07--pacificatlantic-water-flow"></a>
### P07 🟡 Pacific–Atlantic paani ka bahaav
<details><summary>Hint</summary>Har samudra ke kinaron se <b>chadhaai par</b> BFS chalao, phir cells ke do sets ka intersection lo.</details>

📄 `solutions/p07_pacific_atlantic.c`

<a id="p08--do-these-edges-form-a-valid-tree"></a>
### P08 🟢 Kya yeh edges ek valid tree banati hain?
<details><summary>Hint</summary>Tree mein theek n − 1 edges <b>aur</b> koi cycle nahi hota. DSU use karo.</details>

📄 `solutions/p08_valid_tree.c`

---

## B. Cycles, topological order, bipartite

<a id="p09--course-schedule-can-you-finish-kahn-and-3-colour-dfs"></a>
### P09 🟡 Course schedule: kya tum khatam kar sakte ho? (Kahn aur 3-colour DFS)
📄 `solutions/p09_course_schedule.c`

<a id="p10--course-order-plus-the-minimum-number-of-semesters"></a>
### P10 🟡 Course kram, plus semesters ki minimum sankhya
<details><summary>Hint</summary>Kahn ka algorithm level dar level chalao. Levels ki sankhya semesters ki sankhya hai.</details>

📄 `solutions/p10_course_order.c`

### P11 🔴 Alien dictionary
<details><summary>Hint</summary><b>Paas ke</b> words compare karo; pehla letter jahan woh alag hain ek edge deta hai. Aise word par dhyan do jiske baad uska apna prefix aaye ("abc" phir "ab"), jo invalid hai.</details>

📄 `solutions/p11_alien_dictionary.c`

<a id="p12--possible-bipartition-bfs-colouring-and-dsu-of-enemies"></a>
### P12 🟡 Possible bipartition (BFS colouring, aur dushmanon ka DSU)
📄 `solutions/p12_possible_bipartition.c`

### P13 🟡 Eventual safe states
<details><summary>Hint</summary>Graph ulto aur out-degrees par Kahn ka algorithm chalao. Terminal nodes pehle safe hain.</details>

📄 `solutions/p13_eventual_safe_states.c`

<a id="p14--parallel-courses-with-durations-critical-path-plus-the-number-of-critical-courses"></a>
### P14 🔴 Durations wale parallel courses (critical path), plus critical courses ki sankhya
<details><summary>Hint</summary>finish[v] = time[v] + uske prerequisites ka max finish, topological order mein nikala gaya. Course critical hai jab uska earliest finish uske latest finish ke barabar ho.</details>

📄 `solutions/p14_parallel_courses_time.c`

---

## C. Union-find

### P15 🟡 Redundant connection
📄 `solutions/p15_redundant_connection.c`

<a id="p16--lexicographically-smallest-equivalent-string"></a>
### P16 🟡 Lexicographically sabse chhoti equivalent string
<details><summary>Hint</summary>Unite karte waqt, hamesha <b>chhote letter</b> ko root banao.</details>

📄 `solutions/p16_smallest_equivalent_string.c`

<a id="p17--satisfiability-of-equality-equations"></a>
### P17 🟡 Equality equations ki satisfiability
<details><summary>Hint</summary>Pehle har "==" lagao, phir har "!=" check karo.</details>

📄 `solutions/p17_equality_equations.c`

<a id="p18--number-of-islands-ii-land-is-added-online"></a>
### P18 🔴 Number of islands II (zameen online jodi jaati hai)
<details><summary>Hint</summary>Har naya cell count mein 1 jodta hai; zameen padosi ke saath har safal union 1 ghatata hai. Same cell do baar jodne se kuch nahi badalta.</details>

📄 `solutions/p18_islands_online.c`

### P19 🔴 Evaluate division (weighted union-find)
<details><summary>Hint</summary>weight[x] = x / parent(x) rakho. find() ke dauraan, path compress karte waqt us par weights guna karo.</details>

📄 `solutions/p19_evaluate_division.c`

---

## D. Shortest paths

<a id="p20--network-delay-time-dijkstra-plus-the-route-to-the-last-node-reached"></a>
### P20 🟢 Network delay time (Dijkstra), plus aakhri pahunche node tak ka route
📄 `solutions/p20_network_delay.c`

<a id="p21--cheapest-flights-with-at-most-k-stops"></a>
### P21 🟡 Zyada se zyada k stops wali sabse sasti flights
<details><summary>Hint</summary>k+1 rounds ke liye Bellman-Ford chalao. Har round ko pichhle round ki keematon ki <b>copy</b> se padhna chahiye.</details>

📄 `solutions/p21_cheapest_flights_k_stops.c`

<a id="p22--path-with-minimum-effort-dijkstra-on-max-binary-search-and-dsu"></a>
### P22 🟡 Minimum effort wala path (max par Dijkstra, binary search, aur DSU)
📄 `solutions/p22_min_effort_path.c`

<a id="p23--currency-arbitrage-detect-a-negative-cycle-and-print-it"></a>
### P23 🔴 Currency arbitrage (negative cycle pakdo aur print karo)
<details><summary>Hint</summary>weight = −log(rate) use karo. Har distance 0 se shuru karo (virtual source). Pakka karne ke liye ki tum cycle par ho, ikattha karne se pehle parent links par n kadam peeche chalo.</details>

📄 `solutions/p23_negative_cycle_arbitrage.c`

<a id="p24--the-city-with-the-fewest-neighbours-within-a-threshold-floyd-warshall"></a>
### P24 🟡 Threshold ke andar sabse kam padosiyon wala shehar (Floyd-Warshall)
📄 `solutions/p24_city_fewest_neighbours.c`

<a id="p25--minimum-cost-to-make-at-least-one-valid-path-in-a-grid-of-arrows-0-1-bfs"></a>
### P25 🔴 Arrows ke grid mein kam se kam ek valid path banane ki minimum keemat (0-1 BFS)
📄 `solutions/p25_grid_arrows_01bfs.c`

<a id="p26--number-of-shortest-paths-mod-10⁹7"></a>
### P26 🟡 Shortest paths ki sankhya (mod 10⁹+7)
<details><summary>Hint</summary>Dijkstra mein: strictly chhota raasta ways[v] reset karta hai; barabar chhota raasta usmein jodta hai.</details>

📄 `solutions/p26_count_shortest_paths.c`

<a id="p27--second-shortest-path-length-strictly-greater-than-the-shortest"></a>
### P27 🔴 Second-shortest path ki lambai (shortest se strictly badi)
<details><summary>Hint</summary>Har vertex par do values rakho, d1 aur d2, aur har vertex ko do baar tak expand hone do.</details>

📄 `solutions/p27_second_shortest_path.c`

---

## E. Minimum spanning trees

<a id="p28--minimum-cost-to-connect-points-manhattan-distance-prim-in-on²"></a>
### P28 🟡 Points jodne ki minimum keemat (Manhattan distance, O(n²) mein Prim)
📄 `solutions/p28_connect_points.c`

<a id="p29--connecting-cities-with-minimum-cost-1-if-impossible-plus-the-maximum-spanning-tree"></a>
### P29 🟢 Minimum keemat se shehar jodna (asambhav ho to −1), plus maximum spanning tree
📄 `solutions/p29_connecting_cities.c`

### P30 🔴 Minimax (bottleneck) path queries
<details><summary>Hint</summary>Kinhi do vertices ke beech best bottleneck path hamesha MST mein hota hai.</details>

📄 `solutions/p30_bottleneck_queries.c`

<a id="p31--optimise-water-distribution-wells-or-pipes"></a>
### P31 🔴 Paani vitaran optimise karo (kuein ya pipes)
<details><summary>Hint</summary>Ek virtual "paani ka srot" vertex jodo, har ghar tak us ghar ke kuein ki keemat wali edge ke saath. Phir MST dhoondho.</details>

📄 `solutions/p31_water_distribution.c`

---

<a id="f-graph-structure-and-special-walks"></a>
## F. Graph structure aur khaas walks

<a id="p32--critical-connections-bridges-with-an-iterative-dfs"></a>
### P32 🔴 Critical connections (bridges), iterative DFS ke saath
📄 `solutions/p32_critical_connections.c`

<a id="p33--number-of-components-after-removing-each-vertex"></a>
### P33 🔴 Har vertex hatane ke baad components ki sankhya
<details><summary>Hint</summary>Low-link use karo. u hatane se u ke component ke (low ≥ tin[u] wale children) + (1 agar u root nahi hai) tukde bante hain.</details>

📄 `solutions/p33_articulation_points.c`

<a id="p34--minimum-number-of-edges-to-make-a-graph-strongly-connected"></a>
### P34 🔴 Graph ko strongly connected banane ke liye minimum edges
<details><summary>Hint</summary>Graph ko uske SCCs mein condense karo. Jawab max(#source SCCs, #sink SCCs) hai, ya agar sirf ek SCC ho to 0.</details>

📄 `solutions/p34_make_strongly_connected.c`

<a id="p35--reconstruct-itinerary-lexicographically-smallest-euler-path"></a>
### P35 🔴 Itinerary dobara banao (lexicographically sabse chhota Euler path)
<details><summary>Hint</summary>Hierholzer ka algorithm chalao, har airport ke tickets sorted kram mein lete hue.</details>

📄 `solutions/p35_reconstruct_itinerary.c`

<a id="p36--bus-routes-the-fewest-buses-from-s-to-t"></a>
### P36 🔴 Bus routes: S se T tak sabse kam buses
<details><summary>Hint</summary><b>Buses</b> ko BFS ke vertices banao, aur padosi dhoondhne ke liye stop → buses index use karo.</details>

📄 `solutions/p36_bus_routes.c`

<a id="p37--minimum-height-trees-the-centres-of-a-tree"></a>
### P37 🟡 Minimum height trees (tree ke centres)
<details><summary>Hint</summary>Leaves ko layer dar layer chheelo jab tak 1 ya 2 nodes na bachein.</details>

📄 `solutions/p37_minimum_height_trees.c`

<a id="p38--the-shortest-path-that-visits-every-node"></a>
### P38 🔴 Har node visit karne wala shortest path
<details><summary>Hint</summary>States (node, visited bitmask) par BFS chalao, har node se ek saath shuru karke.</details>

📄 `solutions/p38_visit_all_nodes.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30 ya zyada hal karo, P04, P11, P19, P23 aur P35 samet, phir **Phase 11 — Greedy & divide and conquer** par jao.
