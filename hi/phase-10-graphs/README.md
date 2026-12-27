# Phase 10 — Graphs

> **इस phase का लक्ष्य:** असली समस्याओं को graphs की तरह model करें और उन्हें standard एल्गोरिदम से हल करें,
> सब सादे C में ऐरे के साथ लिखे। मतलब BFS और DFS; cycles, topological order और bipartite checks;
> union-find; shortest-path परिवार (BFS, 0-1 BFS, Dijkstra, Bellman-Ford, Floyd-Warshall, DAG paths);
> minimum spanning trees (Kruskal, Prim); strongly connected components; bridges और articulation points;
> और Euler paths। ज़्यादातर "hard" interview प्रश्न एक आसान graph एल्गोरिदम हैं जब आप
> **graph देख लेते हैं**।
>
> **अनुमानित समय:** 2.5 सप्ताह
>
> **पूर्वापेक्षाएँ:** Phase 4 (recursion), Phase 7 (queues, grid पर BFS), Phase 9 (heaps, trees)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-10-graphs/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान + graph.h, heap.h, dsu.h, rnd.h (साझा helpers), सब जाँचे गए
└── Makefile             <- make / make test / make clean
```

`solutions/graph.h` सादे ऐरे (`head`, `next`, `to`, `w`) में रखी adjacency list है। यह तेज़ है,
हर edge पर malloc नहीं चाहिए, और हर उदाहरण इसे इस्तेमाल करता है। इसे पहले पढ़ें।

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — मूल बातें और traversal**
1. [Graph क्या है?](#1-what-is-a-graph)
2. [C में graph रखना](#2-storing-a-graph)
3. [BFS](#3-bfs)
4. [DFS](#4-dfs)
5. [Grids और implicit graphs](#5-grids-and-implicit-graphs)
6. [Cycle detection](#6-cycle-detection)
7. [Topological sort](#7-topological-sort)
8. [Bipartite graphs](#8-bipartite-graphs)
9. [Union-find (DSU)](#9-union-find)

**भाग B — Shortest paths**

10. [कौन-सा shortest-path एल्गोरिदम?](#10-which-shortest-path-algorithm)
11. [Dijkstra](#11-dijkstra)
12. [Bellman-Ford और negative cycles](#12-bellman-ford)
13. [Floyd-Warshall (सभी जोड़ियाँ)](#13-floyd-warshall)
14. [0-1 BFS](#14-zero-one-bfs)
15. [DAG में paths और critical path](#15-dag-paths)

**भाग C — Spanning trees**

16. [Minimum spanning tree: Kruskal और Prim](#16-minimum-spanning-tree)

**भाग D — Graph की बनावट**

17. [Strongly connected components](#17-strongly-connected-components)
18. [Bridges और articulation points](#18-bridges-and-articulation-points)
19. [Euler paths](#19-euler-paths)
20. [State-space search: graphs जो आप कभी नहीं बनाते](#20-state-space-search)
21. [Graph प्रश्न कैसे पहचानें](#21-recognising-graph-problems)
22. [सारांश और आम bugs](#22-summary-and-common-bugs)
23. [Phase 10 चेकलिस्ट](#23-phase-10-checklist)

---

# भाग A — मूल बातें और traversal

<a id="1-what-is-a-graph"></a>
## 1. Graph क्या है?

> **Graph** G = (V, E) **vertices** (nodes) का एक set और उनकी जोड़ियों को जोड़ने वाले **edges** का एक set है।
> Tree (Phase 9) एक विशेष graph है: connected और बिना cycles के।

> 🏠 **असल ज़िंदगी का उदाहरण:** भारतीय रेल। Stations vertices हैं और tracks edges। Track की
> लंबाई या सफ़र का समय उसका **weight** है। WhatsApp contacts एक graph बनाते हैं, और web pages और उनके links भी,
> और PCB के wires भी।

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

| शब्द | अर्थ |
|------|---------|
| **undirected** edge | A — B दोनों ओर जाता है (दोस्ती, दो-तरफ़ा सड़क) |
| **directed** edge | D → E सिर्फ़ एक ओर जाता है (one-way street, "follows", prerequisite) |
| **weighted** | हर edge की एक संख्या: दूरी, लागत, समय |
| degree | vertex पर edges की संख्या (directed graphs: in-degree और out-degree) |
| path | edges से जुड़े vertices का sequence |
| cycle | path जो अपनी शुरुआत पर लौट आए (D → E → F → D) |
| connected | हर vertex हर दूसरे तक पहुँच सकता है (undirected) |
| component | एक maximal connected टुकड़ा |
| **DAG** | directed acyclic graph: directed, बिना cycles के (task dependencies) |
| sparse / dense | E ≈ V / E ≈ V² |

**Handshake lemma:** सभी degrees का योग = 2E, क्योंकि हर edge दोनों सिरों पर गिनी जाती है।

---

<a id="2-storing-a-graph"></a>
## 2. Graph रखना

📄 उदाहरण: `examples/01_representations.c`

| Representation | मेमोरी | "क्या u–v एक edge है?" | u के पड़ोसियों पर जाएँ | किसके लिए best |
|----------------|--------|-------------------|----------------------|----------|
| adjacency **matrix** `adj[u][v]` | O(V²) | O(1) | O(V) | dense graphs, V ≤ कुछ हज़ार, Floyd-Warshall |
| adjacency **list** | O(V + E) | O(degree) | O(degree) | लगभग बाकी सब |
| **edge list** `(u, v, w)` | O(E) | O(E) | O(E) | Kruskal, Bellman-Ford |

इस course में adjacency list ऐरे में रखी जाती है (अक्सर "forward star" कहते हैं):

```c
int head[V];          // head[u] = u से निकलने वाली पहली edge का index, या -1
int to[E], next[E];   // edge e to[e] तक जाती है; next[e] = उसी vertex की अगली edge
long long w[E];       // weight

