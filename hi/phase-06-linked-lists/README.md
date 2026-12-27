# Phase 6 — Linked Lists

> **इस फ़ेज़ का लक्ष्य:** हर तरह की linked list शुरू से बनाना (singly, doubly, circular,
> array-based), पॉइंटर को बिना nodes खोए या मेमोरी leak किए सँभालना, और प्रसिद्ध
> तकनीकों में माहिर होना: dummy nodes, pointer-to-pointer, reversal, fast/slow pointers और merging।
> Linked lists पहला सच में **pointer-based** data structure है। Stacks, queues (Phase 7),
> hash-table chaining (Phase 8), trees (Phase 9) और adjacency lists (Phase 10) सब इन्हीं विचारों से बने हैं।
>
> **अनुमानित समय:** 1.5–2 सप्ताह
>
> **पूर्व-आवश्यकताएँ:** Phase 0 (structs, `malloc`/`free`, `**`, valgrind), Phase 4 (recursion)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-06-linked-lists/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 प्रोग्राम + list_util.h (साझा सहायक)
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान, सब valgrind के अंतर्गत चलते हैं (कोई leak अनुमत नहीं!)
└── Makefile             <- make / make test / make clean
```

**इस फ़ेज़ का सुनहरा नियम: हर पॉइंटर बदलाव के लिए काग़ज़ पर डिब्बे और तीर बनाएँ।** लगभग हर
linked-list bug links को ग़लत क्रम में बदलने से आता है।

---

<a id="table-of-contents"></a>
## विषय सूची

1. [Linked lists क्यों?](#1-why-linked-lists)
2. [Node और list](#2-the-node-and-the-list)
3. [Traversal](#3-traversal)
4. [Insertion](#4-insertion)
5. [Deletion](#5-deletion)
6. [Pointer-to-pointer तकनीक](#6-pointer-to-pointer)
7. [Dummy (sentinel) node](#7-the-dummy-node)
8. [Tail pointer और size रखना](#8-tail-pointer-and-size)
9. [Doubly linked lists](#9-doubly-linked-lists)
10. [Circular linked lists](#10-circular-linked-lists)
11. [Reversal](#11-reversal)
12. [Fast और slow pointers](#12-fast-and-slow-pointers)
13. [Cycle detection (Floyd)](#13-cycle-detection)
14. [Lists को merge और sort करना](#14-merging-and-sorting)
15. [तकनीकें मिलाना: प्रसिद्ध प्रश्न](#15-classic-problems)
16. [बिना malloc के linked lists (static pools)](#16-static-pools)
17. [असली दुनिया के उपयोग: LRU cache, polynomials, बड़ी संख्याएँ](#17-real-world-uses)
18. [ऐरे बनाम linked lists](#18-arrays-vs-linked-lists)
19. [आम bugs और उनसे कैसे बचें](#19-common-bugs)
20. [Phase 6 जाँच-सूची](#20-phase-6-checklist)

---

<a id="1-why-linked-lists"></a>
## 1. Linked lists क्यों?

ऐरे अपने तत्व मेमोरी में **पास-पास** रखता है। इससे index से O(1) access मिलता है, पर बीच में
insert करने का अर्थ उसके बाद सब खिसकाना (O(n)), और बढ़ाने का अर्थ दोबारा allocate करना।

Linked list हर तत्व को मेमोरी में कहीं भी अपने **node** में रखती है। हर node **अगले वाले का
पता** सहेजता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** एक ट्रेन। हर डिब्बा (node) यात्री (data) ले जाता है और अगले
> डिब्बे (pointer) से जुड़ा होता है। बीच में डिब्बा जोड़ने के लिए सिर्फ़ दो coupling बदलनी पड़ती हैं। कोई और नहीं हिलता। पर
> डिब्बे 12 तक पहुँचने के लिए, आपको डिब्बों 1 से 11 से होकर जाना पड़ता है, क्योंकि आप कूद नहीं सकते।

```mermaid
flowchart LR
    H(["head"]) --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | next"]
    C --> N(["NULL"])
