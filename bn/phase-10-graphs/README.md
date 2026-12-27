# Phase 10 — Graphs

> **এই phase-এর লক্ষ্য:** আসল সমস্যাকে graph হিসেবে model করো আর standard অ্যালগরিদম দিয়ে সমাধান করো,
> সব সাধারণ C-তে অ্যারে দিয়ে লেখা। অর্থাৎ BFS আর DFS; cycle, topological order আর bipartite যাচাই;
> union-find; shortest-path পরিবার (BFS, 0-1 BFS, Dijkstra, Bellman-Ford, Floyd-Warshall, DAG path);
> minimum spanning tree (Kruskal, Prim); strongly connected component; bridge আর articulation point;
> আর Euler path। বেশিরভাগ "hard" interview সমস্যা একটি সহজ graph অ্যালগরিদম যখন তুমি
> **graph দেখতে পাও**।
>
> **আনুমানিক সময়:** 2.5 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 4 (recursion), Phase 7 (queue, grid-এ BFS), Phase 9 (heap, tree)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-10-graphs/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান + graph.h, heap.h, dsu.h, rnd.h (ভাগ করা helper), সব যাচাই করা
└── Makefile             <- make / make test / make clean
```

`solutions/graph.h` হলো সাধারণ অ্যারেতে (`head`, `next`, `to`, `w`) রাখা adjacency list। এটি দ্রুত,
প্রতি edge-এ malloc লাগে না, আর প্রতিটি উদাহরণ এটি ব্যবহার করে। আগে পড়ো।

---

<a id="table-of-contents"></a>
## সূচিপত্র

**অংশ A — মৌলিক বিষয় আর traversal**
1. [Graph কী?](#1-what-is-a-graph)
2. [C-তে graph রাখা](#2-storing-a-graph)
3. [BFS](#3-bfs)
4. [DFS](#4-dfs)
5. [Grid আর implicit graph](#5-grids-and-implicit-graphs)
6. [Cycle detection](#6-cycle-detection)
7. [Topological sort](#7-topological-sort)
8. [Bipartite graphs](#8-bipartite-graphs)
9. [Union-find (DSU)](#9-union-find)

**অংশ B — Shortest path**

10. [কোন shortest-path অ্যালগরিদম?](#10-which-shortest-path-algorithm)
11. [Dijkstra](#11-dijkstra)
12. [Bellman-Ford আর negative cycle](#12-bellman-ford)
13. [Floyd-Warshall (সব জোড়া)](#13-floyd-warshall)
14. [0-1 BFS](#14-zero-one-bfs)
15. [DAG-এ path আর critical path](#15-dag-paths)

**অংশ C — Spanning tree**

16. [Minimum spanning tree: Kruskal আর Prim](#16-minimum-spanning-tree)

**অংশ D — Graph-এর গঠন**

17. [Strongly connected components](#17-strongly-connected-components)
18. [Bridge আর articulation point](#18-bridges-and-articulation-points)
19. [Euler paths](#19-euler-paths)
20. [State-space search: যে graph কখনো বানাও না](#20-state-space-search)
21. [Graph সমস্যা কীভাবে চিনবে](#21-recognising-graph-problems)
22. [সারসংক্ষেপ আর সাধারণ bug](#22-summary-and-common-bugs)
23. [Phase 10 চেকলিস্ট](#23-phase-10-checklist)

---

# অংশ A — মৌলিক বিষয় আর traversal

<a id="1-what-is-a-graph"></a>
## 1. Graph কী?

> **Graph** G = (V, E) হলো **vertex** (node)-এর একটি set আর তাদের জোড়া যুক্ত করা **edge**-এর একটি set।
> Tree (Phase 9) একটি বিশেষ graph: connected আর cycle-হীন।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ভারতীয় রেল। Station হলো vertex আর track হলো edge। Track-এর
> দৈর্ঘ্য বা যাত্রার সময় হলো তার **weight**। WhatsApp contact একটি graph বানায়, web page আর তাদের link-ও,
> আর PCB-র তারও।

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

| শব্দ | অর্থ |
|------|---------|
| **undirected** edge | A — B দুই দিকে যায় (বন্ধুত্ব, দুই-মুখী রাস্তা) |
| **directed** edge | D → E শুধু এক দিকে যায় (one-way রাস্তা, "follows", prerequisite) |
| **weighted** | প্রতিটি edge-এর একটি সংখ্যা: দূরত্ব, খরচ, সময় |
| degree | vertex-এ edge-এর সংখ্যা (directed graph: in-degree আর out-degree) |
| path | edge দিয়ে যুক্ত vertex-এর sequence |
| cycle | path যা শুরুতে ফিরে আসে (D → E → F → D) |
| connected | প্রতিটি vertex অন্য প্রতিটিতে পৌঁছাতে পারে (undirected) |
| component | একটি maximal connected টুকরো |
| **DAG** | directed acyclic graph: directed, cycle-হীন (task dependency) |
| sparse / dense | E ≈ V / E ≈ V² |

**Handshake lemma:** সব degree-র যোগফল = 2E, কারণ প্রতিটি edge দুই প্রান্তে গোনা হয়।

---

<a id="2-storing-a-graph"></a>
## 2. Graph রাখা

📄 উদাহরণ: `examples/01_representations.c`

| উপস্থাপনা | মেমরি | "u–v কি একটি edge?" | u-এর প্রতিবেশীতে যাও | কীসের জন্য সেরা |
|----------------|--------|-------------------|----------------------|----------|
| adjacency **matrix** `adj[u][v]` | O(V²) | O(1) | O(V) | dense graph, V ≤ কয়েক হাজার, Floyd-Warshall |
| adjacency **list** | O(V + E) | O(degree) | O(degree) | প্রায় বাকি সব |
| **edge list** `(u, v, w)` | O(E) | O(E) | O(E) | Kruskal, Bellman-Ford |

এই course-এ adjacency list অ্যারেতে রাখা হয় (প্রায়ই "forward star" বলে):

```c
int head[V];          // head[u] = u থেকে বেরোনো প্রথম edge-এর index, বা -1
int to[E], next[E];   // edge e যায় to[e]-তে; next[e] = একই vertex-এর পরের edge
long long w[E];       // weight

