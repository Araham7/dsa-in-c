# Phase 9 — Trees

> **এই phase-এর লক্ষ্য:** সবচেয়ে গুরুত্বপূর্ণ non-linear data structure-এ দক্ষ হও, pure C-তে।
> তুমি binary tree আর সেগুলো traverse করার প্রতিটি উপায় শিখবে, তারপর binary search tree (BST) আর সেগুলো
> কীভাবে balanced রাখতে হয় (AVL)। তারপর আসে **heap** (priority queue), **trie** (prefix tree), আর
> দুটি range-query-র পরিশ্রমী ঘোড়া: **segment tree** আর **Fenwick tree**। Tree-তেই
> recursion (Phase 4)-এর আসল লাভ মেলে।
>
> **আনুমানিক সময়:** 2.5–3 সপ্তাহ (এটি সবচেয়ে বড় phase; অংশ A → E-তে ভাগ করে নাও)
>
> **পূর্বশর্ত:** Phase 4 (recursion), Phase 6 (pointer, linked list), Phase 7 (stack, queue, BFS)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-09-trees/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান + tree_util.h (ভাগ করা helper), সব যাচাই করা
└── Makefile             <- make / make test / make clean
```

`solutions/tree_util.h` তোমাকে দেয় `Node`, `new_node`, `tree_free`, `tree_from_level` (LeetCode-এর মতো
`{3, 9, 20, NIL, NIL, 15, 7}` থেকে tree বানাও), `tree_print`, আর পরীক্ষার জন্য random tree generator।
এটি আগে পড়ো।

---

<a id="table-of-contents"></a>
## সূচিপত্র

**অংশ A — Binary tree**
1. [Tree কী?](#1-what-is-a-tree)
2. [C-তে binary tree](#2-binary-trees-in-c)
3. [Recursive pattern](#3-the-recursive-pattern)
4. [Traversals: pre, in, post, level](#4-traversals)
5. [Recursion ছাড়া traversal (আর Morris)](#5-iterative-traversals)
6. [Tree বানানো আর serialise করা](#6-building-and-serialising)
7. ["একটি ফেরত দাও, অন্যটি record করো": diameter, path sum](#7-return-one-record-another)
8. [Lowest common ancestor](#8-lowest-common-ancestor)

**অংশ B — Binary search tree**

9. [BST: search আর insert](#9-bst-search-and-insert)
10. [BST delete](#10-bst-delete)
11. [ক্রম query: k-তম, floor, ceil, range](#11-order-queries)
12. [Balance কেন জরুরি](#12-why-balance-matters)
13. [AVL tree আর rotation](#13-avl-trees)

**অংশ C — Heap**

14. [অ্যারেতে binary heap](#14-binary-heap)
15. [Heap-এর প্রয়োগ](#15-heap-applications)

**অংশ D — Trie**

16. [Trie (prefix tree)](#16-trie)

**অংশ E — Range query**

17. [Segment tree](#17-segment-tree)
18. [Lazy propagation](#18-lazy-propagation)
19. [Fenwick tree (BIT)](#19-fenwick-tree)
20. [কোন range structure?](#20-which-range-structure)

**অংশ F — আরও আকার**

21. [N-ary tree আর expression tree](#21-n-ary-and-expression-trees)
22. [সারসংক্ষেপ আর সাধারণ bug](#22-summary-and-common-bugs)
23. [Phase 9 চেকলিস্ট](#23-phase-9-checklist)

---

# অংশ A — Binary tree

<a id="1-what-is-a-tree"></a>
## 1. Tree কী?

> **Tree** হলো **edge** দিয়ে যুক্ত **node**-এর একটি set, যাতে একটি বিশেষ node থাকে যাকে **root** বলে।
> অন্য প্রতিটি node-এর ঠিক **একটি parent** থাকে, আর **কোনো cycle নেই**।

> 🏠 **বাস্তব জীবনের উদাহরণ:** বংশতালিকা, কোম্পানির org chart (root-এ CEO), বা তোমার
> laptop-এর folder (root-এ `C:\`, leaf-এ file)।

```mermaid
flowchart TD
    R["A (root, depth 0)"] --> B["B (depth 1)"]
    R --> C["C (depth 1)"]
    B --> D["D (leaf)"]
    B --> E["E"]
    C --> F["F (leaf)"]
    E --> G["G (leaf, depth 3)"]
