# Phase 9 — Trees

> **इस phase का लक्ष्य:** सबसे ज़रूरी non-linear data structure में माहिर बनें, pure C में।
> आप binary trees और उन्हें traverse करने का हर तरीका सीखेंगे, फिर binary search trees (BST) और उन्हें
> balanced कैसे रखें (AVL)। उसके बाद आते हैं **heaps** (priority queues), **tries** (prefix trees), और
> दो range-query के मेहनती घोड़े: **segment tree** और **Fenwick tree**। Trees में ही
> recursion (Phase 4) का असली फ़ायदा मिलता है।
>
> **अनुमानित समय:** 2.5–3 सप्ताह (यह सबसे बड़ा phase है; इसे भागों A → E में लें)
>
> **पूर्वापेक्षाएँ:** Phase 4 (recursion), Phase 6 (pointers, linked lists), Phase 7 (stacks, queues, BFS)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-09-trees/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान + tree_util.h (साझा helpers), सब जाँचे गए
└── Makefile             <- make / make test / make clean
```

`solutions/tree_util.h` आपको देता है `Node`, `new_node`, `tree_free`, `tree_from_level` (LeetCode की तरह
`{3, 9, 20, NIL, NIL, 15, 7}` से tree बनाएँ), `tree_print`, और परीक्षणों के लिए random tree generators।
इसे पहले पढ़ें।

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — Binary trees**
1. [Tree क्या है?](#1-what-is-a-tree)
2. [C में binary trees](#2-binary-trees-in-c)
3. [Recursive pattern](#3-the-recursive-pattern)
4. [Traversals: pre, in, post, level](#4-traversals)
5. [बिना recursion के traversals (और Morris)](#5-iterative-traversals)
6. [Trees बनाना और serialise करना](#6-building-and-serialising)
7. ["एक चीज़ लौटाएँ, दूसरी record करें": diameter, path sum](#7-return-one-record-another)
8. [Lowest common ancestor](#8-lowest-common-ancestor)

**भाग B — Binary search trees**

9. [BST: search और insert](#9-bst-search-and-insert)
10. [BST delete](#10-bst-delete)
11. [क्रम queries: k-वाँ, floor, ceil, range](#11-order-queries)
12. [Balance क्यों ज़रूरी है](#12-why-balance-matters)
13. [AVL trees और rotations](#13-avl-trees)

**भाग C — Heaps**

14. [ऐरे में binary heap](#14-binary-heap)
15. [Heap के उपयोग](#15-heap-applications)

**भाग D — Tries**

16. [Trie (prefix tree)](#16-trie)

**भाग E — Range queries**

17. [Segment tree](#17-segment-tree)
18. [Lazy propagation](#18-lazy-propagation)
19. [Fenwick tree (BIT)](#19-fenwick-tree)
20. [कौन-सा range structure?](#20-which-range-structure)

**भाग F — और आकार**

21. [N-ary trees और expression trees](#21-n-ary-and-expression-trees)
22. [सारांश और आम bugs](#22-summary-and-common-bugs)
23. [Phase 9 चेकलिस्ट](#23-phase-9-checklist)

---

# भाग A — Binary trees

<a id="1-what-is-a-tree"></a>
## 1. Tree क्या है?

> **Tree** **edges** से जुड़े **nodes** का एक set है, जिसमें एक विशेष node होता है जिसे **root** कहते हैं।
> हर दूसरे node का ठीक **एक parent** होता है, और **कोई cycles नहीं** होते।

> 🏠 **असल ज़िंदगी का उदाहरण:** family tree, company का org chart (root पर CEO), या आपके
> laptop के folders (root पर `C:\`, leaves पर files)।

```mermaid
flowchart TD
    R["A (root, depth 0)"] --> B["B (depth 1)"]
    R --> C["C (depth 1)"]
    B --> D["D (leaf)"]
    B --> E["E"]
    C --> F["F (leaf)"]
    E --> G["G (leaf, depth 3)"]
