# Phase 10 — Graphs

> **Is phase ka lakshya:** asli problems ko graphs ki tarah model karo aur unhe standard algorithms se hal karo,
> sab saade C mein arrays ke saath likhe. Matlab BFS aur DFS; cycles, topological order aur bipartite checks;
> union-find; shortest-path parivaar (BFS, 0-1 BFS, Dijkstra, Bellman-Ford, Floyd-Warshall, DAG paths);
> minimum spanning trees (Kruskal, Prim); strongly connected components; bridges aur articulation points;
> aur Euler paths. Zyadatar "hard" interview problems ek aasaan graph algorithm hain jab tum
> **graph dekh lete ho**.
>
> **Andaazan samay:** 2.5 hafte
>
> **Zaroori pehle:** Phase 4 (recursion), Phase 7 (queues, grid par BFS), Phase 9 (heaps, trees).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-10-graphs/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions + graph.h, heap.h, dsu.h, rnd.h (shared helpers), sab jaanche gaye
└── Makefile             <- make / make test / make clean
```

`solutions/graph.h` saade arrays (`head`, `next`, `to`, `w`) mein rakhi adjacency list hai. Yeh tez hai,
har edge par malloc nahi chahiye, aur har example ise use karta hai. Ise pehle padho.

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Basics aur traversal**
1. [Graph kya hai?](#1-what-is-a-graph)
2. [C mein graph rakhna](#2-storing-a-graph)
3. [BFS](#3-bfs)
4. [DFS](#4-dfs)
5. [Grids aur implicit graphs](#5-grids-and-implicit-graphs)
6. [Cycle detection](#6-cycle-detection)
7. [Topological sort](#7-topological-sort)
8. [Bipartite graphs](#8-bipartite-graphs)
9. [Union-find (DSU)](#9-union-find)

**Part B — Shortest paths**

10. [Kaunsa shortest-path algorithm?](#10-which-shortest-path-algorithm)
11. [Dijkstra](#11-dijkstra)
12. [Bellman-Ford aur negative cycles](#12-bellman-ford)
13. [Floyd-Warshall (saare pairs)](#13-floyd-warshall)
14. [0-1 BFS](#14-zero-one-bfs)
15. [DAG mein paths aur critical path](#15-dag-paths)

**Part C — Spanning trees**

16. [Minimum spanning tree: Kruskal aur Prim](#16-minimum-spanning-tree)

**Part D — Graph ki banaavat**

17. [Strongly connected components](#17-strongly-connected-components)
18. [Bridges aur articulation points](#18-bridges-and-articulation-points)
19. [Euler paths](#19-euler-paths)
20. [State-space search: graphs jo tum kabhi nahi banaate](#20-state-space-search)
21. [Graph problem kaise pehchaanein](#21-recognising-graph-problems)
22. [Saaraansh aur aam bugs](#22-summary-and-common-bugs)
23. [Phase 10 checklist](#23-phase-10-checklist)

---

# Part A — Basics aur traversal

<a id="1-what-is-a-graph"></a>
## 1. Graph kya hai?

> **Graph** G = (V, E) **vertices** (nodes) ka ek set aur unki jodiyon ko jodne wale **edges** ka ek set hai.
> Tree (Phase 9) ek khaas graph hai: connected aur bina cycles ke.

> 🏠 **Asli zindagi ka udaharan:** Indian Railways. Stations vertices hain aur tracks edges. Track ki
> lambai ya safar ka samay uska **weight** hai. WhatsApp contacts ek graph banate hain, aur web pages aur unke links bhi,
> aur PCB ke wires bhi.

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

| Shabd | Matlab |
|------|---------|
| **undirected** edge | A — B dono taraf jaata hai (dosti, do-tarfa sadak) |
| **directed** edge | D → E sirf ek taraf jaata hai (one-way street, "follows", prerequisite) |
| **weighted** | har edge ka ek number: doori, keemat, samay |
| degree | vertex par edges ki sankhya (directed graphs: in-degree aur out-degree) |
| path | edges se jude vertices ka sequence |
| cycle | path jo apni shuruaat par laut aaye (D → E → F → D) |
| connected | har vertex har doosre tak pahunch sakta hai (undirected) |
| component | ek maximal connected tukda |
| **DAG** | directed acyclic graph: directed, bina cycles ke (task dependencies) |
| sparse / dense | E ≈ V / E ≈ V² |

**Handshake lemma:** saari degrees ka jod = 2E, kyunki har edge dono siron par gini jaati hai.

---

<a id="2-storing-a-graph"></a>
## 2. Graph rakhna

📄 Udaharan: `examples/01_representations.c`

| Representation | Memory | "Kya u–v ek edge hai?" | u ke padosiyon par jao | Kiske liye best |
|----------------|--------|-------------------|----------------------|----------|
| adjacency **matrix** `adj[u][v]` | O(V²) | O(1) | O(V) | dense graphs, V ≤ kuch hazaar, Floyd-Warshall |
| adjacency **list** | O(V + E) | O(degree) | O(degree) | lagbhag baaki sab |
| **edge list** `(u, v, w)` | O(E) | O(E) | O(E) | Kruskal, Bellman-Ford |

Is course mein adjacency list arrays mein rakhi jaati hai (aksar "forward star" kehte hain):

```c
int head[V];          // head[u] = u se nikalne wali pehli edge ka index, ya -1
int to[E], next[E];   // edge e to[e] tak jaati hai; next[e] = usi vertex ki agli edge
long long w[E];       // weight