```

| | ऐरे | Linked list |
|---|---|---|
| k-वें तत्व का access | **O(1)** | O(k) |
| आगे insert/delete | O(n) | **O(1)** |
| ज्ञात node के बाद insert/delete | O(n) | **O(1)** |
| बढ़ाना | realloc + कॉपी | एक node allocate |
| हर तत्व की मेमोरी | सिर्फ़ मान | मान + pointer(s) |
| cache friendliness | बेहतरीन | ख़राब (nodes बिखरे हुए) |

---

<a id="2-the-node-and-the-list"></a>
## 2. Node और list

📄 उदाहरण: `examples/01_singly_basics.c`, `examples/list_util.h`

```c
typedef struct node {
    int data;
    struct node *next;     // 'struct node' कहना ज़रूरी है: typedef अभी पूरा नहीं हुआ
} Node;

Node *head = NULL;         // ख़ाली list बस एक NULL head है
```

Nodes **heap पर ही रहने चाहिए** (`malloc`)। Local variable की तरह बना node उसके फ़ंक्शन के return होते ही मर जाता है,
और list में dangling pointer छोड़ जाता है (Phase 0, खंड 14)।

`list_util.h` हर उदाहरण और समाधान को समान सहायक देता है: `new_node`, `from_array`, `to_array`,
`equals_array`, `print_list`, `free_list` और एक परीक्षण random generator `rnd`।

---

## 3. Traversal

**यह लूप याद कर लें।** लगभग हर list फ़ंक्शन इसी से शुरू होता है:

```c
for (Node *cur = head; cur != NULL; cur = cur->next) {
    /* cur->data इस्तेमाल करें */
}
```

| कार्य | लूप की body |
|------|------------------|
| लंबाई | `n++` |
| योग | `s += cur->data` |
| खोज | `if (cur->data == key) return cur;` |
| k-वाँ node | k कदम के बाद रुकें |
| आख़िरी node | उसकी बजाय `while (cur->next)` लूप |

**Free करना:** `free(cur)` बुलाने से **पहले** `next` सहेजें, क्योंकि free के बाद आप `cur->next` नहीं पढ़ सकते:

```c
while (cur) { Node *nx = cur->next; free(cur); cur = nx; }
```

---

## 4. Insertion

📄 उदाहरण: `examples/02_insert_operations.c`

**Node `prev` के बाद insert करना। दो चरणों का क्रम मायने रखता है:**

```mermaid
flowchart LR
    subgraph before["पहले"]
        direction LR
        P1["prev: 10"] --> Q1["20"]
        N1["new: 15"]
    end
    subgraph step1["चरण 1: new->next = prev->next"]
        direction LR
        P2["prev: 10"] --> Q2["20"]
        N2["new: 15"] --> Q2
    end
    subgraph step2["चरण 2: prev->next = new"]
        direction LR
        P3["prev: 10"] --> N3["new: 15"] --> Q3["20"]
    end
    before --> step1 --> step2
```

अगर आप चरण 2 पहले करते हैं, तो `prev->next` अब 20 की ओर point नहीं करता, और बाकी list **हमेशा के लिए खो जाती है** (और leak होती है)।

| Insert | लागत | टिप्पणी |
|--------|------|-------|
| head पर | O(1) | `n->next = head; head = n;` — कॉलर का head बदलता है, इसलिए `Node **` pass करें |
| tail पर | O(n), या **tail pointer के साथ O(1)** | आख़िरी node तक चलें; ख़ाली list विशेष मामला है |
| स्थान k पर | O(k) | node k−1 तक चलें |
| sorted list में | O(n) | पहले बड़े मान से पहले रुकें |

**`Node **head` क्यों?** C arguments मान से pass करता है। `Node *head` लेने वाले फ़ंक्शन को पॉइंटर की **प्रति** मिलती है,
इसलिए प्रति को नए node की ओर point कराने से कॉलर की list नहीं बदलती। आप head का पता pass करते हैं:

```c
void push_front(Node **head, int v) {
    Node *n = new_node(v);
    n->next = *head;      // *head कॉलर का head पॉइंटर है
    *head = n;            // कॉलर का head बदलें
}
push_front(&list, 5);
```

---

## 5. Deletion

📄 उदाहरण: `examples/03_delete_operations.c`

Node delete करने के लिए आपको उसका **predecessor** चाहिए, क्योंकि predecessor का `next` उसे छोड़कर आगे जाना चाहिए:

```mermaid
flowchart LR
    A["prev: 10"] -- "prev->next = victim->next" --> C["30"]
    B["victim: 20<br/>इसे अंत में free करें"] -.-> C
