# Phase 13 — Advanced Topics

> **इस phase का लक्ष्य:** course को उन techniques के साथ ख़त्म करना जो कठिन interviews, competitive
> programming और असली systems में आती हैं:
>
> - **string algorithms:** KMP, Z, Manacher, Aho-Corasick, suffix arrays
> - **network flow और matching**
> - exact integer arithmetic के साथ **computational geometry**
> - **advanced data structures:** skip list, treap, persistent segment tree, sqrt decomposition और Mo's algorithm
> - **practical engineering topics:** randomised algorithms, firmware के लिए fixed-block memory pool, O(1) LFU cache,
>   advanced bit tricks, और number theory (Miller-Rabin, CRT, linear sieve)
>
> हर topic पिछले phases पर बनता है। यही मुद्दा है: अब तक आप tools जोड़ते हैं।
>
> **अनुमानित समय:** 3 हफ़्ते। जो हिस्से चाहिए वे चुनें; वे काफ़ी हद तक independent हैं।
>
> **पूर्व-आवश्यकताएँ:** सभी पिछले phases, ख़ासकर 9 (trees), 10 (graphs) और 12 (DP)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-13-advanced-topics/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 solutions + helpers: flow.h (Dinic max flow), sa.h (suffix array + LCP), geom.h (integer geometry), rnd.h; सब verified
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — String algorithms**
1. [ख़ास string algorithms क्यों?](#1-why-string-algorithms)
2. [KMP और prefix function](#2-kmp)
3. [Z-algorithm](#3-z-algorithm)
4. [Manacher (सभी palindromes)](#4-manacher)
5. [Aho-Corasick (कई patterns)](#5-aho-corasick)
6. [Suffix array और LCP](#6-suffix-array)

**भाग B — Flows और matching**

7. [Maximum flow](#7-maximum-flow)
8. [Minimum cut और flows से modelling](#8-minimum-cut)
9. [Bipartite matching](#9-bipartite-matching)

**भाग C — Computational geometry**

10. [Cross product](#10-cross-product)
11. [Segments और polygons](#11-segments-and-polygons)
12. [Convex hull](#12-convex-hull)

**भाग D — Advanced data structures**

13. [Skip list](#13-skip-list)
14. [Treap (और implicit treap)](#14-treap)
15. [Persistent data structures](#15-persistent)
16. [Sqrt decomposition और Mo's algorithm](#16-sqrt-and-mo)

**भाग E — Practical engineering**

17. [Randomised algorithms](#17-randomised-algorithms)
18. [Memory pools (embedded)](#18-memory-pools)
19. [LFU cache](#19-lfu-cache)
20. [Advanced bit tricks](#20-bit-tricks)
21. [Number theory toolkit](#21-number-theory)
22. [आगे कहाँ जाएँ](#22-where-next)
23. [सारांश और आम bugs](#23-summary-and-common-bugs)
24. [Phase 13 checklist और course पूरा](#24-checklist)

---

# भाग A — String algorithms

<a id="1-why-string-algorithms"></a>
## 1. String algorithms क्यों?

Naive pattern search हर position पर pattern compare करता है: **O(n·m)**। "aaaa…a" जैसे text पर pattern
"aaa…ab" के साथ, यह worst case है। उदाहरण 01 naive search के लिए **19,001,000** comparisons और समान input पर KMP के लिए **59,000**
मापता है।

| ज़रूरत | एल्गोरिदम | समय |
|------|-----------|------|
| एक pattern, सभी occurrences | KMP या Z | O(n + m) |
| hashing-based matching | Rabin-Karp (Phase 8) | O(n + m) अपेक्षित |
| एक साथ हर palindrome | Manacher | O(n) |
| एक साथ कई patterns | Aho-Corasick | O(n + Σm + matches) |
| एक fixed text पर कई queries | suffix array (+ LCP) | O(n log n) build |

---

## 2. KMP

📄 उदाहरण: `examples/01_kmp.c`

**Prefix function** `pi[i]` `p[0..i]` के सबसे लंबे **proper prefix** की लंबाई है जो उसका
**suffix** भी है (एक "border")।

```
p  =  a  b  a  b  a  c  a
pi =  0  0  1  2  3  0  1        pi[4] = 3: "aba" "ababa" का prefix और suffix दोनों है
```

j matched अक्षरों के बाद mismatch होने पर, pattern को खिसकाएँ ताकि उसके पहले `pi[j−1]` अक्षर
अभी पढ़े गए से line up हो जाएँ। आप text में कभी पीछे नहीं जाते।

```mermaid
flowchart TD
    S["i = अगला text char, j = अब तक matched"] --> M{"t[i] == p[j]?"}
    M -- हाँ --> J["j++"]
    J --> F{"j == m?"}
    F -- हाँ --> R["i-m+1 पर match report करें<br/>j = pi[j-1]"]
    F -- नहीं --> S
    R --> S
    M -- नहीं --> Z{"j > 0?"}
    Z -- हाँ --> B["j = pi[j-1]<br/>(छोटे border पर वापस)"]
    B --> M
    Z -- नहीं --> S
```

Prefix function अकेले भी काम का है:
- string का **period**: n − pi[n−1] (प्रश्न 3)
- **आगे अक्षर जोड़कर सबसे छोटा palindrome:** s + '#' + reverse(s) का prefix function इस्तेमाल करें (प्रश्न 2)
- हर prefix कितनी बार आता है गिनना

> 🔧 **Embedded:** KMP O(m) state के साथ एक बार में एक byte process करता है, इसलिए यह UART/CAN byte stream में
> sync pattern stream को buffer किए बिना scan कर सकता है।

---

## 3. Z-algorithm

📄 उदाहरण: `examples/02_z_algorithm.c`

`z[i]` = i से शुरू होने वाले सबसे लंबे substring की लंबाई जो s के एक **prefix** के बराबर हो।

```
s = a a b x a a b
z = - 1 0 0 3 1 0
```

यह window [l, r) रखकर O(n) में चलता है: सबसे दाईं segment जो prefix से मेल खाती है।
Pattern search के लिए, `pattern + "$" + text` पर z निकालें; z ≥ |pattern| वाली हर position एक match है।
Z और KMP समान प्रश्न हल करते हैं। जो याद रखना आसान लगे वह इस्तेमाल करें।

---

## 4. Manacher

📄 उदाहरण: `examples/03_manacher.c`

Separators डालें ताकि हर palindrome की लंबाई विषम हो (`"abba"` → `"#a#b#b#a#"`)। फिर `d[i]` = i पर palindrome radius।
अब तक मिले सबसे दाएँ palindrome के अंदर, position i का एक **mirror** 2c − i पर है जिसका radius आपको पता है,
इसलिए वहाँ से शुरू करें। इससे कुल O(n) मिलता है, और उससे:
- सबसे लंबा palindromic substring
- palindromic substrings की संख्या: Σ (d[i]+1)/2

---

## 5. Aho-Corasick

📄 उदाहरण: `examples/04_aho_corasick.c`

एक pass में **कई** patterns search करने के लिए:
1. Patterns का एक **trie** बनाएँ (Phase 9)।
2. BFS से **failure links** जोड़ें। fail[v] v की string के उस सबसे लंबे proper suffix को point करता है जो trie में भी हो।
   यह KMP का prefix function है, trie तक बढ़ाया हुआ।
3. हर node और अक्षर के लिए `go[v][c]` पहले से निकालें, ताकि हर text अक्षर O(1) हो।
4. Current position पर ख़त्म होने वाले हर pattern को report करने के लिए output links इस्तेमाल करें, छोटे वालों समेत।

```mermaid
flowchart LR
    R(("root")) -->|h| H(("h"))
    H -->|e| HE(("he ●"))
    HE -->|r| HER(("her"))
    HER -->|s| HERS(("hers ●"))
    R -->|s| S(("s"))
    S -->|h| SH(("sh"))
    SH -->|e| SHE(("she ●"))
    SHE -. "fail" .-> HE
    SH -. "fail" .-> H
```

जब आप "she" पर हों और 'r' देखें, fail link से "he" जाएँ, फिर "her" जाएँ। इसलिए "ushers" में "she" और "hers" दोनों मिलते हैं।

> 🏠 **असल ज़िंदगी का उदाहरण:** antivirus signature scanning, network intrusion detection (Snort, Suricata), bad-word filters,
> और DNA में कई gene motifs खोजना।

---

## 6. Suffix array

📄 उदाहरण: `examples/05_suffix_array.c`

**Suffix array** सभी suffixes की start positions sorted क्रम में list करता है।

```
s = banana
SA     suffix      ऊपर वाले के साथ LCP
5      a           -
3      ana         1
1      anana       3
0      banana      0
4      na          0
2      nana        2
```

- Prefix doubling से **build** करें: pair (rank[i], rank[i+k]) इस्तेमाल करके पहले 1, 2, 4, … अक्षरों से sort करें।
  qsort के साथ यह O(n log² n) है।
- **Kasai's algorithm** से O(n) में **LCP**: text क्रम में suffixes पर चलते हुए, LCP हर कदम अधिकतम 1 गिरता है।

| सवाल | SA + LCP से उत्तर |
|----------|----------------------|
| क्या p आता है, और कहाँ? | SA पर binary search: O(m log n) |
| अलग substrings की संख्या | n(n+1)/2 − Σ LCP |
| सबसे लंबा दोहराया substring | max LCP |
| a और b का longest common substring | a + '#' + b का SA; अलग strings के पड़ोसियों के बीच max LCP |

> 🏠 **असल ज़िंदगी का उदाहरण:** genome search tools, full-text indexes, और `bzip2` के अंदर Burrows-Wheeler transform।

---

# भाग B — Flows और matching

## 7. Maximum flow

📄 उदाहरण: `examples/06_max_flow.c` और shared header `solutions/flow.h`

Setup एक directed network है जिसमें **capacities**, एक source s और एक sink t है। सवाल यह है कि s से t तक
हर second कितना बह सकता है।

```mermaid
flowchart LR
    S((s)) -- "16" --> A((1))
    S -- "13" --> B((2))
    A -- "10" --> B
    B -- "4" --> A
    A -- "12" --> C((3))
    C -- "9" --> B
    B -- "14" --> D((4))
    D -- "7" --> C
    C -- "20" --> T((t))
    D -- "4" --> T
```

यहाँ maximum flow 23 है।

- **Residual graph:** हर edge को एक **reverse** edge भी मिलता है। Edge पर flow भेजना उसके reverse में capacity जोड़ता है,
  ताकि एल्गोरिदम बाद में ग़लत choice को "undo" कर सके।
- **Ford-Fulkerson विचार:** जब तक s से t तक spare capacity वाला augmenting path है, उसका bottleneck भेजें।
- **Edmonds-Karp:** सबसे छोटा augmenting path (BFS) इस्तेमाल करें। O(V E²)।
- **Dinic** (`flow.h`): BFS levels बनाता है, फिर DFS level-बढ़ते edges पर एक साथ कई paths भेजता है,
  dead edges को छोड़ते हुए ("current arc" trick)। O(V² E), और व्यवहार में बहुत तेज़।

> 🏠 **असल ज़िंदगी का उदाहरण:** पानी के pipes, oil pipelines, data centres के बीच network bandwidth, और evacuation planning
> (stadium से हर मिनट कितने लोग निकल सकते हैं)।

---

## 8. Minimum cut

**Max-flow min-cut theorem:** maximum flow उन edges की सबसे छोटी कुल capacity के बराबर है जिन्हें s को t से अलग करने के लिए
हटाना पड़ता है। एल्गोरिदम ख़त्म होने के बाद, residual graph में s से अब भी पहुँचने लायक vertices minimum cut की source side
बनाते हैं। उदाहरण 06 इसे vertices के हर subset पर brute force से जाँचता है।

कई प्रश्न flow प्रश्न बन जाते हैं:

| प्रश्न | Network |
|---------|---------|
| maximum bipartite matching | s → left (cap 1), left → right (cap 1), right → t (cap 1) |
| edge-disjoint paths s → t | हर edge की capacity 1; max flow = paths की संख्या (Menger) |
| vertex-disjoint paths | हर vertex v को capacity 1 वाले v_in → v_out में तोड़ें |
| **project selection** (मुनाफ़े वाले projects लें, उनके prerequisites का पैसा दें) | s → project (profit), tool → t (cost), project → tool (∞); उत्तर = Σ profits − min cut |
| image segmentation (foreground बनाम background) | pixel likelihoods के लिए s/t edges, smoothness के लिए पड़ोसी edges |

---

## 9. Bipartite matching

📄 उदाहरण: `examples/07_bipartite_matching.c`

```mermaid
flowchart LR
    W1["worker 1"] --- J1["job A"]
    W1 --- J2["job B"]
    W2["worker 2"] --- J1
    W3["worker 3"] --- J2
    W3 --- J3["job C"]
```

**Kuhn's algorithm** DFS से हर free worker के लिए augmenting path खोजता है: free job लें, या job वाले worker से
दूसरी job पर जाने को कहें (recursively)। यह O(V·E) है, और सरल।

**König's theorem:** bipartite graph में, **minimum vertex cover** का size **maximum matching** जितना है।
Maximum independent set का size V − matching है (प्रश्न 13)।

> 🏠 **असल ज़िंदगी का उदाहरण:** students को projects, riders को taxis, interns को mentors, और tasks को machines assign करना।

---

# भाग C — Computational geometry

## 10. Cross product

📄 उदाहरण: `examples/08_geometry_basics.c`

लगभग सारी 2-D geometry एक formula पर टिकी है:

```
cross(O, A, B) = (A.x − O.x)(B.y − O.y) − (A.y − O.y)(B.x − O.x)
```

| मान | अर्थ |
|-------|---------|
| > 0 | O → A → B **बाएँ** मुड़ता है (counter-clockwise) |
| < 0 | **दाएँ** मुड़ता है (clockwise) |
| = 0 | तीनों बिंदु **collinear** हैं |
| \|value\| | triangle OAB का **दोगुना area** |

> ⚠️ **जब भी input integral हो, integers (`long long`) इस्तेमाल करें।** Floating-point "क्या यह 0 है?" tests को epsilons चाहिए और
> फिर भी near-degenerate inputs पर fail होते हैं। इस phase का हर geometry program सटीक है।

---

<a id="11-segments-and-polygons"></a>
## 11. Segments और polygons

| काम | तरीका |
|------|--------|
| क्या segments AB और CD intersect करते हैं? | C और D AB के उल्टी ओर **और** A और B CD के उल्टी ओर, साथ में collinear endpoint cases |
| polygon area | **shoelace formula**: 2·Area = \|Σ (xᵢ yᵢ₊₁ − xᵢ₊₁ yᵢ)\| |
| बिंदु polygon के अंदर? | दाईं ओर एक ray चलाएँ और crossings गिनें (विषम = अंदर); पहले "boundary पर" जाँचें |
| polygon के अंदर lattice points | **Pick's theorem**: A = I + B/2 − 1, जहाँ हर edge पर B = gcd(\|dx\|, \|dy\|) |
| क्या polygon convex है? | सभी लगातार cross products का sign समान है |

> 🏠 **असल ज़िंदगी का उदाहरण:** "क्या यह GPS point city limits / geofence के अंदर है?" (point in polygon), surveyed कोनों से ज़मीन के plot का area
> (shoelace), PCB design-rule checks (क्या दो traces intersect करते हैं?)।

---

## 12. Convex hull

📄 उदाहरण: `examples/09_convex_hull.c`

**Convex hull** सभी बिंदुओं को समाने वाला सबसे छोटा convex polygon है: कीलों के चारों ओर खींचा rubber band।

**Andrew's monotone chain**, O(n log n):
1. बिंदुओं को (x, y) से sort करें।
2. **Lower hull**, बाएँ से दाएँ: जब तक आख़िरी दो बिंदु और नया बिंदु left turn नहीं बनाते, pop करें।
3. **Upper hull**, दाएँ से बाएँ, उसी तरह।

```mermaid
flowchart TD
    A["बिंदुओं को x, फिर y से sort करें"] --> B["हर बिंदु p के लिए (बाएँ से दाएँ)"]
    B --> C{"आख़िरी दो hull points + p<br/>left turn? (cross > 0)"}
    C -- नहीं --> D["आख़िरी hull point pop करें"]
    D --> C
    C -- हाँ --> E["p push करें"]
    E --> B
    B -- "हो गया" --> F["upper hull के लिए दाएँ से बाएँ दोहराएँ"]
```

Hull के साथ, **rotating calipers** O(n) में सबसे दूर बिंदुओं की जोड़ी (diameter) देता है (प्रश्न 21)।

---

# भाग D — Advanced data structures

## 13. Skip list

📄 उदाहरण: `examples/10_skip_list.c`

**Skip list** express lanes वाली एक sorted linked list है। हर node probability ½ से level 1 तक भी जाता है,
probability ¼ से level 2 तक, और ऐसे ही।

```
level 3:  head ----------------------------> 40 ---------------> NULL
level 2:  head ----------> 17 -------------> 40 ------> 55 ----> NULL
level 1:  head ---> 8 ---> 17 ---> 25 -----> 40 ------> 55 ----> NULL
level 0:  head > 3 > 8 > 12 > 17 > 21 > 25 > 33 > 40 > 47 > 55 > NULL
```

Search करने के लिए, top level से शुरू करें और जब भी अगला node आगे निकल जाए एक level नीचे उतरें।
हर operation expected O(log n) है, बिना rotations के। Skip lists को **concurrent** बनाना आसान है, इसलिए
**Redis** sorted sets और **LevelDB/RocksDB** memtables इन्हें इस्तेमाल करते हैं।

> 🏠 **असल ज़िंदगी का उदाहरण:** express train वाली metro line। अपने stop के पास तक express लें, फिर
> slow train में बदलें।

---

## 14. Treap

📄 उदाहरण: `examples/11_treap.c`

**Treap** key से BST और random **priority** से heap है। Random priorities shape को random BST बनाती हैं,
इसलिए expected depth O(log n) है, बिना rotation case analysis के। सब कुछ दो operations से बनता है:

```mermaid
flowchart LR
    T["treap"] -- "split(k)" --> L["keys < k"]
    T -- "split(k)" --> R["keys >= k"]
    L -- "merge" --> M["treap<br/>(ज़्यादा priority<br/>root जीतता है)"]
    R -- "merge" --> M
```

- insert = split, फिर merge(merge(L, node), R)
- erase = दो बार split, फिर बीच वाला हटाएँ
- k-वाँ सबसे छोटा और rank subtree sizes से आते हैं

**Implicit treap:** key की जगह **position** से split करें। आपको एक sequence मिलता है जो position i पर insert,
delete, और **range reverse** (lazy "flip" flag से) O(log n) में support करता है। यह एक powerful "rope" structure है (प्रश्न 24)।

---

## 15. Persistent

📄 उदाहरण: `examples/12_persistent_segment_tree.c`

एक update एक path पर सिर्फ़ O(log n) nodes बदलता है। **उन nodes को copy करें** और बाकी सब share करें:
हर पुराना version उपलब्ध रहता है, हर update पर O(log n) अतिरिक्त मेमोरी में।

```mermaid
flowchart TD
    R1["root v1"] --> A["left (shared)"]
    R1 --> B1["right v1"]
    R2["root v2"] --> A
    R2 --> B2["right v2 (copy किया)"]
    B1 --> C["... shared ..."]
    B2 --> C
```

**Classic use:** a[l..r] में k-वाँ सबसे छोटा मान। Version i a[0..i−1] के मानों के counts रखता है।
Version r+1 और version l पर साथ चलें, उनके counts का **अंतर** इस्तेमाल करके।

> 🏠 **असल ज़िंदगी का उदाहरण:** "undo" history, databases में time-travel queries ("सुबह 10 बजे के हिसाब से"), और Git के commit snapshots
> जो बिना बदली files share करते हैं।

---

<a id="16-sqrt-and-mo"></a>
## 16. Sqrt और Mo

📄 उदाहरण: `examples/13_mo_algorithm.c`

- **Sqrt decomposition:** लगभग √n तत्वों के blocks, हर एक का summary। Query की cost partial blocks साथ में पूरे blocks,
  O(√n)। यह सरल और लचीला है, और अक्सर काफ़ी है जब segment tree का merge जटिल हो।
- **Mo's algorithm (offline):** queries को (l का block, r) से sort करें। दो pointers खिसकाएँ, **एक बार में एक तत्व**
  जोड़ते या हटाते हुए। कुल O((n + q)·√n)। यह उन चीज़ों के लिए काम करता है जिन्हें merge करना कठिन पर update करना आसान हो, जैसे
  range में **अलग मानों की संख्या**।

---

# भाग E — Practical engineering

## 17. Randomised algorithms

📄 उदाहरण: `examples/14_random_sampling.c`

| एल्गोरिदम | विचार |
|-----------|------|
| **Fisher-Yates shuffle** | `for i = n−1..1: swap(a[i], a[rand(0..i)])`: हर permutation बराबर संभव है |
| ❌ "rand(0..n−1) से swap" | **biased**। 3 तत्वों के साथ, उदाहरण 14 600k में से 89k बनाम 111k permutation frequencies मापता है |
| **reservoir sampling** | अनजान लंबाई की stream से k items चुनें: item i probability k/(i+1) से एक random slot बदलता है |
| randomised quicksort/quickselect | random pivot worst case को बेहद असंभव बना देता है |
| **Karger's min cut** | random edges contract करें; ज़्यादा probability से minimum cut पाने के लिए काफ़ी बार दोहराएँ (प्रश्न 38) |
| Monte Carlo | random sampling से अनुमान; error 1/√N की तरह घटता है |

**Las Vegas** एल्गोरिदम हमेशा सही होते हैं, random running time के साथ (randomised quicksort)।
**Monte Carlo** एल्गोरिदम का running time fixed है और वे शायद सही होते हैं (Karger, random bases के साथ Miller-Rabin)।

---

## 18. Memory pools

📄 उदाहरण: `examples/15_memory_pool.c`

Firmware `malloc` से क्यों बचता है: timing deterministic नहीं, दिनों चलने के बाद **fragmentation** बढ़ता है, और
MISRA C जैसे safety standards initialisation के बाद dynamic allocation मना करते हैं।

**Fixed-block pool** एक static ऐरे है जो बराबर blocks में बँटा है। Free blocks एक linked list बनाते हैं जो
**ख़ुद free blocks के अंदर से पिरोई** होती है:

```mermaid
flowchart LR
    FL["free_list"] --> B3["block 3"]
    B3 --> B7["block 7"]
    B7 --> B1["block 1"]
    B1 --> N["NULL"]
```

- alloc = head pop करें, free = वापस push करें। दोनों **O(1)** हैं, बिना fragmentation और बिना छिपे headers के।
- उदाहरण 15 **double frees और foreign pointers भी पकड़ता है** (debug checks जो development builds में रखने चाहिए)।
- FreeRTOS/Zephyr memory slabs, network packet buffers, और game engines (bullets, particles) में इस्तेमाल होता है।

> 🔧 अलग sizes के लिए, कई pools रखें (32, 64, 128, 256 bytes) और fit होने वाला सबसे छोटा block चुनें।
> यह "size-class allocator" है, modern mallocs के पीछे का विचार।

---

## 19. LFU cache

📄 उदाहरण: `examples/16_lfu_cache.c`

**Least-frequently-used** eviction (बराबरी least recently used से टूटी), O(1) get और put के साथ:
- key → node lookup
- **हर frequency** के लिए एक doubly linked list, सबसे नया node head पर
- `min_freq` = अभी मौजूद सबसे छोटी frequency। नए key की frequency हमेशा 1 होती है, इसलिए insert के बाद
  `min_freq = 1`। जब node min list से अगली पर जाता है और उसे ख़ाली छोड़ देता है, `min_freq++`।

LRU (Phase 6) हाल के items रखता है; LFU लोकप्रिय items रखता है। असली caches (CDNs, databases) अक्सर दोनों मिलाते हैं।

---

## 20. Bit tricks

📄 उदाहरण: `examples/17_bit_tricks_sos.c`

| Trick | Code |
|-------|------|
| m के सभी submasks | `for (s = m; s; s = (s − 1) & m)`: सभी masks पर 3ⁿ जोड़ियाँ |
| सबसे नीचा set bit / उसे clear करें | `x & −x` / `x & (x − 1)` |
| **Gray code** (हर कदम एक bit बदलता है) | `g = i ^ (i >> 1)`; inverse = prefix XOR |
| क्रम में सभी k-subsets (Gosper's hack) | `c = x & −x; r = x + c; x = (((r ^ x) >> 2) / c) \| r;` |
| **SOS DP**: हर mask के लिए, सभी submasks का sum | हर bit b के लिए, bit b वाले हर mask के लिए: `F[mask] += F[mask ^ (1 << b)]`: O(3ⁿ) की जगह O(n 2ⁿ) |

> 🔧 **Embedded:** rotary encoders और absolute position sensors Gray code output करते हैं, इसलिए transition के बीच ली गई reading
> अधिकतम एक step ग़लत होती है।

---

## 21. Number theory

📄 उदाहरण: `examples/18_number_theory_advanced.c`

| Tool | उपयोग |
|------|-----|
| bases {2, …, 37} के साथ **Miller-Rabin** | **हर 64-bit संख्या** के लिए deterministic primality test, a·b mod n के लिए `__int128` इस्तेमाल करके |
| **extended Euclid** | ax + by = gcd(a, b) वाले x, y खोजें, जो **modular inverse** देता है |
| **Chinese remainder theorem** | x ≡ a₁ (mod m₁) और x ≡ a₂ (mod m₂) को एक congruence में जोड़ें, या पकड़ें कि कोई नहीं है |
| **linear sieve** | ≤ N सभी primes साथ में हर संख्या का सबसे छोटा prime factor O(N) में, इसलिए कोई भी n ≤ N O(log n) में factorise होता है |

> 🏠 **असल ज़िंदगी का उदाहरण:** "हर 6 और 10 मिनट वाले timers हर 30 मिनट पर साथ चलते हैं" (CRT/lcm)। RSA key generation
> को बड़े primes (Miller-Rabin) और inverses (extended Euclid) चाहिए।

---

<a id="22-where-next"></a>
## 22. आगे कहाँ?

अब आप DSA का core जानते हैं। अगर और आगे जाना हो तो ये स्वाभाविक अगले कदम हैं:

| Topic | क्या जोड़ता है |
|-------|--------------|
| FFT / NTT | polynomials और बड़े integers का O(n log n) में गुणा; DSP में convolutions भी, जो ECE background के लिए सही है |
| heavy-light decomposition, centroid decomposition | trees पर path और distance queries |
| link-cut trees, Euler-tour trees | trees जिनका shape बदलता है |
| min-cost max-flow, Hungarian algorithm | weighted matching और transport प्रश्न |
| suffix automaton, palindromic tree | सबसे मज़बूत string structures |
| B-trees, LSM-trees | databases और file systems असल में क्या इस्तेमाल करते हैं |
| lock-free data structures | ISRs/threads के बीच बिना locks के share होने वाले ring buffers और queues |
| practice | LeetCode (patterns), Codeforces/CodeChef (speed और depth), और सब कुछ याद से C में दोबारा implement करना |

---

<a id="23-summary-and-common-bugs"></a>
## 23. सारांश और आम bugs

| Topic | मुख्य complexity | मुख्य विचार |
|-------|----------------|----------|
| KMP / Z | O(n + m) | जो पहले match हो चुका उसे दोबारा इस्तेमाल करें |
| Manacher | O(n) | सबसे दाएँ palindrome के अंदर mirror |
| Aho-Corasick | O(n + Σm + matches) | trie + failure links |
| suffix array + LCP | O(n log² n) + O(n) | doubling, फिर Kasai |
| Dinic | O(V² E) | level graph + blocking flow |
| Kuhn matching | O(V E) | augmenting paths |
| convex hull | O(n log n) | sort + सिर्फ़ left turns |
| skip list / treap | O(log n) अपेक्षित | rotations की जगह randomness |
| persistent segment tree | O(log n) प्रति version | सिर्फ़ बदला path copy करें |
| Mo's algorithm | O((n + q)√n) | offline queries का क्रम बदलें |
| memory pool | O(1) | free blocks के अंदर free list |

| Bug | सुधार |
|-----|-----|
| KMP: पूरे match के बाद `j = pi[j−1]` भूलना | overlapping matches खोजने के लिए ज़रूरी |
| text में आने वाले separator के साथ Z search | ऐसा अक्षर चुनें जो आ ही न सके |
| Aho-Corasick लंबे patterns के अंदर छोटे miss करता है | हर position पर output/fail links follow करें |
| i + k ≥ n के लिए ग़लत rank इस्तेमाल करता suffix array comparator | उसे −1 मानें (सबसे छोटा) |
| reverse edges के बिना flow | हर edge e को एक partner e^1 चाहिए |
| current-arc pointer के बिना Dinic | बहुत धीमा हो जाता है; `it[u]` रखें |
| floating point के साथ geometry | integer cross products (`long long`) इस्तेमाल करें |
| ग़लती से collinear points रखता hull | cross ≤ 0 तक pop करें (या < 0 अगर उन्हें रखना हो) |
| treap: split/merge के बाद subtree sizes update करना भूलना | हर छुए node पर `upd()` call करें |
| biased shuffle | rand(0..i) के साथ Fisher-Yates इस्तेमाल करें |
| memory pool: pointer से छोटा block | BLOCK_SIZE ≥ sizeof(void *), और aligned रखें |
| a*b mod n में Miller-Rabin overflow | `unsigned __int128` इस्तेमाल करें |

---

## 24. Checklist

- [ ] KMP (prefix function) और Z-algorithm, साथ में period और shortest-palindrome tricks
- [ ] Manacher: सबसे लंबा palindrome और palindromic substrings की गिनती
- [ ] कई patterns के लिए Aho-Corasick
- [ ] Suffix array + LCP: अलग substrings, longest repeated/common substring
- [ ] Max flow (Edmonds-Karp, Dinic), min cut, और प्रश्नों को flows की तरह model करना
- [ ] Bipartite matching (Kuhn, और flow से), König's theorem
- [ ] Integer geometry: cross product, segment intersection, shoelace, point in polygon, convex hull
- [ ] Skip list, treap (और implicit treap), persistent segment tree, sqrt decomposition, Mo's algorithm
- [ ] Fisher-Yates, reservoir sampling, Karger; Las Vegas बनाम Monte Carlo
- [ ] Double-free detection के साथ fixed-block memory pool
- [ ] O(1) LFU cache
- [ ] Submask enumeration, Gray code, Gosper's hack, SOS DP
- [ ] Miller-Rabin, extended Euclid / inverse, CRT, linear sieve
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

---

<a id="-course-complete"></a>
### 🎓 Course पूरा

आप C pointers (Phase 0) से complexity, arrays, recursion, sorting, linked structures, hashing,
trees, graphs, greedy, divide and conquer, और DP से होते हुए यहाँ advanced topics तक आ गए हैं। हर phase में आपने सब कुछ
pure C में implement किया और **brute force से test किया**। यह आदत किसी भी एक एल्गोरिदम से ज़्यादा क़ीमती है।

अब क्या करें:
1. Core structures याद से दोबारा implement करके **revise** करें (heap, DSU, segment tree, Dijkstra, KMP, knapsack)
   बिना देखे।
2. LeetCode और Codeforces पर **patterns practise** करें। अटक जाएँ तो हर README के decision flowcharts पर वापस आएँ।
3. **अपने projects में इस्तेमाल करें।** Ring buffers, memory pools, CRC, state machines और priority queues रोज़ के
   firmware tools हैं।