```

| শব্দ | অর্থ (ওপরের tree-এর জন্য) |
|------|------------------------------|
| root | সবার ওপরের node, parent ছাড়া (A) |
| parent / child | B হলো D আর E-এর parent |
| siblings | একই parent-এর children (D, E) |
| leaf | children ছাড়া node (D, F, G) |
| internal node | অন্তত একটি child আছে (A, B, C, E) |
| node-এর depth | root থেকে edge (G-এর depth = 3) |
| tree-এর height | দীর্ঘতম root-to-leaf path। এই course-এ: **node**-এ গোনা হয় (এখানে 4), আর ফাঁকা tree = 0। কিছু বই edge গোনে; সবসময় যাচাই করো। |
| subtree | একটি node তার সব descendant-সহ |
| ancestor / descendant | A হলো G-এর ancestor; G হলো A-এর descendant |

**n node-এর tree-তে n − 1টি edge** থাকে (root বাদে প্রতিটি node-এর parent পর্যন্ত একটি edge)।

---

<a id="2-binary-trees-in-c"></a>
## 2. C-তে binary tree

📄 উদাহরণ: `examples/01_binary_tree_basics.c`

**Binary tree** হলো যেখানে প্রতিটি node-এর সর্বোচ্চ দুটি child, **left** আর **right**।

```c
typedef struct Node {
    int val;
    struct Node *left, *right;    // NULL = child নেই
} Node;
```

| আকার | অর্থ | n node-এ height |
|-------|---------|--------------------|
| **full** | প্রতিটি node-এর 0 বা 2টি child | — |
| **complete** | প্রতিটি level ভরা, হয়তো শেষটি বাদে, যা বাঁ থেকে ভরে | ⌊log₂ n⌋ + 1 |
| **perfect** | সব leaf একই depth-এ (2^h − 1টি node) | log₂(n+1) |
| **balanced** | প্রতিটি node-এর দুই subtree height-এর পার্থক্য সর্বোচ্চ 1 | O(log n) |
| **degenerate** | প্রতিটি node-এর একটি child, তাই আসলে linked list | n |

Height গতি ঠিক করে: বেশিরভাগ tree অপারেশনের খরচ **O(height)**। Balanced tree-তে এটি O(log n)
আর chain-এ O(n)। উদাহরণ 01 দেখায় plain BST-তে 10টি sorted key insert করলে height 10-এর
chain তৈরি হয়।

---

<a id="3-the-recursive-pattern"></a>
## 3. Recursive pattern

Tree recursively সংজ্ঞায়িত: *tree হয় ফাঁকা, নয়তো একটি node যার একটি left tree আর একটি right tree আছে*।
তাই প্রায় প্রতিটি tree function-এর একই তিনটি লাইন:

```c
int f(Node *t) {
    if (t == NULL) return BASE;                 // ফাঁকা tree-এর উত্তর
    int a = f(t->left), b = f(t->right);        // subtree-এর জন্য recursion-এ ভরসা করো
    return COMBINE(t->val, a, b);               // এই node-এর উত্তর বানাও
}
```

| Function | BASE | COMBINE |
|----------|------|---------|
| size | 0 | 1 + a + b |
| height | 0 | 1 + max(a, b) |
| sum | 0 | val + a + b |
| leaf গোনো | 0 | (child নেই) ? 1 : a + b |
| mirror / invert | NULL | child swap করো |
| equal(s, t) | দুটোই NULL? | একই val && equal(lefts) && equal(rights) |

> 🏠 **বাস্তব জীবনের উদাহরণ:** "CEO-র অধীনে কতজন কাজ করে?" প্রতিটি direct report-কে জিজ্ঞেস করো তার অধীনে
> *কতজন* কাজ করে, উত্তর যোগ করো, তারপর প্রতিটি report-এর জন্য 1 যোগ করো। কাউকে পুরো কোম্পানি দেখতে হয় না।

> ⚠️ **Tree post-order-এ free করো** (আগে child, তারপর node)। আগে parent free করলে
> তার child-দের কাছে আর পৌঁছাতে পারবে না।

---

<a id="4-traversals"></a>
## 4. Traversal

📄 উদাহরণ: `examples/02_traversals.c`

```mermaid
flowchart TD
    F["F"] --> B["B"]
    F --> G["G"]
    B --> A["A"]
    B --> D["D"]
    G --> GX[" "]
    G --> I["I"]
    D --> C["C"]
    D --> E["E"]
    I --> H["H"]
    I --> IX[" "]
    style GX fill:none,stroke:none
    style IX fill:none,stroke:none
```

| Traversal | ক্রম | ফল | সাধারণ ব্যবহার |
|-----------|-------|--------|-------------|
| **pre-order** | Node, Left, Right | F B A D C E G I H | tree copy বা serialise করো; folder listing print করো |
| **in-order** | Left, Node, Right | A B C D E F G H I | **BST sorted ক্রমে** |
| **post-order** | Left, Right, Node | A C E D B H I G F | tree free করো; size আর height বের করো; expression evaluate করো |
| **level order** | depth ধরে ধরে (BFS) | F B G A D I C E H | level অনুযায়ী print; shortest depth; right-side view |

তিনটি depth-first traversal-এ পার্থক্য শুধু **visit লাইন কোথায়**:

```c
void dfs(Node *t) {
    if (!t) return;
    /* এখানে visit -> PRE-order  */
    dfs(t->left);
    /* এখানে visit -> IN-order   */
    dfs(t->right);
    /* এখানে visit -> POST-order */
}
```

**Level order** একটি **queue** (Phase 7) ব্যবহার করে। একবারে একটি level সামলাতে প্রতিটি level-এর শুরুতে
queue size পড়ো। Zigzag order, right-side view আর level average-এর পেছনে এই কৌশল।

> 🏠 **বাস্তব জীবনের উদাহরণ:** বইয়ের সূচিপত্র পড়া pre-order: অধ্যায়, তারপর তার section,
> তারপর পরের অধ্যায়। পরীক্ষার ফল আগে পুরো স্কুলে, তারপর ক্লাসে, তারপর section-এ ঘোষণা করা level order।

---

<a id="5-iterative-traversals"></a>
## 5. Iterative traversal

📄 উদাহরণ: `examples/03_iterative_traversals.c`

Recursion depth tree height-এর সমান। 1,000,000 node-এর degenerate tree-তে এটি
call stack crash করায়, আর embedded system-এ প্রায়ই মাত্র কয়েক KB stack থাকে। প্রতিটি traversal
এর বদলে একটি **explicit stack** দিয়ে করা যায়:

```mermaid
flowchart TD
    S["cur = root"] --> L{"cur != NULL?"}
    L -- হ্যাঁ --> P["cur push করো<br/>cur = cur->left"]
    P --> L
    L -- না --> E{"stack ফাঁকা?"}
    E -- হ্যাঁ --> D["শেষ"]
    E -- না --> V["cur = pop<br/>VISIT cur<br/>cur = cur->right"]
    V --> L
