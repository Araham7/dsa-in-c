# Phase 6 — Linked Lists

> **এই ধাপের লক্ষ্য:** সব ধরনের linked list গোড়া থেকে বানানো (singly, doubly, circular,
> array-based), node না হারিয়ে বা memory leak না করে পয়েন্টার সামলানো, আর চিরাচরিত
> কৌশলে দক্ষ হওয়া: dummy node, pointer-to-pointer, reversal, fast/slow pointer আর merging।
> Linked list প্রথম সত্যিকারের **pointer-based** data structure। Stack, queue (Phase 7),
> hash-table chaining (Phase 8), tree (Phase 9) আর adjacency list (Phase 10) সবই এই ভাবনায় গড়া।
>
> **আনুমানিক সময়:** 1.5–2 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 0 (struct, `malloc`/`free`, `**`, valgrind), Phase 4 (recursion)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-06-linked-lists/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি প্রোগ্রাম + list_util.h (ভাগ করা সহায়ক)
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান, সব valgrind-এর অধীনে চলে (কোনো leak চলবে না!)
└── Makefile             <- make / make test / make clean
```

**এই ধাপের সোনালি নিয়ম: প্রতিটি পয়েন্টার বদলের জন্য কাগজে বাক্স আর তীর আঁকো।** প্রায় প্রতিটি
linked-list bug আসে ভুল ক্রমে link বদলানো থেকে।

---

<a id="table-of-contents"></a>
## সূচিপত্র

1. [Linked list কেন?](#1-why-linked-lists)
2. [Node আর list](#2-the-node-and-the-list)
3. [Traversal](#3-traversal)
4. [Insertion](#4-insertion)
5. [Deletion](#5-deletion)
6. [Pointer-to-pointer কৌশল](#6-pointer-to-pointer)
7. [Dummy (sentinel) node](#7-the-dummy-node)
8. [Tail pointer আর size রাখা](#8-tail-pointer-and-size)
9. [Doubly linked lists](#9-doubly-linked-lists)
10. [Circular linked lists](#10-circular-linked-lists)
11. [Reversal](#11-reversal)
12. [Fast আর slow pointers](#12-fast-and-slow-pointers)
13. [Cycle detection (Floyd)](#13-cycle-detection)
14. [List merge আর sort করা](#14-merging-and-sorting)
15. [কৌশল মেলানো: চিরাচরিত সমস্যা](#15-classic-problems)
16. [malloc ছাড়া linked list (static pools)](#16-static-pools)
17. [বাস্তব প্রয়োগ: LRU cache, polynomial, বড় সংখ্যা](#17-real-world-uses)
18. [অ্যারে বনাম linked list](#18-arrays-vs-linked-lists)
19. [সাধারণ bug আর কীভাবে এড়াবে](#19-common-bugs)
20. [Phase 6 চেকলিস্ট](#20-phase-6-checklist)

---

<a id="1-why-linked-lists"></a>
## 1. Linked list কেন?

অ্যারে তার উপাদান মেমরিতে **পাশাপাশি** রাখে। এতে index দিয়ে O(1) অ্যাক্সেস পাওয়া যায়, কিন্তু মাঝে
insert মানে তার পরের সব সরানো (O(n)), আর বড় করা মানে আবার allocate।

Linked list প্রতিটি উপাদান মেমরির যেকোনো জায়গায় নিজের **node**-এ রাখে। প্রতিটি node **পরেরটির
ঠিকানা** রাখে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** একটি ট্রেন। প্রতিটি কামরা (node) যাত্রী (data) বহন করে আর পরের
> কামরার (pointer) সাথে জোড়া। মাঝে কামরা যোগ করতে শুধু দুটি coupling বদলাতে হয়। আর কেউ সরে না। কিন্তু
> কামরা 12-তে পৌঁছাতে 1 থেকে 11 নম্বর কামরা পেরোতে হয়, কারণ লাফানো যায় না।

```mermaid
flowchart LR
    H(["head"]) --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | next"]
    C --> N(["NULL"])
