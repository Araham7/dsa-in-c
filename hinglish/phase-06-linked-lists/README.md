# Phase 6 — Linked Lists

> **Is phase ka lakshya:** har tarah ki linked list shuru se banana (singly, doubly, circular,
> array-based), pointers ko bina nodes khoye ya memory leak kiye sambhalna, aur classic
> techniques mein maahir hona: dummy nodes, pointer-to-pointer, reversal, fast/slow pointers aur merging.
> Linked lists pehla sach mein **pointer-based** data structure hai. Stacks, queues (Phase 7),
> hash-table chaining (Phase 8), trees (Phase 9) aur adjacency lists (Phase 10) sab inhi ideas se bane hain.
>
> **Andaazit samay:** 1.5–2 hafte
>
> **Pehle se zaroori:** Phase 0 (structs, `malloc`/`free`, `**`, valgrind), Phase 4 (recursion).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-06-linked-lists/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 programs + list_util.h (saajhe helpers)
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions, sab valgrind ke neeche chalte hain (koi leak allowed nahi!)
└── Makefile             <- make / make test / make clean
```

**Is phase ka sunehra niyam: har pointer badlaav ke liye kaagaz par dibbe aur teer banao.** Lagbhag har
linked-list bug links ko galat kram mein badalne se aata hai.

---

<a id="table-of-contents"></a>
## Vishay suchi

1. [Linked lists kyun?](#1-why-linked-lists)
2. [Node aur list](#2-the-node-and-the-list)
3. [Traversal](#3-traversal)
4. [Insertion](#4-insertion)
5. [Deletion](#5-deletion)
6. [Pointer-to-pointer technique](#6-pointer-to-pointer)
7. [Dummy (sentinel) node](#7-the-dummy-node)
8. [Tail pointer aur size rakhna](#8-tail-pointer-and-size)
9. [Doubly linked lists](#9-doubly-linked-lists)
10. [Circular linked lists](#10-circular-linked-lists)
11. [Reversal](#11-reversal)
12. [Fast aur slow pointers](#12-fast-and-slow-pointers)
13. [Cycle detection (Floyd)](#13-cycle-detection)
14. [Lists ko merge aur sort karna](#14-merging-and-sorting)
15. [Techniques milaana: classic problems](#15-classic-problems)
16. [Bina malloc ke linked lists (static pools)](#16-static-pools)
17. [Asli duniya ke upyog: LRU cache, polynomials, bade numbers](#17-real-world-uses)
18. [Arrays vs linked lists](#18-arrays-vs-linked-lists)
19. [Aam bugs aur unse kaise bachein](#19-common-bugs)
20. [Phase 6 checklist](#20-phase-6-checklist)

---

<a id="1-why-linked-lists"></a>
## 1. Linked lists kyun?

Array apne elements memory mein **paas-paas** rakhta hai. Isse index se O(1) access milta hai, par beech mein
insert karne ka matlab uske baad sab khiskaana (O(n)), aur badhaane ka matlab dobara allocate karna.

Linked list har element ko memory mein kahin bhi apne **node** mein rakhti hai. Har node **agle wale ka
address** store karta hai.

> 🏠 **Asli zindagi ka udaharan:** ek train. Har coach (node) yatri (data) le jaata hai aur agle
> coach (pointer) se juda hota hai. Beech mein coach jodne ke liye sirf do coupling badalni padti hain. Koi aur nahi hilta. Par
> coach 12 tak pahunchne ke liye, aapko coaches 1 se 11 se hokar jaana padta hai, kyunki aap kood nahi sakte.

```mermaid
flowchart LR
    H(["head"]) --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | next"]
    C --> N(["NULL"])