add(u, v, w):  to[m] = v; w[m] = w; next[m] = head[u]; head[u] = m++;
for (int e = head[u]; e != -1; e = next[e])  { v = to[e]; ... }
```

> 💡 Undirected graph के लिए, हर edge दो बार रखें: u→v और v→u। अगर आप उन्हें जोड़ी की तरह जोड़ते हैं (`g_add2`),
> तो edge `e` और edge `e ^ 1` एक ही सड़क की दो दिशाएँ हैं। यह तरकीब cycle detection और
> bridge finding में "जिस edge से आए उसी से वापस न जाने" के लिए इस्तेमाल होती है।

100,000 vertices और 200,000 edges के लिए, bytes का matrix 10 GB है। List 7 MB है।

---

## 3. BFS

📄 उदाहरण: `examples/02_bfs_shortest_path.c`

**Breadth-first search** **layers** में खोजता है: पहले दूरी 1 पर सब, फिर 2, और आगे। यह एक **queue** इस्तेमाल करता है।

```mermaid
flowchart TD
    S["dist[all] = -1<br/>dist[s] = 0, enqueue s"] --> Q{"queue empty?"}
    Q -- हाँ --> D["हो गया"]
    Q -- नहीं --> U["u = dequeue"]
    U --> N["u के हर पड़ोसी v के लिए"]
    N --> C{"dist[v] == -1?"}
    C -- हाँ --> M["dist[v] = dist[u] + 1<br/>parent[v] = u<br/>enqueue v"]
    C -- नहीं --> N
    M --> N
    N -- "और पड़ोसी नहीं" --> Q
