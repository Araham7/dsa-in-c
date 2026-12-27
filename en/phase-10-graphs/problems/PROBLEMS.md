# Phase 10 — Practice Problems (38)

**How to practise this phase:**
1. **Say what the graph is** before you write any code: what is a vertex, what is an edge, is it directed, and is it weighted?
   Half of these problems hide the graph (grid cells, words, lock combinations, buses, currencies).
2. Decide what is being asked, then pick the algorithm with the chart below (or the one in README §21).
3. Test the edge cases: one vertex, no edges, a disconnected graph, self-loops, parallel edges.
4. Every solution checks itself against a slow but obviously correct method (Floyd-Warshall, brute force over
   subsets, or BFS over every pair). The shared helpers are in `graph.h`, `heap.h`, `dsu.h` and `rnd.h`.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Traversal (BFS/DFS, grids, states) | 1 – 8 |
| B. Cycles, topological order, bipartite | 9 – 14 |
| C. Union-find | 15 – 19 |
| D. Shortest paths | 20 – 27 |
| E. Minimum spanning trees | 28 – 31 |
| F. Graph structure and special walks | 32 – 38 |

```mermaid
flowchart TD
    A["graph problem"] --> B{"fewest steps?"}
    B -- Yes --> B1["BFS / multi-source BFS<br/>/ BFS over states"]
    A --> C{"cheapest / weighted?"}
    C -- Yes --> C1["Dijkstra, 0-1 BFS,<br/>Bellman-Ford, Floyd"]
    A --> D{"order with prerequisites?"}
    D -- Yes --> D1["topological sort (Kahn)"]
    A --> E{"groups that only merge?"}
    E -- Yes --> E1["union-find"]
    A --> F{"connect everything cheaply?"}
    F -- Yes --> F1["MST (Kruskal / Prim)"]
    A --> G{"weak points / mutual reachability?"}
    G -- Yes --> G1["low-link: bridges, articulation, SCC"]
```

---

## A. Traversal

### P01 🟢 Number of islands (DFS, BFS and DSU), plus the largest island
<details><summary>Hint</summary>Use an explicit stack for the DFS. A 300×300 grid that's all land would overflow a recursive DFS.</details>

📄 `solutions/p01_number_of_islands.c`

### P02 🟢 Flood fill, and count closed islands
<details><summary>Hint</summary>For flood fill: if the new colour equals the old one, return immediately. For closed islands: first flood-fill all land touching the border, then count what's left.</details>

📄 `solutions/p02_max_area_and_flood_fill.c`

### P03 🟢 Number of provinces from an adjacency matrix, plus the count of unreachable pairs
<details><summary>Hint</summary>Unreachable pairs = Σ size × (n − size) / 2, summed over the components.</details>

📄 `solutions/p03_count_components.c`

### P04 🔴 Word ladder
<details><summary>Hint</summary>Run BFS over words. To find neighbours, change one letter at a time and look the result up in the dictionary. Don't compare against every other word.</details>

📄 `solutions/p04_word_ladder.c`

### P05 🟡 Open the lock (BFS over 10⁴ states), plus bidirectional BFS
<details><summary>Hint</summary>Encode a combination as a number from 0 to 9999. Each state has 8 neighbours.</details>

📄 `solutions/p05_open_the_lock.c`

### P06 🟡 Surrounded regions
<details><summary>Hint</summary>Think backwards: find what is <b>safe</b>. That's every O reachable from a border O.</details>

📄 `solutions/p06_surrounded_regions.c`

### P07 🟡 Pacific–Atlantic water flow
<details><summary>Hint</summary>Run BFS <b>uphill</b> from each ocean's edges, then intersect the two sets of cells.</details>

📄 `solutions/p07_pacific_atlantic.c`

### P08 🟢 Do these edges form a valid tree?
<details><summary>Hint</summary>A tree has exactly n − 1 edges <b>and</b> no cycle. Use DSU.</details>

📄 `solutions/p08_valid_tree.c`

---

## B. Cycles, topological order, bipartite

### P09 🟡 Course schedule: can you finish? (Kahn and 3-colour DFS)
📄 `solutions/p09_course_schedule.c`

### P10 🟡 Course order, plus the minimum number of semesters
<details><summary>Hint</summary>Run Kahn's algorithm level by level. The number of levels is the number of semesters.</details>

📄 `solutions/p10_course_order.c`

### P11 🔴 Alien dictionary
<details><summary>Hint</summary>Compare <b>adjacent</b> words; the first letter where they differ gives one edge. Watch out for a word followed by its own prefix ("abc" before "ab"), which is invalid.</details>

📄 `solutions/p11_alien_dictionary.c`

### P12 🟡 Possible bipartition (BFS colouring, and DSU of enemies)
📄 `solutions/p12_possible_bipartition.c`

### P13 🟡 Eventual safe states
<details><summary>Hint</summary>Reverse the graph and run Kahn's algorithm on out-degrees. Terminal nodes are safe first.</details>

📄 `solutions/p13_eventual_safe_states.c`

### P14 🔴 Parallel courses with durations (critical path), plus the number of critical courses
<details><summary>Hint</summary>finish[v] = time[v] + the max finish of its prerequisites, computed in topological order. A course is critical when its earliest finish equals its latest finish.</details>

📄 `solutions/p14_parallel_courses_time.c`

---

