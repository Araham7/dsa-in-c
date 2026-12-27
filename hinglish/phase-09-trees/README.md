# Phase 9 — Trees

> **Is phase ka lakshya:** sabse zaroori non-linear data structure mein maahir bano, pure C mein.
> Tum binary trees aur unhe traverse karne ka har tareeka seekhoge, phir binary search trees (BST) aur unhe
> balanced kaise rakhein (AVL). Uske baad aate hain **heaps** (priority queues), **tries** (prefix trees), aur
> do range-query ke mehnati ghode: **segment tree** aur **Fenwick tree**. Trees mein hi
> recursion (Phase 4) ka asli fayda milta hai.
>
> **Andaazan samay:** 2.5–3 hafte (yeh sabse bada phase hai; ise hisson A → E mein lo)
>
> **Zaroori pehle:** Phase 4 (recursion), Phase 6 (pointers, linked lists), Phase 7 (stacks, queues, BFS).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-09-trees/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions + tree_util.h (shared helpers), sab jaanche gaye
└── Makefile             <- make / make test / make clean
```

`solutions/tree_util.h` tumhe deta hai `Node`, `new_node`, `tree_free`, `tree_from_level` (LeetCode ki tarah
`{3, 9, 20, NIL, NIL, 15, 7}` se tree banao), `tree_print`, aur tests ke liye random tree generators.
Ise pehle padho.

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Binary trees**
1. [Tree kya hai?](#1-what-is-a-tree)
2. [C mein binary trees](#2-binary-trees-in-c)
3. [Recursive pattern](#3-the-recursive-pattern)
4. [Traversals: pre, in, post, level](#4-traversals)
5. [Bina recursion ke traversals (aur Morris)](#5-iterative-traversals)
6. [Trees banana aur serialise karna](#6-building-and-serialising)
7. ["Ek cheez return karo, doosri record karo": diameter, path sum](#7-return-one-record-another)
8. [Lowest common ancestor](#8-lowest-common-ancestor)

**Part B — Binary search trees**

9. [BST: search aur insert](#9-bst-search-and-insert)
10. [BST delete](#10-bst-delete)
11. [Kram queries: k-th, floor, ceil, range](#11-order-queries)
12. [Balance kyun zaroori hai](#12-why-balance-matters)
13. [AVL trees aur rotations](#13-avl-trees)

**Part C — Heaps**

14. [Array mein binary heap](#14-binary-heap)
15. [Heap ke upyog](#15-heap-applications)

**Part D — Tries**

16. [Trie (prefix tree)](#16-trie)

**Part E — Range queries**

17. [Segment tree](#17-segment-tree)
18. [Lazy propagation](#18-lazy-propagation)
19. [Fenwick tree (BIT)](#19-fenwick-tree)
20. [Kaunsa range structure?](#20-which-range-structure)

**Part F — Aur shapes**

21. [N-ary trees aur expression trees](#21-n-ary-and-expression-trees)
22. [Saaraansh aur aam bugs](#22-summary-and-common-bugs)
23. [Phase 9 checklist](#23-phase-9-checklist)

---

# Part A — Binary trees

<a id="1-what-is-a-tree"></a>
## 1. Tree kya hai?

> **Tree** **edges** se jude **nodes** ka ek set hai, jismein ek khaas node hota hai jise **root** kehte hain.
> Har doosre node ka theek **ek parent** hota hai, aur **koi cycles nahi** hote.

> 🏠 **Asli zindagi ka udaharan:** family tree, company ka org chart (root par CEO), ya tumhare
> laptop ke folders (root par `C:\`, leaves par files).

```mermaid
flowchart TD
    R["A (root, depth 0)"] --> B["B (depth 1)"]
    R --> C["C (depth 1)"]
    B --> D["D (leaf)"]
    B --> E["E"]
    C --> F["F (leaf)"]
    E --> G["G (leaf, depth 3)"]