add(u, v, w):  to[m] = v; w[m] = w; next[m] = head[u]; head[u] = m++;
for (int e = head[u]; e != -1; e = next[e])  { v = to[e]; ... }
```

> 💡 Undirected graph ke liye, har edge do baar rakho: u→v aur v→u. Agar tum unhe jodi ki tarah jodte ho (`g_add2`),
> to edge `e` aur edge `e ^ 1` ek hi sadak ki do dishaayein hain. Yeh trick cycle detection aur
> bridge finding mein "jis edge se aaye usi se wapas na jaane" ke liye use hoti hai.

100,000 vertices aur 200,000 edges ke liye, bytes ka matrix 10 GB hai. List 7 MB hai.

---

## 3. BFS

📄 Udaharan: `examples/02_bfs_shortest_path.c`

**Breadth-first search** **layers** mein khojta hai: pehle doori 1 par sab, phir 2, aur aage. Yeh ek **queue** use karta hai.

```mermaid
flowchart TD
    S["dist[all] = -1<br/>dist[s] = 0, enqueue s"] --> Q{"queue empty?"}
    Q -- Haan --> D["ho gaya"]
    Q -- Nahi --> U["u = dequeue"]
    U --> N["u ke har padosi v ke liye"]
    N --> C{"dist[v] == -1?"}
    C -- Haan --> M["dist[v] = dist[u] + 1<br/>parent[v] = u<br/>enqueue v"]
    C -- Nahi --> N
    M --> N
    N -- "aur padosi nahi" --> Q