```

| शब्द | अर्थ (ऊपर वाले tree के लिए) |
|------|------------------------------|
| root | सबसे ऊपर का node, बिना parent के (A) |
| parent / child | B, D और E का parent है |
| siblings | समान parent के children (D, E) |
| leaf | बिना children का node (D, F, G) |
| internal node | कम से कम एक child है (A, B, C, E) |
| node की depth | root से edges (G की depth = 3) |
| tree की height | सबसे लंबा root-to-leaf path। इस course में: **nodes** में गिना जाता है (यहाँ 4), और ख़ाली tree = 0। कुछ किताबें edges गिनती हैं; हमेशा जाँचें। |
| subtree | एक node अपने सभी descendants के साथ |
| ancestor / descendant | A, G का ancestor है; G, A का descendant है |

**n nodes वाले tree में n − 1 edges** होते हैं (root को छोड़कर हर node की अपने parent तक एक edge है)।

---

<a id="2-binary-trees-in-c"></a>
## 2. C में binary trees

📄 उदाहरण: `examples/01_binary_tree_basics.c`

**Binary tree** वह है जहाँ हर node के अधिकतम दो children हों, **left** और **right**।

```c
typedef struct Node {
    int val;
    struct Node *left, *right;    // NULL = कोई child नहीं
} Node;
```

| आकार | अर्थ | n nodes के लिए height |
|-------|---------|--------------------|
| **full** | हर node के 0 या 2 children | — |
| **complete** | हर level भरा है शायद आख़िरी को छोड़कर, जो बाएँ से भरता है | ⌊log₂ n⌋ + 1 |
| **perfect** | सभी leaves समान depth पर (2^h − 1 nodes) | log₂(n+1) |
| **balanced** | हर node की दो subtree heights में अधिकतम 1 का अंतर | O(log n) |
| **degenerate** | हर node का एक child, तो यह असल में linked list है | n |

Height गति तय करती है: ज़्यादातर tree operations की लागत **O(height)** है। Balanced tree के लिए यह O(log n) है
और chain के लिए O(n)। उदाहरण 01 दिखाता है कि plain BST में 10 sorted keys insert करने से height 10 की
chain बनती है।

---

<a id="3-the-recursive-pattern"></a>
## 3. Recursive pattern

Tree recursively define होता है: *tree या तो ख़ाली है, या एक node जिसके पास एक left tree और एक right tree है*।
इसलिए लगभग हर tree function की समान तीन lines होती हैं:

```c
int f(Node *t) {
    if (t == NULL) return BASE;                 // ख़ाली tree का उत्तर
    int a = f(t->left), b = f(t->right);        // subtrees के लिए recursion पर भरोसा करें
    return COMBINE(t->val, a, b);               // इस node का उत्तर बनाएँ
}
```

| Function | BASE | COMBINE |
|----------|------|---------|
| size | 0 | 1 + a + b |
| height | 0 | 1 + max(a, b) |
| sum | 0 | val + a + b |
| leaves गिनें | 0 | (कोई children नहीं) ? 1 : a + b |
| mirror / invert | NULL | children को swap करें |
| equal(s, t) | दोनों NULL? | समान val && equal(lefts) && equal(rights) |

> 🏠 **असल ज़िंदगी का उदाहरण:** "CEO के नीचे कितने लोग काम करते हैं?" हर direct report से पूछें उसके नीचे
> *कितने* काम करते हैं, उत्तर जोड़ें, फिर हर report के लिए 1 जोड़ें। किसी को पूरी company देखने की ज़रूरत नहीं।

> ⚠️ **Tree को post-order में free करें** (पहले children, फिर node)। अगर पहले parent free करेंगे,
> तो उसके children तक पहुँच नहीं पाएँगे।

---

## 4. Traversals

📄 उदाहरण: `examples/02_traversals.c`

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

| Traversal | क्रम | परिणाम | आम उपयोग |
|-----------|-------|--------|-------------|
| **pre-order** | Node, Left, Right | F B A D C E G I H | tree copy या serialise करें; folder listing print करें |
| **in-order** | Left, Node, Right | A B C D E F G H I | **BST sorted क्रम में** |
| **post-order** | Left, Right, Node | A C E D B H I G F | tree free करें; sizes और heights निकालें; expressions evaluate करें |
| **level order** | depth दर depth (BFS) | F B G A D I C E H | levels से print; shortest depth; right-side view |

तीनों depth-first traversals में सिर्फ़ **visit line कहाँ है** का अंतर है:

```c
void dfs(Node *t) {
    if (!t) return;
    /* यहाँ visit -> PRE-order  */
    dfs(t->left);
    /* यहाँ visit -> IN-order   */
    dfs(t->right);
    /* यहाँ visit -> POST-order */
}
```

**Level order** एक **queue** (Phase 7) इस्तेमाल करता है। एक बार में एक level सँभालने के लिए, हर level की शुरुआत में
queue size पढ़ें। Zigzag order, right-side view, और level averages के पीछे यही तरकीब है।

> 🏠 **असल ज़िंदगी का उदाहरण:** किताब की विषय-सूची पढ़ना pre-order है: chapter, फिर उसके sections,
> फिर अगला chapter। Exam results पहले पूरे school में, फिर class में, फिर section में घोषित करना level order है।

---

## 5. Iterative traversals

📄 उदाहरण: `examples/03_iterative_traversals.c`

Recursion depth tree height के बराबर है। 1,000,000 nodes वाले degenerate tree के लिए, यह
call stack crash कर देता है, और embedded systems में अक्सर सिर्फ़ कुछ KB stack होता है। हर traversal
इसकी बजाय एक **explicit stack** से किया जा सकता है:

```mermaid
flowchart TD
    S["cur = root"] --> L{"cur != NULL?"}
    L -- हाँ --> P["cur push करें<br/>cur = cur->left"]
    P --> L
    L -- नहीं --> E{"stack ख़ाली?"}
    E -- हाँ --> D["हो गया"]
    E -- नहीं --> V["cur = pop<br/>VISIT cur<br/>cur = cur->right"]
    V --> L