```

| Shabd | Matlab (upar wale tree ke liye) |
|------|------------------------------|
| root | sabse upar ka node, bina parent ke (A) |
| parent / child | B, D aur E ka parent hai |
| siblings | same parent ke children (D, E) |
| leaf | bina children ka node (D, F, G) |
| internal node | kam se kam ek child hai (A, B, C, E) |
| node ki depth | root se edges (G ki depth = 3) |
| tree ki height | sabse lamba root-to-leaf path. Is course mein: **nodes** mein gina jaata hai (yahan 4), aur khaali tree = 0. Kuch kitaabein edges ginti hain; hamesha check karo. |
| subtree | ek node apne saare descendants ke saath |
| ancestor / descendant | A, G ka ancestor hai; G, A ka descendant hai |

**n nodes wale tree mein n − 1 edges** hote hain (root ko chhodkar har node ki apne parent tak ek edge hai).

---

<a id="2-binary-trees-in-c"></a>
## 2. C mein binary trees

📄 Udaharan: `examples/01_binary_tree_basics.c`

**Binary tree** woh hai jahan har node ke zyada se zyada do children hon, **left** aur **right**.

```c
typedef struct Node {
    int val;
    struct Node *left, *right;    // NULL = koi child nahi
} Node;
```

| Shape | Matlab | n nodes ke liye height |
|-------|---------|--------------------|
| **full** | har node ke 0 ya 2 children | — |
| **complete** | har level bhara hai shaayad aakhri ko chhodkar, jo left se bharta hai | ⌊log₂ n⌋ + 1 |
| **perfect** | saare leaves same depth par (2^h − 1 nodes) | log₂(n+1) |
| **balanced** | har node ki do subtree heights mein zyada se zyada 1 ka antar | O(log n) |
| **degenerate** | har node ka ek child, to yeh asal mein linked list hai | n |

Height speed tay karti hai: zyadatar tree operations ki keemat **O(height)** hai. Balanced tree ke liye yeh O(log n) hai
aur chain ke liye O(n). Example 01 dikhata hai ki plain BST mein 10 sorted keys insert karne se height 10 ki
chain banti hai.

---

<a id="3-the-recursive-pattern"></a>
## 3. Recursive pattern

Tree recursively define hota hai: *tree ya to khaali hai, ya ek node jiske paas ek left tree aur ek right tree hai*.
Isliye lagbhag har tree function ki same teen lines hoti hain:

```c
int f(Node *t) {
    if (t == NULL) return BASE;                 // khaali tree ka jawab
    int a = f(t->left), b = f(t->right);        // subtrees ke liye recursion par bharosa karo
    return COMBINE(t->val, a, b);               // is node ka jawab banao
}
```

| Function | BASE | COMBINE |
|----------|------|---------|
| size | 0 | 1 + a + b |
| height | 0 | 1 + max(a, b) |
| sum | 0 | val + a + b |
| leaves gino | 0 | (koi children nahi) ? 1 : a + b |
| mirror / invert | NULL | children ko swap karo |
| equal(s, t) | dono NULL? | same val && equal(lefts) && equal(rights) |

> 🏠 **Asli zindagi ka udaharan:** "CEO ke neeche kitne log kaam karte hain?" Har direct report se poocho uske neeche
> *kitne* kaam karte hain, jawab jodo, phir har report ke liye 1 jodo. Kisi ko poori company dekhne ki zaroorat nahi.

> ⚠️ **Tree ko post-order mein free karo** (pehle children, phir node). Agar pehle parent free karoge,
> to uske children tak pahunch nahi paoge.

---

## 4. Traversals

📄 Udaharan: `examples/02_traversals.c`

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

| Traversal | Kram | Result | Aam upyog |
|-----------|-------|--------|-------------|
| **pre-order** | Node, Left, Right | F B A D C E G I H | tree copy ya serialise karo; folder listing print karo |
| **in-order** | Left, Node, Right | A B C D E F G H I | **BST sorted kram mein** |
| **post-order** | Left, Right, Node | A C E D B H I G F | tree free karo; sizes aur heights nikaalo; expressions evaluate karo |
| **level order** | depth dar depth (BFS) | F B G A D I C E H | levels se print; shortest depth; right-side view |

Teeno depth-first traversals mein sirf **visit line kahan hai** ka antar hai:

```c
void dfs(Node *t) {
    if (!t) return;
    /* yahan visit -> PRE-order  */
    dfs(t->left);
    /* yahan visit -> IN-order   */
    dfs(t->right);
    /* yahan visit -> POST-order */
}
```

**Level order** ek **queue** (Phase 7) use karta hai. Ek baar mein ek level sambhaalne ke liye, har level ki shuruaat mein
queue size padho. Zigzag order, right-side view, aur level averages ke peeche yahi trick hai.

> 🏠 **Asli zindagi ka udaharan:** kitaab ki vishay-soochi padhna pre-order hai: chapter, phir uske sections,
> phir agla chapter. Exam results pehle poore school mein, phir class mein, phir section mein ghoshit karna level order hai.

---

## 5. Iterative traversals

📄 Udaharan: `examples/03_iterative_traversals.c`

Recursion depth tree height ke barabar hai. 1,000,000 nodes wale degenerate tree ke liye, yeh
call stack crash kar deta hai, aur embedded systems mein aksar sirf kuch KB stack hota hai. Har traversal
iske bajaye ek **explicit stack** se kiya ja sakta hai:

```mermaid
flowchart TD
    S["cur = root"] --> L{"cur != NULL?"}
    L -- Haan --> P["cur push karo<br/>cur = cur->left"]
    P --> L
    L -- Nahi --> E{"stack khaali?"}
    E -- Haan --> D["ho gaya"]
    E -- Nahi --> V["cur = pop<br/>VISIT cur<br/>cur = cur->right"]
    V --> L