```

| | অ্যারে | Linked list |
|---|---|---|
| k-তম উপাদান অ্যাক্সেস | **O(1)** | O(k) |
| সামনে insert/delete | O(n) | **O(1)** |
| জানা node-এর পরে insert/delete | O(n) | **O(1)** |
| বাড়ানো | realloc + কপি | একটি node allocate |
| প্রতি উপাদানের মেমরি | শুধু মান | মান + pointer(s) |
| cache friendliness | চমৎকার | খারাপ (node ছড়ানো) |

---

<a id="2-the-node-and-the-list"></a>
## 2. Node আর list

📄 উদাহরণ: `examples/01_singly_basics.c`, `examples/list_util.h`

```c
typedef struct node {
    int data;
    struct node *next;     // 'struct node' বলতেই হবে: typedef এখনো শেষ হয়নি
} Node;

Node *head = NULL;         // ফাঁকা list শুধু একটি NULL head
```

Node **heap-এই থাকতে হবে** (`malloc`)। Local variable হিসেবে বানানো node ফাংশন return করলেই মরে যায়,
আর list-এ dangling pointer রেখে যায় (Phase 0, অংশ 14)।

`list_util.h` প্রতিটি উদাহরণ আর সমাধানকে একই সহায়ক দেয়: `new_node`, `from_array`, `to_array`,
`equals_array`, `print_list`, `free_list` আর একটি পরীক্ষার random generator `rnd`।

---

## 3. Traversal

**এই লুপ মুখস্থ করো।** প্রায় প্রতিটি list ফাংশন এটা দিয়েই শুরু:

```c
for (Node *cur = head; cur != NULL; cur = cur->next) {
    /* cur->data ব্যবহার করো */
}
```

| কাজ | লুপের body |
|------|------------------|
| দৈর্ঘ্য | `n++` |
| যোগফল | `s += cur->data` |
| খোঁজ | `if (cur->data == key) return cur;` |
| k-তম node | k ধাপ পরে থামো |
| শেষ node | বদলে `while (cur->next)` লুপ |

**Free করা:** `free(cur)` ডাকার **আগে** `next` রেখে দাও, কারণ free-এর পর `cur->next` পড়া চলবে না:

```c
while (cur) { Node *nx = cur->next; free(cur); cur = nx; }
```

---

## 4. Insertion

📄 উদাহরণ: `examples/02_insert_operations.c`

**Node `prev`-এর পরে insert করা। দুই ধাপের ক্রম গুরুত্বপূর্ণ:**

```mermaid
flowchart LR
    subgraph before["আগে"]
        direction LR
        P1["prev: 10"] --> Q1["20"]
        N1["new: 15"]
    end
    subgraph step1["ধাপ 1: new->next = prev->next"]
        direction LR
        P2["prev: 10"] --> Q2["20"]
        N2["new: 15"] --> Q2
    end
    subgraph step2["ধাপ 2: prev->next = new"]
        direction LR
        P3["prev: 10"] --> N3["new: 15"] --> Q3["20"]
    end
    before --> step1 --> step2
```

ধাপ 2 আগে করলে `prev->next` আর 20-কে নির্দেশ করে না, আর বাকি list **চিরতরে হারিয়ে যায়** (আর leak হয়)।

| Insert | খরচ | টীকা |
|--------|------|-------|
| head-এ | O(1) | `n->next = head; head = n;` — কলারের head বদলায়, তাই `Node **` পাঠাও |
| tail-এ | O(n), বা **tail pointer-এ O(1)** | শেষ node পর্যন্ত চলো; ফাঁকা list বিশেষ ক্ষেত্র |
| অবস্থান k-তে | O(k) | node k−1 পর্যন্ত চলো |
| sorted list-এ | O(n) | প্রথম বড় মানের আগে থামো |

**`Node **head` কেন?** C argument মান হিসেবে পাঠায়। `Node *head` পাওয়া ফাংশন পয়েন্টারের **কপি** পায়,
তাই কপিকে নতুন node-এ নির্দেশ করালে কলারের list বদলায় না। তুমি head-এর ঠিকানা পাঠাও:

```c
void push_front(Node **head, int v) {
    Node *n = new_node(v);
    n->next = *head;      // *head হলো কলারের head পয়েন্টার
    *head = n;            // কলারের head বদলাও
}
push_front(&list, 5);
```

---

## 5. Deletion

📄 উদাহরণ: `examples/03_delete_operations.c`

Node delete করতে তার **predecessor** লাগে, কারণ predecessor-এর `next` তাকে ডিঙিয়ে যেতে হবে:

```mermaid
flowchart LR
    A["prev: 10"] -- "prev->next = victim->next" --> C["30"]
    B["victim: 20<br/>একে সবশেষে free করো"] -.-> C