```

- **Pre-order**: pop, visit, **right** child push करें और फिर **left** (ताकि left पहले निकले)।
- **Post-order**: एक stack और एक `last_visited` pointer। Node को सिर्फ़ तब visit करें जब उसका right subtree हो चुका हो।
- **Morris in-order** **O(1) अतिरिक्त मेमोरी** इस्तेमाल करता है। Left जाने से पहले, यह in-order predecessor के
  ख़ाली `right` pointer को current node की ओर point करवाता है (एक "thread")। जब वह उस thread से
  वापस आता है, उसे हटा देता है। Tree बिल्कुल वैसा ही छोड़ा जाता है जैसा था।

> ⚠️ उदाहरण 03 से सीख: पहले संस्करण ने अपना stack **recursive** `tree_size()` से size किया था,
> और वह 200,000-node chain पर crash हो गया। यही वह चीज़ थी जिससे वह बचना चाहता था। बढ़ने वाला stack इस्तेमाल करें।

---

<a id="6-building-and-serialising"></a>
## 6. बनाना और serialise करना

📄 उदाहरण: `examples/04_build_from_traversals.c`, `examples/15_serialize_tree.c`

**Pre-order + in-order से** (distinct मान):
1. पहला pre-order मान **root** है।
2. In-order sequence में root खोजें। उसके बाएँ का सब कुछ left subtree है, और दाएँ का सब कुछ right subtree।
3. दोनों ओर recurse करें। मान → index lookup table इसे O(n) बनाता है।

```
pre = 3 9 20 15 7        root = 3
in  = 9 | 3 | 15 20 7    left = {9}, right = {15, 20, 7}
```

अकेला एक traversal आकार तय नहीं कर सकता, क्योंकि कई trees का समान pre-order होता है। **Null markers के साथ**
pre-order कर सकता है, और इसी तरह आप tree को text में **serialise** करते हैं:

```
        1
       / \        "1 2 # # 3 4 # # 5 # #"
      2   3
         / \
        4   5
```

वापस पढ़ने में वही recursion लगता है जो लिखने में: एक token पढ़ें; `#` मतलब NULL; वरना एक node बनाएँ,
उसका left subtree पढ़ें, फिर right subtree।

---

<a id="7-return-one-record-another"></a>
## 7. एक लौटाएँ, दूसरा record करें

📄 उदाहरण: `examples/18_diameter_path_sum.c`

कुछ उत्तर ऐसे path के बारे में होते हैं जो किसी node से **गुज़रता** है और वहाँ मुड़ता है। ऐसे paths
parent को लौटाए नहीं जा सकते, क्योंकि parent सिर्फ़ **नीचे** जाने वाले path को बढ़ा सकता है। इसलिए हर call दो काम करती है:

```mermaid
flowchart LR
    C["node t पर call"] --> L["l = result(left)<br/>r = result(right)"]
    L --> R["global best में RECORD:<br/>t पर मुड़ता path<br/>(l और r इस्तेमाल करता है)"]
    L --> T["parent को RETURN:<br/>t से नीचे जाता best path<br/>(l, r का max इस्तेमाल करता है)"]
```

| प्रश्न | Record | Return |
|---------|--------|--------|
| diameter (edges) | `l + r` | `1 + max(l, r)` (height) |
| max path sum | `val + max(0,l) + max(0,r)` | `val + max(0, max(l, r))` |
| सबसे लंबा समान-मान path | समान मान की दो भुजाएँ | लंबी भुजा |
| balanced? | (fail अगर \|l − r\| > 1) | height, या "unbalanced" के लिए −1 |