add(u, v, w):  to[m] = v; w[m] = w; next[m] = head[u]; head[u] = m++;
for (int e = head[u]; e != -1; e = next[e])  { v = to[e]; ... }
```

> 💡 Undirected graph-এ প্রতিটি edge দুবার রাখো: u→v আর v→u। জোড়া হিসেবে যোগ করলে (`g_add2`),
> edge `e` আর edge `e ^ 1` একই রাস্তার দুই দিক। এই কৌশল cycle detection আর
> bridge খোঁজায় "যে edge দিয়ে এসেছি সেটি দিয়ে ফিরে না যাওয়া"-র জন্য ব্যবহৃত।

100,000 vertex আর 200,000 edge-এ byte-এর matrix 10 GB। List 7 MB।

---

## 3. BFS

📄 উদাহরণ: `examples/02_bfs_shortest_path.c`

**Breadth-first search** **স্তরে** খোঁজে: আগে দূরত্ব 1-এ সব, তারপর 2, এভাবে। এটি একটি **queue** ব্যবহার করে।

```mermaid
flowchart TD
    S["dist[all] = -1<br/>dist[s] = 0, enqueue s"] --> Q{"queue empty?"}
    Q -- হ্যাঁ --> D["শেষ"]
    Q -- না --> U["u = dequeue"]
    U --> N["u-এর প্রতিটি প্রতিবেশী v-এর জন্য"]
    N --> C{"dist[v] == -1?"}
    C -- হ্যাঁ --> M["dist[v] = dist[u] + 1<br/>parent[v] = u<br/>enqueue v"]
    C -- না --> N
    M --> N
    N -- "আর প্রতিবেশী নেই" --> Q
```

- **Unweighted** graph-এ BFS s থেকে প্রতিটি vertex-এ **shortest path** (সবচেয়ে কম edge) দেয়।
- `parent[]` দিয়ে path আবার বানানো যায়: target থেকে পেছনে অনুসরণ করে উল্টাও।
- Vertex visited mark করো **enqueue-এর সময়**, dequeue-এর সময় নয়। নইলে বহুবার enqueue হয়।
- O(V + E).

> 🏠 **বাস্তব জীবনের উদাহরণ:** LinkedIn-এ "degrees of separation" (1st, 2nd আর 3rd connection হলো BFS স্তর);
> দুটি station-এর মধ্যে সবচেয়ে কম metro stop।

---

## 4. DFS

📄 উদাহরণ: `examples/03_dfs_components.c`

**Depth-first search** যতটা সম্ভব **গভীরে** যায় আর শুধু dead end-এ পিছিয়ে আসে।
এটি recursion বা explicit stack ব্যবহার করে।

```c
void dfs(int u) {
    visited[u] = 1;                     // tin[u] = timer++  (আবিষ্কৃত)
    for (each neighbour v of u)
        if (!visited[v]) dfs(v);
                                        // tout[u] = timer++ (শেষ)
}
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** দেয়ালে এক হাত রেখে maze খোঁজা: অনাবিষ্কৃত গলিতে হাঁটতে থাকো, আর
> প্রতিটি dead end-এ শেষ মোড়ে ফিরে যাও।

DFS কী কাজে লাগে:
- **connected component**: প্রতিটি unvisited vertex থেকে DFS শুরু করো; প্রতিটি run একটি component label করে
- cycle detection (§6), topological order (§7), SCC (§17), bridge (§18): সব DFS **finish time**-এর ওপর তৈরি
- backtracking (Phase 4) হলো পছন্দের tree-তে একটি DFS