```

```c
Node *victim = prev->next;
prev->next = victim->next;   // 1. bypass
free(victim);                // 2. free শুধু যখন victim->next আর লাগবে না
```

সামলানোর বিশেষ ক্ষেত্র: **ফাঁকা** list, **head** delete (কলারের head বদলায়),
**শেষ** node delete (তার predecessor-এর next NULL হয়), আর এমন মান যা **পাওয়া যায়নি**।

> 🏠 **বাস্তব জীবনের উদাহরণ:** হাত ধরা মানুষের শিকল থেকে একজনকে সরানো। তার আগের জনকে
> আগে তার পরের জনের হাত ধরতে হয়। তবেই মাঝের জন যেতে পারে। আগে ছেড়ে দিলে
> শিকল ভেঙে যায়।

---

## 6. Pointer to pointer

📄 উদাহরণ: `examples/02_insert_operations.c` (`insert_sorted`), `examples/03_delete_operations.c` (`delete_all`)

**আগের node** ট্র্যাক না করে **যে পয়েন্টার বদলাতে হতে পারে সেটা** ট্র্যাক করো: প্রথমে `head` নিজে,
তারপর কোনো node-এর `next` field।

```c
Node **link = &head;                       // head পয়েন্টারকে নির্দেশ করে
while (*link && (*link)->data != v)
    link = &(*link)->next;                 // বর্তমান node-এর 'next' field-কে নির্দেশ করে
if (*link) {                               // পাওয়া গেছে: *link সেই পয়েন্টার যা victim-কে নির্দেশ করে
    Node *victim = *link;
    *link = victim->next;                  // head আর মাঝের node দুটোতেই কাজ করে
    free(victim);
}
```

```mermaid
flowchart LR
    L(["link"]) -.-> HP["head (pointer)"]
    HP --> A["10 | next"]
    A --> B["20 | next"]
    L2(["এক ধাপ পরে link"]) -.-> AN["node 10-এর ভেতরের<br/>'next' field"]
```

কোনো `prev` variable নেই আর **head-এর জন্য বিশেষ ক্ষেত্র নেই**। Linux kernel এই শৈলী ব্যবহার করে।

---

<a id="7-the-dummy-node"></a>
## 7. Dummy node

📄 উদাহরণ: `examples/04_dummy_node.c`

**Dummy node** হলো আসল head-এর **আগে** রাখা নকল node, সাধারণত stack-এ local variable। তখন প্রতিটি আসল
node-এর একটি predecessor থাকে, তাই insert/delete কোডে **head-এর বিশেষ ক্ষেত্র লাগে না**। কাজ শেষে
আসল list `dummy.next` থেকে শুরু।

```c
Node dummy = {0, head};     // dummy.next = head
Node *prev = &dummy;
/* ... prev->next ব্যবহার করা একরূপ কোড ... */
return dummy.next;          // হয়তো বদলানো head
```

```mermaid
flowchart LR
    D["dummy<br/>(stack-এ,<br/>কখনো free নয়)"] --> A["6"] --> B["1"] --> C["6"] --> E["2"] --> N(["NULL"])
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** ট্রেনের ইঞ্জিন। প্রতিটি যাত্রী-কামরা বদলালেও ইঞ্জিন
> সামনেই থাকে, তাই "X-এর পরে কামরা জোড়ো" প্রথম কামরার জন্যও একইভাবে চলে।

**যখনই head বদলাতে পারে dummy ব্যবহার করো:** উপাদান সরানো, list merge, partition, নতুন
list node ধরে বানানো, আর দল উল্টানো।

---