यह एक pass और O(n) है। Naive तरीका ("हर node पर height निकालें") O(n²) है।

---

## 8. Lowest common ancestor

📄 उदाहरण: `examples/14_lca.c`

u और v का **LCA** सबसे गहरा node है जिसके subtree में दोनों हों।

> 🏠 **असल ज़िंदगी का उदाहरण:** दो employees का सबसे नज़दीकी common boss; `/home/user/a.txt` और
> `/home/user/docs/b.txt` का common parent folder, जो `/home/user` है; दो git branches का merge base।

- **Binary tree में एक query:** recurse करें। अगर यह node u या v है, उसे लौटाएँ। अगर left और right recursive
  calls दोनों कुछ पाती हैं, तो यह node LCA है। वरना जो भी ओर कुछ मिला उसे ऊपर भेजें। O(n)।
- **BST में एक query:** root से नीचे चलें। अगर दोनों keys छोटी हैं, left जाएँ; अगर दोनों बड़ी हैं,
  right जाएँ; वरना आपको मिल गया। O(height)।
- **कई queries:** **binary lifting** इस्तेमाल करें। `up[j][x]` = x का 2ʲ-वाँ ancestor रखें। गहरे node को
  समान depth तक उठाएँ, फिर दोनों nodes को घटती powers of two से कुदाएँ जब तक वे अलग रहें। हर query O(log n)।

---

# भाग B — Binary search trees

<a id="9-bst-search-and-insert"></a>
## 9. BST search और insert

📄 उदाहरण: `examples/05_bst_basics.c`

> **BST नियम:** **हर** node के लिए, left subtree की सभी keys node से छोटी हैं, और
> right subtree की सभी बड़ी। इसलिए in-order traversal keys **sorted** देता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** "ज़्यादा या कम" number-guessing game। हर उत्तर एक ओर फेंक देता है,
> जो tree की तरह रखा गया binary search (Phase 5) है।

```mermaid
flowchart TD
    S["t = root"] --> N{"t == NULL?"}
    N -- हाँ --> NF["नहीं मिला<br/>(insert यहाँ जाएगा)"]
    N -- नहीं --> Q{"key vs t->val"}
    Q -- "बराबर" --> F["मिल गया"]
    Q -- "छोटी" --> GL["t = t->left"]
    Q -- "बड़ी" --> GR["t = t->right"]
    GL --> N
    GR --> N
```

Search, insert, min (जब तक हो सके left जाएँ) और max (right जाएँ) सब **O(height)** हैं।
Duplicates की नीति पहले तय करें: उन्हें अनदेखा करें, हर node पर गिनती रखें, या हमेशा right भेजें।

---

## 10. BST delete

```mermaid
flowchart TD
    D["node z delete करें"] --> C{"कितने children?"}
    C -- "0 (leaf)" --> A["बस उसे हटाएँ"]
    C -- "1" --> B["उसका child उसकी जगह लेता है"]
    C -- "2" --> S["SUCCESSOR s खोजें<br/>(z के right subtree की सबसे छोटी key)"]
    S --> S2["s की key z में copy करें"]
    S2 --> S3["right subtree से s delete करें<br/>(s का कोई left child नहीं: case 0 या 1)"]
```

```
delete 50:      50                60
               /  \              /  \
             30    70    ->    30    70
                  /  \                 \
                60    80                80
```

Delete को recursively ऐसे लिखें कि वह **subtree का नया root लौटाए**: `t->left = del(t->left, key)`।
तब आपको कभी parent pointers या root के लिए विशेष मामलों की ज़रूरत नहीं।

---

<a id="11-order-queries"></a>
## 11. क्रम queries

📄 उदाहरण: `examples/06_bst_queries.c`

ये वे प्रश्न हैं जिनका **hash table उत्तर नहीं दे सकता** (Phase 8), पर BST O(height) में देता है:

| Query | विचार |
|-------|------|
| क्या यह valid BST है? | अनुमत range `(lo, hi)` नीचे भेजें; left child को `(lo, val)`, right को `(val, hi)` मिलता है |
| k-वाँ सबसे छोटा | in-order walk, k-वें visit पर रुकें (या O(height) के लिए subtree sizes रखें) |
| floor(x): सबसे बड़ी key ≤ x | right जाना एक उम्मीदवार याद रखता है, left जाना नहीं |
| ceil(x): सबसे छोटी key ≥ x | दर्पण प्रतिबिंब |
| [lo, hi] में keys | val ≤ lo पर left subtree छोड़ें, और val ≥ hi पर right वाला |
| node का successor | उसके right subtree का न्यूनतम, वरना सबसे पास का ancestor जहाँ आप left जाकर पहुँचे |