```

```c
Node *victim = prev->next;
prev->next = victim->next;   // 1. bypass
free(victim);                // 2. free सिर्फ़ तब जब victim->next की ज़रूरत न रहे
```

सँभालने के विशेष मामले: **ख़ाली** list, **head** delete करना (कॉलर का head बदलता है),
**आख़िरी** node delete करना (उसके predecessor का next NULL हो जाता है), और ऐसा मान जो **नहीं मिला**।

> 🏠 **असल ज़िंदगी का उदाहरण:** हाथ पकड़े लोगों की ज़ंजीर से एक व्यक्ति को हटाना। उससे पहले वाले को
> पहले उसके बाद वाले का हाथ पकड़ना पड़ता है। तभी बीच वाला जा सकता है। अगर वह पहले छोड़ दे,
> तो ज़ंजीर टूट जाती है।

---

## 6. Pointer to pointer

📄 उदाहरण: `examples/02_insert_operations.c` (`insert_sorted`), `examples/03_delete_operations.c` (`delete_all`)

**पिछले node** को track करने की बजाय, **वह पॉइंटर track करें जिसे बदलना पड़ सकता है**: पहले ख़ुद `head`,
फिर किसी node का `next` field।

```c
Node **link = &head;                       // head पॉइंटर की ओर point करता है
while (*link && (*link)->data != v)
    link = &(*link)->next;                 // वर्तमान node के 'next' field की ओर point करता है
if (*link) {                               // मिला: *link वह पॉइंटर है जो victim की ओर point करता है
    Node *victim = *link;
    *link = victim->next;                  // head और बीच के nodes दोनों के लिए काम करता है
    free(victim);
}
```

```mermaid
flowchart LR
    L(["link"]) -.-> HP["head (pointer)"]
    HP --> A["10 | next"]
    A --> B["20 | next"]
    L2(["एक कदम के बाद link"]) -.-> AN["node 10 के अंदर<br/>'next' field"]
```

कोई `prev` variable नहीं और **head के लिए कोई विशेष मामला नहीं**। Linux kernel यही शैली इस्तेमाल करता है।

---

<a id="7-the-dummy-node"></a>
## 7. Dummy node

📄 उदाहरण: `examples/04_dummy_node.c`

**Dummy node** असली head से **पहले** रखा नकली node है, आमतौर पर stack पर local variable। तब हर असली
node का एक predecessor होता है, इसलिए insert/delete कोड को **head के लिए कोई विशेष मामला नहीं** चाहिए। काम ख़त्म होने पर
असली list `dummy.next` से शुरू होती है।

```c
Node dummy = {0, head};     // dummy.next = head
Node *prev = &dummy;
/* ... prev->next इस्तेमाल करता एक जैसा कोड ... */
return dummy.next;          // शायद बदला हुआ head
```

```mermaid
flowchart LR
    D["dummy<br/>(stack पर,<br/>कभी free नहीं)"] --> A["6"] --> B["1"] --> C["6"] --> E["2"] --> N(["NULL"])