```

- **Unweighted** graph में, BFS s से हर vertex तक **shortest path** (सबसे कम edges) देता है।
- `parent[]` से आप path दोबारा बना सकते हैं: target से वापस follow करें और उलटें।
- Vertex को visited **enqueue करते समय** mark करें, dequeue करते समय नहीं। वरना वह कई बार enqueue होता है।
- O(V + E).

> 🏠 **असल ज़िंदगी का उदाहरण:** LinkedIn पर "degrees of separation" (1st, 2nd और 3rd connections BFS layers हैं);
> दो stations के बीच सबसे कम metro stops।

---

## 4. DFS

📄 उदाहरण: `examples/03_dfs_components.c`

**Depth-first search** जितना हो सके **गहरा** जाता है और सिर्फ़ dead end पर पीछे आता है।
यह recursion, या explicit stack इस्तेमाल करता है।

```c
void dfs(int u) {
    visited[u] = 1;                     // tin[u] = timer++  (खोजा गया)
    for (each neighbour v of u)
        if (!visited[v]) dfs(v);
                                        // tout[u] = timer++ (ख़त्म)
}
```

> 🏠 **असल ज़िंदगी का उदाहरण:** दीवार पर एक हाथ रखकर maze खोजना: बिना खोजे गलियारों में चलते रहें, और
> हर dead end पर पिछले junction तक वापस चलें।

DFS किस काम आता है:
- **connected components**: हर unvisited vertex से DFS शुरू करें; हर run एक component label करता है
- cycle detection (§6), topological order (§7), SCCs (§17), bridges (§18): सब DFS **finish times** पर बने
- backtracking (Phase 4) choices के tree पर एक DFS है

**Discovery/finish times** "parenthesis" नियम का पालन करते हैं। किन्हीं दो vertices के लिए, उनके intervals
`[tin, tout]` या तो nested हैं या disjoint। v, u का descendant ठीक तब है जब u का interval v का interval रखता है।

> ⚠️ लंबी chain जैसे graph (10⁵–10⁶ vertices) पर recursive DFS call stack overflow कर सकता है। Iterative
> संस्करण इस्तेमाल करें, जो उदाहरण 03 में शामिल है।

---

<a id="5-grids-and-implicit-graphs"></a>
## 5. Grids और implicit graphs

📄 उदाहरण: `examples/13_grid_graphs.c`

2-D grid एक graph **ही है**। हर cell एक vertex है, और उसके पड़ोसी 4 (या 8) पास के cells हैं।
आप कभी edge list नहीं बनाते। Direction ऐरे काम करते हैं:

```c
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
for (int k = 0; k < 4; k++) {
    int nr = r + dr[k], nc = c + dc[k];
    if (nr < 0 || nc < 0 || nr >= R || nc >= C || blocked(nr, nc)) continue;
    ...
}
```

| Grid प्रश्न | एल्गोरिदम |
|--------------|-----------|
| islands गिनें, paint-bucket fill | हर unvisited land cell से DFS/BFS flood fill |
| maze में shortest path | BFS |
| **सबसे पास** के exit/fire station/gate तक दूरी | **multi-source BFS**: सभी sources समय 0 पर queue में डालें |
| दीवार तोड़ना 1 की लागत, सड़कें free | 0-1 BFS (§14) |
| cells की अलग लागत | Dijkstra (§11) |

`dist[]` और queue के लिए साधारण 1-D ऐरे इस्तेमाल करने के लिए cell को `id = r * C + c` की तरह encode करें।

---

## 6. Cycle detection

📄 उदाहरण: `examples/04_cycle_detection.c`

**Undirected:** DFS के दौरान, पहले से visited vertex से मिलना cycle का मतलब है, **जब तक** आप उस तक उसी edge से
नहीं पहुँचे जिससे अभी आए। (Parent vertex नहीं, **edge id** छोड़ें, ताकि दो parallel edges cycle गिने जाएँ।)
Union-find भी काम करता है: ऐसी edge जिसके दोनों सिरे पहले से समान set में हैं cycle बंद करती है।

**Directed:** तीन रंग इस्तेमाल करें।

```mermaid
flowchart LR
    W["WHITE<br/>अभी visit नहीं हुआ"] -- "dfs(u) शुरू" --> G["GRAY<br/>current path पर"]
    G -- "सभी पड़ोसी हो गए" --> B["BLACK<br/>ख़त्म"]
    G -. "GRAY vertex तक edge<br/>= CYCLE" .-> G
```

**Gray** vertex तक edge current path पर वापस ऊपर जाती है, जो एक cycle है। **Black** vertex तक edge
cycle **नहीं** है; यह बस पहले से ख़त्म काम का दूसरा रास्ता है। इन दोनों को मिलाना प्रसिद्ध bug है।

> 🏠 **असल ज़िंदगी का उदाहरण:** deadlock "कौन किसका इंतज़ार कर रहा है" graph में एक cycle है। वैसे ही circular `#include`,
> या दो spreadsheet cells जो एक दूसरे को refer करते हैं।

---

## 7. Topological sort

📄 उदाहरण: `examples/05_topological_sort.c`

DAG का **topological order** vertices को ऐसे list करता है कि हर edge u → v में u, v से **पहले** हो।
यह **सिर्फ़** तब मौजूद है जब कोई cycle न हो।

> 🏠 **असल ज़िंदगी का उदाहरण:** कपड़े पहनना। Underwear pant से पहले, pant जूते से पहले, और मोज़े जूते से पहले।
> Course prerequisites, `make` का तय करना कि पहले क्या compile हो, और spreadsheet recalculation भी ऐसे ही काम करते हैं।

**Kahn का एल्गोरिदम (in-degrees पर BFS)**

```mermaid
flowchart TD
    A["हर vertex की in-degree निकालें"] --> B["queue = in-degree 0 वाले सभी vertices"]
    B --> C{"queue ख़ाली?"}
    C -- नहीं --> D["u = dequeue, u output करें"]
    D --> E["हर u -> v के लिए: in-degree[v]--<br/>0 हो जाए तो v enqueue"]
    E --> C
    C -- हाँ --> F{"सभी V vertices output हुए?"}
    F -- हाँ --> G["valid क्रम"]
    F -- नहीं --> H["एक CYCLE है"]
```