**Discovery/finish time** "parenthesis" নিয়ম মানে। যেকোনো দুটি vertex-এর interval
`[tin, tout]` হয় nested নয়তো disjoint। v হলো u-এর descendant ঠিক তখন যখন u-এর interval v-এরটিকে ধারণ করে।

> ⚠️ লম্বা chain-এর মতো graph-এ (10⁵–10⁶ vertex) recursive DFS call stack overflow করতে পারে। Iterative
> সংস্করণ ব্যবহার করো, যা উদাহরণ 03-এ আছে।

---

<a id="5-grids-and-implicit-graphs"></a>
## 5. Grid আর implicit graph

📄 উদাহরণ: `examples/13_grid_graphs.c`

2-D grid **নিজেই** একটি graph। প্রতিটি ঘর একটি vertex, আর তার প্রতিবেশী 4টি (বা 8টি) পাশের ঘর।
কখনো edge list বানাও না। Direction অ্যারে কাজটা করে:

```c
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
for (int k = 0; k < 4; k++) {
    int nr = r + dr[k], nc = c + dc[k];
    if (nr < 0 || nc < 0 || nr >= R || nc >= C || blocked(nr, nc)) continue;
    ...
}
```

| Grid সমস্যা | অ্যালগরিদম |
|--------------|-----------|
| island গোনো, paint-bucket fill | প্রতিটি unvisited land ঘর থেকে DFS/BFS flood fill |
| maze-এ shortest path | BFS |
| **নিকটতম** exit/fire station/gate পর্যন্ত দূরত্ব | **multi-source BFS**: সব source সময় 0-তে queue-তে রাখো |
| দেয়াল ভাঙার খরচ 1, রাস্তা free | 0-1 BFS (§14) |
| ঘরের ভিন্ন খরচ | Dijkstra (§11) |

`dist[]` আর queue-তে সাধারণ 1-D অ্যারে ব্যবহারে ঘরকে `id = r * C + c` হিসেবে encode করো।

---

## 6. Cycle detection

📄 উদাহরণ: `examples/04_cycle_detection.c`

**Undirected:** DFS-এর সময় আগে visited vertex-এ পৌঁছানো মানে cycle, **যদি না** তুমি সেখানে সেই edge দিয়েই
পৌঁছেছ যেটি দিয়ে এইমাত্র এলে। (Parent vertex নয়, **edge id** বাদ দাও, যাতে দুটি parallel edge cycle গণ্য হয়।)
Union-find-ও কাজ করে: যে edge-এর দুই প্রান্ত আগে থেকেই একই set-এ সেটি cycle বন্ধ করে।

**Directed:** তিনটি রং ব্যবহার করো।

```mermaid
flowchart LR
    W["WHITE<br/>এখনো visit হয়নি"] -- "dfs(u) শুরু" --> G["GRAY<br/>বর্তমান path-এ"]
    G -- "সব প্রতিবেশী শেষ" --> B["BLACK<br/>শেষ"]
    G -. "GRAY vertex-এ edge<br/>= CYCLE" .-> G
```

**Gray** vertex-এ edge বর্তমান path-এ আবার ওপরে যায়, যা একটি cycle। **Black** vertex-এ edge
cycle **নয়**; এটি শুধু আগেই শেষ হওয়া কাজের দ্বিতীয় পথ। এই দুটো গুলিয়ে ফেলা চিরাচরিত bug।

> 🏠 **বাস্তব জীবনের উদাহরণ:** deadlock হলো "কে কার অপেক্ষায়" graph-এ একটি cycle। তেমনই circular `#include`,
> বা দুটি spreadsheet ঘর যা একে অপরকে নির্দেশ করে।

---

## 7. Topological sort

📄 উদাহরণ: `examples/05_topological_sort.c`

DAG-এর **topological order** vertex এমনভাবে তালিকা করে যাতে প্রতিটি edge u → v-তে u থাকে v-এর **আগে**।
এটি থাকে **শুধু** তখন যখন কোনো cycle নেই।

> 🏠 **বাস্তব জীবনের উদাহরণ:** জামা পরা। Underwear প্যান্টের আগে, প্যান্ট জুতোর আগে, আর মোজা জুতোর আগে।
> Course prerequisite, `make`-এর ঠিক করা আগে কী compile হবে, আর spreadsheet recalculation-ও এভাবে কাজ করে।

**Kahn-এর অ্যালগরিদম (in-degree-তে BFS)**

```mermaid
flowchart TD
    A["প্রতিটি vertex-এর in-degree বের করো"] --> B["queue = in-degree 0-এর সব vertex"]
    B --> C{"queue ফাঁকা?"}
    C -- না --> D["u = dequeue, u output করো"]
    D --> E["প্রতিটি u -> v-এ: in-degree[v]--<br/>0 হলে v enqueue"]
    E --> C
    C -- হ্যাঁ --> F{"সব V vertex output হয়েছে?"}
    F -- হ্যাঁ --> G["বৈধ ক্রম"]
    F -- না --> H["একটি CYCLE আছে"]
```