```

> 🏠 **असल ज़िंदगी का उदाहरण:** ट्रेन का इंजन। चाहे हर यात्री डिब्बा बदल जाए, इंजन
> आगे ही रहता है, इसलिए "X के बाद डिब्बा जोड़ें" पहले डिब्बे के लिए भी वही काम करता है।

**जब भी head बदल सकता हो dummy इस्तेमाल करें:** तत्व हटाना, lists merge करना, partition करना, नई
list node दर node बनाना, और समूह उलटना।

---

<a id="8-tail-pointer-and-size"></a>
## 8. Tail pointer और size

📄 उदाहरण: `examples/05_list_with_tail.c`

List को एक struct में लपेटें:

```c
typedef struct { Node *head, *tail; int size; } List;
```

- `push_back` **O(1)** हो जाता है (अंत तक चलना नहीं), और लंबाई O(1) हो जाती है।
- लागत: **हर** ऑपरेशन को `tail` और `size` सही रखना चाहिए। प्रसिद्ध bugs हैं आख़िरी node हटाने पर
  `tail = NULL` करना भूलना, और पहला node जोड़ने पर `head = tail = n` भूलना।
- O(1) `push_back` + O(1) `pop_front` = एक **queue** (Phase 7)।

---

## 9. Doubly linked lists

📄 उदाहरण: `examples/06_doubly_linked.c`

हर node अपने **पिछले** node की ओर भी point करता है।

```mermaid
flowchart LR
    N1(["NULL"]) --- A
    A["prev | 10 | next"] <--> B["prev | 20 | next"]
    B <--> C["prev | 30 | next"]
    C --- N2(["NULL"])
```

> 🏠 **असल ज़िंदगी का उदाहरण:** web browser के back/forward बटन, या "previous" और
> "next" बटन वाली music playlist। किसी भी गाने से आप किसी भी ओर जा सकते हैं।

| लाभ | लागत |
|------|------|
| पीछे की ओर चलना | हर node पर एक अतिरिक्त पॉइंटर |
| node का पॉइंटर हो तो उसे **O(1)** में delete | insert पर **चार** links, delete पर दो अपडेट |
| दोनों सिरों पर O(1) ऑपरेशन (head + tail के साथ) | link bugs के ज़्यादा मौक़े |

**Node x delete करें:**
```c
if (x->prev) x->prev->next = x->next; else head = x->next;
if (x->next) x->next->prev = x->prev; else tail = x->prev;
free(x);
```

उदाहरण में एक `check()` फ़ंक्शन है जो list पर चलकर हर node के लिए `c->prev == previous node`
assert करता है। जब भी कोई कठिन structure बनाएँ, ऐसा checker लिखें।

**Doubly linked lists के लिए sentinel तरकीब:** निश्चित `head` और `tail` sentinel nodes रखें (जैसे LRU उदाहरण में)। तब
हर असली node के हमेशा दोनों पड़ोसी होते हैं, और सभी `if (x->prev)` जाँचें ग़ायब हो जाती हैं।

---

## 10. Circular linked lists

📄 उदाहरण: `examples/07_circular_list.c`

आख़िरी node वापस **पहले** की ओर point करता है, इसलिए कोई NULL नहीं होता।

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3"] --> D["4<br/>(tail)"]
    D --> A
```

> 🏠 **असल ज़िंदगी का उदाहरण:** ताश के खेल के लिए मेज़ के चारों ओर बैठे खिलाड़ी। आख़िरी खिलाड़ी के बाद,
> फिर पहले खिलाड़ी की बारी। Round-robin CPU scheduling ऐसे ही काम करती है।

- एक **tail** पॉइंटर रखें। Head `tail->next` है, इसलिए दोनों सिरों का O(1) access मिलता है।
- Traversal: `do { … c = c->next; } while (c != tail->next);`। NULL पर न रुकें, क्योंकि NULL है ही नहीं।
- Free करने के लिए: पहले घेरा तोड़ें (`tail->next = NULL`), फिर साधारण list की तरह free करें।
- **Josephus समस्या** स्वाभाविक रूप से फ़िट है: एक बचने तक हर k-वाँ node delete करें।

---

## 11. Reversal