**DFS संस्करण:** vertices को **उल्टे finishing order** में output करें। Vertex तभी ख़त्म होता है जब वह सब
जिसकी ओर वह point करता है ख़त्म हो चुका हो।

अगर Kahn की queue को **min-heap** से बदलें, तो lexicographically सबसे छोटा क्रम मिलता है।

---

## 8. Bipartite graphs

📄 उदाहरण: `examples/06_bipartite.c`

Graph **bipartite** है अगर उसके vertices दो ओर बाँटे जा सकें जहाँ हर edge उनके बीच पार जाए।
जाँचने के लिए, BFS से रंग दें: start को रंग 0, उसके पड़ोसियों को 1, उनके पड़ोसियों को 0, और आगे।
अगर कभी कोई edge समान रंग के दो vertices को जोड़ती है, तो graph bipartite नहीं है।

**Theorem:** graph ठीक तब bipartite है जब उसमें **कोई odd-length cycle नहीं** हो।

> 🏠 **असल ज़िंदगी का उदाहरण:** class को दो teams में ऐसे बाँटना कि कोई दो rivals एक team में न हों; matching
> students ↔ projects या jobs ↔ machines (bipartite matching)।

हर बिना रंग वाले vertex से नया BFS शुरू करना याद रखें, क्योंकि graph में कई components हो सकते हैं।

---

## 9. Union-find

📄 उदाहरण: `examples/07_union_find.c`

**Disjoint Set Union** ऐसे groups track करता है जो सिर्फ़ **merge** होते हैं:
- `find(x)` x के group का leader लौटाता है (parent pointers के tree का root)
- `unite(a, b)` दो groups merge करता है

```c
int find(int x) {                                   // PATH COMPRESSION के साथ
    int r = x; while (parent[r] != r) r = parent[r];
    while (parent[x] != r) { int nx = parent[x]; parent[x] = r; x = nx; }
    return r;
}
int unite(int a, int b) {                           // UNION BY SIZE के साथ
    a = find(a); b = find(b); if (a == b) return 0;
    if (size[a] < size[b]) swap(a, b);
    parent[b] = a; size[a] += size[b]; return 1;
}
```

दोनों तरकीबों के साथ, हर ऑपरेशन असल में O(1) है (किसी भी असली n के लिए α(n) ≤ 4)। उनके बिना,
10,000 unions की chain depth 9,999 का tree बनाती है, जैसा उदाहरण 07 दिखाता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** शादी में दोस्त-मंडलियों का मिलना; cables लगते रहने के बाद पूछना "क्या ये दो PCs
> समान network पर हैं?"; duplicate customer records merge करना।

| DSU तब इस्तेमाल करें जब… | BFS/DFS तब इस्तेमाल करें जब… |
|---------------|-------------------|
| edges **एक-एक करके** आती हैं और आप बीच में connectivity पूछते हैं | graph पहले से पता है |
| Kruskal का MST | आपको paths या distances चाहिए, सिर्फ़ "समान group?" नहीं |
| a == b, b != c जैसे equations | |

DSU groups को **बाँट नहीं सकता**। अगर edges delete होती हैं, operations उल्टे क्रम में process करें, या दूसरा तरीका इस्तेमाल करें।

---

# भाग B — Shortest paths

<a id="10-which-shortest-path-algorithm"></a>
## 10. कौन-सा shortest-path एल्गोरिदम?

```mermaid
flowchart TD
    Q{"edge weights?"} -- "सब बराबर (unweighted)" --> BFS["BFS<br/>O(V + E)"]
    Q -- "सिर्फ़ 0 और 1" --> ZO["deque के साथ 0-1 BFS<br/>O(V + E)"]
    Q -- "ऋणेतर" --> DJ["heap के साथ DIJKSTRA<br/>O((V + E) log V)"]
    Q -- "कुछ ऋणात्मक" --> NEG{"graph DAG है?"}
    NEG -- हाँ --> DAG["topological order + relax<br/>O(V + E)"]
    NEG -- नहीं --> BF["BELLMAN-FORD<br/>O(V E), ऋणात्मक cycles खोजता है"]
    Q -- "सभी जोड़ियाँ चाहिए, V <= ~400" --> FW["FLOYD-WARSHALL<br/>O(V^3)"]
```