```

- **Unweighted** graph mein, BFS s se har vertex tak **shortest path** (sabse kam edges) deta hai.
- `parent[]` se tum path dobara bana sakte ho: target se wapas follow karo aur ulto.
- Vertex ko visited **enqueue karte waqt** mark karo, dequeue karte waqt nahi. Warna woh kai baar enqueue hota hai.
- O(V + E).

> 🏠 **Asli zindagi ka udaharan:** LinkedIn par "degrees of separation" (1st, 2nd aur 3rd connections BFS layers hain);
> do stations ke beech sabse kam metro stops.

---

## 4. DFS

📄 Udaharan: `examples/03_dfs_components.c`

**Depth-first search** jitna ho sake **gehra** jaata hai aur sirf dead end par peeche aata hai.
Yeh recursion, ya explicit stack use karta hai.

```c
void dfs(int u) {
    visited[u] = 1;                     // tin[u] = timer++  (khoja gaya)
    for (each neighbour v of u)
        if (!visited[v]) dfs(v);
                                        // tout[u] = timer++ (khatam)
}
```

> 🏠 **Asli zindagi ka udaharan:** deewar par ek haath rakhkar maze khojna: bina khoje galiyaaron mein chalte raho, aur
> har dead end par pichhle junction tak wapas chalo.

DFS kis kaam aata hai:
- **connected components**: har unvisited vertex se DFS shuru karo; har run ek component label karta hai
- cycle detection (§6), topological order (§7), SCCs (§17), bridges (§18): sab DFS **finish times** par bane
- backtracking (Phase 4) choices ke tree par ek DFS hai

**Discovery/finish times** "parenthesis" niyam follow karte hain. Kinhi do vertices ke liye, unke intervals
`[tin, tout]` ya to nested hain ya disjoint. v, u ka descendant theek tab hai jab u ka interval v ka interval rakhta hai.

> ⚠️ Lambi chain jaise graph (10⁵–10⁶ vertices) par recursive DFS call stack overflow kar sakta hai. Iterative
> version use karo, jo example 03 mein shaamil hai.

---

<a id="5-grids-and-implicit-graphs"></a>
## 5. Grids aur implicit graphs

📄 Udaharan: `examples/13_grid_graphs.c`

2-D grid ek graph **hi hai**. Har cell ek vertex hai, aur uske padosi 4 (ya 8) paas ke cells hain.
Tum kabhi edge list nahi banaate. Direction arrays kaam karte hain:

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
| islands gino, paint-bucket fill | har unvisited land cell se DFS/BFS flood fill |
| maze mein shortest path | BFS |
| **sabse paas** ke exit/fire station/gate tak doori | **multi-source BFS**: saare sources time 0 par queue mein daalo |
| deewar todna 1 ki keemat, sadkein free | 0-1 BFS (§14) |
| cells ki alag keemat | Dijkstra (§11) |

`dist[]` aur queue ke liye saadharan 1-D arrays use karne ke liye cell ko `id = r * C + c` ki tarah encode karo.

---

## 6. Cycle detection

📄 Udaharan: `examples/04_cycle_detection.c`

**Undirected:** DFS ke dauraan, pehle se visited vertex se milna cycle ka matlab hai, **jab tak** tum us tak usi edge se
nahi pahunche jisse abhi aaye. (Parent vertex nahi, **edge id** chhodo, taaki do parallel edges cycle gine jaayein.)
Union-find bhi kaam karta hai: aisi edge jiske dono sire pehle se same set mein hain cycle band karti hai.

**Directed:** teen rang use karo.

```mermaid
flowchart LR
    W["WHITE<br/>abhi visit nahi hua"] -- "dfs(u) shuru" --> G["GRAY<br/>current path par"]
    G -- "saare padosi ho gaye" --> B["BLACK<br/>khatam"]
    G -. "GRAY vertex tak edge<br/>= CYCLE" .-> G
```

**Gray** vertex tak edge current path par wapas upar jaati hai, jo ek cycle hai. **Black** vertex tak edge
cycle **nahi** hai; yeh bas pehle se khatam kaam ka doosra raasta hai. In dono ko milana classic bug hai.

> 🏠 **Asli zindagi ka udaharan:** deadlock "kaun kiska intezaar kar raha hai" graph mein ek cycle hai. Waise hi circular `#include`,
> ya do spreadsheet cells jo ek doosre ko refer karte hain.

---

## 7. Topological sort

📄 Udaharan: `examples/05_topological_sort.c`

DAG ka **topological order** vertices ko aise list karta hai ki har edge u → v mein u, v se **pehle** ho.
Yeh **sirf** tab maujood hai jab koi cycle na ho.

> 🏠 **Asli zindagi ka udaharan:** kapde pehenna. Underwear pant se pehle, pant joote se pehle, aur moze joote se pehle.
> Course prerequisites, `make` ka tay karna ki pehle kya compile ho, aur spreadsheet recalculation bhi aise hi kaam karte hain.

**Kahn ka algorithm (in-degrees par BFS)**

```mermaid
flowchart TD
    A["har vertex ki in-degree nikaalo"] --> B["queue = in-degree 0 wale saare vertices"]
    B --> C{"queue khaali?"}
    C -- Nahi --> D["u = dequeue, u output karo"]
    D --> E["har u -> v ke liye: in-degree[v]--<br/>0 ho jaaye to v enqueue"]
    E --> C
    C -- Haan --> F{"saare V vertices output hue?"}
    F -- Haan --> G["valid kram"]
    F -- Nahi --> H["ek CYCLE hai"]
```