<a id="8-tail-pointer-and-size"></a>
## 8. Tail pointer আর size

📄 উদাহরণ: `examples/05_list_with_tail.c`

List-কে একটি struct-এ মোড়ো:

```c
typedef struct { Node *head, *tail; int size; } List;
```

- `push_back` **O(1)** হয় (শেষ পর্যন্ত হাঁটা নয়), আর দৈর্ঘ্য O(1)।
- মূল্য: **প্রতিটি** অপারেশনকে `tail` আর `size` ঠিক রাখতে হবে। চিরাচরিত bug: শেষ node সরালে
  `tail = NULL` করতে ভোলা, আর প্রথম node যোগে `head = tail = n` ভোলা।
- O(1) `push_back` + O(1) `pop_front` = একটি **queue** (Phase 7)।

---

## 9. Doubly linked lists

📄 উদাহরণ: `examples/06_doubly_linked.c`

প্রতিটি node তার **আগের** node-কেও নির্দেশ করে।

```mermaid
flowchart LR
    N1(["NULL"]) --- A
    A["prev | 10 | next"] <--> B["prev | 20 | next"]
    B <--> C["prev | 30 | next"]
    C --- N2(["NULL"])
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** ওয়েব ব্রাউজারের back/forward বোতাম, বা "previous" আর
> "next" বোতামের গানের playlist। যেকোনো গান থেকে দুদিকেই যাওয়া যায়।

| লাভ | খরচ |
|------|------|
| পেছনের দিকে চলা | প্রতি node-এ একটি বাড়তি পয়েন্টার |
| node-এর পয়েন্টার থাকলে **O(1)**-এ delete | insert-এ **চারটি** link, delete-এ দুটি আপডেট |
| দুই প্রান্তে O(1) অপারেশন (head + tail সহ) | link bug-এর বেশি সুযোগ |

**Node x delete করো:**
```c
if (x->prev) x->prev->next = x->next; else head = x->next;
if (x->next) x->next->prev = x->prev; else tail = x->prev;
free(x);
```

উদাহরণে একটি `check()` ফাংশন আছে যা list ধরে হেঁটে প্রতিটি node-এ `c->prev == previous node`
assert করে। কঠিন structure বানালেই এমন checker লেখো।

**Doubly linked list-এর sentinel কৌশল:** স্থির `head` আর `tail` sentinel node রাখো (LRU উদাহরণের মতো)। তখন
প্রতিটি আসল node-এর সবসময় দুই প্রতিবেশী থাকে, আর সব `if (x->prev)` যাচাই উধাও।

---

## 10. Circular linked lists

📄 উদাহরণ: `examples/07_circular_list.c`

শেষ node আবার **প্রথমটিকে** নির্দেশ করে, তাই কোনো NULL নেই।

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3"] --> D["4<br/>(tail)"]
    D --> A
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** তাস খেলায় টেবিল ঘিরে বসা খেলোয়াড়। শেষ খেলোয়াড়ের পর
> আবার প্রথম খেলোয়াড়ের পালা। Round-robin CPU scheduling এভাবেই কাজ করে।

- একটি **tail** পয়েন্টার রাখো। Head হলো `tail->next`, তাই দুই প্রান্তে O(1) অ্যাক্সেস।
- Traversal: `do { … c = c->next; } while (c != tail->next);`। NULL-এ থেমো না, কারণ NULL নেই।
- Free করতে: আগে বৃত্ত ভাঙো (`tail->next = NULL`), তারপর সাধারণ list-এর মতো free করো।
- **Josephus সমস্যা** স্বাভাবিকভাবে মেলে: একটি থাকা পর্যন্ত প্রতি k-তম node delete করো।

---

## 11. Reversal

📄 উদাহরণ: `examples/08_reverse.c`

সবচেয়ে বেশি জিজ্ঞাসিত linked-list প্রশ্ন। **তিনটি পয়েন্টার**, O(n) সময়, O(1) জায়গা:

```c
Node *prev = NULL, *cur = head;
while (cur) {
    Node *next = cur->next;   // 1. বাকিটা রেখে দাও
    cur->next = prev;         // 2. এই তীর উল্টাও
    prev = cur;               // 3. prev এগোও
    cur = next;               // 4. cur এগোও
}
head = prev;
```

```mermaid
flowchart TD
    S0["NULL ← 1 → 2 → 3<br/>(শুরু: prev=NULL, cur=1)"] --> S1["NULL ← 1   2 → 3<br/>prev=1, cur=2"]
    S1 --> S2["NULL ← 1 ← 2   3<br/>prev=2, cur=3"]
    S2 --> S3["NULL ← 1 ← 2 ← 3<br/>prev=3, cur=NULL: head = 3"]
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** সবাই সামনে মুখ করা লাইন, প্রত্যেকের হাত সামনের জনের কাঁধে।
> উল্টাতে প্রত্যেকে একে একে ঘুরে সেই জনের কাঁধে হাত রাখে যে আগে
> তার পেছনে ছিল।