```

| | Array | Linked list |
|---|---|---|
| k-th element access | **O(1)** | O(k) |
| aage insert/delete | O(n) | **O(1)** |
| jaane-maane node ke baad insert/delete | O(n) | **O(1)** |
| badhaana | realloc + copy | ek node allocate |
| har element ki memory | sirf value | value + pointer(s) |
| cache friendliness | behtareen | kharaab (nodes bikhre hue) |

---

<a id="2-the-node-and-the-list"></a>
## 2. Node aur list

📄 Udaharan: `examples/01_singly_basics.c`, `examples/list_util.h`

```c
typedef struct node {
    int data;
    struct node *next;     // 'struct node' kehna zaroori hai: typedef abhi poora nahi hua
} Node;

Node *head = NULL;         // KHAALI list bas ek NULL head hai
```

Nodes **heap par hi rehne chahiye** (`malloc`). Local variable ki tarah bana node uske function ke return hote hi mar jaata hai,
aur list mein dangling pointer chhod jaata hai (Phase 0, section 14).

`list_util.h` har example aur solution ko same helpers deta hai: `new_node`, `from_array`, `to_array`,
`equals_array`, `print_list`, `free_list` aur ek test random generator `rnd`.

---

## 3. Traversal

**Ye loop yaad kar lo.** Lagbhag har list function isi se shuru hota hai:

```c
for (Node *cur = head; cur != NULL; cur = cur->next) {
    /* cur->data use karo */
}
```

| Kaam | Loop ki body |
|------|------------------|
| length | `n++` |
| sum | `s += cur->data` |
| search | `if (cur->data == key) return cur;` |
| k-th node | k steps ke baad ruko |
| aakhri node | uski jagah `while (cur->next)` loop |

**Free karna:** `free(cur)` call karne se **pehle** `next` save karo, kyunki free ke baad aap `cur->next` nahi padh sakte:

```c
while (cur) { Node *nx = cur->next; free(cur); cur = nx; }
```

---

## 4. Insertion

📄 Udaharan: `examples/02_insert_operations.c`

**Node `prev` ke baad insert karna. Do steps ka kram maayne rakhta hai:**

```mermaid
flowchart LR
    subgraph before["Pehle"]
        direction LR
        P1["prev: 10"] --> Q1["20"]
        N1["new: 15"]
    end
    subgraph step1["Step 1: new->next = prev->next"]
        direction LR
        P2["prev: 10"] --> Q2["20"]
        N2["new: 15"] --> Q2
    end
    subgraph step2["Step 2: prev->next = new"]
        direction LR
        P3["prev: 10"] --> N3["new: 15"] --> Q3["20"]
    end
    before --> step1 --> step2
```

Agar aap step 2 pehle karte ho, to `prev->next` ab 20 ki taraf point nahi karta, aur baaki list **hamesha ke liye kho jaati hai** (aur leak hoti hai).

| Insert | Keemat | Notes |
|--------|------|-------|
| head par | O(1) | `n->next = head; head = n;` — caller ka head badalta hai, isliye `Node **` pass karo |
| tail par | O(n), ya **tail pointer ke saath O(1)** | aakhri node tak chalo; khaali list special case hai |
| position k par | O(k) | node k−1 tak chalo |
| sorted list mein | O(n) | pehli badi value se pehle ruko |

**`Node **head` kyun?** C arguments value se pass karta hai. `Node *head` lene wale function ko pointer ki **copy** milti hai,
isliye copy ko naye node ki taraf point karwane se caller ki list nahi badalti. Aap head ka address pass karte ho:

```c
void push_front(Node **head, int v) {
    Node *n = new_node(v);
    n->next = *head;      // *head caller ka head pointer hai
    *head = n;            // caller ka head badlo
}
push_front(&list, 5);
```

---

## 5. Deletion

📄 Udaharan: `examples/03_delete_operations.c`

Node delete karne ke liye aapko uska **predecessor** chahiye, kyunki predecessor ka `next` use chhodkar aage jaana chahiye:

```mermaid
flowchart LR
    A["prev: 10"] -- "prev->next = victim->next" --> C["30"]
    B["victim: 20<br/>ise AAKHIR mein free karo"] -.-> C