हर एल्गोरिदम **relaxation** पर बना है:

```c
if (dist[u] + w(u, v) < dist[v]) { dist[v] = dist[u] + w(u, v); parent[v] = u; }
```

एल्गोरिदमों में सिर्फ़ edges relax करने के **क्रम** का अंतर है।

---

## 11. Dijkstra

📄 उदाहरण: `examples/08_dijkstra.c`

Dijkstra BFS जैसा है, बस frontier एक **दूरी से ordered min-heap** है:

```mermaid
flowchart TD
    A["dist[all] = INF, dist[s] = 0<br/>push (0, s)"] --> B{"heap ख़ाली?"}
    B -- हाँ --> Z["हो गया"]
    B -- नहीं --> C["सबसे छोटे d वाला (d, u) pop करें"]
    C --> D{"d > dist[u]?"}
    D -- "हाँ (पुरानी entry)" --> B
    D -- नहीं --> E["हर edge u -> v (w) के लिए:<br/>अगर dist[u] + w < dist[v]:<br/>dist[v] update, push (dist[v], v)"]
    E --> B
```

- **यह क्यों काम करता है:** जब u सबसे छोटी दूरी के साथ heap से निकलता है, बाद में कोई u तक सस्ता नहीं पहुँच सकता,
  क्योंकि हर बचा path कम से कम d दूर शुरू होता है और weights **ऋणेतर** हैं।
- **एक ऋणात्मक edge इसे तोड़ देता है।** उदाहरण 09 दिखाता है Dijkstra vertex को 2 पर final करता है जब असली दूरी 1 है।
- C में decrease-key heap नहीं है, इसलिए duplicates push करें और **पुरानी entries छोड़ें** (`d > dist[u]`)। यह "lazy deletion" है।
- (distance, vertex) को एक `long long` heap key में रखने के लिए, `dist << 20 | vertex` इस्तेमाल करें।
- **Dense** graph (E ≈ V²) के लिए, बिना heap का O(V²) ऐरे संस्करण तेज़ है।

> 🏠 **असल ज़िंदगी का उदाहरण:** Google Maps का सबसे तेज़ रास्ता खोजना; internet में OSPF routing।

---

## 12. Bellman-Ford

📄 उदाहरण: `examples/09_bellman_ford.c`

Shortest path अधिकतम V−1 edges इस्तेमाल करता है, इसलिए **हर edge को V−1 बार relax करें**। अगर round V अब भी कुछ बेहतर करे,
तो start से एक **ऋणात्मक cycle** तक पहुँचा जा सकता है (आप उसके चक्कर हमेशा लगा सकते हैं, हर बार सस्ता होते हुए)।

```c
for (round = 0; round < V; round++) {
    changed = 0;
    for every edge (u, v, w): if (dist[u] != INF && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; changed = 1; }
    if (!changed) break;                // जल्दी ख़त्म
    if (round == V - 1) -> NEGATIVE CYCLE
}
```

इसकी लागत O(V·E) है: Dijkstra से धीमा, पर यह ऋणात्मक edges अनुमत करता है।
**सीमित hops:** "अधिकतम k stops वाली सबसे सस्ती flight" सिर्फ़ k+1 rounds के लिए चला Bellman-Ford है,
हर round पिछले dist ऐरे की **copy** से काम करता है (प्रश्न 21)।

> 🏠 **असल ज़िंदगी का उदाहरण:** currency **arbitrage**। Edge weight −log(rate) के साथ, ऋणात्मक cycle currency
> exchanges का एक loop है जो पैसा बनाता है।

---

## 13. Floyd-Warshall

📄 उदाहरण: `examples/10_floyd_warshall.c`

```c
for (k = 0; k < n; k++)                     // k outer loop होना चाहिए
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                d[i][j] = d[i][k] + d[k][j];
```

Round k के बाद, `d[i][j]` वह best path है जो बीच में सिर्फ़ vertices 0..k इस्तेमाल करता है। यह
dynamic programming है (Phase 12)। यह O(V³) में चलता है और लगभग 400 vertices तक ठीक है। यह ऋणात्मक edges सँभालता है, और
`d[i][i] < 0` मतलब i ऋणात्मक cycle पर है। `next[i][j]` table असली paths दोबारा बनाती है।

> 🏠 **असल ज़िंदगी का उदाहरण:** road atlas का distance chart, जो हर शहर को हर दूसरे के सामने list करता है।