**DFS version:** vertices ko **ulte finishing order** mein output karo. Vertex tabhi khatam hota hai jab woh sab
jiski taraf woh point karta hai khatam ho chuka ho.

Agar Kahn ki queue ko **min-heap** se badlo, to lexicographically sabse chhota kram milta hai.

---

## 8. Bipartite graphs

📄 Udaharan: `examples/06_bipartite.c`

Graph **bipartite** hai agar uske vertices do taraf baante ja sakein jahan har edge unke beech paar jaaye.
Check karne ke liye, BFS se rang do: start ko rang 0, uske padosiyon ko 1, unke padosiyon ko 0, aur aage.
Agar kabhi koi edge same rang ke do vertices ko jodti hai, to graph bipartite nahi hai.

**Theorem:** graph theek tab bipartite hai jab usmein **koi odd-length cycle nahi** ho.

> 🏠 **Asli zindagi ka udaharan:** class ko do teams mein aise baantna ki koi do rivals ek team mein na hon; matching
> students ↔ projects ya jobs ↔ machines (bipartite matching).

Har bina rang wale vertex se naya BFS shuru karna yaad rakho, kyunki graph mein kai components ho sakte hain.

---

## 9. Union-find

📄 Udaharan: `examples/07_union_find.c`

**Disjoint Set Union** aise groups track karta hai jo sirf **merge** hote hain:
- `find(x)` x ke group ka leader return karta hai (parent pointers ke tree ka root)
- `unite(a, b)` do groups merge karta hai

```c
int find(int x) {                                   // PATH COMPRESSION ke saath
    int r = x; while (parent[r] != r) r = parent[r];
    while (parent[x] != r) { int nx = parent[x]; parent[x] = r; x = nx; }
    return r;
}
int unite(int a, int b) {                           // UNION BY SIZE ke saath
    a = find(a); b = find(b); if (a == b) return 0;
    if (size[a] < size[b]) swap(a, b);
    parent[b] = a; size[a] += size[b]; return 1;
}
```

Dono tricks ke saath, har operation asal mein O(1) hai (kisi bhi asli n ke liye α(n) ≤ 4). Unke bina,
10,000 unions ki chain depth 9,999 ka tree banati hai, jaisa example 07 dikhata hai.

> 🏠 **Asli zindagi ka udaharan:** shaadi mein dost-mandaliyon ka milna; cables lagte rehne ke baad poochhna "kya yeh do PCs
> same network par hain?"; duplicate customer records merge karna.

| DSU tab use karo jab… | BFS/DFS tab use karo jab… |
|---------------|-------------------|
| edges **ek-ek karke** aati hain aur tum beech mein connectivity poochhte ho | graph pehle se pata hai |
| Kruskal ka MST | tumhe paths ya distances chahiye, sirf "same group?" nahi |
| a == b, b != c jaise equations | |

DSU groups ko **baant nahi sakta**. Agar edges delete hoti hain, operations ulte kram mein process karo, ya doosra tareeka use karo.

---

# Part B — Shortest paths

<a id="10-which-shortest-path-algorithm"></a>
## 10. Kaunsa shortest-path algorithm?

```mermaid
flowchart TD
    Q{"edge weights?"} -- "sab barabar (unweighted)" --> BFS["BFS<br/>O(V + E)"]
    Q -- "sirf 0 aur 1" --> ZO["deque ke saath 0-1 BFS<br/>O(V + E)"]
    Q -- "non-negative" --> DJ["heap ke saath DIJKSTRA<br/>O((V + E) log V)"]
    Q -- "kuch negative" --> NEG{"graph DAG hai?"}
    NEG -- Haan --> DAG["topological order + relax<br/>O(V + E)"]
    NEG -- Nahi --> BF["BELLMAN-FORD<br/>O(V E), negative cycles dhoondhta hai"]
    Q -- "SAARE pairs chahiye, V <= ~400" --> FW["FLOYD-WARSHALL<br/>O(V^3)"]
```