```

```c
Node *victim = prev->next;
prev->next = victim->next;   // 1. bypass
free(victim);                // 2. free sirf tab jab victim->next ki zaroorat na rahe
```

Sambhalne ke special cases: **khaali** list, **head** delete karna (caller ka head badalta hai),
**aakhri** node delete karna (uske predecessor ka next NULL ho jaata hai), aur aisi value jo **nahi mili**.

> 🏠 **Asli zindagi ka udaharan:** haath pakde logon ki zanjeer se ek insaan ko hatana. Usse pehle wale ko
> pehle uske baad wale ka haath pakadna padta hai. Tabhi beech wala jaa sakta hai. Agar woh pehle chhod de,
> to zanjeer toot jaati hai.

---

## 6. Pointer to pointer

📄 Udaharan: `examples/02_insert_operations.c` (`insert_sorted`), `examples/03_delete_operations.c` (`delete_all`)

**Pichhle node** ko track karne ki jagah, **woh pointer track karo jise badalna pad sakta hai**: pehle khud `head`,
phir kisi node ka `next` field.

```c
Node **link = &head;                       // head pointer ki taraf point karta hai
while (*link && (*link)->data != v)
    link = &(*link)->next;                 // current node ke 'next' field ki taraf point karta hai
if (*link) {                               // mila: *link woh pointer hai jo victim ki taraf point karta hai
    Node *victim = *link;
    *link = victim->next;                  // head AUR beech ke nodes dono ke liye kaam karta hai
    free(victim);
}
```

```mermaid
flowchart LR
    L(["link"]) -.-> HP["head (pointer)"]
    HP --> A["10 | next"]
    A --> B["20 | next"]
    L2(["ek step ke baad link"]) -.-> AN["node 10 ke andar<br/>'next' field"]
```

Koi `prev` variable nahi aur **head ke liye koi special case nahi**. Linux kernel yahi style use karta hai.

---

<a id="7-the-dummy-node"></a>
## 7. Dummy node

📄 Udaharan: `examples/04_dummy_node.c`

**Dummy node** asli head se **pehle** rakha nakli node hai, aam taur par stack par local variable. Tab har asli
node ka ek predecessor hota hai, isliye insert/delete code ko **head ke liye koi special case nahi** chahiye. Kaam khatam hone par
asli list `dummy.next` se shuru hoti hai.

```c
Node dummy = {0, head};     // dummy.next = head
Node *prev = &dummy;
/* ... prev->next use karta ek jaisa code ... */
return dummy.next;          // shayad badla hua head
```

```mermaid
flowchart LR
    D["dummy<br/>(stack par,<br/>kabhi free nahi)"] --> A["6"] --> B["1"] --> C["6"] --> E["2"] --> N(["NULL"])
```

> 🏠 **Asli zindagi ka udaharan:** train ka engine. Chahe har yatri coach badal jaaye, engine
> aage hi rehta hai, isliye "X ke baad coach jodo" pehle coach ke liye bhi wahi kaam karta hai.

**Jab bhi head badal sakta ho dummy use karo:** elements hatana, lists merge karna, partition karna, naya
list node dar node banana, aur groups ulatna.

---

<a id="8-tail-pointer-and-size"></a>
## 8. Tail pointer aur size

📄 Udaharan: `examples/05_list_with_tail.c`

List ko ek struct mein lapeto:

```c
typedef struct { Node *head, *tail; int size; } List;
```

- `push_back` **O(1)** ho jaata hai (aakhir tak chalna nahi), aur length O(1) ho jaati hai.
- Keemat: **har** operation ko `tail` aur `size` sahi rakhna chahiye. Classic bugs hain aakhri node hatane par
  `tail = NULL` karna bhoolna, aur pehla node jodne par `head = tail = n` bhoolna.
- O(1) `push_back` + O(1) `pop_front` = ek **queue** (Phase 7).

---

## 9. Doubly linked lists

📄 Udaharan: `examples/06_doubly_linked.c`

Har node apne **pichhle** node ki taraf bhi point karta hai.

```mermaid
flowchart LR
    N1(["NULL"]) --- A
    A["prev | 10 | next"] <--> B["prev | 20 | next"]
    B <--> C["prev | 30 | next"]
    C --- N2(["NULL"])