```

- **Pre-order**: pop, visit, **right** child push করো তারপর **left** (যাতে left আগে বেরোয়)।
- **Post-order**: একটি stack আর একটি `last_visited` pointer। Node visit করো শুধু তার right subtree শেষ হলে।
- **Morris in-order** **O(1) বাড়তি মেমরি** ব্যবহার করে। Left-এ যাওয়ার আগে in-order predecessor-এর
  ফাঁকা `right` pointer-কে বর্তমান node-এর দিকে নির্দেশ করায় (একটি "thread")। সেই thread দিয়ে
  ফিরে এলে সেটি সরিয়ে দেয়। Tree ঠিক আগের মতোই থাকে।

> ⚠️ উদাহরণ 03 থেকে শিক্ষা: প্রথম সংস্করণ তার stack-এর আকার **recursive** `tree_size()` দিয়ে নির্ধারণ করেছিল,
> আর সেটি 200,000-node chain-এ crash করেছিল। ঠিক এটাই সে এড়াতে চাইছিল। বাড়ন্ত stack ব্যবহার করো।

---

<a id="6-building-and-serialising"></a>
## 6. বানানো আর serialise করা

📄 উদাহরণ: `examples/04_build_from_traversals.c`, `examples/15_serialize_tree.c`

**Pre-order + in-order থেকে** (distinct মান):
1. প্রথম pre-order মান হলো **root**।
2. In-order sequence-এ root খোঁজো। তার বাঁয়ের সব left subtree, ডানের সব right subtree।
3. দুই দিকে recurse করো। মান → index lookup table এটিকে O(n) করে।

```
pre = 3 9 20 15 7        root = 3
in  = 9 | 3 | 15 20 7    left = {9}, right = {15, 20, 7}
```

একা একটি traversal আকার ঠিক করতে পারে না, কারণ অনেক tree-এর একই pre-order। **Null marker-সহ**
pre-order পারে, আর এভাবেই tree-কে text-এ **serialise** করো:

```
        1
       / \        "1 2 # # 3 4 # # 5 # #"
      2   3
         / \
        4   5
```

আবার পড়তে লেখার মতোই recursion লাগে: একটি token পড়ো; `#` মানে NULL; নইলে একটি node বানাও,
তার left subtree পড়ো, তারপর right subtree।

---

<a id="7-return-one-record-another"></a>
## 7. একটি ফেরত দাও, অন্যটি record করো

📄 উদাহরণ: `examples/18_diameter_path_sum.c`

কিছু উত্তর এমন path নিয়ে যা কোনো node **দিয়ে যায়** আর সেখানে বাঁকে। এমন path
parent-কে ফেরত দেওয়া যায় না, কারণ parent শুধু **নিচে** যাওয়া path বাড়াতে পারে। তাই প্রতিটি call দুটি কাজ করে:

```mermaid
flowchart LR
    C["node t-তে call"] --> L["l = result(left)<br/>r = result(right)"]
    L --> R["global best-এ RECORD:<br/>t-তে বাঁকা path<br/>(l আর r ব্যবহার করে)"]
    L --> T["parent-কে RETURN:<br/>t থেকে নিচে যাওয়া best path<br/>(l, r-এর max ব্যবহার করে)"]
```

| সমস্যা | Record | Return |
|---------|--------|--------|
| diameter (edges) | `l + r` | `1 + max(l, r)` (height) |
| max path sum | `val + max(0,l) + max(0,r)` | `val + max(0, max(l, r))` |
| দীর্ঘতম একই-মান path | একই মানের দুই বাহু | লম্বা বাহু |
| balanced? | (fail যদি \|l − r\| > 1) | height, বা "unbalanced"-এর জন্য −1 |

এটি এক pass আর O(n)। Naive পদ্ধতি ("প্রতিটি node-এ height বের করো") O(n²)।

---

## 8. Lowest common ancestor

📄 উদাহরণ: `examples/14_lca.c`