> ⚠️ **प्रसिद्ध validation bug:** node को सिर्फ़ उसके अपने children से जाँचना। Tree
> `10 → (5, 15 → (6, 20))` में, 6, 15 के left child की तरह ठीक है, पर वह 10 के **right** subtree में है
> और 6 < 10। आपको bounds पूरे tree में नीचे भेजने होंगे।

---

<a id="12-why-balance-matters"></a>
## 12. Balance क्यों ज़रूरी है

| Insert क्रम | Plain BST height (n = 100,000) |
|--------------|-------------------------------|
| random | लगभग 50 (अपेक्षित ≈ 2.99 log₂ n) |
| **sorted** | **100,000** (एक linked list; हर ऑपरेशन O(n)) |
| AVL, कोई भी क्रम | **17** (≤ 1.44 log₂ n, गारंटीकृत) |

असली डेटा अक्सर लगभग sorted होता है: timestamps, IDs, sensor readings। इससे plain BST
**ख़तरनाक** हो जाता है। **Self-balancing** tree हर बदलाव के बाद अपना आकार ठीक करता है:

| Balanced tree | विचार | कहाँ इस्तेमाल |
|---------------|------|---------|
| **AVL** | subtree heights में ≤ 1 का अंतर; ठीक करने के लिए rotate | lookup-heavy workloads |
| Red-black | रंग के नियम; height ≤ 2 log₂ n; कम rotations | Linux kernel (`rbtree.h`), C++ `std::map`, Java `TreeMap` |
| B-tree / B+ tree | हर node में कई keys, इसलिए tree बहुत उथला है | databases, file systems |
| Treap / skip list | randomness उन्हें औसतन balanced रखती है | competitive programming, Redis |

---

## 13. AVL trees

📄 उदाहरण: `examples/07_avl_tree.c`

हर node अपनी **height** रखता है। **Balance factor** `height(left) − height(right)` है, और यह **{−1, 0, +1}** में रहना चाहिए।
Insert या delete के बाद, वापस ऊपर चलें। जहाँ भी balance ±2 हो, उसे **rotation** से ठीक करें:

```mermaid
flowchart LR
    subgraph Before["पहले: y पर RIGHT rotate"]
        Y["y"] --> X["x"]
        Y --> C1["C"]
        X --> A1["A"]
        X --> B1["B"]
    end
    subgraph After["बाद में"]
        X2["x"] --> A2["A"]
        X2 --> Y2["y"]
        Y2 --> B2["B"]
        Y2 --> C2["C"]
    end
    Before --> After
```

In-order sequence `A x B y C` नहीं बदलता, इसलिए tree अब भी valid BST है, और सिर्फ़ 3 pointers बदलते हैं।

| मामला | अतिरिक्त height कहाँ है | हल |
|------|---------------------------|-----|
| **LL** | left child का left subtree | node पर right rotate करें |
| **RR** | right child का right subtree | left rotate करें |
| **LR** | left child का **right** subtree | child पर left rotate, फिर node पर right |
| **RL** | right child का **left** subtree | child पर right rotate, फिर node पर left |

```c
static AVL *rebalance(AVL *t) {
    fix_height(t);
    if (balance(t) > 1)  { if (balance(t->left)  < 0) t->left  = rot_left(t->left);   return rot_right(t); }
    if (balance(t) < -1) { if (balance(t->right) > 0) t->right = rot_right(t->right); return rot_left(t);  }
    return t;
}
```

हर recursive insert या delete से वापस ऊपर आते समय `rebalance` call करें। उदाहरण 07
1..100,000 sorted क्रम में insert करता है और height **17** है। Checker BST क्रम, रखी heights और
हर node का balance factor जाँचता है।

---

# भाग C — Heaps

## 14. Binary heap

📄 उदाहरण: `examples/08_binary_heap.c`

**Min-heap** एक **complete** binary tree है जहाँ हर parent ≤ उसके children, इसलिए सबसे छोटा तत्व हमेशा root पर होता है।
क्योंकि यह complete है, यह बिना किसी pointer के सादे **ऐरे** में fit होता है:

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
    P["push(x): x को a[n] पर रखें, n++"] --> U{"x < parent?"}
    U -- हाँ --> S["parent से swap<br/>(sift UP)"]
    S --> U
    U -- नहीं --> D1["हो गया: O(log n)"]
    Q["pop(): उत्तर = a[0]<br/>a[0] = a[n-1], n--"] --> W{"छोटे child से<br/>बड़ा?"}
    W -- हाँ --> T["छोटे child से swap<br/>(sift DOWN)"]
    T --> W
    W -- नहीं --> D2["हो गया: O(log n)"]