**Recursive সংস্করণ** (leap of faith, Phase 4): head-এর পরের সব উল্টাও, তারপর পুরোনো দ্বিতীয় node-কে আবার head-এর দিকে নির্দেশ করাও:

```c
Node *rest = reverse(head->next);
head->next->next = head;
head->next = NULL;
return rest;
```

রূপভেদ: অবস্থান m আর n-এর মাঝে উল্টাও, k-এর দলে উল্টাও (`examples/13_reverse_k_group.c`), আর জোড়া অদলবদল করো।

---

<a id="12-fast-and-slow-pointers"></a>
## 12. Fast আর slow pointers

📄 উদাহরণ: `examples/09_fast_slow_middle.c`

দুটি পয়েন্টার একই list-এ **ভিন্ন গতিতে** চলে।

| লক্ষ্য | Setup | ফল |
|------|-------|--------|
| মাঝের node | slow +1, fast +2 | fast শেষ হলে slow মাঝখানে |
| প্রথম মধ্য (list ভাঙতে) | fast শুরু করো head->next থেকে | slow প্রথম মধ্যে শেষ হয় |
| শেষ থেকে n-তম node | lead n node এগিয়ে শুরু, তারপর দুটোই +1 | lead পড়ে গেলে trail-ই উত্তর |
| cycle detection | slow +1, fast +2 | মেলে যদি ও কেবল যদি cycle থাকে |

> 🏠 **বাস্তব জীবনের উদাহরণ:** দুই বন্ধু ট্র্যাকে দৌড়ায়, একজন অন্যজনের দ্বিগুণ দ্রুত। দ্রুতজন
> ট্র্যাক শেষ করলে ধীরজন ঠিক অর্ধেক চিহ্নে। ট্র্যাক যদি **loop** হয়, দ্রুতজন শেষমেশ
> ধীরজনকে পেছন থেকে ধরে ফেলে।

এগুলো সব **এক পাস** আর O(1) অতিরিক্ত জায়গা নেয়, আগে দৈর্ঘ্য বের না করে।

---

## 13. Cycle detection

📄 উদাহরণ: `examples/10_floyd_cycle.c`

একটি bug, বা ইচ্ছাকৃত structure, শেষ node-কে আবার list-এ নির্দেশ করাতে পারে। তখন সাধারণ traversal **কখনো শেষ হয় না**।

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3<br/>(cycle-এর শুরু)"] --> D["4"] --> E["5"]
    E --> C
```

**Floyd-এর অ্যালগরিদম (কচ্ছপ আর খরগোশ):**

```mermaid
flowchart TD
    A["slow = fast = head"] --> B{"fast আর fast->next<br/>NULL নয়?"}
    B -- না --> N["কোনো cycle নেই"]
    B -- হ্যাঁ --> C["slow = slow->next<br/>fast = fast->next->next"]
    C --> D{"slow == fast ?"}
    D -- না --> B
    D -- হ্যাঁ --> E["cycle আছে"]
    E --> F["p = head<br/>p আর slow এক এক ধাপ সরাও"]
    F --> G["যেখানে মেলে = cycle-এর শুরু"]