u আর v-এর **LCA** হলো গভীরতম node যার subtree-তে দুটোই আছে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** দুজন কর্মীর নিকটতম common boss; `/home/user/a.txt` আর
> `/home/user/docs/b.txt`-এর common parent folder, যা `/home/user`; দুটি git branch-এর merge base।

- **Binary tree-তে একটি query:** recurse করো। এই node u বা v হলে ফেরত দাও। Left আর right recursive
  call দুটোই কিছু পেলে এই node-ই LCA। নইলে যে দিকে কিছু পাওয়া গেছে সেটি ওপরে পাঠাও। O(n)।
- **BST-তে একটি query:** root থেকে নিচে চলো। দুটো key ছোট হলে left-এ যাও; দুটো বড় হলে
  right-এ যাও; নইলে পেয়ে গেছ। O(height)।
- **অনেক query:** **binary lifting** ব্যবহার করো। `up[j][x]` = x-এর 2ʲ-তম ancestor রাখো। গভীর node-কে
  একই depth পর্যন্ত তোলো, তারপর দুটি node-কে অবরোহী power of two-তে লাফাও যতক্ষণ আলাদা থাকে। প্রতি query O(log n)।

---

# অংশ B — Binary search tree

<a id="9-bst-search-and-insert"></a>
## 9. BST search আর insert

📄 উদাহরণ: `examples/05_bst_basics.c`

> **BST নিয়ম:** **প্রতিটি** node-এর জন্য left subtree-র সব key node-এর চেয়ে ছোট, আর
> right subtree-র সব বড়। তাই in-order traversal key **sorted** দেয়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** "বেশি না কম" সংখ্যা-অনুমানের খেলা। প্রতিটি উত্তর এক দিক বাদ দেয়,
> যা tree হিসেবে রাখা binary search (Phase 5)।

```mermaid
flowchart TD
    S["t = root"] --> N{"t == NULL?"}
    N -- হ্যাঁ --> NF["পাওয়া যায়নি<br/>(insert এখানে যাবে)"]
    N -- না --> Q{"key vs t->val"}
    Q -- "সমান" --> F["পাওয়া গেছে"]
    Q -- "ছোট" --> GL["t = t->left"]
    Q -- "বড়" --> GR["t = t->right"]
    GL --> N
    GR --> N
```

Search, insert, min (যতক্ষণ পারো left-এ যাও) আর max (right-এ যাও) সব **O(height)**।
Duplicate-এর নীতি আগে ঠিক করো: উপেক্ষা করো, প্রতি node-এ গণনা রাখো, বা সবসময় right-এ পাঠাও।

---

## 10. BST delete

```mermaid
flowchart TD
    D["node z delete করো"] --> C{"কতগুলো child?"}
    C -- "0 (leaf)" --> A["শুধু সরাও"]
    C -- "1" --> B["তার child তার জায়গা নেয়"]
    C -- "2" --> S["SUCCESSOR s খোঁজো<br/>(z-এর right subtree-র ক্ষুদ্রতম key)"]
    S --> S2["s-এর key z-এ copy করো"]
    S2 --> S3["right subtree থেকে s delete করো<br/>(s-এর left child নেই: case 0 বা 1)"]
```

```
delete 50:      50                60
               /  \              /  \
             30    70    ->    30    70
                  /  \                 \
                60    80                80
```

Delete recursively এমনভাবে লেখো যাতে এটি **subtree-র নতুন root ফেরত দেয়**: `t->left = del(t->left, key)`।
তখন কখনো parent pointer বা root-এর জন্য বিশেষ ক্ষেত্র লাগে না।

---

<a id="11-order-queries"></a>
## 11. ক্রম query

📄 উদাহরণ: `examples/06_bst_queries.c`

এগুলো এমন প্রশ্ন যার উত্তর **hash table দিতে পারে না** (Phase 8), কিন্তু BST O(height)-এ দেয়:

| Query | ভাবনা |
|-------|------|
| এটি কি valid BST? | অনুমোদিত পরিসর `(lo, hi)` নিচে পাঠাও; left child পায় `(lo, val)`, right পায় `(val, hi)` |
| k-তম ক্ষুদ্রতম | in-order walk, k-তম visit-এ থামো (বা O(height)-এর জন্য subtree size রাখো) |
| floor(x): বৃহত্তম key ≤ x | right-এ গেলে একটি প্রার্থী মনে রাখে, left-এ গেলে নয় |
| ceil(x): ক্ষুদ্রতম key ≥ x | আয়না প্রতিবিম্ব |
| [lo, hi]-এ key | val ≤ lo হলে left subtree বাদ, আর val ≥ hi হলে right |
| node-এর successor | তার right subtree-র ন্যূনতম, নইলে নিকটতম ancestor যেখানে left-এ গিয়ে পৌঁছেছ |

> ⚠️ **চিরাচরিত validation bug:** node-কে শুধু তার নিজের child-দের সাথে যাচাই করা। Tree
> `10 → (5, 15 → (6, 20))`-এ 6, 15-এর left child হিসেবে ঠিক, কিন্তু সেটি 10-এর **right** subtree-তে
> আর 6 < 10। bound পুরো tree-তে নিচে পাঠাতে হবে।

---