```

- **Pre-order**: pop, visit, **right** child push karo aur phir **left** (taaki left pehle nikle).
- **Post-order**: ek stack plus ek `last_visited` pointer. Node ko sirf tab visit karo jab uska right subtree ho chuka ho.
- **Morris in-order** **O(1) extra memory** use karta hai. Left jaane se pehle, yeh in-order predecessor ke
  khaali `right` pointer ko current node ki taraf point karwata hai (ek "thread"). Jab woh us thread se
  wapas aata hai, use hata deta hai. Tree bilkul waisa hi chhoda jaata hai jaisa tha.

> ⚠️ Example 03 se seekh: pehle version ne apna stack **recursive** `tree_size()` se size kiya tha,
> aur woh 200,000-node chain par crash ho gaya. Yahi woh cheez thi jisse woh bachna chahta tha. Badhne wala stack use karo.

---

<a id="6-building-and-serialising"></a>
## 6. Banana aur serialise karna

📄 Udaharan: `examples/04_build_from_traversals.c`, `examples/15_serialize_tree.c`

**Pre-order + in-order se** (distinct values):
1. Pehli pre-order value **root** hai.
2. In-order sequence mein root dhoondho. Uske left ka sab kuch left subtree hai, aur right ka sab kuch right subtree.
3. Dono taraf recurse karo. Value → index lookup table ise O(n) banata hai.

```
pre = 3 9 20 15 7        root = 3
in  = 9 | 3 | 15 20 7    left = {9}, right = {15, 20, 7}
```

Akela ek traversal shape tay nahi kar sakta, kyunki kai trees ka same pre-order hota hai. **Null markers ke saath**
pre-order kar sakta hai, aur isi tarah tum tree ko text mein **serialise** karte ho:

```
        1
       / \        "1 2 # # 3 4 # # 5 # #"
      2   3
         / \
        4   5
```

Wapas padhne mein wahi recursion lagta hai jo likhne mein: ek token padho; `#` matlab NULL; warna ek node banao,
uska left subtree padho, phir right subtree.

---

<a id="7-return-one-record-another"></a>
## 7. Ek return karo, doosra record karo

📄 Udaharan: `examples/18_diameter_path_sum.c`

Kuch jawab aise path ke baare mein hote hain jo kisi node se **guzarta** hai aur wahan mudta hai. Aise paths
parent ko return nahi ho sakte, kyunki parent sirf **neeche** jaane wale path ko badha sakta hai. Isliye har call do kaam karti hai:

```mermaid
flowchart LR
    C["node t par call"] --> L["l = result(left)<br/>r = result(right)"]
    L --> R["global best mein RECORD:<br/>t par mudta path<br/>(l AUR r use karta hai)"]
    L --> T["parent ko RETURN:<br/>t se neeche jaata best path<br/>(l, r ka max use karta hai)"]
```