```

**দ্বিতীয় ধাপ কেন শুরু খুঁজে পায়:** ধরো a = head থেকে cycle শুরুর দূরত্ব, b = শুরু থেকে
মিলনবিন্দুর দূরত্ব, আর c = cycle দৈর্ঘ্য। Fast হেঁটেছে slow-এর দ্বিগুণ:
2(a + b) = a + b + k·c, তাই **a = k·c − b**। মিলনবিন্দু থেকে a ধাপ হাঁটলে ঠিক
cycle-এর শুরুতে পৌঁছায়, যেখানে head থেকে একটি পয়েন্টারও a ধাপ পরে পৌঁছায়।

উদাহরণ এটা **প্রতিটি** list দৈর্ঘ্য 1–15 আর প্রতিটি সম্ভাব্য cycle অবস্থানে যাচাই করে। cycle-ওয়ালা list free করার **আগে
cycle ভাঙতে** মনে রাখো।

---

<a id="14-merging-and-sorting"></a>
## 14. Merge আর sort

📄 উদাহরণ: `examples/11_merge_sorted.c`, `examples/12_merge_sort_list.c`

**দুটি sorted list merge** বিদ্যমান node আবার জোড়ে, কপি ছাড়া: O(n + m) সময় আর O(1) অতিরিক্ত জায়গা।
Dummy node আর tail পয়েন্টার ব্যবহার করো।

**Merge sort linked list-এর সেরা sort:**
- এতে random access লাগে না (quick sort আর heap sort-এ লাগে)
- merging শুধু আবার জোড়ে, তাই O(n) buffer লাগে না (অ্যারের উল্টো)
- এটি stable আর সবসময় O(n log n)

```mermaid
flowchart TD
    A["sort(list)"] --> B{"0 বা 1টি node?"}
    B -- হ্যাঁ --> R["সেটি ফেরত দাও"]
    B -- না --> C["প্রথম মধ্য খোঁজো (slow/fast)<br/>কাটো: middle->next = NULL"]
    C --> D["left = sort(প্রথম অর্ধেক)"]
    C --> E["right = sort(দ্বিতীয় অর্ধেক)"]
    D --> F["return merge(left, right)"]
    E --> F
```

---

<a id="15-classic-problems"></a>
## 15. চিরাচরিত সমস্যা

📄 উদাহরণ: `examples/14_palindrome_list.c`, `examples/13_reverse_k_group.c`

অনেক ইন্টারভিউ সমস্যা ওপরের কৌশলের **সমাবেশ**:

| সমস্যা | রেসিপি |
|---------|--------|
| প্যালিনড্রোম list, O(1) জায়গা | মধ্য → দ্বিতীয় অর্ধেক উল্টাও → তুলনা → আবার উল্টাও |
| reorder L0 Ln L1 Ln−1 … | মধ্য → দ্বিতীয় অর্ধেক উল্টাও → পালা করে জোড়ো |
| দুটি list-এর intersection | দুটোতে হাঁটো; একটি শেষ হলে অন্য list-এর head-এ লাফাও; তারা junction-এ মেলে |
| শেষ থেকে n-তম node সরাও | lead/trail পয়েন্টার + dummy node |
| k দিয়ে rotate | দৈর্ঘ্য বের করো, tail-কে head-এ জোড়ো, length − k-তে কাটো |
| দুটি সংখ্যা যোগ | দুটোতে হাতে-রাখা নিয়ে চলো (অঙ্ক উল্টো ক্রমে) |
| x-এর চারপাশে partition | দুটি dummy দিয়ে দুটি list বানাও, তারপর জোড়ো |
| random pointer-ওয়ালা list কপি | কপি মাঝে মাঝে বসাও (A A' B B' …), random সেট করো, তারপর আলাদা করো |
| 1..n-এর অ্যারেতে ডুপ্লিকেট খোঁজো | `i → a[i]`-কে linked list ধরে Floyd চালাও |

---

## 16. Static pools

📄 উদাহরণ: `examples/17_static_pool_list.c`

Embedded firmware-এ (microcontroller, real-time system) `malloc` প্রায়ই **চলে না**: heap
fragment হতে পারে, allocation সময় অনিশ্চিত, আর heap না-ও থাকতে পারে। বদলে:

- সব node একটি স্থির **অ্যারে**-তে (pool) থাকে
- `next` অ্যারেতে একটি **index** (−1 মানে NULL)
- অব্যবহৃত slot একটি **free list**-এ জোড়া: allocate = free list থেকে pop, release = আবার push

```mermaid
flowchart LR
    subgraph pool["pool[ ] অ্যারে"]
        direction LR
        S0["slot 0<br/>data 10<br/>next = −1"]
        S1["slot 1<br/>data 20<br/>next = 0"]
        S2["slot 2<br/>(ফাঁকা)<br/>next = 3"]
        S3["slot 3<br/>(ফাঁকা)<br/>next = −1"]
    end
    HEAD(["list head = 1"]) -.-> S1
    FREE(["free head = 2"]) -.-> S2