<a id="12-why-balance-matters"></a>
## 12. Balance কেন জরুরি

| Insert ক্রম | Plain BST height (n = 100,000) |
|--------------|-------------------------------|
| random | প্রায় 50 (প্রত্যাশিত ≈ 2.99 log₂ n) |
| **sorted** | **100,000** (একটি linked list; প্রতিটি অপারেশন O(n)) |
| AVL, যেকোনো ক্রম | **17** (≤ 1.44 log₂ n, নিশ্চিত) |

আসল ডেটা প্রায়ই প্রায়-sorted: timestamp, ID, sensor reading। এতে plain BST
**বিপজ্জনক** হয়ে যায়। **Self-balancing** tree প্রতিটি পরিবর্তনের পর আকার ঠিক করে:

| Balanced tree | ভাবনা | কোথায় ব্যবহৃত |
|---------------|------|---------|
| **AVL** | subtree height-এর পার্থক্য ≤ 1; ঠিক করতে rotate | lookup-প্রধান workload |
| Red-black | রঙের নিয়ম; height ≤ 2 log₂ n; কম rotation | Linux kernel (`rbtree.h`), C++ `std::map`, Java `TreeMap` |
| B-tree / B+ tree | প্রতি node-এ অনেক key, তাই tree খুব অগভীর | database, file system |
| Treap / skip list | randomness গড়ে balanced রাখে | competitive programming, Redis |

---

<a id="13-avl-trees"></a>
## 13. AVL tree

📄 উদাহরণ: `examples/07_avl_tree.c`

প্রতিটি node তার **height** রাখে। **Balance factor** `height(left) − height(right)`, আর এটি **{−1, 0, +1}**-এ থাকতে হবে।
Insert বা delete-এর পর আবার ওপরে চলো। যেখানে balance ±2 হয়, **rotation** দিয়ে ঠিক করো:

```mermaid
flowchart LR
    subgraph Before["আগে: y-তে RIGHT rotate"]
        Y["y"] --> X["x"]
        Y --> C1["C"]
        X --> A1["A"]
        X --> B1["B"]
    end
    subgraph After["পরে"]
        X2["x"] --> A2["A"]
        X2 --> Y2["y"]
        Y2 --> B2["B"]
        Y2 --> C2["C"]
    end
    Before --> After
```

In-order sequence `A x B y C` বদলায় না, তাই tree এখনো valid BST, আর শুধু 3টি pointer বদলায়।

| ক্ষেত্র | বাড়তি height কোথায় | সমাধান |
|------|---------------------------|-----|
| **LL** | left child-এর left subtree | node-এ right rotate করো |
| **RR** | right child-এর right subtree | left rotate করো |
| **LR** | left child-এর **right** subtree | child-এ left rotate, তারপর node-এ right |
| **RL** | right child-এর **left** subtree | child-এ right rotate, তারপর node-এ left |

```c
static AVL *rebalance(AVL *t) {
    fix_height(t);
    if (balance(t) > 1)  { if (balance(t->left)  < 0) t->left  = rot_left(t->left);   return rot_right(t); }
    if (balance(t) < -1) { if (balance(t->right) > 0) t->right = rot_right(t->right); return rot_left(t);  }
    return t;
}
```

প্রতিটি recursive insert বা delete থেকে ওপরে ফেরার সময় `rebalance` call করো। উদাহরণ 07
1..100,000 sorted ক্রমে insert করে আর height **17**। Checker BST ক্রম, রাখা height আর
প্রতিটি node-এর balance factor যাচাই করে।

---

# অংশ C — Heap

## 14. Binary heap

📄 উদাহরণ: `examples/08_binary_heap.c`

**Min-heap** হলো একটি **complete** binary tree যেখানে প্রতিটি parent ≤ তার child, তাই ক্ষুদ্রতম উপাদান সবসময় root-এ।
Complete বলে এটি কোনো pointer ছাড়াই সাধারণ **অ্যারেতে** আঁটে:

```
index:   0   1   2   3   4   5
value: [ 1 | 3 | 2 | 5 | 9 | 8 ]       parent(i) = (i−1)/2
                                        left(i)   = 2i+1
        1                               right(i)  = 2i+2
      /   \
     3     2
    / \   /
   5   9 8
```

```mermaid
flowchart TD
    P["push(x): x-কে a[n]-এ রাখো, n++"] --> U{"x < parent?"}
    U -- হ্যাঁ --> S["parent-এর সাথে swap<br/>(sift UP)"]
    S --> U
    U -- না --> D1["শেষ: O(log n)"]
    Q["pop(): উত্তর = a[0]<br/>a[0] = a[n-1], n--"] --> W{"ছোট child-এর<br/>চেয়ে বড়?"}
    W -- হ্যাঁ --> T["ছোট child-এর সাথে swap<br/>(sift DOWN)"]
    T --> W
    W -- না --> D2["শেষ: O(log n)"]
```

| অপারেশন | খরচ |
|-----------|------|
| peek min | O(1) |
| push / pop | O(log n) |
| অ্যারে **heapify** করা (শেষ parent থেকে index 0 পর্যন্ত sift down) | **O(n)**, O(n log n) নয়: বেশিরভাগ node নিচের কাছে আর অল্পই sift হয় |
| heapsort (max-heap, max-কে শেষে swap, পুনরাবৃত্তি) | O(n log n), in place, stable নয় |