```

> 🏠 **Asli zindagi ka udaharan:** web browser ke back/forward buttons, ya "previous" aur
> "next" buttons wali music playlist. Kisi bhi gaane se aap kisi bhi taraf ja sakte ho.

| Fayda | Keemat |
|------|------|
| peeche ki taraf chalna | har node par ek extra pointer |
| node ka pointer ho to use **O(1)** mein delete | insert par **chaar** links, delete par do update |
| dono siron par O(1) operations (head + tail ke saath) | link bugs ke zyada mauke |

**Node x delete karo:**
```c
if (x->prev) x->prev->next = x->next; else head = x->next;
if (x->next) x->next->prev = x->prev; else tail = x->prev;
free(x);
```

Example mein ek `check()` function hai jo list par chalkar har node ke liye `c->prev == previous node`
assert karta hai. Jab bhi koi mushkil structure banao, aisa checker likho.

**Doubly linked lists ke liye sentinel trick:** fixed `head` aur `tail` sentinel nodes rakho (jaise LRU example mein). Tab
har asli node ke hamesha dono padosi hote hain, aur saare `if (x->prev)` checks gayab ho jaate hain.

---

## 10. Circular linked lists

📄 Udaharan: `examples/07_circular_list.c`

Aakhri node wapas **pehle** ki taraf point karta hai, isliye koi NULL nahi hota.

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3"] --> D["4<br/>(tail)"]
    D --> A
```

> 🏠 **Asli zindagi ka udaharan:** taash ke khel ke liye mez ke chaaron taraf baithe khiladi. Aakhri khiladi ke baad,
> phir pehle khiladi ki baari. Round-robin CPU scheduling aise hi kaam karti hai.

- Ek **tail** pointer rakho. Head `tail->next` hai, isliye dono siron ka O(1) access milta hai.
- Traversal: `do { … c = c->next; } while (c != tail->next);`. NULL par mat ruko, kyunki NULL hai hi nahi.
- Free karne ke liye: pehle ghera todo (`tail->next = NULL`), phir saadhaaran list ki tarah free karo.
- **Josephus problem** swaabhaavik roop se fit hai: ek bachne tak har k-th node delete karo.

---

## 11. Reversal

📄 Udaharan: `examples/08_reverse.c`

Sabse zyada poocha jaane wala linked-list sawaal. **Teen pointers**, O(n) time, O(1) space:

```c
Node *prev = NULL, *cur = head;
while (cur) {
    Node *next = cur->next;   // 1. baaki save karo
    cur->next = prev;         // 2. ye teer palto
    prev = cur;               // 3. prev aage badhao
    cur = next;               // 4. cur aage badhao
}
head = prev;
```

```mermaid
flowchart TD
    S0["NULL ← 1 → 2 → 3<br/>(shuru: prev=NULL, cur=1)"] --> S1["NULL ← 1   2 → 3<br/>prev=1, cur=2"]
    S1 --> S2["NULL ← 1 ← 2   3<br/>prev=2, cur=3"]
    S2 --> S3["NULL ← 1 ← 2 ← 3<br/>prev=3, cur=NULL: head = 3"]
```

> 🏠 **Asli zindagi ka udaharan:** sab aage dekhte logon ki line, har ek ka haath aage wale ke kandhe par.
> Ise ulatne ke liye, har insaan ek-ek karke mudta hai aur us insaan par haath rakhta hai jo pehle
> uske peeche tha.

**Recursive version** (leap of faith, Phase 4): head ke baad sab ulto, phir purane doosre node ko wapas head ki taraf point karwao:

```c
Node *rest = reverse(head->next);
head->next->next = head;
head->next = NULL;
return rest;
```

Variants: positions m aur n ke beech ulto, k ke groups mein ulto (`examples/13_reverse_k_group.c`), aur jodiyan swap karo.