Har algorithm **relaxation** par bana hai:

```c
if (dist[u] + w(u, v) < dist[v]) { dist[v] = dist[u] + w(u, v); parent[v] = u; }
```

Algorithms mein sirf edges relax karne ke **kram** ka antar hai.

---

## 11. Dijkstra

📄 Udaharan: `examples/08_dijkstra.c`

Dijkstra BFS jaisa hai, bas frontier ek **doori se ordered min-heap** hai:

```mermaid
flowchart TD
    A["dist[all] = INF, dist[s] = 0<br/>push (0, s)"] --> B{"heap khaali?"}
    B -- Haan --> Z["ho gaya"]
    B -- Nahi --> C["sabse chhote d wala (d, u) pop karo"]
    C --> D{"d > dist[u]?"}
    D -- "Haan (purani entry)" --> B
    D -- Nahi --> E["har edge u -> v (w) ke liye:<br/>agar dist[u] + w < dist[v]:<br/>dist[v] update, push (dist[v], v)"]
    E --> B
```

- **Yeh kyun kaam karta hai:** jab u sabse chhoti doori ke saath heap se nikalta hai, baad mein koi u tak sasta nahi pahunch sakta,
  kyunki har bacha path kam se kam d door shuru hota hai aur weights **non-negative** hain.
- **Ek negative edge ise tod deta hai.** Example 09 dikhata hai Dijkstra vertex ko 2 par final karta hai jab asli doori 1 hai.
- C mein decrease-key heap nahi hai, isliye duplicates push karo aur **purani entries chhodo** (`d > dist[u]`). Yeh "lazy deletion" hai.
- (distance, vertex) ko ek `long long` heap key mein rakhne ke liye, `dist << 20 | vertex` use karo.
- **Dense** graph (E ≈ V²) ke liye, bina heap ka O(V²) array version tez hai.

> 🏠 **Asli zindagi ka udaharan:** Google Maps ka sabse tez raasta dhoondhna; internet mein OSPF routing.

---

## 12. Bellman-Ford

📄 Udaharan: `examples/09_bellman_ford.c`

Shortest path zyada se zyada V−1 edges use karta hai, isliye **har edge ko V−1 baar relax karo**. Agar round V ab bhi kuch behtar kare,
to start se ek **negative cycle** tak pahuncha ja sakta hai (tum uske chakkar hamesha laga sakte ho, har baar sasta hote hue).

```c
for (round = 0; round < V; round++) {
    changed = 0;
    for every edge (u, v, w): if (dist[u] != INF && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; changed = 1; }
    if (!changed) break;                // jaldi khatam
    if (round == V - 1) -> NEGATIVE CYCLE
}
```

Iski keemat O(V·E) hai: Dijkstra se dheema, par yeh negative edges allow karta hai.
**Seemit hops:** "zyada se zyada k stops wali sabse sasti flight" sirf k+1 rounds ke liye chala Bellman-Ford hai,
har round pichhle dist array ki **copy** se kaam karta hai (problem 21).

> 🏠 **Asli zindagi ka udaharan:** currency **arbitrage**. Edge weight −log(rate) ke saath, negative cycle currency
> exchanges ka ek loop hai jo paisa banata hai.

---

## 13. Floyd-Warshall

📄 Udaharan: `examples/10_floyd_warshall.c`

```c
for (k = 0; k < n; k++)                     // k outer loop HONA CHAHIYE
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                d[i][j] = d[i][k] + d[k][j];
```

Round k ke baad, `d[i][j]` woh best path hai jo beech mein sirf vertices 0..k use karta hai. Yeh
dynamic programming hai (Phase 12). Yeh O(V³) mein chalta hai aur lagbhag 400 vertices tak theek hai. Yeh negative edges sambhaalta hai, aur
`d[i][i] < 0` matlab i negative cycle par hai. `next[i][j]` table asli paths dobara banati hai.

> 🏠 **Asli zindagi ka udaharan:** road atlas ka distance chart, jo har shehar ko har doosre ke saamne list karta hai.

Agar min aur + ki jagah OR aur AND use karo, to yeh **transitive closure** bhi nikaalta hai (kya i, j tak pahunch sakta hai?).