> 🏠 **বাস্তব জীবনের উদাহরণ:** হাসপাতালের emergency room। সবচেয়ে জরুরি রোগী পরের জন, যখনই আসুক।
> সর্বোচ্চ priority-র task বাছা operating-system scheduler-ও এভাবেই কাজ করে।

Heap sorted **নয়**। শুধু ন্যূনতম দ্রুত পাওয়া যায়। যেকোনো মান খোঁজা এখনো O(n)।

---

<a id="15-heap-applications"></a>
## 15. Heap-এর প্রয়োগ

📄 উদাহরণ: `examples/09_heap_applications.c`

| সমস্যা | Heap কৌশল | খরচ |
|---------|-----------|------|
| stream-এর k-টি বৃহত্তম | আকার k-এর **min**-heap রাখো; তার root হলো k-তম বৃহত্তম | O(n log k), O(k) মেমরি |
| k-টি sorted list merge করো | k-টি সামনের উপাদানের heap | O(N log k) |
| running median | নিচের অর্ধেকের জন্য **max**-heap + ওপরের অর্ধেকের জন্য **min**-heap, আকারের পার্থক্য 1-এর মধ্যে | প্রতি add O(log n), প্রতি median O(1) |
| Dijkstra, Prim (Phase 10) | সবসময় সবচেয়ে সস্তা frontier node expand করো | O(E log V) |
| scheduling / event simulation | সময় অনুযায়ী পরের event | প্রতি event O(log n) |

> 💡 C-তে কোনো `priority_queue` নেই। Max-heap হলো **negated** মানের min-heap,
> আর বাড়তি ডেটা key-তে pack করা যায় (উদাহরণ 09 মান, list id আর index একটি `long long`-এ pack করে)।

---

# অংশ D — Trie

## 16. Trie

📄 উদাহরণ: `examples/10_trie.c`

**Trie** স্ট্রিং অক্ষর ধরে ধরে রাখে। প্রতিটি node-এর 26টি পর্যন্ত child থাকে (ছোট হাতের শব্দের জন্য)
আর একটি flag যা "এখানে একটি শব্দ শেষ" চিহ্নিত করে। Prefix ভাগ করা শব্দ একটি path ভাগ করে।

```mermaid
flowchart TD
    R["root"] --> C["c"]
    R --> D["d"]
    C --> CA["a"]
    CA --> CAT["t ●"]
    CA --> CAR["r ●"]
    CAR --> CARD["d ●"]
    CAR --> CARE["e ●"]
    D --> DO["o ●"]
    DO --> DOV["v"]
    DOV --> DOVE["e ●"]
```

`●` শব্দের শেষ চিহ্নিত করে। এই trie-তে আছে cat, car, card, care, do আর dove।

| অপারেশন | খরচ |
|-----------|------|
| insert / search / starts_with | **O(শব্দের দৈর্ঘ্য)**, যত শব্দই রাখা থাকুক |
| prefix-এর শব্দ গোনো | O(prefix দৈর্ঘ্য), যদি প্রতিটি node একটি `pass` count রাখে |
| autocomplete | prefix পর্যন্ত চলো, তারপর DFS; a–z ক্রমে child বর্ণানুক্রমিক output দেয় |

> 🏠 **বাস্তব জীবনের উদাহরণ:** তোমার ফোন keyboard-এর শব্দ পরামর্শ; অভিধানের thumb index; internet router
> যা দীর্ঘতম মিলে-যাওয়া IP prefix খোঁজে (address bit-এর ওপর **binary trie**)।

মেমরিই খরচ: প্রতি node-এ 26টি pointer। বড় alphabet-এ প্রতি node-এ hash map ব্যবহার করো, বা
sorted child list। **Binary trie** (দুটি child, 0 আর 1, প্রতি bit-এ একটি level) "দুটি সংখ্যার সর্বোচ্চ XOR"
প্রতি query O(32)-এ সমাধান করে (সমস্যা 30)।

---

# অংশ E — Range query

## 17. Segment tree

📄 উদাহরণ: `examples/11_segment_tree.c`

সমস্যা: অ্যারে প্রায়ই বদলায়, আর তুমি প্রায়ই `a[l..r]`-এর যোগফল বা ন্যূনতম জানতে চাও।

| পদ্ধতি | Update | Range query |
|----------|--------|-------------|
| সাধারণ অ্যারে | O(1) | O(n) |
| prefix sums (Phase 3) | O(n) | O(1) |
| **segment tree** | **O(log n)** | **O(log n)** |

প্রতিটি node একটি segment-এর উত্তর রাখে, আর তার দুটি child সেই segment অর্ধেক করে ভাগ করে:

```mermaid
flowchart TD
    A["[0..7] sum 36"] --> B["[0..3] sum 10"]
    A --> C["[4..7] sum 26"]
    B --> D["[0..1] 3"]
    B --> E["[2..3] 7"]
    C --> F["[4..5] 11"]
    C --> G["[6..7] 15"]
    D --> H["a0=1"]
    D --> I["a1=2"]
```