| Problem | Record | Return |
|---------|--------|--------|
| diameter (edges) | `l + r` | `1 + max(l, r)` (height) |
| max path sum | `val + max(0,l) + max(0,r)` | `val + max(0, max(l, r))` |
| sabse lamba same-value path | same value ki do bhujaayein | lambi bhuja |
| balanced? | (fail agar \|l − r\| > 1) | height, ya "unbalanced" ke liye −1 |

Yeh ek pass aur O(n) hai. Naive tareeka ("har node par height nikaalo") O(n²) hai.

---

## 8. Lowest common ancestor

📄 Udaharan: `examples/14_lca.c`

u aur v ka **LCA** sabse gehra node hai jiske subtree mein dono hon.

> 🏠 **Asli zindagi ka udaharan:** do employees ka sabse najdeeki common boss; `/home/user/a.txt` aur
> `/home/user/docs/b.txt` ka common parent folder, jo `/home/user` hai; do git branches ka merge base.

- **Binary tree mein ek query:** recurse karo. Agar yeh node u ya v hai, use return karo. Agar left aur right recursive
  calls dono kuch paati hain, to yeh node LCA hai. Warna jo bhi taraf kuch mila use upar bhejo. O(n).
- **BST mein ek query:** root se neeche chalo. Agar dono keys chhoti hain, left jao; agar dono badi hain,
  right jao; warna tumhe mil gaya. O(height).
- **Kai queries:** **binary lifting** use karo. `up[j][x]` = x ka 2ʲ-th ancestor rakho. Gehre node ko
  same depth tak uthao, phir dono nodes ko ghatti powers of two se kudao jab tak woh alag rahein. Har query O(log n).

---

# Part B — Binary search trees

<a id="9-bst-search-and-insert"></a>
## 9. BST search aur insert

📄 Udaharan: `examples/05_bst_basics.c`

> **BST niyam:** **har** node ke liye, left subtree ki saari keys node se chhoti hain, aur
> right subtree ki saari badi. Isliye in-order traversal keys **sorted** deta hai.

> 🏠 **Asli zindagi ka udaharan:** "zyada ya kam" number-guessing game. Har jawab ek taraf phenk deta hai,
> jo tree ki tarah rakha gaya binary search (Phase 5) hai.

```mermaid
flowchart TD
    S["t = root"] --> N{"t == NULL?"}
    N -- Haan --> NF["nahi mila<br/>(insert yahan jaayega)"]
    N -- Nahi --> Q{"key vs t->val"}
    Q -- "barabar" --> F["mil gaya"]
    Q -- "chhoti" --> GL["t = t->left"]
    Q -- "badi" --> GR["t = t->right"]
    GL --> N
    GR --> N
```

Search, insert, min (jab tak ho sake left jao) aur max (right jao) sab **O(height)** hain.
Duplicates ki policy pehle tay karo: unhe nazarandaaz karo, har node par count rakho, ya hamesha right bhejo.

---

## 10. BST delete

```mermaid
flowchart TD
    D["node z delete karo"] --> C{"kitne children?"}
    C -- "0 (leaf)" --> A["bas use hatao"]
    C -- "1" --> B["uska child uski jagah leta hai"]
    C -- "2" --> S["SUCCESSOR s dhoondho<br/>(z ke right subtree ki sabse chhoti key)"]
    S --> S2["s ki key z mein copy karo"]
    S2 --> S3["right subtree se s delete karo<br/>(s ka koi left child nahi: case 0 ya 1)"]
```

```
delete 50:      50                60
               /  \              /  \
             30    70    ->    30    70
                  /  \                 \
                60    80                80
```

Delete ko recursively aise likho ki woh **subtree ka naya root return kare**: `t->left = del(t->left, key)`.
Tab tumhe kabhi parent pointers ya root ke liye khaas cases ki zaroorat nahi.

---

<a id="11-order-queries"></a>
## 11. Kram queries

📄 Udaharan: `examples/06_bst_queries.c`

Yeh woh sawaal hain jinka **hash table jawab nahi de sakta** (Phase 8), par BST O(height) mein deta hai:

| Query | Idea |
|-------|------|
| kya yeh valid BST hai? | allowed range `(lo, hi)` neeche bhejo; left child ko `(lo, val)`, right ko `(val, hi)` milta hai |
| k-th smallest | in-order walk, k-th visit par ruko (ya O(height) ke liye subtree sizes rakho) |
| floor(x): sabse badi key ≤ x | right jaana ek candidate yaad rakhta hai, left jaana nahi |
| ceil(x): sabse chhoti key ≥ x | mirror image |
| [lo, hi] mein keys | val ≤ lo par left subtree chhodo, aur val ≥ hi par right wala |
| node ka successor | uske right subtree ka minimum, warna sabse paas ka ancestor jahan tum left jaakar pahunche |

> ⚠️ **Classic validation bug:** node ko sirf uske apne children se check karna. Tree
> `10 → (5, 15 → (6, 20))` mein, 6, 15 ke left child ki tarah theek hai, par woh 10 ke **right** subtree mein hai
> aur 6 < 10. Tumhe bounds poore tree mein neeche bhejne honge.

---

<a id="12-why-balance-matters"></a>
## 12. Balance kyun zaroori hai

| Insert kram | Plain BST height (n = 100,000) |
|--------------|-------------------------------|
| random | lagbhag 50 (expected ≈ 2.99 log₂ n) |
| **sorted** | **100,000** (ek linked list; har operation O(n)) |
| AVL, koi bhi kram | **17** (≤ 1.44 log₂ n, guaranteed) |

Asli data aksar lagbhag sorted hota hai: timestamps, IDs, sensor readings. Isse plain BST
**khatarnaak** ho jaata hai. **Self-balancing** tree har badlaav ke baad apna shape theek karta hai:

| Balanced tree | Idea | Kahan use |
|---------------|------|---------|
| **AVL** | subtree heights mein ≤ 1 ka antar; theek karne ke liye rotate | lookup-heavy workloads |
| Red-black | rang ke niyam; height ≤ 2 log₂ n; kam rotations | Linux kernel (`rbtree.h`), C++ `std::map`, Java `TreeMap` |
| B-tree / B+ tree | har node mein kai keys, isliye tree bahut uthla hai | databases, file systems |
| Treap / skip list | randomness unhe average par balanced rakhti hai | competitive programming, Redis |

---

## 13. AVL trees

📄 Udaharan: `examples/07_avl_tree.c`

Har node apni **height** rakhta hai. **Balance factor** `height(left) − height(right)` hai, aur yeh **{−1, 0, +1}** mein rehna chahiye.
Insert ya delete ke baad, wapas upar chalo. Jahan bhi balance ±2 ho, use **rotation** se theek karo:

```mermaid
flowchart LR
    subgraph Before["pehle: y par RIGHT rotate"]
        Y["y"] --> X["x"]
        Y --> C1["C"]
        X --> A1["A"]
        X --> B1["B"]
    end
    subgraph After["baad mein"]
        X2["x"] --> A2["A"]
        X2 --> Y2["y"]
        Y2 --> B2["B"]
        Y2 --> C2["C"]
    end
    Before --> After
```

In-order sequence `A x B y C` nahi badalta, isliye tree ab bhi valid BST hai, aur sirf 3 pointers badalte hain.

| Case | Extra height kahan hai | Hal |
|------|---------------------------|-----|
| **LL** | left child ka left subtree | node par right rotate karo |
| **RR** | right child ka right subtree | left rotate karo |
| **LR** | left child ka **right** subtree | child par left rotate, phir node par right |
| **RL** | right child ka **left** subtree | child par right rotate, phir node par left |

```c
static AVL *rebalance(AVL *t) {
    fix_height(t);
    if (balance(t) > 1)  { if (balance(t->left)  < 0) t->left  = rot_left(t->left);   return rot_right(t); }
    if (balance(t) < -1) { if (balance(t->right) > 0) t->right = rot_right(t->right); return rot_left(t);  }
    return t;
}
```

Har recursive insert ya delete se wapas upar aate waqt `rebalance` call karo. Example 07
1..100,000 sorted kram mein insert karta hai aur height **17** hai. Checker BST kram, rakhi heights aur
har node ka balance factor jaanchta hai.

---

# Part C — Heaps

## 14. Binary heap

📄 Udaharan: `examples/08_binary_heap.c`