```

| ऑपरेशन | लागत |
|-----------|------|
| peek min | O(1) |
| push / pop | O(log n) |
| ऐरे को **heapify** करना (आख़िरी parent से index 0 तक sift down) | **O(n)**, O(n log n) नहीं: ज़्यादातर nodes नीचे के पास हैं और थोड़ा ही sift होते हैं |
| heapsort (max-heap, max को अंत में swap, दोहराएँ) | O(n log n), in place, stable नहीं |

> 🏠 **असल ज़िंदगी का उदाहरण:** अस्पताल का emergency room। सबसे urgent मरीज़ अगला देखा जाता है, चाहे वह कभी भी आया हो।
> सबसे ज़्यादा priority वाला task चुनने वाला operating-system scheduler भी ऐसे ही काम करता है।

Heap sorted **नहीं** है। आप सिर्फ़ न्यूनतम जल्दी पा सकते हैं। किसी भी मान को खोजना अब भी O(n) है।

---

<a id="15-heap-applications"></a>
## 15. Heap के उपयोग

📄 उदाहरण: `examples/09_heap_applications.c`

| प्रश्न | Heap तरकीब | लागत |
|---------|-----------|------|
| stream के k सबसे बड़े | आकार k का **min**-heap रखें; उसका root k-वाँ सबसे बड़ा है | O(n log k), O(k) मेमोरी |
| k sorted lists merge करें | k front तत्वों का heap | O(N log k) |
| running median | नीचे के आधे के लिए **max**-heap + ऊपर के आधे के लिए **min**-heap, sizes 1 के अंदर | हर add O(log n), हर median O(1) |
| Dijkstra, Prim (Phase 10) | हमेशा सबसे सस्ते frontier node को expand करें | O(E log V) |
| scheduling / event simulation | समय के हिसाब से अगला event | हर event O(log n) |

> 💡 C में कोई `priority_queue` नहीं है। Max-heap बस **negated** मानों का min-heap है,
> और अतिरिक्त डेटा key में pack किया जा सकता है (उदाहरण 09 मान, list id और index को एक `long long` में pack करता है)।

---

# भाग D — Tries

## 16. Trie

📄 उदाहरण: `examples/10_trie.c`

**Trie** स्ट्रिंग को अक्षर दर अक्षर रखता है। हर node के 26 तक children होते हैं (छोटे अक्षरों वाले शब्दों के लिए)
और एक flag जो "यहाँ एक शब्द ख़त्म होता है" mark करता है। Prefix साझा करने वाले शब्द एक path साझा करते हैं।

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

`●` शब्द का अंत mark करता है। इस trie में cat, car, card, care, do और dove हैं।

| ऑपरेशन | लागत |
|-----------|------|
| insert / search / starts_with | **O(शब्द की लंबाई)**, चाहे कितने भी शब्द रखे हों |
| prefix वाले शब्द गिनें | O(prefix लंबाई), अगर हर node एक `pass` count रखे |
| autocomplete | prefix तक चलें, फिर DFS; a–z क्रम में children वर्णानुक्रम output देते हैं |

> 🏠 **असल ज़िंदगी का उदाहरण:** आपके फ़ोन keyboard के शब्द सुझाव; dictionary का thumb index; internet router
> जो सबसे लंबा matching IP prefix खोजता है (address bits पर **binary trie**)।

मेमोरी लागत है: हर node पर 26 pointers। बड़े alphabets के लिए हर node पर hash map इस्तेमाल करें, या
sorted child list। **Binary trie** (दो children, 0 और 1, हर bit पर एक level) "दो संख्याओं का अधिकतम XOR"
हर query O(32) में हल करता है (प्रश्न 30)।

---

# भाग E — Range queries

## 17. Segment tree

📄 उदाहरण: `examples/11_segment_tree.c`

समस्या: ऐरे अक्सर बदलता है, और आप अक्सर `a[l..r]` का योग या न्यूनतम पूछते हैं।

| तरीका | Update | Range query |
|----------|--------|-------------|
| सादा ऐरे | O(1) | O(n) |
| prefix sums (Phase 3) | O(n) | O(1) |
| **segment tree** | **O(log n)** | **O(log n)** |

हर node एक segment का उत्तर रखता है, और उसके दो children उस segment को आधा-आधा बाँटते हैं:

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

यह heap की तरह रखा जाता है: node `v` के children `2v` और `2v+1` हैं, root 1 है, और आकार **4n** का ऐरे हमेशा पर्याप्त है।

Query `[l, r]` के हर node पर तीन मामले हैं:
1. **कोई overlap नहीं** → identity लौटाएँ (योग के लिए 0, min के लिए +∞)
2. **पूरी तरह अंदर** → रखा मान लौटाएँ
3. **आंशिक** → दोनों children से पूछें और combine करें

कोई भी **associative** combine चलता है: sum, min, max, gcd, product, XOR, या पूरा struct भी
(प्रश्न 38 "range में maximum subarray sum" का उत्तर देने के लिए हर node पर चार संख्याएँ रखता है)।

> 🏠 **असल ज़िंदगी का उदाहरण:** cricket scoreboard जिसे "over 12 से over 35 के बीच runs" तुरंत बताने हैं,
> जबकि हर ball score बदलती रहती है।

---

## 18. Lazy propagation

📄 उदाहरण: `examples/12_segment_tree_lazy.c`

अब समस्या: **[l, r] के हर तत्व में x जोड़ें**। Leaves को एक-एक करके update करना O(n log n) लेता है।
इसकी बजाय **आलसी** बनें: जब node का segment पूरी तरह [l, r] के अंदर हो, उस node का sum update करें
(`sum += x × length`), `lazy[v]` में "+x pending" लिखें, और **रुकें**। बाद में, उस node के नीचे जाने से पहले,
pending मान को उसके दो children तक **push** करें।

```mermaid
flowchart TD
    Q["node v पर [l, r] पर range add x"] --> O{"overlap?"}
    O -- कोई नहीं --> N["return"]
    O -- "पूरी तरह अंदर" --> L["sum[v] += x * len<br/>lazy[v] += x<br/>return (यहीं रुकें!)"]
    O -- आंशिक --> P["lazy[v] को दोनों children तक PUSH"]
    P --> R["left और right recurse"]
    R --> U["sum[v] = sum[left] + sum[right]"]