---

<a id="12-fast-and-slow-pointers"></a>
## 12. Fast aur slow pointers

📄 Udaharan: `examples/09_fast_slow_middle.c`

Do pointers same list mein **alag speeds** se chalte hain.

| Lakshya | Setup | Result |
|------|-------|--------|
| beech ka node | slow +1, fast +2 | jab fast khatam ho, slow beech mein hai |
| pehla beech (list todne ke liye) | fast ko head->next se shuru karo | slow pehle beech par khatam |
| aakhir se n-th node | lead n nodes aage se shuru, phir dono +1 | jab lead gir jaaye, trail jawab hai |
| cycle detection | slow +1, fast +2 | woh milte hain agar aur sirf agar cycle hai |

> 🏠 **Asli zindagi ka udaharan:** do dost track par daudte hain, ek doosre se do guna tez. Jab tez wala
> track khatam karta hai, dheema wala theek aadhe nishaan par hota hai. Agar track ek **loop** hai, to tez wala aakhirkaar
> dheeme wale ko peeche se pakad leta hai.

Ye sab **ek pass** aur O(1) extra space lete hain, pehle length nikaale bina.

---

## 13. Cycle detection

📄 Udaharan: `examples/10_floyd_cycle.c`

Ek bug, ya jaan-boojhkar bana structure, aakhri node ko wapas list mein point karwa sakta hai. Tab saadhaaran traversal **kabhi khatam nahi hota**.

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3<br/>(cycle ki shuruaat)"] --> D["4"] --> E["5"]
    E --> C
```

**Floyd ka algorithm (kachhua aur khargosh):**

```mermaid
flowchart TD
    A["slow = fast = head"] --> B{"fast aur fast->next<br/>NULL nahi?"}
    B -- Nahi --> N["koi cycle nahi"]
    B -- Haan --> C["slow = slow->next<br/>fast = fast->next->next"]
    C --> D{"slow == fast ?"}
    D -- Nahi --> B
    D -- Haan --> E["cycle hai"]
    E --> F["p = head<br/>p aur slow ko ek-ek step hilao"]
    F --> G["jahan milein = cycle ki shuruaat"]
```

**Doosra charan shuruaat kyun dhoondhta hai:** maano a = head se cycle shuruaat ki doori, b = shuruaat se
milne ke point ki doori, aur c = cycle length. Fast ne slow se do guna chala hai:
2(a + b) = a + b + k·c, isliye **a = k·c − b**. Milne ke point se a steps chalne par theek
cycle ki shuruaat par pahunchte hain, jahan head se ek pointer bhi a steps ke baad pahunchta hai.

Example ise **har** list length 1–15 aur har sambhav cycle position ke liye verify karta hai. Cycle wali list free karne se **pehle
cycle todna** yaad rakho.

---

<a id="14-merging-and-sorting"></a>
## 14. Merge aur sort

📄 Udaharan: `examples/11_merge_sorted.c`, `examples/12_merge_sort_list.c`

**Do sorted lists merge karna** maujooda nodes ko dobara jodta hai, bina copy ke: O(n + m) time aur O(1) extra space.
Dummy node plus tail pointer use karo.

**Merge sort linked lists ke liye sabse accha sort hai:**
- ise random access nahi chahiye (quick sort aur heap sort ko chahiye)
- merging sirf dobara jodti hai, isliye O(n) buffer nahi chahiye (arrays ke ulat)
- ye stable aur hamesha O(n log n) hai

```mermaid
flowchart TD
    A["sort(list)"] --> B{"0 ya 1 node?"}
    B -- Haan --> R["use return karo"]
    B -- Nahi --> C["PEHLA beech dhoondho (slow/fast)<br/>kaato: middle->next = NULL"]
    C --> D["left = sort(pehla aadha)"]
    C --> E["right = sort(doosra aadha)"]
    D --> F["return merge(left, right)"]
    E --> F