अगर min और + की जगह OR और AND इस्तेमाल करें, तो यह **transitive closure** भी निकालता है (क्या i, j तक पहुँच सकता है?)।

---

## 14. Zero-one BFS

📄 उदाहरण: `examples/14_zero_one_bfs.c`

जब हर weight 0 या 1 हो, **deque** इस्तेमाल करें। 0-edge पर relax करना **front** पर push करता है, और 1-edge पर
**back** पर। Deque में कभी दो से ज़्यादा distance मान नहीं होते, d और d+1, क्रम में। यह ठीक वही
क्रम है जो Dijkstra इस्तेमाल करता, पर हर कदम O(1) है। कुल: **O(V + E)**।

> 🏠 **असल ज़िंदगी का उदाहरण:** maze जहाँ चलना free है और दीवार तोड़ने की लागत 1 है ("सबसे कम दीवारें तोड़नी")।
> या metro map जहाँ सफ़र free है और line बदलने की लागत 1 है।

---

## 15. DAG paths

📄 उदाहरण: `examples/18_dag_paths.c`

DAG में, vertices को **topological order** में process करें और हर vertex की out-edges एक बार relax करें। यह **O(V + E)** है,
यह **ऋणात्मक** weights के साथ चलता है, और `min` की जगह `max` के साथ **सबसे लंबा** path देता है। (General graph में,
सबसे लंबा path NP-hard है।)

> 🏠 **असल ज़िंदगी का उदाहरण: project planning (CPM/PERT)।** Tasks की durations और prerequisites हैं। पूरा
> project सबसे जल्दी कब ख़त्म हो सकता है यह task DAG का **सबसे लंबा** path है। उस path के tasks **critical** हैं:
> उनमें से किसी में भी देरी करें और पूरा project खिसक जाता है। उदाहरण 18 में, design (3) → build (4) → test (2) = 9 दिन।

---

# भाग C — Spanning trees

## 16. Minimum spanning tree

📄 उदाहरण: `examples/11_kruskal_mst.c`, `examples/12_prim_mst.c`

**Spanning tree** सभी V vertices को V−1 edges और बिना cycles के जोड़ता है। **Minimum** spanning tree (MST)
सबसे कम कुल weight वाला है।

> 🏠 **असल ज़िंदगी का उदाहरण:** सबसे कम कुल लंबाई से हर गाँव को जोड़ने के लिए fibre cable, पानी के pipe या सड़कें बिछाना।
> या factory floor पर हर sensor को wire करने का सबसे सस्ता तरीका।

| | Kruskal | Prim |
|--|---------|------|
| विचार | edges sort करें; हर वह edge लें जो **दो अलग components** को जोड़े (DSU) | **एक tree** बढ़ाएँ; उससे निकलने वाली सबसे सस्ती edge जोड़ें (heap) |
| लागत | O(E log E) | heap के साथ O(E log V), ऐरे के साथ O(V²) |
| किसके लिए best | sparse graphs, edge lists | dense graphs, complete graphs (plane में बिंदु) |

```mermaid
flowchart TD
    A["edges को weight से sort करें"] --> B["अगली सबसे हल्की edge (u, v) लें"]
    B --> C{"find(u) == find(v)?"}
    C -- "हाँ: cycle बनेगी" --> B
    C -- नहीं --> D["MST में जोड़ें<br/>unite(u, v)"]
    D --> E{"V - 1 edges ले लीं?"}
    E -- नहीं --> B
    E -- हाँ --> F["हो गया"]
```

**Greedy क्यों काम करता है (cut property):** vertices को किन्हीं भी दो groups में बाँटें। उनके बीच पार जाने वाली
सबसे हल्की edge लेना हमेशा सुरक्षित है। Kruskal और Prim दोनों सिर्फ़ ऐसी ही edges लेते हैं।

- अगर graph disconnected है, आपको एक **forest** मिलता है: Kruskal V−1 से कम edges के साथ ख़त्म होता है।
- **Clustering:** Kruskal को k−1 edges पहले रोक दें और आपके पास k clusters हैं।
- **कुल** MST weight unique है, तब भी जब कई अलग trees उसे पाते हैं।

---

# भाग D — Graph की बनावट

## 17. Strongly connected components

📄 उदाहरण: `examples/15_scc.c`

Directed graph में, **SCC** एक maximal group है जहाँ हर vertex हर दूसरे तक पहुँच सकता है।
हर SCC को एक vertex में दबाएँ और जो बचता है वह हमेशा एक **DAG** है (*condensation*)।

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