**DFS সংস্করণ:** vertex **উল্টো finishing order**-এ output করো। Vertex শেষ হয় তখনই যখন সে যা যা
নির্দেশ করে সব শেষ হয়েছে।

Kahn-এর queue-কে **min-heap** দিয়ে বদলালে lexicographically ক্ষুদ্রতম ক্রম পাওয়া যায়।

---

<a id="8-bipartite-graphs"></a>
## 8. Bipartite graph

📄 উদাহরণ: `examples/06_bipartite.c`

Graph **bipartite** যদি তার vertex দুই দিকে ভাগ করা যায় আর প্রতিটি edge তাদের মধ্যে পার হয়।
যাচাই করতে BFS দিয়ে রং দাও: start-কে রং 0, তার প্রতিবেশীদের 1, তাদের প্রতিবেশীদের 0, এভাবে।
কোনো edge কখনো একই রঙের দুটি vertex জুড়লে graph bipartite নয়।

**উপপাদ্য:** graph ঠিক তখন bipartite যখন তাতে **কোনো বিজোড়-দৈর্ঘ্যের cycle নেই**।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ক্লাসকে দুটি দলে এমনভাবে ভাগ করা যাতে কোনো দুই প্রতিদ্বন্দ্বী এক দলে না থাকে; matching
> students ↔ projects বা jobs ↔ machines (bipartite matching)।

প্রতিটি রং-না-দেওয়া vertex থেকে নতুন BFS শুরু করতে মনে রাখো, কারণ graph-এ একাধিক component থাকতে পারে।

---

## 9. Union-find

📄 উদাহরণ: `examples/07_union_find.c`

**Disjoint Set Union** এমন group track করে যা শুধু **merge** হয়:
- `find(x)` x-এর group-এর leader ফেরত দেয় (parent pointer-এর tree-র root)
- `unite(a, b)` দুটি group merge করে

```c
int find(int x) {                                   // PATH COMPRESSION-সহ
    int r = x; while (parent[r] != r) r = parent[r];
    while (parent[x] != r) { int nx = parent[x]; parent[x] = r; x = nx; }
    return r;
}
int unite(int a, int b) {                           // UNION BY SIZE-সহ
    a = find(a); b = find(b); if (a == b) return 0;
    if (size[a] < size[b]) swap(a, b);
    parent[b] = a; size[a] += size[b]; return 1;
}
```

দুটি কৌশলে প্রতিটি অপারেশন কার্যত O(1) (যেকোনো বাস্তব n-এ α(n) ≤ 4)। এগুলো ছাড়া
10,000টি union-এর chain depth 9,999-এর tree বানায়, যেমন উদাহরণ 07 দেখায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** বিয়েতে বন্ধুদের দল মিশে যাওয়া; cable লাগাতে থাকার পর জিজ্ঞেস করা "এই দুটি PC কি
> একই network-এ?"; duplicate customer record merge করা।

| DSU ব্যবহার করো যখন… | BFS/DFS ব্যবহার করো যখন… |
|---------------|-------------------|
| edge **একে একে** আসে আর তুমি মাঝে connectivity জিজ্ঞেস করো | graph আগে থেকেই জানা |
| Kruskal-এর MST | তোমার path বা দূরত্ব লাগবে, শুধু "একই group?" নয় |
| a == b, b != c-এর মতো সমীকরণ | |

DSU group **ভাগ করতে পারে না**। Edge delete হলে অপারেশন উল্টো ক্রমে process করো, বা অন্য পদ্ধতি নাও।

---

# অংশ B — Shortest path

<a id="10-which-shortest-path-algorithm"></a>
## 10. কোন shortest-path অ্যালগরিদম?

```mermaid
flowchart TD
    Q{"edge weight?"} -- "সব সমান (unweighted)" --> BFS["BFS<br/>O(V + E)"]
    Q -- "শুধু 0 আর 1" --> ZO["deque-সহ 0-1 BFS<br/>O(V + E)"]
    Q -- "অ-ঋণাত্মক" --> DJ["heap-সহ DIJKSTRA<br/>O((V + E) log V)"]
    Q -- "কিছু ঋণাত্মক" --> NEG{"graph কি DAG?"}
    NEG -- হ্যাঁ --> DAG["topological order + relax<br/>O(V + E)"]
    NEG -- না --> BF["BELLMAN-FORD<br/>O(V E), ঋণাত্মক cycle খোঁজে"]
    Q -- "সব জোড়া লাগবে, V <= ~400" --> FW["FLOYD-WARSHALL<br/>O(V^3)"]
```

প্রতিটি অ্যালগরিদম **relaxation**-এর ওপর তৈরি:

```c
if (dist[u] + w(u, v) < dist[v]) { dist[v] = dist[u] + w(u, v); parent[v] = u; }
```