## C. Union-find

### P15 🟡 Redundant connection
📄 `solutions/p15_redundant_connection.c`

### P16 🟡 Lexicographically smallest equivalent string
<details><summary>Hint</summary>When uniting, always make the <b>smaller letter</b> the root.</details>

📄 `solutions/p16_smallest_equivalent_string.c`

### P17 🟡 Satisfiability of equality equations
<details><summary>Hint</summary>Apply every "==" first, then check every "!=".</details>

📄 `solutions/p17_equality_equations.c`

### P18 🔴 Number of islands II (land is added online)
<details><summary>Hint</summary>Each new cell adds 1 to the count; each successful union with a land neighbour subtracts 1. Adding the same cell twice changes nothing.</details>

📄 `solutions/p18_islands_online.c`

### P19 🔴 Evaluate division (weighted union-find)
<details><summary>Hint</summary>Store weight[x] = x / parent(x). During find(), multiply the weights along the path as you compress it.</details>

📄 `solutions/p19_evaluate_division.c`

---

## D. Shortest paths

### P20 🟢 Network delay time (Dijkstra), plus the route to the last node reached
📄 `solutions/p20_network_delay.c`

### P21 🟡 Cheapest flights with at most k stops
<details><summary>Hint</summary>Run Bellman-Ford for k+1 rounds. Each round must read from a <b>copy</b> of the previous round's prices.</details>

📄 `solutions/p21_cheapest_flights_k_stops.c`

### P22 🟡 Path with minimum effort (Dijkstra on max, binary search, and DSU)
📄 `solutions/p22_min_effort_path.c`

### P23 🔴 Currency arbitrage (detect a negative cycle and print it)
<details><summary>Hint</summary>Use weight = −log(rate). Start every distance at 0 (a virtual source). To make sure you're on the cycle, walk the parent links back n steps before collecting it.</details>

📄 `solutions/p23_negative_cycle_arbitrage.c`

### P24 🟡 The city with the fewest neighbours within a threshold (Floyd-Warshall)
📄 `solutions/p24_city_fewest_neighbours.c`

### P25 🔴 Minimum cost to make at least one valid path in a grid of arrows (0-1 BFS)
📄 `solutions/p25_grid_arrows_01bfs.c`

### P26 🟡 Number of shortest paths (mod 10⁹+7)
<details><summary>Hint</summary>In Dijkstra: a strictly shorter route resets ways[v]; an equally short route adds to it.</details>

📄 `solutions/p26_count_shortest_paths.c`

### P27 🔴 Second-shortest path length (strictly greater than the shortest)
<details><summary>Hint</summary>Keep two values per vertex, d1 and d2, and let each vertex be expanded up to twice.</details>

📄 `solutions/p27_second_shortest_path.c`

---

## E. Minimum spanning trees

### P28 🟡 Minimum cost to connect points (Manhattan distance, Prim in O(n²))
📄 `solutions/p28_connect_points.c`

### P29 🟢 Connecting cities with minimum cost (−1 if impossible), plus the maximum spanning tree
📄 `solutions/p29_connecting_cities.c`

### P30 🔴 Minimax (bottleneck) path queries
<details><summary>Hint</summary>The best bottleneck path between any two vertices always lies in the MST.</details>

📄 `solutions/p30_bottleneck_queries.c`

### P31 🔴 Optimise water distribution (wells or pipes)
<details><summary>Hint</summary>Add a virtual "water source" vertex, with an edge to each house costing that house's well price. Then find the MST.</details>

📄 `solutions/p31_water_distribution.c`

---

## F. Graph structure and special walks

### P32 🔴 Critical connections (bridges), with an iterative DFS
📄 `solutions/p32_critical_connections.c`

### P33 🔴 Number of components after removing each vertex
<details><summary>Hint</summary>Use low-link. Removing u gives (children with low ≥ tin[u]) + (1 if u isn't the root) pieces of u's component.</details>

📄 `solutions/p33_articulation_points.c`

### P34 🔴 Minimum number of edges to make a graph strongly connected
<details><summary>Hint</summary>Condense the graph into its SCCs. The answer is max(#source SCCs, #sink SCCs), or 0 if there's only one SCC.</details>

📄 `solutions/p34_make_strongly_connected.c`

### P35 🔴 Reconstruct itinerary (lexicographically smallest Euler path)
<details><summary>Hint</summary>Run Hierholzer's algorithm, taking each airport's tickets in sorted order.</details>

📄 `solutions/p35_reconstruct_itinerary.c`

### P36 🔴 Bus routes: the fewest buses from S to T
<details><summary>Hint</summary>Make the <b>buses</b> the vertices of the BFS, and use a stop → buses index to find neighbours.</details>

📄 `solutions/p36_bus_routes.c`

### P37 🟡 Minimum height trees (the centres of a tree)
<details><summary>Hint</summary>Peel off the leaves layer by layer until 1 or 2 nodes are left.</details>

📄 `solutions/p37_minimum_height_trees.c`

### P38 🔴 The shortest path that visits every node
<details><summary>Hint</summary>Run BFS over states (node, visited bitmask), starting from every node at once.</details>

📄 `solutions/p38_visit_all_nodes.c`

---

### ✅ Done?
Solve 30 or more of these, including P04, P11, P19, P23 and P35, then move on to **Phase 11 — Greedy & divide and conquer**.