- **Kosaraju:** (1) DFS और finish order record करें; (2) हर edge उलटें; (3) उल्टे graph पर
  घटते finish order में DFS। हर DFS tree एक SCC है।
- **Tarjan:** `low[u]` के साथ एक DFS, u के subtree से अब भी stack पर मौजूद vertices के द्वारा
  पहुँचने लायक सबसे छोटा discovery time। जब `low[u] == tin[u]`, stack को u तक pop करें; वे vertices एक SCC बनाते हैं।

> 🏠 **असल ज़िंदगी का उदाहरण:** websites के group जो सब एक दूसरे को link करती हैं; circular dependencies वाले software modules;
> one-way road network में कौन से शहर सब एक दूसरे तक पहुँच सकते हैं।

---

<a id="18-bridges-and-articulation-points"></a>
## 18. Bridges और articulation points

📄 उदाहरण: `examples/16_bridges_articulation.c`

- **Bridge:** ऐसी edge जिसे हटाने से graph disconnect हो जाता है।
- **Articulation point (cut vertex):** ऐसा vertex जिसे हटाने से graph disconnect हो जाता है।

दोनों `tin[]` और `low[]` के साथ एक DFS से आते हैं (Tarjan का low-link):

| शर्त | अर्थ |
|-----------|---------|
| `low[v] > tin[u]` वाली tree edge u–v | **bridge**: v के subtree में कुछ भी v के ऊपर वापस नहीं चढ़ सकता |
| non-root u जिसका child v हो जहाँ `low[v] >= tin[u]` | u एक **articulation point** है |
| 2 या ज़्यादा children वाला DFS root | root articulation point है |

जिस edge से आए उसे **edge id से** छोड़ें (`e ^ 1`), ताकि parallel edges सही सँभाली जाएँ।

> 🏠 **असल ज़िंदगी का उदाहरण:** failure के single points। "अगर यह पुल गिर गया, गाँव कट जाएगा।"
> "अगर यह router fail हुआ, आधा office internet खो देगा।"

---

## 19. Euler paths

📄 उदाहरण: `examples/17_euler_path.c`

**Euler path** **हर edge ठीक एक बार** इस्तेमाल करता है। Euler **circuit** वहीं ख़त्म भी होता है जहाँ शुरू हुआ।

| Graph | Circuit तब मौजूद जब | Path तब मौजूद जब |
|-------|---------------------|------------------|
| undirected | हर degree सम है | ठीक 0 या 2 vertices की degree विषम है |
| directed | हर जगह in = out | एक vertex का out − in = 1 (start), एक का in − out = 1 (end), बाकी सब balanced |

दोनों मामलों में, edges वाला हर vertex एक ही connected टुकड़े में भी होना चाहिए।

**Hierholzer का एल्गोरिदम:** unused edges पर तब तक चलें जब तक अटक न जाएँ। पीछे हटते समय हर vertex लिखें
(post-order), फिर अंत में list उलटें। अटकना और पीछे हटना अपने आप छोटे
side loops को main route में जोड़ देता है। O(E)।

> 🏠 **असल ज़िंदगी का उदाहरण:** Euler की Königsberg bridges पहेली (1736), जिसने graph theory शुरू की; pen उठाए बिना
> figure बनाना; postman या snow-plough का route जो हर सड़क एक बार cover करे।

---

## 20. State-space search

कई पहेलियाँ ऐसे graph पर BFS हैं जो आप **कभी explicitly नहीं बनाते**:
- **vertex** एक *state* है (lock combination, board position, (cell, इकट्ठी keys), (node, visited bitmask))
- **edge** दो states के बीच एक *move* है

| प्रश्न | State | BFS क्या देता है |
|---------|-------|-----------|
| 4-wheel lock खोलना | "0000" … "9999" (10⁴ states) | सबसे कम turns |
| word ladder | एक शब्द | सबसे कम single-letter बदलाव |
| सभी nodes visit करने वाला shortest path | (node, visited nodes का mask) | सबसे कम कदम |
| keys और doors वाला grid | (r, c, रखी keys) | सबसे कम moves |

States की संख्या इतनी छोटी रखें कि "visited" flags के ऐरे में fit हो, और हर state को integer की तरह encode करें।

---

<a id="21-recognising-graph-problems"></a>
## 21. Graph प्रश्न पहचानना