অ্যালগরিদমগুলোর পার্থক্য শুধু edge relax করার **ক্রমে**।

---

## 11. Dijkstra

📄 উদাহরণ: `examples/08_dijkstra.c`

Dijkstra BFS-এর মতো, শুধু frontier হলো **দূরত্ব অনুযায়ী ordered min-heap**:

```mermaid
flowchart TD
    A["dist[all] = INF, dist[s] = 0<br/>push (0, s)"] --> B{"heap ফাঁকা?"}
    B -- হ্যাঁ --> Z["শেষ"]
    B -- না --> C["ক্ষুদ্রতম d-এর (d, u) pop করো"]
    C --> D{"d > dist[u]?"}
    D -- "হ্যাঁ (পুরোনো entry)" --> B
    D -- না --> E["প্রতিটি edge u -> v (w)-এ:<br/>যদি dist[u] + w < dist[v]:<br/>dist[v] update, push (dist[v], v)"]
    E --> B
```

- **কেন কাজ করে:** u ক্ষুদ্রতম দূরত্ব নিয়ে heap থেকে বেরোলে পরে কেউ u-তে সস্তায় পৌঁছাতে পারে না,
  কারণ বাকি প্রতিটি path অন্তত d দূরে শুরু হয় আর weight **অ-ঋণাত্মক**।
- **একটি ঋণাত্মক edge এটিকে ভাঙে।** উদাহরণ 09 দেখায় Dijkstra vertex-কে 2-এ চূড়ান্ত করে যখন আসল দূরত্ব 1।
- C-তে decrease-key heap নেই, তাই duplicate push করো আর **পুরোনো entry বাদ দাও** (`d > dist[u]`)। এটি "lazy deletion"।
- (distance, vertex) একটি `long long` heap key-তে রাখতে `dist << 20 | vertex` ব্যবহার করো।
- **Dense** graph-এ (E ≈ V²) heap ছাড়া O(V²) অ্যারে সংস্করণ দ্রুত।

> 🏠 **বাস্তব জীবনের উদাহরণ:** Google Maps-এর দ্রুততম পথ খোঁজা; internet-এ OSPF routing।

---

## 12. Bellman-Ford

📄 উদাহরণ: `examples/09_bellman_ford.c`

Shortest path সর্বোচ্চ V−1টি edge ব্যবহার করে, তাই **প্রতিটি edge V−1 বার relax করো**। Round V এখনো কিছু উন্নত করলে
start থেকে একটি **ঋণাত্মক cycle**-এ পৌঁছানো যায় (তুমি এটি অনন্তকাল ঘুরতে পারো, প্রতিবার সস্তা হয়ে)।

```c
for (round = 0; round < V; round++) {
    changed = 0;
    for every edge (u, v, w): if (dist[u] != INF && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; changed = 1; }
    if (!changed) break;                // আগেই শেষ
    if (round == V - 1) -> NEGATIVE CYCLE
}
```

এর খরচ O(V·E): Dijkstra-র চেয়ে ধীর, কিন্তু ঋণাত্মক edge চলে।
**সীমিত hop:** "সর্বোচ্চ k stop-এর সবচেয়ে সস্তা flight" হলো মাত্র k+1 round চালানো Bellman-Ford,
প্রতিটি round আগের dist অ্যারের **copy** থেকে কাজ করে (সমস্যা 21)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** currency **arbitrage**। Edge weight −log(rate) হলে ঋণাত্মক cycle হলো currency
> বিনিময়ের একটি loop যা লাভ দেয়।

---

## 13. Floyd-Warshall

📄 উদাহরণ: `examples/10_floyd_warshall.c`

```c
for (k = 0; k < n; k++)                     // k অবশ্যই outer loop হবে
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                d[i][j] = d[i][k] + d[k][j];
```

Round k-এর পর `d[i][j]` হলো সেই best path যা মাঝে শুধু vertex 0..k ব্যবহার করে। এটি
dynamic programming (Phase 12)। এটি O(V³)-এ চলে আর প্রায় 400 vertex পর্যন্ত ঠিক। এটি ঋণাত্মক edge সামলায়, আর
`d[i][i] < 0` মানে i ঋণাত্মক cycle-এ আছে। `next[i][j]` table আসল path আবার বানায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** road atlas-এর দূরত্ব তালিকা, যেখানে প্রতিটি শহর অন্য প্রতিটির বিপরীতে।

min আর +-এর বদলে OR আর AND ব্যবহার করলে এটি **transitive closure**-ও বের করে (i কি j-তে পৌঁছাতে পারে?)।

---

## 14. Zero-one BFS

📄 উদাহরণ: `examples/14_zero_one_bfs.c`