এটি heap-এর মতো রাখা হয়: node `v`-এর child `2v` আর `2v+1`, root 1, আর আকার **4n**-এর অ্যারে সবসময় যথেষ্ট।

Query `[l, r]`-এর প্রতিটি node-এ তিনটি ক্ষেত্র:
1. **overlap নেই** → identity ফেরত দাও (যোগফলে 0, min-এ +∞)
2. **সম্পূর্ণ ভেতরে** → রাখা মান ফেরত দাও
3. **আংশিক** → দুটি child-কে জিজ্ঞেস করে combine করো

যেকোনো **associative** combine চলে: sum, min, max, gcd, product, XOR, এমনকি পুরো struct
(সমস্যা 38 "range-এ maximum subarray sum"-এর উত্তর দিতে প্রতি node-এ চারটি সংখ্যা রাখে)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ক্রিকেট scoreboard যাকে "over 12 থেকে over 35-এর মধ্যে রান" সঙ্গে সঙ্গে জানাতে হয়,
> যখন প্রতিটি বল score বদলাতে থাকে।

---

## 18. Lazy propagation

📄 উদাহরণ: `examples/12_segment_tree_lazy.c`

এখন সমস্যা: **[l, r]-এর প্রতিটি উপাদানে x যোগ করো**। Leaf একে একে update করলে O(n log n) লাগে।
বদলে **অলস** হও: node-এর segment সম্পূর্ণ [l, r]-এর ভেতরে থাকলে সেই node-এর sum update করো
(`sum += x × length`), `lazy[v]`-এ "+x pending" লেখো, আর **থামো**। পরে সেই node-এর নিচে যাওয়ার আগে
pending মান তার দুটি child-এ **push** করো।

```mermaid
flowchart TD
    Q["node v-তে [l, r]-এ range add x"] --> O{"overlap?"}
    O -- নেই --> N["return"]
    O -- "সম্পূর্ণ ভেতরে" --> L["sum[v] += x * len<br/>lazy[v] += x<br/>return (এখানেই থামো!)"]
    O -- আংশিক --> P["lazy[v] দুটি child-এ PUSH"]
    P --> R["left আর right recurse"]
    R --> U["sum[v] = sum[left] + sum[right]"]
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** শিক্ষিকা পুরো section-কে 5 grace marks দেন। 60টি সারি edit করার বদলে
> register-এর মলাটে "section B-র জন্য +5" লেখেন, আর একটি সারি update হয় কেউ দেখলে তবেই।

Range update আর range query দুটোই **O(log n)** হয়।

---

## 19. Fenwick tree

📄 উদাহরণ: `examples/13_fenwick_tree.c`

**Binary Indexed Tree** প্রায় দশ লাইনের code আর n+1টি int মেমরি, আর O(log n)-এ update-সহ prefix sum দেয়।
`bit[i]` (index 1 থেকে শুরু) i-তে শেষ হওয়া দৈর্ঘ্য `lowbit(i) = i & −i`-এর block-এর যোগফল রাখে:

```
i      binary   lowbit   bit[i] covers
1      0001     1        a[1]
2      0010     2        a[1..2]
4      0100     4        a[1..4]
6      0110     2        a[5..6]
8      1000     8        a[1..8]
12     1100     4        a[9..12]