```

> 🏠 **असल ज़िंदगी का उदाहरण:** शिक्षिका पूरे section को 5 grace marks देती है। वह 60 पंक्तियाँ edit करने की बजाय
> register के cover पर "section B के लिए +5" लिखती है, और एक पंक्ति तभी update होती है जब कोई उसे देखे।

Range update और range query दोनों **O(log n)** बन जाते हैं।

---

## 19. Fenwick tree

📄 उदाहरण: `examples/13_fenwick_tree.c`

**Binary Indexed Tree** लगभग दस lines का code और n+1 ints मेमोरी है, और O(log n) में updates के साथ prefix sums देता है।
`bit[i]` (indices 1 से शुरू) i पर ख़त्म होने वाले लंबाई `lowbit(i) = i & −i` के block का योग रखता है:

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

**Fenwick tree के साथ तरकीबें**
- range sum = `prefix(r) − prefix(l−1)`
- **range add, point query**: differences रखें। `add(l, x); add(r+1, −x)`, फिर i पर मान `prefix(i)` है।
- **inversion count**: बाएँ से दाएँ scan करें; हर a[j] के लिए, पहले के > a[j] मानों को `j − prefix(a[j])` की तरह गिनें।
  मान छोटे होने चाहिए, या पहले **compressed** (distinct मान sort करें, हर एक को उसके rank से बदलें)।

---

<a id="20-which-range-structure"></a>
## 20. कौन-सा range structure?

```mermaid
flowchart TD
    Q{"क्या ऐरे बदलता है?"} -- नहीं --> P["PREFIX SUMS (sum)<br/>sparse table (min/max)"]
    Q -- हाँ --> O{"operation invertible?<br/>(sum, xor)"}
    O -- हाँ --> F["FENWICK TREE<br/>सबसे छोटा code"]
    O -- "नहीं (min, max, gcd, custom)" --> S["SEGMENT TREE"]
    S --> R{"range UPDATES भी?"}
    R -- हाँ --> L["segment tree + LAZY"]