```mermaid
flowchart TD
    P["प्रश्न"] --> A{"चीज़ें + जोड़ी-जोड़ी रिश्ते?<br/>(शहर/सड़कें, लोग/दोस्त,<br/>tasks/dependencies, cells/moves)"}
    A -- हाँ --> G["यह एक GRAPH है"]
    G --> B{"क्या पूछा गया है?"}
    B -- "connected? groups?" --> B1["DFS/BFS components या DSU"]
    B -- "सबसे कम कदम" --> B2["BFS (कई starts हों तो multi-source)"]
    B -- "सबसे सस्ता रास्ता" --> B3["Dijkstra / 0-1 BFS / Bellman-Ford"]
    B -- "prerequisites के साथ क्रम" --> B4["topological sort"]
    B -- "दो groups / teams" --> B5["bipartite check"]
    B -- "सबको min लागत पर जोड़ें" --> B6["MST"]
    B -- "failure का single point" --> B7["bridges / articulation"]
    B -- "आपस में पहुँचने वाले groups" --> B8["SCC"]
    B -- "हर edge एक बार इस्तेमाल करें" --> B9["Euler path"]
```

---

<a id="22-summary-and-common-bugs"></a>
## 22. सारांश और आम bugs

| एल्गोरिदम | समय | टिप्पणी |
|-----------|------|-------|
| BFS / DFS | O(V + E) | unweighted हो तो shortest path (BFS) |
| topological sort | O(V + E) | Kahn का cycles भी पकड़ता है |
| union-find | ≈ हर op O(1) | path compression + union by size |
| Dijkstra (heap) | O((V + E) log V) | सिर्फ़ ऋणेतर weights |
| Bellman-Ford | O(V E) | ऋणात्मक weights, ऋणात्मक cycles खोजता है |
| Floyd-Warshall | O(V³) | सभी जोड़ियाँ |
| 0-1 BFS | O(V + E) | weights 0 या 1 |
| DAG shortest/longest | O(V + E) | topological order + relax |
| Kruskal / Prim | O(E log E) / O(E log V) | MST |
| Kosaraju / Tarjan | O(V + E) | SCCs |
| bridges / articulation | O(V + E) | low-link |
| Hierholzer | O(E) | Euler path |

| Bug | सुधार |
|-----|-----|
| BFS dequeue करते समय visited mark करता है | enqueue करते समय mark करें |
| undirected graph जिसमें हर edge सिर्फ़ एक बार रखी | दोनों दिशाएँ जोड़ें |
| directed cycle check किसी भी visited vertex को cycle मानता है | सिर्फ़ **gray** (on-stack) vertex मतलब cycle |
| undirected DFS में parent **vertex** छोड़ना | आने वाली **edge id** छोड़ें, ताकि parallel edges गिनें |
| ऋणात्मक weights के साथ Dijkstra | Bellman-Ford, या DAG relaxation |
| Dijkstra में पुरानी heap entries न छोड़ना | `if (d > dist[u]) continue;` |
| `INF + w` overflow होता है | जोड़ने से पहले `dist[u] != INF` जाँचें; 2⁶⁰ जैसा `long long` INF इस्तेमाल करें |
| Floyd-Warshall जिसमें k सबसे बाहर नहीं | k outer loop होना चाहिए |
| disconnected हिस्से भूलना | **सभी** vertices को start points की तरह loop करें |
| 10⁶-vertex path पर recursive DFS | iterative DFS |
| path compression या union by size के बिना DSU | दोनों जोड़ें |

---

<a id="23-phase-10-checklist"></a>
## 23. Phase 10 चेकलिस्ट

- [ ] Graph शब्दावली समझाएँ; matrix, adjacency list और edge list में से चुनें
- [ ] Distances और path rebuilding के साथ BFS, और grids पर multi-source BFS implement करें
- [ ] DFS recursively और iteratively implement करें; connected components गिनें
- [ ] Undirected graphs (edge id) और directed graphs (तीन रंग) में cycles पकड़ें
- [ ] Kahn के एल्गोरिदम और DFS से topological sort; असंभव क्रम पकड़ें
- [ ] जाँचें graph bipartite है या नहीं
- [ ] Path compression और union by size के साथ union-find implement करें
- [ ] सही shortest-path एल्गोरिदम चुनें; Dijkstra, Bellman-Ford, Floyd-Warshall, 0-1 BFS, DAG relaxation implement करें
- [ ] Kruskal और Prim implement करें, और cut property समझाएँ
- [ ] SCCs (Kosaraju या Tarjan), bridges और articulation points खोजें
- [ ] Hierholzer के एल्गोरिदम से Euler path खोजें
- [ ] पहेली को states पर BFS की तरह model करें
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 11 — Greedy & divide and conquer।