```

---

## 15. Classic problems

📄 Udaharan: `examples/14_palindrome_list.c`, `examples/13_reverse_k_group.c`

Bahut saare interview problems upar ki techniques ke **combinations** hain:

| Problem | Recipe |
|---------|--------|
| palindrome list, O(1) space | beech → doosra aadha ulto → compare → wapas ulto |
| reorder L0 Ln L1 Ln−1 … | beech → doosra aadha ulto → baari-baari jodo |
| do lists ka intersection | dono par chalo; jab ek khatam ho, doosri list ke head par kood; woh junction par milte hain |
| aakhir se n-th node hatao | lead/trail pointers + dummy node |
| k se rotate | length nikaalo, tail ko head se jodo, length − k par kaato |
| do numbers jodo | dono par carry ke saath chalo (digits ulte kram mein) |
| x ke aas-paas partition | do dummies se do lists banao, phir jodo |
| random pointers wali list copy karo | copies beech-beech mein (A A' B B' …), randoms set karo, phir alag karo |
| 1..n ke array mein duplicate dhoondho | `i → a[i]` ko linked list maano aur Floyd chalao |

---

## 16. Static pools

📄 Udaharan: `examples/17_static_pool_list.c`

Embedded firmware (microcontrollers, real-time systems) mein `malloc` aksar **allowed nahi** hota: heap
fragment ho sakta hai, allocation time anishchit hai, aur shayad heap ho hi nahi. Uski jagah:

- saare nodes ek fixed **array** (pool) mein rehte hain
- `next` array mein ek **index** hai (−1 matlab NULL)
- na use hue slots ek **free list** mein jude hote hain: allocate = free list se pop, release = wapas push

```mermaid
flowchart LR
    subgraph pool["pool[ ] array"]
        direction LR
        S0["slot 0<br/>data 10<br/>next = −1"]
        S1["slot 1<br/>data 20<br/>next = 0"]
        S2["slot 2<br/>(khaali)<br/>next = 3"]
        S3["slot 3<br/>(khaali)<br/>next = −1"]
    end
    HEAD(["list head = 1"]) -.-> S1
    FREE(["free head = 2"]) -.-> S2
```

O(1) allocation, anumaanit memory, koi fragmentation nahi. Slots khatam hona report hota hai, crash nahi.

---

<a id="17-real-world-uses"></a>
## 17. Asli duniya ke upyog

📄 Udaharan: `examples/18_lru_cache_preview.c`, `examples/16_polynomial.c`, `examples/15_add_two_numbers.c`

| Upyog | Linked list kyun |
|-----|-------------------|
| **LRU cache** (browsers, databases, OS page cache) | use ke kram mein doubly linked list: aage le jao O(1), peeche se nikaalo O(1) |
| **polynomials / sparse data** | sirf non-zero terms store karo: x¹⁰⁰⁰ + 1 ko 2 nodes chahiye, 1001 slots nahi |
| **bade integers** | har node mein ek digit, asimit length |
| undo/redo history, browser history | doubly linked list |
| OS process lists, free-memory blocks | kahin bhi O(1) mein insert/remove |
| hash-table chaining (Phase 8), adjacency lists (Phase 10) | har bucket/vertex ki chhoti list |

**LRU cache** (Least Recently Used): jab cache bhar jaaye, woh item bahar phenko jo sabse
lambe samay se use nahi hua.

```mermaid
flowchart LR
    H["head sentinel"] <--> A["key 4<br/>sabse haal ka"] <--> B["key 3"] <--> C["key 1<br/>sabse purana"] <--> T["tail sentinel"]