📄 उदाहरण: `examples/08_reverse.c`

सबसे ज़्यादा पूछा जाने वाला linked-list प्रश्न। **तीन पॉइंटर**, O(n) समय, O(1) स्थान:

```c
Node *prev = NULL, *cur = head;
while (cur) {
    Node *next = cur->next;   // 1. बाकी सहेजें
    cur->next = prev;         // 2. यह तीर पलटें
    prev = cur;               // 3. prev आगे बढ़ाएँ
    cur = next;               // 4. cur आगे बढ़ाएँ
}
head = prev;
```

```mermaid
flowchart TD
    S0["NULL ← 1 → 2 → 3<br/>(शुरू: prev=NULL, cur=1)"] --> S1["NULL ← 1   2 → 3<br/>prev=1, cur=2"]
    S1 --> S2["NULL ← 1 ← 2   3<br/>prev=2, cur=3"]
    S2 --> S3["NULL ← 1 ← 2 ← 3<br/>prev=3, cur=NULL: head = 3"]
```

> 🏠 **असल ज़िंदगी का उदाहरण:** सब आगे देखते लोगों की कतार, हर एक का हाथ आगे वाले के कंधे पर।
> इसे उलटने के लिए, हर व्यक्ति एक-एक करके मुड़ता है और उस व्यक्ति पर हाथ रखता है जो पहले
> उसके पीछे था।

**Recursive संस्करण** (leap of faith, Phase 4): head के बाद सब उलटें, फिर पुराने दूसरे node को वापस head की ओर point कराएँ:

```c
Node *rest = reverse(head->next);
head->next->next = head;
head->next = NULL;
return rest;
```

रूप: स्थान m और n के बीच उलटें, k के समूहों में उलटें (`examples/13_reverse_k_group.c`), और जोड़ियाँ स्वैप करें।

---

<a id="12-fast-and-slow-pointers"></a>
## 12. Fast और slow pointers

📄 उदाहरण: `examples/09_fast_slow_middle.c`

दो पॉइंटर समान list में **अलग गति** से चलते हैं।

| लक्ष्य | Setup | परिणाम |
|------|-------|--------|
| बीच का node | slow +1, fast +2 | जब fast ख़त्म हो, slow बीच में है |
| पहला मध्य (list तोड़ने के लिए) | fast को head->next से शुरू करें | slow पहले मध्य पर ख़त्म |
| अंत से n-वाँ node | lead n nodes आगे से शुरू, फिर दोनों +1 | जब lead गिर जाए, trail उत्तर है |
| cycle detection | slow +1, fast +2 | वे मिलते हैं यदि और केवल यदि cycle है |

> 🏠 **असल ज़िंदगी का उदाहरण:** दो दोस्त ट्रैक पर दौड़ते हैं, एक दूसरे से दोगुना तेज़। जब तेज़ वाला
> ट्रैक ख़त्म करता है, धीमा वाला ठीक आधे निशान पर होता है। अगर ट्रैक एक **loop** है, तो तेज़ वाला आख़िरकार
> धीमे वाले को पीछे से पकड़ लेता है।

ये सब **एक पास** और O(1) अतिरिक्त स्थान लेते हैं, पहले लंबाई निकाले बिना।

---

## 13. Cycle detection

📄 उदाहरण: `examples/10_floyd_cycle.c`

एक bug, या जानबूझकर बना structure, आख़िरी node को वापस list में point करा सकता है। तब साधारण traversal **कभी ख़त्म नहीं होता**।

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3<br/>(cycle की शुरुआत)"] --> D["4"] --> E["5"]
    E --> C
```

**Floyd का एल्गोरिदम (कछुआ और ख़रगोश):**

```mermaid
flowchart TD
    A["slow = fast = head"] --> B{"fast और fast->next<br/>NULL नहीं?"}
    B -- नहीं --> N["कोई cycle नहीं"]
    B -- हाँ --> C["slow = slow->next<br/>fast = fast->next->next"]
    C --> D{"slow == fast ?"}
    D -- नहीं --> B
    D -- हाँ --> E["cycle है"]
    E --> F["p = head<br/>p और slow को एक-एक कदम हिलाएँ"]
    F --> G["जहाँ मिलें = cycle की शुरुआत"]
