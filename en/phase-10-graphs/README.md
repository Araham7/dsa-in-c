# Phase 10 — Graphs

> **Goal of this phase:** model real problems as graphs and solve them with the standard algorithms,
> all written in plain C with arrays. That means BFS and DFS; cycles, topological order and bipartite checks;
> union-find; the shortest-path family (BFS, 0-1 BFS, Dijkstra, Bellman-Ford, Floyd-Warshall, DAG paths);
> minimum spanning trees (Kruskal, Prim); strongly connected components; bridges and articulation points;
> and Euler paths. Most "hard" interview problems are an easy graph algorithm once you
> **see the graph**.
>
> **Estimated time:** 2.5 weeks
>
> **Prerequisites:** Phase 4 (recursion), Phase 7 (queues, BFS on a grid), Phase 9 (heaps, trees).

---

## How to use this folder

```
phase-10-graphs/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions + graph.h, heap.h, dsu.h, rnd.h (shared helpers), all verified
└── Makefile             <- make / make test / make clean
```

`solutions/graph.h` is an adjacency list kept in plain arrays (`head`, `next`, `to`, `w`). It's fast,
needs no malloc per edge, and every example uses it. Read it first.

---

## Table of Contents

**Part A — Basics and traversal**
1. [What is a graph?](#1-what-is-a-graph)
2. [Storing a graph in C](#2-storing-a-graph)
3. [BFS](#3-bfs)
4. [DFS](#4-dfs)
5. [Grids and implicit graphs](#5-grids-and-implicit-graphs)
6. [Cycle detection](#6-cycle-detection)
7. [Topological sort](#7-topological-sort)
8. [Bipartite graphs](#8-bipartite-graphs)
9. [Union-find (DSU)](#9-union-find)

**Part B — Shortest paths**

10. [Which shortest-path algorithm?](#10-which-shortest-path-algorithm)
11. [Dijkstra](#11-dijkstra)
12. [Bellman-Ford and negative cycles](#12-bellman-ford)
13. [Floyd-Warshall (all pairs)](#13-floyd-warshall)
14. [0-1 BFS](#14-zero-one-bfs)
15. [Paths in a DAG and the critical path](#15-dag-paths)

**Part C — Spanning trees**

16. [Minimum spanning tree: Kruskal and Prim](#16-minimum-spanning-tree)

**Part D — Structure of a graph**

17. [Strongly connected components](#17-strongly-connected-components)
18. [Bridges and articulation points](#18-bridges-and-articulation-points)
19. [Euler paths](#19-euler-paths)
20. [State-space search: graphs you never build](#20-state-space-search)
21. [How to recognise a graph problem](#21-recognising-graph-problems)
22. [Summary and common bugs](#22-summary-and-common-bugs)
23. [Phase 10 checklist](#23-phase-10-checklist)

---

# Part A — Basics and traversal

## 1. What is a graph?

> A **graph** G = (V, E) is a set of **vertices** (nodes) and a set of **edges** connecting pairs of them.
> A tree (Phase 9) is a special graph: connected and without cycles.

> 🏠 **Real-life example:** Indian Railways. Stations are vertices and tracks are edges. A track's
> length or travel time is its **weight**. WhatsApp contacts form a graph, and so do web pages and their links,
> and the wires on a PCB.

```mermaid
flowchart LR
    A((A)) --- B((B))
    A --- C((C))
    B --- C
    B --- D((D))
    D --> E((E))
    E --> F((F))
    F --> D
```

| Term | Meaning |
|------|---------|
| **undirected** edge | A — B goes both ways (a friendship, a two-way road) |
| **directed** edge | D → E goes one way only (a one-way street, "follows", a prerequisite) |
| **weighted** | each edge has a number: distance, cost, time |
| degree | the number of edges at a vertex (directed graphs: in-degree and out-degree) |
| path | a sequence of vertices joined by edges |
| cycle | a path that returns to its start (D → E → F → D) |
| connected | every vertex can reach every other one (undirected) |
| component | a maximal connected piece |
| **DAG** | a directed acyclic graph: directed, with no cycles (task dependencies) |
| sparse / dense | E ≈ V / E ≈ V² |

**Handshake lemma:** the sum of all degrees = 2E, because every edge is counted at both ends.

---

## 2. Storing a graph

📄 Example: `examples/01_representations.c`

| Representation | Memory | "Is u–v an edge?" | Visit u's neighbours | Best for |
|----------------|--------|-------------------|----------------------|----------|
| adjacency **matrix** `adj[u][v]` | O(V²) | O(1) | O(V) | dense graphs, V ≤ a few thousand, Floyd-Warshall |
| adjacency **list** | O(V + E) | O(degree) | O(degree) | almost everything else |
| **edge list** `(u, v, w)` | O(E) | O(E) | O(E) | Kruskal, Bellman-Ford |

The adjacency list in this course is stored in arrays (often called "forward star"):

```c
int head[V];          // head[u] = index of the first edge leaving u, or -1
int to[E], next[E];   // edge e goes to to[e]; next[e] = the next edge of the same vertex
long long w[E];       // weight

add(u, v, w):  to[m] = v; w[m] = w; next[m] = head[u]; head[u] = m++;
for (int e = head[u]; e != -1; e = next[e])  { v = to[e]; ... }
```

> 💡 For an undirected graph, store every edge twice: u→v and v→u. If you add them as a pair (`g_add2`),
> edge `e` and edge `e ^ 1` are the two directions of the same road. That trick is used in cycle detection and
> bridge finding to "not go back along the edge I came on".

For 100,000 vertices and 200,000 edges, a matrix of bytes is 10 GB. The list is 7 MB.

---

## 3. BFS

📄 Example: `examples/02_bfs_shortest_path.c`

**Breadth-first search** explores in **layers**: first everything at distance 1, then 2, and so on. It uses a **queue**.

```mermaid
flowchart TD
    S["dist[all] = -1<br/>dist[s] = 0, enqueue s"] --> Q{"queue empty?"}
    Q -- Yes --> D["done"]
    Q -- No --> U["u = dequeue"]
    U --> N["for each neighbour v of u"]
    N --> C{"dist[v] == -1?"}
    C -- Yes --> M["dist[v] = dist[u] + 1<br/>parent[v] = u<br/>enqueue v"]
    C -- No --> N
    M --> N
    N -- "no more neighbours" --> Q
```

- In an **unweighted** graph, BFS gives the **shortest path** (fewest edges) from s to every vertex.
- `parent[]` lets you rebuild the path: follow it back from the target and reverse.
- Mark a vertex visited **when you enqueue it**, not when you dequeue it. Otherwise it gets enqueued many times.
- O(V + E).

> 🏠 **Real-life example:** "degrees of separation" on LinkedIn (1st, 2nd and 3rd connections are BFS layers);
> the fewest metro stops between two stations.

---

## 4. DFS

📄 Example: `examples/03_dfs_components.c`

**Depth-first search** goes as **deep** as possible and backs up only at a dead end.
It uses recursion, or an explicit stack.

```c
void dfs(int u) {
    visited[u] = 1;                     // tin[u] = timer++  (discovered)
    for (each neighbour v of u)
        if (!visited[v]) dfs(v);
                                        // tout[u] = timer++ (finished)
}
```

> 🏠 **Real-life example:** exploring a maze with one hand on the wall: keep walking into unexplored corridors, and
> walk back to the last junction at each dead end.

What DFS is used for:
- **connected components**: start a DFS from each unvisited vertex; each run labels one component
- cycle detection (§6), topological order (§7), SCCs (§17), bridges (§18): all built on DFS **finish times**
- backtracking (Phase 4) is a DFS over a tree of choices

**Discovery/finish times** follow the "parenthesis" rule. For any two vertices, their intervals
`[tin, tout]` are either nested or disjoint. v is a descendant of u exactly when u's interval contains v's.

> ⚠️ Recursive DFS on a graph shaped like a long chain (10⁵–10⁶ vertices) can overflow the call stack. Use the iterative
> version, which example 03 includes.

---

## 5. Grids and implicit graphs

📄 Example: `examples/13_grid_graphs.c`

A 2-D grid **is** a graph. Each cell is a vertex, and its neighbours are the 4 (or 8) adjacent cells.
You never build an edge list. Direction arrays do the job:

```c
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
for (int k = 0; k < 4; k++) {
    int nr = r + dr[k], nc = c + dc[k];
    if (nr < 0 || nc < 0 || nr >= R || nc >= C || blocked(nr, nc)) continue;
    ...
}
```

| Grid problem | Algorithm |
|--------------|-----------|
| count islands, paint-bucket fill | DFS/BFS flood fill from each unvisited land cell |
| shortest path in a maze | BFS |
| distance to the **nearest** exit/fire station/gate | **multi-source BFS**: put all sources in the queue at time 0 |
| walls cost 1 to break, roads are free | 0-1 BFS (§14) |
| cells have different costs | Dijkstra (§11) |

Encode a cell as `id = r * C + c` to use ordinary 1-D arrays for `dist[]` and the queue.

---

## 6. Cycle detection

📄 Example: `examples/04_cycle_detection.c`

**Undirected:** during DFS, meeting an already-visited vertex means a cycle, **unless** you reached it through the edge
you just came along. (Skip the **edge id**, not the parent vertex, so that two parallel edges count as a cycle.)
Union-find also works: an edge whose two ends are already in the same set closes a cycle.

**Directed:** use three colours.

```mermaid
flowchart LR
    W["WHITE<br/>not visited yet"] -- "dfs(u) starts" --> G["GRAY<br/>on the current path"]
    G -- "all neighbours done" --> B["BLACK<br/>finished"]
    G -. "edge to a GRAY vertex<br/>= CYCLE" .-> G
```

An edge to a **gray** vertex goes back up the current path, which is a cycle. An edge to a **black** vertex is
**not** a cycle; it's just a second route to work that's already finished. Mixing these two up is the classic bug.

> 🏠 **Real-life example:** a deadlock is a cycle in the "who is waiting for whom" graph. So is a circular `#include`,
> or two spreadsheet cells that refer to each other.

---

## 7. Topological sort

📄 Example: `examples/05_topological_sort.c`

A **topological order** of a DAG lists the vertices so that every edge u → v has u **before** v.
It exists **only** if there is no cycle.

> 🏠 **Real-life example:** getting dressed. Underwear comes before trousers, trousers before shoes, and socks before shoes.
> Course prerequisites, `make` deciding what to compile first, and spreadsheet recalculation work the same way.

**Kahn's algorithm (BFS on in-degrees)**

```mermaid
flowchart TD
    A["compute in-degree of every vertex"] --> B["queue = all vertices with in-degree 0"]
    B --> C{"queue empty?"}
    C -- No --> D["u = dequeue, output u"]
    D --> E["for each u -> v: in-degree[v]--<br/>if it becomes 0, enqueue v"]
    E --> C
    C -- Yes --> F{"output all V vertices?"}
    F -- Yes --> G["valid order"]
    F -- No --> H["there is a CYCLE"]
```

**DFS version:** output vertices in **reverse finishing order**. A vertex finishes only after everything it
points to has finished.

If you replace Kahn's queue with a **min-heap**, you get the lexicographically smallest order.

---

## 8. Bipartite graphs

📄 Example: `examples/06_bipartite.c`

A graph is **bipartite** if its vertices can be split into two sides with every edge crossing between them.
To check, colour with BFS: give the start colour 0, its neighbours 1, their neighbours 0, and so on.
If an edge ever joins two vertices of the same colour, the graph is not bipartite.

**Theorem:** a graph is bipartite exactly when it has **no odd-length cycle**.

> 🏠 **Real-life example:** splitting a class into two teams so that no two rivals share a team; matching
> students ↔ projects or jobs ↔ machines (bipartite matching).

Remember to start a new BFS from every uncoloured vertex, because the graph may have several components.

---

## 9. Union-find

📄 Example: `examples/07_union_find.c`

**Disjoint Set Union** tracks groups that only ever **merge**:
- `find(x)` returns the leader of x's group (the root of a tree of parent pointers)
- `unite(a, b)` merges two groups

```c
int find(int x) {                                   // with PATH COMPRESSION
    int r = x; while (parent[r] != r) r = parent[r];
    while (parent[x] != r) { int nx = parent[x]; parent[x] = r; x = nx; }
    return r;
}
int unite(int a, int b) {                           // with UNION BY SIZE
    a = find(a); b = find(b); if (a == b) return 0;
    if (size[a] < size[b]) swap(a, b);
    parent[b] = a; size[a] += size[b]; return 1;
}
```

With both tricks, each operation is effectively O(1) (α(n) ≤ 4 for any real n). Without them,
a chain of 10,000 unions builds a tree of depth 9,999, as example 07 shows.

> 🏠 **Real-life example:** friend circles merging at a wedding; asking "are these two PCs on the same network?" after
> cables keep being plugged in; merging duplicate customer records.

| Use DSU when… | Use BFS/DFS when… |
|---------------|-------------------|
| edges arrive **one by one** and you query connectivity in between | the graph is known up front |
| Kruskal's MST | you need paths or distances, not just "same group?" |
| equations like a == b, b != c | |

DSU **can't split** groups. If edges are deleted, process the operations backwards, or use another method.

---

# Part B — Shortest paths

## 10. Which shortest-path algorithm?

```mermaid
flowchart TD
    Q{"edge weights?"} -- "all equal (unweighted)" --> BFS["BFS<br/>O(V + E)"]
    Q -- "only 0 and 1" --> ZO["0-1 BFS with a deque<br/>O(V + E)"]
    Q -- "non-negative" --> DJ["DIJKSTRA with a heap<br/>O((V + E) log V)"]
    Q -- "some negative" --> NEG{"graph is a DAG?"}
    NEG -- Yes --> DAG["topological order + relax<br/>O(V + E)"]
    NEG -- No --> BF["BELLMAN-FORD<br/>O(V E), finds negative cycles"]
    Q -- "need ALL pairs, V <= ~400" --> FW["FLOYD-WARSHALL<br/>O(V^3)"]
```

Every algorithm is built on **relaxation**:

```c
if (dist[u] + w(u, v) < dist[v]) { dist[v] = dist[u] + w(u, v); parent[v] = u; }
```

The algorithms differ only in **the order** they relax edges.

---

## 11. Dijkstra

📄 Example: `examples/08_dijkstra.c`

Dijkstra is like BFS, except the frontier is a **min-heap ordered by distance**:

```mermaid
flowchart TD
    A["dist[all] = INF, dist[s] = 0<br/>push (0, s)"] --> B{"heap empty?"}
    B -- Yes --> Z["done"]
    B -- No --> C["pop (d, u) with smallest d"]
    C --> D{"d > dist[u]?"}
    D -- "Yes (stale entry)" --> B
    D -- No --> E["for each edge u -> v (w):<br/>if dist[u] + w < dist[v]:<br/>update dist[v], push (dist[v], v)"]
    E --> B
```

- **Why it works:** when u comes off the heap with the smallest distance, nothing can reach u more cheaply later,
  because every remaining path starts at least d away and weights are **non-negative**.
- **One negative edge breaks it.** Example 09 shows Dijkstra finalising a vertex at 2 when the true distance is 1.
- C has no decrease-key heap, so push duplicates and **skip stale entries** (`d > dist[u]`). This is "lazy deletion".
- To store (distance, vertex) in one `long long` heap key, use `dist << 20 | vertex`.
- For a **dense** graph (E ≈ V²), the O(V²) array version without a heap is faster.

> 🏠 **Real-life example:** Google Maps finding the fastest route; OSPF routing in the internet.

---

## 12. Bellman-Ford

📄 Example: `examples/09_bellman_ford.c`

A shortest path uses at most V−1 edges, so **relax every edge V−1 times**. If round V still improves anything,
a **negative cycle** is reachable from the start (you could loop round it forever, getting cheaper each time).

```c
for (round = 0; round < V; round++) {
    changed = 0;
    for every edge (u, v, w): if (dist[u] != INF && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; changed = 1; }
    if (!changed) break;                // finished early
    if (round == V - 1) -> NEGATIVE CYCLE
}
```

It costs O(V·E): slower than Dijkstra, but it allows negative edges.
**Limited hops:** "cheapest flight with at most k stops" is Bellman-Ford run for only k+1 rounds,
each round working from a **copy** of the previous dist array (problem 21).

> 🏠 **Real-life example:** currency **arbitrage**. With edge weight −log(rate), a negative cycle is a loop of
> currency exchanges that makes money.

---

## 13. Floyd-Warshall

📄 Example: `examples/10_floyd_warshall.c`

```c
for (k = 0; k < n; k++)                     // k MUST be the outer loop
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                d[i][j] = d[i][k] + d[k][j];
```

After round k, `d[i][j]` is the best path that uses only vertices 0..k in the middle. This is
dynamic programming (Phase 12). It runs in O(V³) and is fine up to about 400 vertices. It handles negative edges, and
`d[i][i] < 0` means i lies on a negative cycle. A `next[i][j]` table rebuilds the actual paths.

> 🏠 **Real-life example:** the distance chart in a road atlas, listing every city against every other.

It also computes **transitive closure** (can i reach j at all?) if you use OR and AND instead of min and +.

---

## 14. Zero-one BFS

📄 Example: `examples/14_zero_one_bfs.c`

When every weight is 0 or 1, use a **deque**. Relaxing over a 0-edge pushes to the **front**, and over a 1-edge
pushes to the **back**. The deque never holds more than two distance values, d and d+1, in order. That's exactly the
order Dijkstra would use, but each step is O(1). Total: **O(V + E)**.

> 🏠 **Real-life example:** a maze where walking is free and breaking a wall costs 1 ("the fewest walls to break").
> Or a metro map where riding is free and changing lines costs 1.

---

## 15. DAG paths

📄 Example: `examples/18_dag_paths.c`

In a DAG, process vertices in **topological order** and relax each vertex's out-edges once. That's **O(V + E)**,
it works with **negative** weights, and with `max` instead of `min` it gives the **longest** path. (In a general graph,
the longest path is NP-hard.)

> 🏠 **Real-life example: project planning (CPM/PERT).** Tasks have durations and prerequisites. The earliest
> the whole project can finish is the **longest** path through the task DAG. Tasks on that path are **critical**:
> delay any of them and the whole project slips. In example 18, design (3) → build (4) → test (2) = 9 days.

---

# Part C — Spanning trees

## 16. Minimum spanning tree

📄 Examples: `examples/11_kruskal_mst.c`, `examples/12_prim_mst.c`

A **spanning tree** connects all V vertices using V−1 edges and no cycles. A **minimum** spanning tree (MST) is
the one with the smallest total weight.

> 🏠 **Real-life example:** laying fibre cable, water pipes or roads to connect every village with the least total length.
> Or the cheapest way to wire up every sensor on a factory floor.

| | Kruskal | Prim |
|--|---------|------|
| idea | sort the edges; take each edge that joins **two different components** (DSU) | grow **one tree**; add the cheapest edge that leaves it (heap) |
| cost | O(E log E) | O(E log V) with a heap, O(V²) with an array |
| best for | sparse graphs, edge lists | dense graphs, complete graphs (points in a plane) |

```mermaid
flowchart TD
    A["sort edges by weight"] --> B["take next lightest edge (u, v)"]
    B --> C{"find(u) == find(v)?"}
    C -- "Yes: would make a cycle" --> B
    C -- No --> D["add it to the MST<br/>unite(u, v)"]
    D --> E{"V - 1 edges taken?"}
    E -- No --> B
    E -- Yes --> F["done"]
```

**Why greedy works (the cut property):** split the vertices into any two groups. The lightest edge crossing
between them is always safe to take. Kruskal and Prim both only ever take such edges.

- If the graph is disconnected, you get a **forest**: Kruskal ends with fewer than V−1 edges.
- **Clustering:** stop Kruskal k−1 edges early and you have k clusters.
- The **total** MST weight is unique, even when several different trees achieve it.

---

# Part D — Structure of a graph

## 17. Strongly connected components

📄 Example: `examples/15_scc.c`

In a directed graph, an **SCC** is a maximal group where every vertex can reach every other.
Squash each SCC to a single vertex and what remains is always a **DAG** (the *condensation*).

```mermaid
flowchart LR
    subgraph S1["SCC 1"]
        A((A)) --> B((B))
        B --> C((C))
        C --> A
    end
    subgraph S2["SCC 2"]
        D((D)) --> E((E))
        E --> D
    end
    subgraph S3["SCC 3"]
        F((F))
    end
    C --> D
    E --> F
```

- **Kosaraju:** (1) DFS and record finish order; (2) reverse every edge; (3) DFS the reversed graph in
  decreasing finish order. Each DFS tree is one SCC.
- **Tarjan:** one DFS with `low[u]`, the smallest discovery time reachable from u's subtree through vertices
  still on the stack. When `low[u] == tin[u]`, pop the stack down to u; those vertices form one SCC.

> 🏠 **Real-life example:** groups of websites that all link to each other; software modules with circular dependencies;
> which cities in a one-way road network can all reach one another.

---

## 18. Bridges and articulation points

📄 Example: `examples/16_bridges_articulation.c`

- **Bridge:** an edge whose removal disconnects the graph.
- **Articulation point (cut vertex):** a vertex whose removal disconnects the graph.

Both come from one DFS with `tin[]` and `low[]` (Tarjan's low-link):

| Condition | Meaning |
|-----------|---------|
| tree edge u–v with `low[v] > tin[u]` | **bridge**: nothing in v's subtree can climb back above v |
| non-root u with a child v where `low[v] >= tin[u]` | u is an **articulation point** |
| the DFS root with 2 or more children | the root is an articulation point |

Skip the edge you arrived on **by edge id** (`e ^ 1`), so that parallel edges are handled correctly.

> 🏠 **Real-life example:** single points of failure. "If this bridge collapses, the village is cut off."
> "If this router fails, half the office loses the internet."

---

## 19. Euler paths

📄 Example: `examples/17_euler_path.c`

An **Euler path** uses **every edge exactly once**. An Euler **circuit** also ends where it started.

| Graph | Circuit exists when | Path exists when |
|-------|---------------------|------------------|
| undirected | every degree is even | exactly 0 or 2 vertices have odd degree |
| directed | in = out everywhere | one vertex has out − in = 1 (the start), one has in − out = 1 (the end), all others balanced |

In both cases, every vertex that has edges must also be in one connected piece.

**Hierholzer's algorithm:** walk along unused edges until you get stuck. Write each vertex down as you back out
(post-order), then reverse the list at the end. Getting stuck and backing up automatically splices the small
side loops into the main route. O(E).

> 🏠 **Real-life example:** Euler's Königsberg bridges puzzle (1736), which started graph theory; drawing a figure
> without lifting your pen; a postman or snow-plough route that covers every street once.

---

## 20. State-space search

Many puzzles are BFS on a graph you **never build explicitly**:
- a **vertex** is a *state* (a lock combination, a board position, (cell, keys collected), (node, visited bitmask))
- an **edge** is a *move* between two states

| Problem | State | BFS gives |
|---------|-------|-----------|
| open a 4-wheel lock | "0000" … "9999" (10⁴ states) | fewest turns |
| word ladder | a word | fewest single-letter changes |
| shortest path visiting all nodes | (node, mask of nodes visited) | fewest steps |
| grid with keys and doors | (r, c, keys held) | fewest moves |

Keep the number of states small enough to fit in an array of "visited" flags, and encode each state as an integer.

---

## 21. Recognising graph problems

```mermaid
flowchart TD
    P["problem"] --> A{"things + pairwise relations?<br/>(cities/roads, people/friends,<br/>tasks/dependencies, cells/moves)"}
    A -- Yes --> G["it's a GRAPH"]
    G --> B{"what is asked?"}
    B -- "connected? groups?" --> B1["DFS/BFS components or DSU"]
    B -- "fewest steps" --> B2["BFS (multi-source if many starts)"]
    B -- "cheapest route" --> B3["Dijkstra / 0-1 BFS / Bellman-Ford"]
    B -- "order with prerequisites" --> B4["topological sort"]
    B -- "two groups / teams" --> B5["bipartite check"]
    B -- "connect all at min cost" --> B6["MST"]
    B -- "single point of failure" --> B7["bridges / articulation"]
    B -- "mutually reachable groups" --> B8["SCC"]
    B -- "use every edge once" --> B9["Euler path"]
```

---

## 22. Summary and common bugs

| Algorithm | Time | Notes |
|-----------|------|-------|
| BFS / DFS | O(V + E) | shortest path when unweighted (BFS) |
| topological sort | O(V + E) | Kahn's also detects cycles |
| union-find | ≈ O(1) per op | path compression + union by size |
| Dijkstra (heap) | O((V + E) log V) | non-negative weights only |
| Bellman-Ford | O(V E) | negative weights, finds negative cycles |
| Floyd-Warshall | O(V³) | all pairs |
| 0-1 BFS | O(V + E) | weights 0 or 1 |
| DAG shortest/longest | O(V + E) | topological order + relax |
| Kruskal / Prim | O(E log E) / O(E log V) | MST |
| Kosaraju / Tarjan | O(V + E) | SCCs |
| bridges / articulation | O(V + E) | low-link |
| Hierholzer | O(E) | Euler path |

| Bug | Fix |
|-----|-----|
| BFS marks visited when dequeuing | mark when enqueuing |
| undirected graph with each edge stored only once | add both directions |
| directed cycle check treats any visited vertex as a cycle | only a **gray** (on-stack) vertex means a cycle |
| skipping the parent **vertex** in an undirected DFS | skip the incoming **edge id**, so parallel edges count |
| Dijkstra with negative weights | Bellman-Ford, or DAG relaxation |
| not skipping stale heap entries in Dijkstra | `if (d > dist[u]) continue;` |
| `INF + w` overflows | check `dist[u] != INF` before adding; use a `long long` INF like 2⁶⁰ |
| Floyd-Warshall with k not outermost | k must be the outer loop |
| forgetting disconnected parts | loop over **all** vertices as start points |
| recursive DFS on a 10⁶-vertex path | iterative DFS |
| DSU without path compression or union by size | add both |

---

## 23. Phase 10 checklist

- [ ] Explain the graph vocabulary; choose between matrix, adjacency list and edge list
- [ ] Implement BFS with distances and path rebuilding, and multi-source BFS on grids
- [ ] Implement DFS recursively and iteratively; count connected components
- [ ] Detect cycles in undirected graphs (edge id) and directed graphs (three colours)
- [ ] Topological sort with Kahn's algorithm and with DFS; detect impossible orders
- [ ] Check whether a graph is bipartite
- [ ] Implement union-find with path compression and union by size
- [ ] Pick the right shortest-path algorithm; implement Dijkstra, Bellman-Ford, Floyd-Warshall, 0-1 BFS, DAG relaxation
- [ ] Implement Kruskal and Prim, and explain the cut property
- [ ] Find SCCs (Kosaraju or Tarjan), bridges and articulation points
- [ ] Find an Euler path with Hierholzer's algorithm
- [ ] Model a puzzle as BFS over states
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 11 — Greedy & divide and conquer.