প্রতিটি weight 0 বা 1 হলে **deque** ব্যবহার করো। 0-edge-এ relax **front**-এ push করে, আর 1-edge-এ
**back**-এ। Deque-এ কখনো দুটির বেশি দূরত্ব মান থাকে না, d আর d+1, ক্রমে। এটি ঠিক সেই
ক্রম যা Dijkstra ব্যবহার করত, কিন্তু প্রতিটি ধাপ O(1)। মোট: **O(V + E)**।

> 🏠 **বাস্তব জীবনের উদাহরণ:** maze যেখানে হাঁটা free আর দেয়াল ভাঙার খরচ 1 ("সবচেয়ে কম দেয়াল ভাঙা")।
> বা metro map যেখানে চড়া free আর line বদলানোর খরচ 1।

---

<a id="15-dag-paths"></a>
## 15. DAG path

📄 উদাহরণ: `examples/18_dag_paths.c`

DAG-এ vertex **topological order**-এ process করো আর প্রতিটি vertex-এর out-edge একবার relax করো। এটি **O(V + E)**,
**ঋণাত্মক** weight-এ চলে, আর `min`-এর বদলে `max` দিলে **দীর্ঘতম** path দেয়। (সাধারণ graph-এ
দীর্ঘতম path NP-hard।)

> 🏠 **বাস্তব জীবনের উদাহরণ: project planning (CPM/PERT)।** Task-এর সময়কাল আর prerequisite আছে। পুরো
> project সবচেয়ে আগে কখন শেষ হতে পারে তা task DAG-এর **দীর্ঘতম** path। সেই path-এর task **critical**:
> এর যেকোনোটিতে দেরি হলে পুরো project পিছিয়ে যায়। উদাহরণ 18-এ design (3) → build (4) → test (2) = 9 দিন।

---

# অংশ C — Spanning tree

## 16. Minimum spanning tree

📄 উদাহরণ: `examples/11_kruskal_mst.c`, `examples/12_prim_mst.c`

**Spanning tree** সব V-টি vertex V−1টি edge-এ cycle ছাড়া জোড়ে। **Minimum** spanning tree (MST)
হলো ন্যূনতম মোট weight-এর।

> 🏠 **বাস্তব জীবনের উদাহরণ:** সবচেয়ে কম মোট দৈর্ঘ্যে প্রতিটি গ্রাম জুড়তে fibre cable, জলের পাইপ বা রাস্তা বসানো।
> বা factory floor-এ প্রতিটি sensor তার দিয়ে জোড়ার সবচেয়ে সস্তা উপায়।

| | Kruskal | Prim |
|--|---------|------|
| ভাবনা | edge sort করো; প্রতিটি edge নাও যা **দুটি আলাদা component** জোড়ে (DSU) | **একটি tree** বাড়াও; তা থেকে বেরোনো সবচেয়ে সস্তা edge যোগ করো (heap) |
| খরচ | O(E log E) | heap-সহ O(E log V), অ্যারে-সহ O(V²) |
| কীসের জন্য সেরা | sparse graph, edge list | dense graph, complete graph (সমতলে বিন্দু) |

```mermaid
flowchart TD
    A["edge weight অনুযায়ী sort করো"] --> B["পরের সবচেয়ে হালকা edge (u, v) নাও"]
    B --> C{"find(u) == find(v)?"}
    C -- "হ্যাঁ: cycle হবে" --> B
    C -- না --> D["MST-তে যোগ করো<br/>unite(u, v)"]
    D --> E{"V - 1টি edge নেওয়া হয়েছে?"}
    E -- না --> B
    E -- হ্যাঁ --> F["শেষ"]
```

**Greedy কেন কাজ করে (cut property):** vertex যেকোনো দুটি group-এ ভাগ করো। তাদের মধ্যে পার হওয়া
সবচেয়ে হালকা edge নেওয়া সবসময় নিরাপদ। Kruskal আর Prim দুটোই শুধু এমন edge নেয়।

- Graph disconnected হলে **forest** পাও: Kruskal V−1-এর কম edge নিয়ে শেষ হয়।
- **Clustering:** Kruskal k−1টি edge আগে থামালে k-টি cluster পাও।
- **মোট** MST weight অনন্য, যদিও একাধিক আলাদা tree তা অর্জন করতে পারে।

---

# অংশ D — Graph-এর গঠন

<a id="17-strongly-connected-components"></a>
## 17. Strongly connected component

📄 উদাহরণ: `examples/15_scc.c`

Directed graph-এ **SCC** হলো একটি maximal group যেখানে প্রতিটি vertex অন্য প্রতিটিতে পৌঁছাতে পারে।
প্রতিটি SCC-কে একটি vertex-এ সংকুচিত করলে যা থাকে তা সবসময় একটি **DAG** (*condensation*)।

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

- **Kosaraju:** (1) DFS করে finish order record করো; (2) প্রতিটি edge উল্টাও; (3) উল্টো graph-এ
  অবরোহী finish order-এ DFS। প্রতিটি DFS tree একটি SCC।