```

**दूसरा चरण शुरुआत क्यों खोजता है:** मान लें a = head से cycle शुरुआत की दूरी, b = शुरुआत से
मिलने के बिंदु की दूरी, और c = cycle लंबाई। Fast ने slow से दोगुना चला है:
2(a + b) = a + b + k·c, इसलिए **a = k·c − b**। मिलने के बिंदु से a कदम चलने पर ठीक
cycle की शुरुआत पर पहुँचते हैं, जहाँ head से एक पॉइंटर भी a कदम के बाद पहुँचता है।

उदाहरण इसे **हर** list लंबाई 1–15 और हर संभव cycle स्थान के लिए जाँचता है। Cycle वाली list free करने से **पहले
cycle तोड़ना** याद रखें।

---

<a id="14-merging-and-sorting"></a>
## 14. Merge और sort

📄 उदाहरण: `examples/11_merge_sorted.c`, `examples/12_merge_sort_list.c`

**दो sorted lists merge करना** मौजूदा nodes को दोबारा जोड़ता है, बिना कॉपी के: O(n + m) समय और O(1) अतिरिक्त स्थान।
Dummy node और tail पॉइंटर इस्तेमाल करें।

**Merge sort linked lists के लिए सबसे अच्छा sort है:**
- इसे random access नहीं चाहिए (quick sort और heap sort को चाहिए)
- merging सिर्फ़ दोबारा जोड़ती है, इसलिए O(n) buffer नहीं चाहिए (ऐरे के उलट)
- यह stable और हमेशा O(n log n) है

```mermaid
flowchart TD
    A["sort(list)"] --> B{"0 या 1 node?"}
    B -- हाँ --> R["उसे लौटाएँ"]
    B -- नहीं --> C["पहला मध्य खोजें (slow/fast)<br/>काटें: middle->next = NULL"]
    C --> D["left = sort(पहला आधा)"]
    C --> E["right = sort(दूसरा आधा)"]
    D --> F["return merge(left, right)"]
    E --> F
```

---

<a id="15-classic-problems"></a>
## 15. प्रसिद्ध प्रश्न

📄 उदाहरण: `examples/14_palindrome_list.c`, `examples/13_reverse_k_group.c`

बहुत सारे इंटरव्यू प्रश्न ऊपर की तकनीकों के **संयोजन** हैं:

| प्रश्न | विधि |
|---------|--------|
| पैलिंड्रोम list, O(1) स्थान | मध्य → दूसरा आधा उलटें → तुलना → वापस उलटें |
| reorder L0 Ln L1 Ln−1 … | मध्य → दूसरा आधा उलटें → बारी-बारी जोड़ें |
| दो lists का intersection | दोनों पर चलें; जब एक ख़त्म हो, दूसरी list के head पर कूदें; वे junction पर मिलते हैं |
| अंत से n-वाँ node हटाएँ | lead/trail पॉइंटर + dummy node |
| k से rotate | लंबाई निकालें, tail को head से जोड़ें, length − k पर काटें |
| दो संख्याएँ जोड़ें | दोनों पर हासिल के साथ चलें (अंक उल्टे क्रम में) |
| x के चारों ओर partition | दो dummies से दो lists बनाएँ, फिर जोड़ें |
| random pointers वाली list कॉपी करें | प्रतियाँ बीच-बीच में (A A' B B' …), randoms सेट करें, फिर अलग करें |
| 1..n के ऐरे में डुप्लिकेट खोजें | `i → a[i]` को linked list मानें और Floyd चलाएँ |

---

## 16. Static pools

📄 उदाहरण: `examples/17_static_pool_list.c`

Embedded firmware (microcontrollers, real-time systems) में `malloc` अक्सर **अनुमत नहीं** होता: heap
fragment हो सकता है, allocation समय अनिश्चित है, और शायद heap हो ही नहीं। उसकी बजाय:

- सभी nodes एक निश्चित **ऐरे** (pool) में रहते हैं
- `next` ऐरे में एक **index** है (−1 का अर्थ NULL)
- न इस्तेमाल हुए slots एक **free list** में जुड़े होते हैं: allocate = free list से pop, release = वापस push

```mermaid
flowchart LR
    subgraph pool["pool[ ] ऐरे"]
        direction LR
        S0["slot 0<br/>data 10<br/>next = −1"]
        S1["slot 1<br/>data 20<br/>next = 0"]
        S2["slot 2<br/>(ख़ाली)<br/>next = 3"]
        S3["slot 3<br/>(ख़ाली)<br/>next = −1"]
    end
    HEAD(["list head = 1"]) -.-> S1
    FREE(["free head = 2"]) -.-> S2