**Min-heap** ek **complete** binary tree hai jahan har parent ≤ uske children, isliye sabse chhota element hamesha root par hota hai.
Kyunki yeh complete hai, yeh bina kisi pointer ke saade **array** mein fit hota hai:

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
    P["push(x): x ko a[n] par rakho, n++"] --> U{"x < parent?"}
    U -- Haan --> S["parent se swap<br/>(sift UP)"]
    S --> U
    U -- Nahi --> D1["ho gaya: O(log n)"]
    Q["pop(): jawab = a[0]<br/>a[0] = a[n-1], n--"] --> W{"chhote child se<br/>bada?"}
    W -- Haan --> T["chhote child se swap<br/>(sift DOWN)"]
    T --> W
    W -- Nahi --> D2["ho gaya: O(log n)"]
```

| Operation | Keemat |
|-----------|------|
| peek min | O(1) |
| push / pop | O(log n) |
| array ko **heapify** karna (aakhri parent se index 0 tak sift down) | **O(n)**, O(n log n) nahi: zyadatar nodes neeche ke paas hain aur thoda hi sift hote hain |
| heapsort (max-heap, max ko aakhir mein swap, dohraao) | O(n log n), in place, stable nahi |

> 🏠 **Asli zindagi ka udaharan:** hospital ka emergency room. Sabse urgent mareez agla dekha jaata hai, chahe woh kabhi bhi aaya ho.
> Sabse zyada priority wala task chunne wala operating-system scheduler bhi aise hi kaam karta hai.

Heap sorted **nahi** hai. Tum sirf minimum jaldi pa sakte ho. Kisi bhi value ko dhoondhna ab bhi O(n) hai.

---

<a id="15-heap-applications"></a>
## 15. Heap ke upyog

📄 Udaharan: `examples/09_heap_applications.c`

| Problem | Heap trick | Keemat |
|---------|-----------|------|
| stream ke k sabse bade | size k ka **min**-heap rakho; uska root k-th largest hai | O(n log k), O(k) memory |
| k sorted lists merge karo | k front elements ka heap | O(N log k) |
| running median | neeche ke aadhe ke liye **max**-heap + upar ke aadhe ke liye **min**-heap, sizes 1 ke andar | har add O(log n), har median O(1) |
| Dijkstra, Prim (Phase 10) | hamesha sabse saste frontier node ko expand karo | O(E log V) |
| scheduling / event simulation | time ke hisaab se agla event | har event O(log n) |

> 💡 C mein koi `priority_queue` nahi hai. Max-heap bas **negated** values ka min-heap hai,
> aur extra data key mein pack kiya ja sakta hai (example 09 value, list id aur index ko ek `long long` mein pack karta hai).

---

# Part D — Tries

## 16. Trie

📄 Udaharan: `examples/10_trie.c`

**Trie** strings ko character dar character rakhta hai. Har node ke 26 tak children hote hain (chhote letters wale words ke liye)
aur ek flag jo "yahan ek word khatam hota hai" mark karta hai. Prefix share karne wale words ek path share karte hain.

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

`●` word ka ant mark karta hai. Is trie mein cat, car, card, care, do aur dove hain.

| Operation | Keemat |
|-----------|------|
| insert / search / starts_with | **O(word ki lambai)**, chahe kitne bhi words rakhe hon |
| prefix wale words gino | O(prefix lambai), agar har node ek `pass` count rakhe |
| autocomplete | prefix tak chalo, phir DFS; a–z kram mein children alphabetical output dete hain |

> 🏠 **Asli zindagi ka udaharan:** tumhare phone keyboard ke word suggestions; dictionary ka thumb index; internet router
> jo sabse lamba matching IP prefix dhoondhta hai (address bits par **binary trie**).

Memory keemat hai: har node par 26 pointers. Bade alphabets ke liye har node par hash map use karo, ya
sorted child list. **Binary trie** (do children, 0 aur 1, har bit par ek level) "do numbers ka maximum XOR"
har query O(32) mein hal karta hai (problem 30).

---

# Part E — Range queries

## 17. Segment tree

📄 Udaharan: `examples/11_segment_tree.c`

Samasya: array aksar badalta hai, aur tum aksar `a[l..r]` ka sum ya minimum poochhte ho.

| Tareeka | Update | Range query |
|----------|--------|-------------|
| saada array | O(1) | O(n) |
| prefix sums (Phase 3) | O(n) | O(1) |
| **segment tree** | **O(log n)** | **O(log n)** |

Har node ek segment ka jawab rakhta hai, aur uske do children us segment ko aadha-aadha baant-te hain:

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

Yeh heap ki tarah rakha jaata hai: node `v` ke children `2v` aur `2v+1` hain, root 1 hai, aur size **4n** ka array hamesha kaafi hai.

Query `[l, r]` ke har node par teen cases hain:
1. **koi overlap nahi** → identity return karo (sum ke liye 0, min ke liye +∞)
2. **poori tarah andar** → rakhi value return karo
3. **aanshik** → dono children se poocho aur combine karo

Koi bhi **associative** combine chalta hai: sum, min, max, gcd, product, XOR, ya poora struct bhi
(problem 38 "range mein maximum subarray sum" ka jawab dene ke liye har node par chaar numbers rakhta hai).

> 🏠 **Asli zindagi ka udaharan:** cricket scoreboard jise "over 12 se over 35 ke beech runs" turant batane hain,
> jabki har ball score badalti rehti hai.

---

## 18. Lazy propagation

📄 Udaharan: `examples/12_segment_tree_lazy.c`

Ab samasya: **[l, r] ke har element mein x jodo**. Leaves ko ek-ek karke update karna O(n log n) leta hai.
Iske bajaye **aalsi** bano: jab node ka segment poori tarah [l, r] ke andar ho, us node ka sum update karo
(`sum += x × length`), `lazy[v]` mein "+x pending" likho, aur **ruko**. Baad mein, us node ke neeche jaane se pehle,
pending value ko uske do children tak **push** karo.

```mermaid
flowchart TD
    Q["node v par [l, r] par range add x"] --> O{"overlap?"}
    O -- koi nahi --> N["return"]
    O -- "poori tarah andar" --> L["sum[v] += x * len<br/>lazy[v] += x<br/>return (yahin ruko!)"]
    O -- aanshik --> P["lazy[v] ko dono children tak PUSH"]
    P --> R["left aur right recurse"]
    R --> U["sum[v] = sum[left] + sum[right]"]