---

## 14. Zero-one BFS

📄 Udaharan: `examples/14_zero_one_bfs.c`

Jab har weight 0 ya 1 ho, **deque** use karo. 0-edge par relax karna **front** par push karta hai, aur 1-edge par
**back** par. Deque mein kabhi do se zyada distance values nahi hoti, d aur d+1, kram mein. Yeh theek wahi
kram hai jo Dijkstra use karta, par har kadam O(1) hai. Kul: **O(V + E)**.

> 🏠 **Asli zindagi ka udaharan:** maze jahan chalna free hai aur deewar todne ki keemat 1 hai ("sabse kam deewarein todni").
> Ya metro map jahan safar free hai aur line badalne ki keemat 1 hai.

---

## 15. DAG paths

📄 Udaharan: `examples/18_dag_paths.c`

DAG mein, vertices ko **topological order** mein process karo aur har vertex ki out-edges ek baar relax karo. Yeh **O(V + E)** hai,
yeh **negative** weights ke saath chalta hai, aur `min` ki jagah `max` ke saath **sabse lamba** path deta hai. (General graph mein,
sabse lamba path NP-hard hai.)

> 🏠 **Asli zindagi ka udaharan: project planning (CPM/PERT).** Tasks ki durations aur prerequisites hain. Poora
> project sabse jaldi kab khatam ho sakta hai yeh task DAG ka **sabse lamba** path hai. Us path ke tasks **critical** hain:
> unmein se kisi mein bhi deri karo aur poora project khisak jaata hai. Example 18 mein, design (3) → build (4) → test (2) = 9 din.

---

# Part C — Spanning trees

## 16. Minimum spanning tree

📄 Udaharan: `examples/11_kruskal_mst.c`, `examples/12_prim_mst.c`

**Spanning tree** saare V vertices ko V−1 edges aur bina cycles ke jodta hai. **Minimum** spanning tree (MST)
sabse kam kul weight wala hai.

> 🏠 **Asli zindagi ka udaharan:** sabse kam kul lambai se har gaon ko jodne ke liye fibre cable, paani ke pipe ya sadkein bichhana.
> Ya factory floor par har sensor ko wire karne ka sabse sasta tareeka.

| | Kruskal | Prim |
|--|---------|------|
| idea | edges sort karo; har woh edge lo jo **do alag components** ko jode (DSU) | **ek tree** badhao; usse nikalne wali sabse sasti edge jodo (heap) |
| keemat | O(E log E) | heap ke saath O(E log V), array ke saath O(V²) |
| kiske liye best | sparse graphs, edge lists | dense graphs, complete graphs (plane mein points) |

```mermaid
flowchart TD
    A["edges ko weight se sort karo"] --> B["agli sabse halki edge (u, v) lo"]
    B --> C{"find(u) == find(v)?"}
    C -- "Haan: cycle banegi" --> B
    C -- Nahi --> D["MST mein jodo<br/>unite(u, v)"]
    D --> E{"V - 1 edges le li?"}
    E -- Nahi --> B
    E -- Haan --> F["ho gaya"]
```

**Greedy kyun kaam karta hai (cut property):** vertices ko kinhi bhi do groups mein baanto. Unke beech paar jaane wali
sabse halki edge lena hamesha surakshit hai. Kruskal aur Prim dono sirf aisi hi edges lete hain.

- Agar graph disconnected hai, tumhe ek **forest** milta hai: Kruskal V−1 se kam edges ke saath khatam hota hai.
- **Clustering:** Kruskal ko k−1 edges pehle rok do aur tumhare paas k clusters hain.
- **Kul** MST weight unique hai, tab bhi jab kai alag trees use paate hain.

---

# Part D — Graph ki banaavat

## 17. Strongly connected components

📄 Udaharan: `examples/15_scc.c`

Directed graph mein, **SCC** ek maximal group hai jahan har vertex har doosre tak pahunch sakta hai.
Har SCC ko ek vertex mein dabao aur jo bachta hai woh hamesha ek **DAG** hai (*condensation*).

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