```

O(1) allocation, পূর্বানুমেয় মেমরি, fragmentation নেই। slot ফুরোলে জানানো হয়, crash নয়।

---

<a id="17-real-world-uses"></a>
## 17. বাস্তব প্রয়োগ

📄 উদাহরণ: `examples/18_lru_cache_preview.c`, `examples/16_polynomial.c`, `examples/15_add_two_numbers.c`

| ব্যবহার | Linked list কেন |
|-----|-------------------|
| **LRU cache** (browser, database, OS page cache) | ব্যবহারের ক্রমে doubly linked list: সামনে আনো O(1), পেছন থেকে বের করো O(1) |
| **polynomial / sparse ডেটা** | শুধু অশূন্য পদ রাখো: x¹⁰⁰⁰ + 1-এ 2টি node লাগে, 1001টি slot নয় |
| **বড় পূর্ণসংখ্যা** | প্রতি node-এ একটি অঙ্ক, অসীম দৈর্ঘ্য |
| undo/redo ইতিহাস, browser ইতিহাস | doubly linked list |
| OS process list, free-memory block | যেকোনো জায়গায় O(1)-এ insert/remove |
| hash-table chaining (Phase 8), adjacency list (Phase 10) | প্রতি bucket/vertex-এ ছোট list |

**LRU cache** (Least Recently Used): cache ভরে গেলে সেই বস্তু ফেলে দাও যা সবচেয়ে
দীর্ঘ সময় ব্যবহার হয়নি।

```mermaid
flowchart LR
    H["head sentinel"] <--> A["key 4<br/>সবচেয়ে সাম্প্রতিক"] <--> B["key 3"] <--> C["key 1<br/>সবচেয়ে পুরোনো"] <--> T["tail sentinel"]