```

- `get(k)`: node dhoondho (array/hash table → O(1)), phir use aage le jao.
- `put(k)`: aage insert karo. Agar cache capacity se zyada hai, `tail.prev` hatao.

> 🏠 **Asli zindagi ka udaharan:** padhaai ki mez ke paas ek chhoti bookshelf jismein sirf 5 kitaabein aati hain. Har baar jab aap
> koi kitaab use karte ho, use left sire par wapas rakhte ho. Jab nayi kitaab laate ho aur shelf bhari ho, to right
> sire wali kitaab (jise sabse lambe samay se nahi chhua) badi almaari mein wapas jaati hai.

---

## 18. Arrays vs linked lists

| Zaroorat | Pasand karo |
|------|--------|
| index se random access | array |
| aage ya beech mein baar-baar insert/delete (node pointer ke saath) | linked list |
| anjaan size, bahut insertions | linked list (ya dynamic array) |
| iteration ki speed (cache) | array |
| har element ki memory | array |
| sthir node addresses (doosre structures nodes ki taraf point karte hain) | linked list |
| malloc allowed nahi (embedded) | static pool list |

Vyavhaar mein, **zyadatar roz ke kaamon mein dynamic arrays jeet-te hain** kyunki CPUs ko lagaatar memory pasand hai. Linked lists
tab jeet-ti hain jab aap nodes ke pointers rakhte ho aur unhe idhar-udhar jodte ho (LRU, schedulers, allocators), aur doosre structures
ke building blocks ki tarah.

---

<a id="19-common-bugs"></a>
## 19. Aam bugs

| Bug | Lakshan | Bachaav |
|-----|---------|------------|
| baaki list kho dena (links galat kram mein badle) | nodes gayab, leak | purana link modne se **pehle** naye node ka next set karo |
| `free(cur)` phir `cur = cur->next` | use after free (valgrind: invalid read) | pehle `next` save karo |
| NULL dereference (khaali list par `head->next`) | segfault | use karne se pehle `head` / `cur->next` check karo |
| function head ki *copy* badalta hai | caller ki list nahi badli | `Node **` pass karo ya naya head return karo |
| tail/size update nahi | append free kiye node par jaata hai | aakhir mein har insert/delete par tail update karo |
| circular ya bigdi list par anant loop | program atak jaata hai | circular lists ke liye stop conditions; detection ke liye Floyd |
| free se pehle cycle todna bhoolna | double free | pehle `tail->next = NULL` |
| nodes free na karna | memory leak | aakhir mein `free_list`; valgrind se check karo |
| apne function ka naam library wale jaisa rakhna (`cfree`, `index`) | ajeeb crashes / tool confusion | alag naam use karo (example `cfree` se takraya tha!) |

**Debugging routine:** har operation ke baad list print karo; doubly linked lists ke liye `check()` jaise `assert` checkers use karo;
aur **hamesha** valgrind chalao. Makefile is phase ke har program ke liye ye karta hai.

---

## 20. Phase 6 checklist

- [ ] Array vs linked list ke trade-offs samjhao
- [ ] Singly linked list banao, traverse karo, search karo aur free karo
- [ ] Head, tail, ek position, aur sorted list mein insert karo, links sahi kram mein badalte hue
- [ ] Head, tail, value se, position se, aur saari ghatnaayein delete karo, bina leaks
- [ ] Samjhao head badalne wale functions `Node **` kyun lete hain
- [ ] Pointer-to-pointer technique aur dummy-node technique use karo
- [ ] head, tail aur size ke saath List struct sahi tareeke se sambhalo
- [ ] Jaane-maane node ke O(1) delete ke saath doubly linked list implement karo, plus link checker
- [ ] Tail pointer ke saath circular list implement karo, aur usse Josephus hal karo
- [ ] List ko iteratively aur recursively ulto, aur k ke groups mein
- [ ] Ek pass mein beech aur aakhir se n-th node dhoondho
- [ ] Cycle detect karo, uski shuruaat aur length dhoondho, aur samjhao Floyd kyun kaam karta hai
- [ ] Do sorted lists merge karo, aur list ko merge-sort karo
- [ ] Techniques milao: palindrome, reorder, intersection, rotate
- [ ] Static pool aur free list ke saath malloc-free list banao
- [ ] Doubly linked list se LRU cache banao
- [ ] Sab kuch valgrind ke neeche zero errors aur zero leaks ke saath chalao
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 7 — Stacks aur Queues.