- **Kosaraju:** (1) DFS aur finish order record karo; (2) har edge ulto; (3) ulte graph par
  ghatte finish order mein DFS. Har DFS tree ek SCC hai.
- **Tarjan:** `low[u]` ke saath ek DFS, u ke subtree se ab bhi stack par maujood vertices ke through
  pahunchne laayak sabse chhota discovery time. Jab `low[u] == tin[u]`, stack ko u tak pop karo; woh vertices ek SCC banate hain.

> 🏠 **Asli zindagi ka udaharan:** websites ke group jo sab ek doosre ko link karti hain; circular dependencies wale software modules;
> one-way road network mein kaun se shehar sab ek doosre tak pahunch sakte hain.

---

<a id="18-bridges-and-articulation-points"></a>
## 18. Bridges aur articulation points

📄 Udaharan: `examples/16_bridges_articulation.c`

- **Bridge:** aisi edge jise hatane se graph disconnect ho jaata hai.
- **Articulation point (cut vertex):** aisa vertex jise hatane se graph disconnect ho jaata hai.

Dono `tin[]` aur `low[]` ke saath ek DFS se aate hain (Tarjan ka low-link):

| Shart | Matlab |
|-----------|---------|
| `low[v] > tin[u]` wali tree edge u–v | **bridge**: v ke subtree mein kuch bhi v ke upar wapas nahi chadh sakta |
| non-root u jiska child v ho jahan `low[v] >= tin[u]` | u ek **articulation point** hai |
| 2 ya zyada children wala DFS root | root articulation point hai |

Jis edge se aaye use **edge id se** chhodo (`e ^ 1`), taaki parallel edges sahi sambhaali jaayein.

> 🏠 **Asli zindagi ka udaharan:** failure ke single points. "Agar yeh pul gir gaya, gaon kat jaayega."
> "Agar yeh router fail hua, aadha office internet kho dega."

---

## 19. Euler paths

📄 Udaharan: `examples/17_euler_path.c`

**Euler path** **har edge theek ek baar** use karta hai. Euler **circuit** wahin khatam bhi hota hai jahan shuru hua.

| Graph | Circuit tab maujood jab | Path tab maujood jab |
|-------|---------------------|------------------|
| undirected | har degree even hai | theek 0 ya 2 vertices ki degree odd hai |
| directed | har jagah in = out | ek vertex ka out − in = 1 (start), ek ka in − out = 1 (end), baaki sab balanced |

Dono cases mein, edges wala har vertex ek hi connected tukde mein bhi hona chahiye.

**Hierholzer ka algorithm:** unused edges par tab tak chalo jab tak atak na jao. Peeche hatte waqt har vertex likho
(post-order), phir aakhir mein list ulto. Atakna aur peeche hatna apne aap chhote
side loops ko main route mein jod deta hai. O(E).

> 🏠 **Asli zindagi ka udaharan:** Euler ki Königsberg bridges paheli (1736), jisne graph theory shuru ki; pen uthaye bina
> figure banana; postman ya snow-plough ka route jo har sadak ek baar cover kare.

---

## 20. State-space search

Kai paheliyaan aise graph par BFS hain jo tum **kabhi explicitly nahi banaate**:
- **vertex** ek *state* hai (lock combination, board position, (cell, ikatthi keys), (node, visited bitmask))
- **edge** do states ke beech ek *move* hai

| Problem | State | BFS kya deta hai |
|---------|-------|-----------|
| 4-wheel lock kholna | "0000" … "9999" (10⁴ states) | sabse kam turns |
| word ladder | ek word | sabse kam single-letter badlaav |
| saare nodes visit karne wala shortest path | (node, visited nodes ka mask) | sabse kam kadam |
| keys aur doors wala grid | (r, c, rakhi keys) | sabse kam moves |

States ki sankhya itni chhoti rakho ki "visited" flags ke array mein fit ho, aur har state ko integer ki tarah encode karo.

---

<a id="21-recognising-graph-problems"></a>
## 21. Graph problems pehchaanna