prefix(13): 13 → 12 → 8 → 0     (i -= i & -i : drop the lowest set bit)
add(5, x):  5 → 6 → 8 → 16 ...  (i += i & -i : add the lowest set bit)
```

```c
void add(int i, long long x) { for (; i <= n; i += i & -i) bit[i] += x; }
long long prefix(int i)      { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
```

**Fenwick tree-এর কৌশল**
- range sum = `prefix(r) − prefix(l−1)`
- **range add, point query**: difference রাখো। `add(l, x); add(r+1, −x)`, তারপর i-তে মান `prefix(i)`।
- **inversion count**: বাঁ থেকে ডানে scan করো; প্রতিটি a[j]-এ আগের > a[j] মানগুলো `j − prefix(a[j])` হিসেবে গোনো।
  মান ছোট হতে হবে, নয়তো আগে **compressed** (distinct মান sort করে প্রতিটিকে তার rank দিয়ে বদলাও)।

---

<a id="20-which-range-structure"></a>
## 20. কোন range structure?

```mermaid
flowchart TD
    Q{"অ্যারে কি বদলায়?"} -- না --> P["PREFIX SUMS (sum)<br/>sparse table (min/max)"]
    Q -- হ্যাঁ --> O{"operation invertible?<br/>(sum, xor)"}
    O -- হ্যাঁ --> F["FENWICK TREE<br/>সবচেয়ে ছোট code"]
    O -- "না (min, max, gcd, custom)" --> S["SEGMENT TREE"]
    S --> R{"range UPDATE-ও?"}
    R -- হ্যাঁ --> L["segment tree + LAZY"]
```

---

# অংশ F — আরও আকার

<a id="21-n-ary-and-expression-trees"></a>
## 21. N-ary আর expression tree

📄 উদাহরণ: `examples/17_nary_tree.c`, `examples/16_expression_tree.c`

**N-ary tree** (যেকোনো সংখ্যক child), যেমন file system, HTML DOM, বা menu system:
- প্রতি node-এ child pointer-এর অ্যারে, বা
- **left-child, right-sibling**: শুধু `child` আর `sibling` pointer। তখন যেকোনো tree ছদ্মবেশী binary tree
  হয়ে যায়, যা C-তে আর fixed-size embedded memory pool-এ কাজের।

Folder size হলো **post-order** যোগফল, আর `tree` command-এর মতো tree print করা একটি **pre-order** walk (উদাহরণ 17)।

**Expression tree**-তে internal node-এ operator আর leaf-এ সংখ্যা থাকে। Post-order দেয় postfix (Phase 7),
pre-order দেয় prefix, আর বন্ধনী-সহ in-order দেয় infix। এটি evaluate করা একটি post-order walk।
Compiler ঠিক এটাই বানায়; একে **abstract syntax tree** বলে।

---

<a id="22-summary-and-common-bugs"></a>
## 22. সারসংক্ষেপ আর সাধারণ bug

| Structure | Search | Insert | Delete | বিশেষ ক্ষমতা |
|-----------|--------|--------|--------|---------------|
| binary tree | O(n) | — | — | hierarchy |
| BST (random input) | O(log n) avg | O(log n) avg | O(log n) avg | sorted ক্রম, floor/ceil |
| BST (sorted input) | **O(n)** | O(n) | O(n) | — |
| AVL | O(log n) | O(log n) | O(log n) | নিশ্চিত balance |
| binary heap | O(n) | O(log n) | pop-min O(log n) | O(1)-এ min, heapify O(n) |
| trie | O(L) | O(L) | O(L) | prefix queries |
| segment tree | — | point update O(log n) | — | যেকোনো associative range query |
| Fenwick tree | — | O(log n) | — | 10 লাইনে prefix sum |

| Bug | সমাধান |
|-----|-----|
| `if (!t) return ...` ভুলে যাওয়া | প্রতিটি recursive tree function ফাঁকা ক্ষেত্র দিয়ে শুরু হয় |
| child-এর আগে parent free করা | post-order-এ free করো |
| BST শুধু child-দের সাথে validate করা | `(lo, hi)` bound পাঠাও; `long long` bound ব্যবহার করো যাতে INT_MIN/INT_MAX key চলে |
| BST insert যা নতুন node হারায় | `t->left = insert(t->left, k)`, অর্থাৎ subtree root ফেরত দাও |
| হেলানো tree-তে গভীর recursion | বাড়ন্ত stack-সহ iterative সংস্করণ ব্যবহার করো |
| AVL: rotation-এর পর ভুল ক্রমে height update | যে node **নিচে** গেছে সেটি আগে update করো |
| heap index-এ এক-এর ভুল | 0-based: child 2i+1 আর 2i+2; 1-based: 2i আর 2i+1 (মিশিয়ো না) |
| segment tree অ্যারে খুব ছোট | 4n allocate করো |
| recurse-এর আগে lazy মান **push** করতে ভুলে যাওয়া | update আর query দুটোতেই push করো |
| index 0-সহ Fenwick tree | এটি 1-based; index 0-তে `i & −i` হলো 0, তাই loop কখনো শেষ হয় না |
| trie node pointer initialise করা হয়নি | `calloc` ব্যবহার করো |

---

<a id="23-phase-9-checklist"></a>
## 23. Phase 9 চেকলিস্ট

- [ ] Root, leaf, depth, height আর full/complete/perfect/balanced আকার ব্যাখ্যা করো
- [ ] 3-লাইনের recursive pattern দিয়ে size, height, sum, leaves, mirror আর equal লেখো
- [ ] Pre/in/post-order traversal recursively **আর** stack দিয়ে করো; level order queue দিয়ে (একবারে একটি level)
- [ ] Morris traversal ব্যাখ্যা করো
- [ ] Pre-order + in-order থেকে tree আবার বানাও; null marker-সহ serialise/deserialise করো
- [ ] Diameter আর max path sum-এ "একটি ফেরত দাও, অন্যটি record করো" ব্যবহার করো
- [ ] LCA recursively, BST-তে আর binary lifting দিয়ে খোঁজো
- [ ] BST search, insert, delete (3 ক্ষেত্র), validate, k-তম, floor/ceil, range implement করো
- [ ] ব্যাখ্যা করো sorted input কেন BST ভাঙে; চারটি rotation ক্ষেত্র-সহ AVL tree implement করো
- [ ] অ্যারে heap implement করো: push, pop, O(n) heapify, heapsort; k-তম বৃহত্তম, k-way merge, running median
- [ ] Prefix count, delete আর autocomplete-সহ trie implement করো; XOR-এর জন্য binary trie জানো
- [ ] Segment tree (sum/min), lazy propagation (range add), আর Fenwick tree (inversion সহ) implement করো
- [ ] Prefix sum, Fenwick, segment tree আর lazy segment tree-র মধ্যে বেছে নাও
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 10 — Graphs।