```

> 🏠 **Asli zindagi ka udaharan:** teacher poore section ko 5 grace marks deti hai. Woh 60 rows edit karne ke bajaye
> register ke cover par "section B ke liye +5" likhti hai, aur ek row tabhi update hoti hai jab koi use dekhe.

Range update aur range query dono **O(log n)** ban jaate hain.

---

## 19. Fenwick tree

📄 Udaharan: `examples/13_fenwick_tree.c`

**Binary Indexed Tree** lagbhag das lines ka code aur n+1 ints memory hai, aur O(log n) mein updates ke saath prefix sums deta hai.
`bit[i]` (indices 1 se shuru) i par khatam hone wale lambai `lowbit(i) = i & −i` ke block ka sum rakhta hai:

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

**Fenwick tree ke saath tricks**
- range sum = `prefix(r) − prefix(l−1)`
- **range add, point query**: differences rakho. `add(l, x); add(r+1, −x)`, phir i par value `prefix(i)` hai.
- **inversion count**: left se right scan karo; har a[j] ke liye, pehle ki > a[j] values ko `j − prefix(a[j])` ki tarah gino.
  Values chhoti honi chahiye, ya pehle **compressed** (distinct values sort karo, har ek ko uske rank se badlo).

---

<a id="20-which-range-structure"></a>
## 20. Kaunsa range structure?

```mermaid
flowchart TD
    Q{"kya array badalta hai?"} -- Nahi --> P["PREFIX SUMS (sum)<br/>sparse table (min/max)"]
    Q -- Haan --> O{"operation invertible?<br/>(sum, xor)"}
    O -- Haan --> F["FENWICK TREE<br/>sabse chhota code"]
    O -- "Nahi (min, max, gcd, custom)" --> S["SEGMENT TREE"]
    S --> R{"range UPDATES bhi?"}
    R -- Haan --> L["segment tree + LAZY"]