```

O(1) allocation, अनुमानित मेमोरी, कोई fragmentation नहीं। Slots ख़त्म होना report होता है, क्रैश नहीं।

---

<a id="17-real-world-uses"></a>
## 17. असली दुनिया के उपयोग

📄 उदाहरण: `examples/18_lru_cache_preview.c`, `examples/16_polynomial.c`, `examples/15_add_two_numbers.c`

| उपयोग | Linked list क्यों |
|-----|-------------------|
| **LRU cache** (browsers, databases, OS page cache) | उपयोग के क्रम में doubly linked list: आगे ले जाएँ O(1), पीछे से निकालें O(1) |
| **polynomials / sparse डेटा** | सिर्फ़ non-zero पद सहेजें: x¹⁰⁰⁰ + 1 को 2 nodes चाहिए, 1001 slots नहीं |
| **बड़े पूर्णांक** | हर node में एक अंक, असीमित लंबाई |
| undo/redo इतिहास, browser इतिहास | doubly linked list |
| OS process lists, free-memory blocks | कहीं भी O(1) में insert/remove |
| hash-table chaining (Phase 8), adjacency lists (Phase 10) | हर bucket/vertex की छोटी list |

**LRU cache** (Least Recently Used): जब cache भर जाए, वह वस्तु बाहर फेंकें जो सबसे
लंबे समय से इस्तेमाल नहीं हुई।

```mermaid
flowchart LR
    H["head sentinel"] <--> A["key 4<br/>सबसे हाल का"] <--> B["key 3"] <--> C["key 1<br/>सबसे पुराना"] <--> T["tail sentinel"]