```mermaid
flowchart TD
    P["problem"] --> A{"cheezein + jodi-jodi rishte?<br/>(shehar/sadkein, log/dost,<br/>tasks/dependencies, cells/moves)"}
    A -- Haan --> G["yeh ek GRAPH hai"]
    G --> B{"kya poochha gaya hai?"}
    B -- "connected? groups?" --> B1["DFS/BFS components ya DSU"]
    B -- "sabse kam kadam" --> B2["BFS (kai starts ho to multi-source)"]
    B -- "sabse sasta raasta" --> B3["Dijkstra / 0-1 BFS / Bellman-Ford"]
    B -- "prerequisites ke saath kram" --> B4["topological sort"]
    B -- "do groups / teams" --> B5["bipartite check"]
    B -- "sabko min keemat par jodo" --> B6["MST"]
    B -- "failure ka single point" --> B7["bridges / articulation"]
    B -- "aapas mein pahunchne wale groups" --> B8["SCC"]
    B -- "har edge ek baar use karo" --> B9["Euler path"]
```

---

<a id="22-summary-and-common-bugs"></a>
## 22. Saaraansh aur aam bugs

| Algorithm | Time | Notes |
|-----------|------|-------|
| BFS / DFS | O(V + E) | unweighted ho to shortest path (BFS) |
| topological sort | O(V + E) | Kahn ka cycles bhi pakadta hai |
| union-find | ≈ har op O(1) | path compression + union by size |
| Dijkstra (heap) | O((V + E) log V) | sirf non-negative weights |
| Bellman-Ford | O(V E) | negative weights, negative cycles dhoondhta hai |
| Floyd-Warshall | O(V³) | saare pairs |
| 0-1 BFS | O(V + E) | weights 0 ya 1 |
| DAG shortest/longest | O(V + E) | topological order + relax |
| Kruskal / Prim | O(E log E) / O(E log V) | MST |
| Kosaraju / Tarjan | O(V + E) | SCCs |
| bridges / articulation | O(V + E) | low-link |
| Hierholzer | O(E) | Euler path |

| Bug | Sudhaar |
|-----|-----|
| BFS dequeue karte waqt visited mark karta hai | enqueue karte waqt mark karo |
| undirected graph jismein har edge sirf ek baar rakhi | dono dishaayein jodo |
| directed cycle check kisi bhi visited vertex ko cycle maanta hai | sirf **gray** (on-stack) vertex matlab cycle |
| undirected DFS mein parent **vertex** chhodna | aane wali **edge id** chhodo, taaki parallel edges ginein |
| negative weights ke saath Dijkstra | Bellman-Ford, ya DAG relaxation |
| Dijkstra mein purani heap entries na chhodna | `if (d > dist[u]) continue;` |
| `INF + w` overflow hota hai | jodne se pehle `dist[u] != INF` check karo; 2⁶⁰ jaisa `long long` INF use karo |
| Floyd-Warshall jismein k sabse bahar nahi | k outer loop hona chahiye |
| disconnected hisse bhoolna | **saare** vertices ko start points ki tarah loop karo |
| 10⁶-vertex path par recursive DFS | iterative DFS |
| path compression ya union by size ke bina DSU | dono jodo |

---

## 23. Phase 10 checklist

- [ ] Graph shabdavali samjhao; matrix, adjacency list aur edge list mein se chuno
- [ ] Distances aur path rebuilding ke saath BFS, aur grids par multi-source BFS implement karo
- [ ] DFS recursively aur iteratively implement karo; connected components gino
- [ ] Undirected graphs (edge id) aur directed graphs (teen rang) mein cycles pakdo
- [ ] Kahn ke algorithm aur DFS se topological sort; asambhav kram pakdo
- [ ] Check karo graph bipartite hai ya nahi
- [ ] Path compression aur union by size ke saath union-find implement karo
- [ ] Sahi shortest-path algorithm chuno; Dijkstra, Bellman-Ford, Floyd-Warshall, 0-1 BFS, DAG relaxation implement karo
- [ ] Kruskal aur Prim implement karo, aur cut property samjhao
- [ ] SCCs (Kosaraju ya Tarjan), bridges aur articulation points dhoondho
- [ ] Hierholzer ke algorithm se Euler path dhoondho
- [ ] Paheli ko states par BFS ki tarah model karo
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 11 — Greedy & divide and conquer.