```

- `get(k)`: node খোঁজো (array/hash table → O(1)), তারপর সামনে আনো।
- `put(k)`: সামনে insert করো। cache ক্ষমতা ছাড়ালে `tail.prev` সরাও।

> 🏠 **বাস্তব জীবনের উদাহরণ:** পড়ার টেবিলের পাশে ছোট একটি বইয়ের তাক যাতে মাত্র 5টি বই ধরে। প্রতিবার
> কোনো বই ব্যবহার করলে বাঁ প্রান্তে ফিরিয়ে রাখো। নতুন বই আনলে আর তাক ভরা থাকলে ডান
> প্রান্তের বইটি (সবচেয়ে দীর্ঘ সময় ছোঁয়া হয়নি) বড় আলমারিতে ফিরে যায়।

---

<a id="18-arrays-vs-linked-lists"></a>
## 18. অ্যারে বনাম linked list

| প্রয়োজন | বেছে নাও |
|------|--------|
| index দিয়ে random access | অ্যারে |
| সামনে বা মাঝে বারবার insert/delete (node পয়েন্টারসহ) | linked list |
| অজানা আকার, অনেক insertion | linked list (বা dynamic অ্যারে) |
| iteration-এর গতি (cache) | অ্যারে |
| প্রতি উপাদানের মেমরি | অ্যারে |
| স্থির node ঠিকানা (অন্য structure node-কে নির্দেশ করে) | linked list |
| malloc চলবে না (embedded) | static pool list |

বাস্তবে **বেশিরভাগ রোজকার কাজে dynamic অ্যারে জেতে** কারণ CPU সংলগ্ন মেমরি পছন্দ করে। Linked list
জেতে যখন node-এর পয়েন্টার রেখে এদিক-ওদিক জোড়া হয় (LRU, scheduler, allocator), আর অন্য structure-এর
building block হিসেবে।

---

<a id="19-common-bugs"></a>
## 19. সাধারণ bug

| Bug | লক্ষণ | প্রতিরোধ |
|-----|---------|------------|
| বাকি list হারানো (ভুল ক্রমে link বদল) | node উধাও, leak | পুরোনো link ঘোরানোর **আগে** নতুন node-এর next সেট করো |
| `free(cur)` তারপর `cur = cur->next` | use after free (valgrind: invalid read) | আগে `next` রেখে দাও |
| NULL dereference (ফাঁকা list-এ `head->next`) | segfault | ব্যবহারের আগে `head` / `cur->next` যাচাই করো |
| ফাংশন head-এর *কপি* বদলায় | কলারের list বদলায়নি | `Node **` পাঠাও বা নতুন head ফেরত দাও |
| tail/size আপডেট নয় | append free হওয়া node-এ যায় | শেষে প্রতিটি insert/delete-এ tail আপডেট করো |
| circular বা নষ্ট list-এ অসীম লুপ | প্রোগ্রাম আটকে যায় | circular list-এ থামার শর্ত; শনাক্তে Floyd |
| free-এর আগে cycle ভাঙতে ভোলা | double free | আগে `tail->next = NULL` |
| node free না করা | memory leak | শেষে `free_list`; valgrind দিয়ে যাচাই করো |
| নিজের ফাংশনের নাম library-র মতো রাখা (`cfree`, `index`) | অদ্ভুত crash / tool বিভ্রান্তি | স্বতন্ত্র নাম দাও (উদাহরণ `cfree`-তে আটকেছিল!) |

**Debugging রুটিন:** প্রতিটি অপারেশনের পর list প্রিন্ট করো; doubly linked list-এ `check()`-এর মতো `assert` checker ব্যবহার করো;
আর **সবসময়** valgrind চালাও। Makefile এই ধাপের প্রতিটি প্রোগ্রামে এটা করে।

---

<a id="20-phase-6-checklist"></a>
## 20. Phase 6 চেকলিস্ট

- [ ] অ্যারে বনাম linked list-এর লাভ-ক্ষতি ব্যাখ্যা করো
- [ ] Singly linked list বানাও, traverse, search আর free করো
- [ ] Head, tail, একটি অবস্থান, আর sorted list-এ insert করো, সঠিক ক্রমে link বদলে
- [ ] Head, tail, মান দিয়ে, অবস্থান দিয়ে, আর সব উপস্থিতি delete করো, leak ছাড়া
- [ ] ব্যাখ্যা করো head বদলানো ফাংশন কেন `Node **` নেয়
- [ ] Pointer-to-pointer আর dummy-node কৌশল ব্যবহার করো
- [ ] head, tail আর size-সহ List struct সঠিকভাবে সামলাও
- [ ] জানা node-এর O(1) delete-সহ doubly linked list বানাও, আর link checker
- [ ] Tail পয়েন্টারসহ circular list বানাও, আর তা দিয়ে Josephus সমাধান করো
- [ ] List iteratively আর recursively উল্টাও, আর k-এর দলে
- [ ] এক পাসে মধ্য আর শেষ থেকে n-তম node খোঁজো
- [ ] Cycle শনাক্ত করো, তার শুরু আর দৈর্ঘ্য বের করো, আর ব্যাখ্যা করো Floyd কেন কাজ করে
- [ ] দুটি sorted list merge করো, আর list merge-sort করো
- [ ] কৌশল মেলাও: palindrome, reorder, intersection, rotate
- [ ] Static pool আর free list দিয়ে malloc-মুক্ত list বানাও
- [ ] Doubly linked list দিয়ে LRU cache বানাও
- [ ] সবকিছু valgrind-এর অধীনে শূন্য error আর শূন্য leak-এ চালাও
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 7 — Stacks আর Queues।