- **Tarjan:** `low[u]`-সহ একটি DFS, u-এর subtree থেকে এখনো stack-এ থাকা vertex দিয়ে
  পৌঁছানো যায় এমন ক্ষুদ্রতম discovery time। `low[u] == tin[u]` হলে stack u পর্যন্ত pop করো; সেই vertex একটি SCC।

> 🏠 **বাস্তব জীবনের উদাহরণ:** website-এর group যারা সবাই একে অপরকে link করে; circular dependency-র software module;
> one-way road network-এ কোন শহরগুলো সবাই একে অপরে পৌঁছাতে পারে।

---

<a id="18-bridges-and-articulation-points"></a>
## 18. Bridge আর articulation point

📄 উদাহরণ: `examples/16_bridges_articulation.c`

- **Bridge:** এমন edge যা সরালে graph বিচ্ছিন্ন হয়।
- **Articulation point (cut vertex):** এমন vertex যা সরালে graph বিচ্ছিন্ন হয়।

দুটোই আসে `tin[]` আর `low[]`-সহ একটি DFS থেকে (Tarjan-এর low-link):

| শর্ত | অর্থ |
|-----------|---------|
| `low[v] > tin[u]`-সহ tree edge u–v | **bridge**: v-এর subtree-র কিছুই v-এর ওপরে উঠতে পারে না |
| non-root u যার child v-তে `low[v] >= tin[u]` | u একটি **articulation point** |
| 2 বা বেশি child-এর DFS root | root একটি articulation point |

যে edge দিয়ে এসেছ সেটি **edge id দিয়ে** বাদ দাও (`e ^ 1`), যাতে parallel edge সঠিকভাবে সামলানো হয়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ব্যর্থতার একক বিন্দু। "এই সেতু ভাঙলে গ্রাম বিচ্ছিন্ন হবে।"
> "এই router বিকল হলে অর্ধেক অফিস internet হারাবে।"

---

<a id="19-euler-paths"></a>
## 19. Euler path

📄 উদাহরণ: `examples/17_euler_path.c`

**Euler path** **প্রতিটি edge ঠিক একবার** ব্যবহার করে। Euler **circuit** যেখানে শুরু সেখানেই শেষ হয়।

| Graph | Circuit থাকে যখন | Path থাকে যখন |
|-------|---------------------|------------------|
| undirected | প্রতিটি degree জোড় | ঠিক 0 বা 2টি vertex-এর degree বিজোড় |
| directed | সব জায়গায় in = out | একটি vertex-এর out − in = 1 (start), একটির in − out = 1 (end), বাকি সব balanced |

দুই ক্ষেত্রেই edge থাকা প্রতিটি vertex-কে একটি connected টুকরোয় থাকতে হবে।

**Hierholzer-এর অ্যালগরিদম:** অব্যবহৃত edge ধরে চলো যতক্ষণ না আটকে যাও। পিছিয়ে আসার সময় প্রতিটি vertex লেখো
(post-order), তারপর শেষে list উল্টাও। আটকে যাওয়া আর পিছিয়ে আসা নিজে থেকেই ছোট
side loop মূল পথে জুড়ে দেয়। O(E)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** Euler-এর Königsberg সেতু ধাঁধা (1736), যা graph theory শুরু করে; কলম না তুলে
> ছবি আঁকা; postman বা snow-plough-এর পথ যা প্রতিটি রাস্তা একবার ঢাকে।

---

## 20. State-space search

অনেক ধাঁধা এমন graph-এ BFS যা তুমি **কখনো স্পষ্টভাবে বানাও না**:
- **vertex** হলো একটি *state* (lock combination, board অবস্থান, (ঘর, জমানো চাবি), (node, visited bitmask))
- **edge** হলো দুটি state-এর মধ্যে একটি *move*

| সমস্যা | State | BFS যা দেয় |
|---------|-------|-----------|
| 4-wheel lock খোলা | "0000" … "9999" (10⁴টি state) | সবচেয়ে কম ঘোরানো |
| word ladder | একটি শব্দ | সবচেয়ে কম একক-অক্ষর পরিবর্তন |
| সব node visit করা shortest path | (node, visited node-এর mask) | সবচেয়ে কম ধাপ |
| চাবি আর দরজার grid | (r, c, রাখা চাবি) | সবচেয়ে কম move |

State-এর সংখ্যা এত ছোট রাখো যাতে "visited" flag-এর অ্যারেতে আঁটে, আর প্রতিটি state integer হিসেবে encode করো।

---

<a id="21-recognising-graph-problems"></a>
## 21. Graph সমস্যা চেনা