```

---

# Part F — Aur shapes

<a id="21-n-ary-and-expression-trees"></a>
## 21. N-ary aur expression trees

📄 Udaharan: `examples/17_nary_tree.c`, `examples/16_expression_tree.c`

**N-ary trees** (kitne bhi children), jaise file system, HTML DOM, ya menu system:
- har node par child pointers ka array, ya
- **left-child, right-sibling**: bas `child` aur `sibling` pointers. Tab koi bhi tree bhes badla binary tree
  ban jaata hai, jo C mein aur fixed-size embedded memory pools mein kaam ka hai.

Folder size ek **post-order** sum hai, aur `tree` command ki tarah tree print karna ek **pre-order** walk hai (example 17).

**Expression trees** mein internal nodes par operators aur leaves par numbers hote hain. Post-order postfix deta hai (Phase 7),
pre-order prefix deta hai, aur brackets ke saath in-order infix deta hai. Ise evaluate karna ek post-order walk hai.
Compilers theek yahi banaate hain; ise **abstract syntax tree** kehte hain.

---

<a id="22-summary-and-common-bugs"></a>
## 22. Saaraansh aur aam bugs

| Structure | Search | Insert | Delete | Khaas shakti |
|-----------|--------|--------|--------|---------------|
| binary tree | O(n) | — | — | hierarchy |
| BST (random input) | O(log n) avg | O(log n) avg | O(log n) avg | sorted kram, floor/ceil |
| BST (sorted input) | **O(n)** | O(n) | O(n) | — |
| AVL | O(log n) | O(log n) | O(log n) | guaranteed balance |
| binary heap | O(n) | O(log n) | pop-min O(log n) | O(1) mein min, heapify O(n) |
| trie | O(L) | O(L) | O(L) | prefix queries |
| segment tree | — | point update O(log n) | — | koi bhi associative range query |
| Fenwick tree | — | O(log n) | — | 10 lines mein prefix sums |

| Bug | Sudhaar |
|-----|-----|
| `if (!t) return ...` bhoolna | har recursive tree function khaali case se shuru hota hai |
| children se pehle parent free karna | post-order mein free karo |
| BST ko sirf children ke khilaaf validate karna | `(lo, hi)` bounds bhejo; `long long` bounds use karo taaki INT_MIN/INT_MAX keys chalein |
| BST insert jo naya node kho deta hai | `t->left = insert(t->left, k)`, yaani subtree root return karo |
| tirchhe tree par gehri recursion | badhne wale stack ke saath iterative version use karo |
| AVL: rotation ke baad galat kram mein heights update karna | jo node **neeche** gaya use pehle update karo |
| heap index mein ek ki galti | 0-based: children 2i+1 aur 2i+2; 1-based: 2i aur 2i+1 (inhe mat milao) |
| segment tree array bahut chhota | 4n allocate karo |
| recurse karne se pehle lazy values **push** karna bhoolna | update aur query dono mein push karo |
| index 0 ke saath Fenwick tree | yeh 1-based hai; index 0 par `i & −i` 0 hai, isliye loop kabhi khatam nahi hota |
| trie node pointers initialise nahi kiye | `calloc` use karo |

---

## 23. Phase 9 checklist

- [ ] Root, leaf, depth, height, aur full/complete/perfect/balanced shapes samjhao
- [ ] 3-line recursive pattern se size, height, sum, leaves, mirror aur equal likho
- [ ] Pre/in/post-order traversals recursively **aur** stack se karo; level order queue se (ek baar mein ek level)
- [ ] Morris traversal samjhao
- [ ] Pre-order + in-order se tree dobara banao; null markers ke saath serialise/deserialise karo
- [ ] Diameter aur max path sum ke liye "ek return karo, doosra record karo" use karo
- [ ] LCA recursively, BST mein, aur binary lifting se dhoondho
- [ ] BST search, insert, delete (3 cases), validate, k-th, floor/ceil, range implement karo
- [ ] Samjhao sorted input BST ko kyun todta hai; chaar rotation cases ke saath AVL tree implement karo
- [ ] Array heap implement karo: push, pop, O(n) heapify, heapsort; k-th largest, k-way merge, running median
- [ ] Prefix counts, delete aur autocomplete ke saath trie implement karo; XOR ke liye binary trie jaano
- [ ] Segment tree (sum/min), lazy propagation (range add), aur Fenwick tree (inversions samet) implement karo
- [ ] Prefix sums, Fenwick, segment tree aur lazy segment tree mein se chuno
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 10 — Graphs.