```

---

# भाग F — और आकार

<a id="21-n-ary-and-expression-trees"></a>
## 21. N-ary और expression trees

📄 उदाहरण: `examples/17_nary_tree.c`, `examples/16_expression_tree.c`

**N-ary trees** (कितने भी children), जैसे file system, HTML DOM, या menu system:
- हर node पर child pointers का ऐरे, या
- **left-child, right-sibling**: बस `child` और `sibling` pointers। तब कोई भी tree भेस बदला binary tree
  बन जाता है, जो C में और fixed-size embedded memory pools में काम का है।

Folder size एक **post-order** योग है, और `tree` command की तरह tree print करना एक **pre-order** walk है (उदाहरण 17)।

**Expression trees** में internal nodes पर operators और leaves पर संख्याएँ होती हैं। Post-order postfix देता है (Phase 7),
pre-order prefix देता है, और कोष्ठक के साथ in-order infix देता है। इसे evaluate करना एक post-order walk है।
Compilers ठीक यही बनाते हैं; इसे **abstract syntax tree** कहते हैं।

---

<a id="22-summary-and-common-bugs"></a>
## 22. सारांश और आम bugs

| Structure | Search | Insert | Delete | विशेष शक्ति |
|-----------|--------|--------|--------|---------------|
| binary tree | O(n) | — | — | hierarchy |
| BST (random input) | O(log n) avg | O(log n) avg | O(log n) avg | sorted क्रम, floor/ceil |
| BST (sorted input) | **O(n)** | O(n) | O(n) | — |
| AVL | O(log n) | O(log n) | O(log n) | गारंटीकृत balance |
| binary heap | O(n) | O(log n) | pop-min O(log n) | O(1) में min, heapify O(n) |
| trie | O(L) | O(L) | O(L) | prefix queries |
| segment tree | — | point update O(log n) | — | कोई भी associative range query |
| Fenwick tree | — | O(log n) | — | 10 lines में prefix sums |

| Bug | सुधार |
|-----|-----|
| `if (!t) return ...` भूलना | हर recursive tree function ख़ाली मामले से शुरू होता है |
| children से पहले parent free करना | post-order में free करें |
| BST को सिर्फ़ children के विरुद्ध validate करना | `(lo, hi)` bounds भेजें; `long long` bounds इस्तेमाल करें ताकि INT_MIN/INT_MAX keys चलें |
| BST insert जो नया node खो देता है | `t->left = insert(t->left, k)`, यानी subtree root लौटाएँ |
| तिरछे tree पर गहरी recursion | बढ़ने वाले stack के साथ iterative संस्करण इस्तेमाल करें |
| AVL: rotation के बाद ग़लत क्रम में heights update करना | जो node **नीचे** गया उसे पहले update करें |
| heap index में एक की ग़लती | 0-based: children 2i+1 और 2i+2; 1-based: 2i और 2i+1 (इन्हें न मिलाएँ) |
| segment tree ऐरे बहुत छोटा | 4n allocate करें |
| recurse करने से पहले lazy मान **push** करना भूलना | update और query दोनों में push करें |
| index 0 के साथ Fenwick tree | यह 1-based है; index 0 पर `i & −i` 0 है, इसलिए loop कभी ख़त्म नहीं होता |
| trie node pointers initialise नहीं किए | `calloc` इस्तेमाल करें |

---

<a id="23-phase-9-checklist"></a>
## 23. Phase 9 चेकलिस्ट

- [ ] Root, leaf, depth, height, और full/complete/perfect/balanced आकार समझाएँ
- [ ] 3-लाइन recursive pattern से size, height, sum, leaves, mirror और equal लिखें
- [ ] Pre/in/post-order traversals recursively **और** stack से करें; level order queue से (एक बार में एक level)
- [ ] Morris traversal समझाएँ
- [ ] Pre-order + in-order से tree दोबारा बनाएँ; null markers के साथ serialise/deserialise करें
- [ ] Diameter और max path sum के लिए "एक लौटाएँ, दूसरा record करें" इस्तेमाल करें
- [ ] LCA recursively, BST में, और binary lifting से खोजें
- [ ] BST search, insert, delete (3 मामले), validate, k-वाँ, floor/ceil, range implement करें
- [ ] समझाएँ sorted input BST को क्यों तोड़ता है; चार rotation मामलों के साथ AVL tree implement करें
- [ ] ऐरे heap implement करें: push, pop, O(n) heapify, heapsort; k-वाँ सबसे बड़ा, k-way merge, running median
- [ ] Prefix counts, delete और autocomplete के साथ trie implement करें; XOR के लिए binary trie जानें
- [ ] Segment tree (sum/min), lazy propagation (range add), और Fenwick tree (inversions समेत) implement करें
- [ ] Prefix sums, Fenwick, segment tree और lazy segment tree में से चुनें
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 10 — Graphs।