```mermaid
flowchart TD
    P["সমস্যা"] --> A{"জিনিস + জোড়ায় জোড়ায় সম্পর্ক?<br/>(শহর/রাস্তা, মানুষ/বন্ধু,<br/>task/dependency, ঘর/move)"}
    A -- হ্যাঁ --> G["এটি একটি GRAPH"]
    G --> B{"কী জিজ্ঞেস করা হয়েছে?"}
    B -- "connected? group?" --> B1["DFS/BFS component বা DSU"]
    B -- "সবচেয়ে কম ধাপ" --> B2["BFS (একাধিক start হলে multi-source)"]
    B -- "সবচেয়ে সস্তা পথ" --> B3["Dijkstra / 0-1 BFS / Bellman-Ford"]
    B -- "prerequisite-সহ ক্রম" --> B4["topological sort"]
    B -- "দুটি group / দল" --> B5["bipartite check"]
    B -- "সবাইকে ন্যূনতম খরচে জোড়ো" --> B6["MST"]
    B -- "ব্যর্থতার একক বিন্দু" --> B7["bridges / articulation"]
    B -- "পরস্পর পৌঁছানো group" --> B8["SCC"]
    B -- "প্রতিটি edge একবার ব্যবহার করো" --> B9["Euler path"]
```

---

<a id="22-summary-and-common-bugs"></a>
## 22. সারসংক্ষেপ আর সাধারণ bug

| অ্যালগরিদম | সময় | মন্তব্য |
|-----------|------|-------|
| BFS / DFS | O(V + E) | unweighted হলে shortest path (BFS) |
| topological sort | O(V + E) | Kahn-এরটা cycle-ও ধরে |
| union-find | ≈ প্রতি op O(1) | path compression + union by size |
| Dijkstra (heap) | O((V + E) log V) | শুধু অ-ঋণাত্মক weight |
| Bellman-Ford | O(V E) | ঋণাত্মক weight, ঋণাত্মক cycle খোঁজে |
| Floyd-Warshall | O(V³) | সব জোড়া |
| 0-1 BFS | O(V + E) | weight 0 বা 1 |
| DAG shortest/longest | O(V + E) | topological order + relax |
| Kruskal / Prim | O(E log E) / O(E log V) | MST |
| Kosaraju / Tarjan | O(V + E) | SCCs |
| bridges / articulation | O(V + E) | low-link |
| Hierholzer | O(E) | Euler path |

| Bug | সমাধান |
|-----|-----|
| BFS dequeue-এর সময় visited mark করে | enqueue-এর সময় mark করো |
| undirected graph-এ প্রতিটি edge মাত্র একবার রাখা | দুই দিকই যোগ করো |
| directed cycle check যেকোনো visited vertex-কে cycle ধরে | শুধু **gray** (on-stack) vertex মানে cycle |
| undirected DFS-এ parent **vertex** বাদ দেওয়া | আসা **edge id** বাদ দাও, যাতে parallel edge গণ্য হয় |
| ঋণাত্মক weight-এ Dijkstra | Bellman-Ford, বা DAG relaxation |
| Dijkstra-তে পুরোনো heap entry বাদ না দেওয়া | `if (d > dist[u]) continue;` |
| `INF + w` overflow করে | যোগের আগে `dist[u] != INF` যাচাই করো; 2⁶⁰-এর মতো `long long` INF ব্যবহার করো |
| Floyd-Warshall-এ k সবচেয়ে বাইরে নয় | k অবশ্যই outer loop |
| বিচ্ছিন্ন অংশ ভুলে যাওয়া | **সব** vertex-কে start হিসেবে loop করো |
| 10⁶-vertex path-এ recursive DFS | iterative DFS |
| path compression বা union by size ছাড়া DSU | দুটোই যোগ করো |

---

<a id="23-phase-10-checklist"></a>
## 23. Phase 10 চেকলিস্ট

- [ ] Graph শব্দভান্ডার ব্যাখ্যা করো; matrix, adjacency list আর edge list-এর মধ্যে বেছে নাও
- [ ] দূরত্ব আর path rebuilding-সহ BFS, আর grid-এ multi-source BFS implement করো
- [ ] DFS recursively আর iteratively implement করো; connected component গোনো
- [ ] Undirected graph (edge id) আর directed graph (তিন রং)-এ cycle ধরো
- [ ] Kahn-এর অ্যালগরিদম আর DFS দিয়ে topological sort; অসম্ভব ক্রম ধরো
- [ ] যাচাই করো graph bipartite কি না
- [ ] Path compression আর union by size-সহ union-find implement করো
- [ ] সঠিক shortest-path অ্যালগরিদম বেছে নাও; Dijkstra, Bellman-Ford, Floyd-Warshall, 0-1 BFS, DAG relaxation implement করো
- [ ] Kruskal আর Prim implement করো, আর cut property ব্যাখ্যা করো
- [ ] SCC (Kosaraju বা Tarjan), bridge আর articulation point খোঁজো
- [ ] Hierholzer-এর অ্যালগরিদম দিয়ে Euler path খোঁজো
- [ ] ধাঁধাকে state-এর ওপর BFS হিসেবে model করো
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 11 — Greedy & divide and conquer।