```

- `get(k)`: node खोजें (array/hash table → O(1)), फिर उसे आगे ले जाएँ।
- `put(k)`: आगे insert करें। अगर cache क्षमता से ज़्यादा है, `tail.prev` हटाएँ।

> 🏠 **असल ज़िंदगी का उदाहरण:** पढ़ाई की मेज़ के पास एक छोटी किताबों की अलमारी जिसमें सिर्फ़ 5 किताबें आती हैं। हर बार जब आप
> कोई किताब इस्तेमाल करते हैं, उसे बाएँ सिरे पर वापस रखते हैं। जब नई किताब लाते हैं और अलमारी भरी हो, तो दाएँ
> सिरे वाली किताब (जिसे सबसे लंबे समय से नहीं छुआ) बड़ी अलमारी में वापस जाती है।

---

<a id="18-arrays-vs-linked-lists"></a>
## 18. ऐरे बनाम linked lists

| आवश्यकता | पसंद करें |
|------|--------|
| index से random access | ऐरे |
| आगे या बीच में बार-बार insert/delete (node पॉइंटर के साथ) | linked list |
| अज्ञात आकार, बहुत insertions | linked list (या dynamic ऐरे) |
| iteration की गति (cache) | ऐरे |
| हर तत्व की मेमोरी | ऐरे |
| स्थिर node पते (दूसरे structures nodes की ओर point करते हैं) | linked list |
| malloc अनुमत नहीं (embedded) | static pool list |

व्यवहार में, **ज़्यादातर रोज़ के कामों में dynamic ऐरे जीतते हैं** क्योंकि CPUs को सटी मेमोरी पसंद है। Linked lists
तब जीतती हैं जब आप nodes के पॉइंटर रखते हैं और उन्हें इधर-उधर जोड़ते हैं (LRU, schedulers, allocators), और दूसरे structures
के building blocks की तरह।

---

<a id="19-common-bugs"></a>
## 19. आम bugs

| Bug | लक्षण | बचाव |
|-----|---------|------------|
| बाकी list खो देना (links ग़लत क्रम में बदले) | nodes ग़ायब, leak | पुराना link मोड़ने से **पहले** नए node का next सेट करें |
| `free(cur)` फिर `cur = cur->next` | use after free (valgrind: invalid read) | पहले `next` सहेजें |
| NULL dereference (ख़ाली list पर `head->next`) | segfault | इस्तेमाल से पहले `head` / `cur->next` जाँचें |
| फ़ंक्शन head की *प्रति* बदलता है | कॉलर की list नहीं बदली | `Node **` pass करें या नया head लौटाएँ |
| tail/size अपडेट नहीं | append free किए node पर जाता है | अंत में हर insert/delete पर tail अपडेट करें |
| circular या बिगड़ी list पर अनंत लूप | प्रोग्राम अटक जाता है | circular lists के लिए stop शर्तें; detection के लिए Floyd |
| free से पहले cycle तोड़ना भूलना | double free | पहले `tail->next = NULL` |
| nodes free न करना | memory leak | अंत में `free_list`; valgrind से जाँचें |
| अपने फ़ंक्शन का नाम library वाले जैसा रखना (`cfree`, `index`) | अजीब क्रैश / tool भ्रम | अलग नाम इस्तेमाल करें (उदाहरण `cfree` से टकराया था!) |

**Debugging दिनचर्या:** हर ऑपरेशन के बाद list प्रिंट करें; doubly linked lists के लिए `check()` जैसे `assert` checkers इस्तेमाल करें;
और **हमेशा** valgrind चलाएँ। Makefile इस फ़ेज़ के हर प्रोग्राम के लिए यह करता है।

---

<a id="20-phase-6-checklist"></a>
## 20. Phase 6 जाँच-सूची

- [ ] ऐरे बनाम linked list के trade-offs समझाएँ
- [ ] Singly linked list बनाएँ, traverse करें, खोजें और free करें
- [ ] Head, tail, एक स्थान, और sorted list में insert करें, links सही क्रम में बदलते हुए
- [ ] Head, tail, मान से, स्थान से, और सभी घटनाएँ delete करें, बिना leaks
- [ ] समझाएँ head बदलने वाले फ़ंक्शन `Node **` क्यों लेते हैं
- [ ] Pointer-to-pointer तकनीक और dummy-node तकनीक इस्तेमाल करें
- [ ] head, tail और size के साथ List struct सही तरीके से सँभालें
- [ ] ज्ञात node के O(1) delete के साथ doubly linked list लागू करें, और link checker
- [ ] Tail पॉइंटर के साथ circular list लागू करें, और उससे Josephus हल करें
- [ ] List को iteratively और recursively उलटें, और k के समूहों में
- [ ] एक पास में मध्य और अंत से n-वाँ node खोजें
- [ ] Cycle detect करें, उसकी शुरुआत और लंबाई खोजें, और समझाएँ Floyd क्यों काम करता है
- [ ] दो sorted lists merge करें, और list को merge-sort करें
- [ ] तकनीकें मिलाएँ: palindrome, reorder, intersection, rotate
- [ ] Static pool और free list के साथ malloc-free list बनाएँ
- [ ] Doubly linked list से LRU cache बनाएँ
- [ ] सब कुछ valgrind के अंतर्गत शून्य errors और शून्य leaks के साथ चलाएँ
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 7 — Stacks और Queues।
