# Phase 7 — Stacks aur Queues

> **Is phase ka lakshya:** stacks, queues, circular buffers, deques aur saadhaaran priority
> queues ko kai tareekon se implement karna, aur unke classic upyog seekhna: bracket matching, expression
> conversion aur evaluation, **monotonic stack** (next greater element, histogram), undo/redo,
> embedded I/O ke liye ring buffers, aur **BFS**. Ye do "seemit" lists computing ki sabse zyada
> use hone wali structures mein se hain.
>
> **Andaazit samay:** 1.5 hafte
>
> **Pehle se zaroori:** Phase 0 (arrays, structs), Phase 3 (sliding window, deque idea), Phase 6 (linked lists).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-07-stacks-queues/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 19 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions, brute force / reference models se verify kiye
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Stacks**
1. [Stack kya hai?](#1-what-is-a-stack)
2. [Array-based stack](#2-array-based-stack)
3. [Badhne wale aur linked-list stacks](#3-growable-and-linked-stacks)
4. [Stacks kahan dikhte hain](#4-where-stacks-appear)
5. [Balanced brackets](#5-balanced-brackets)
6. [Infix, prefix, postfix](#6-infix-prefix-postfix)
7. [Infix → postfix (shunting-yard)](#7-shunting-yard)
8. [Expressions evaluate karna](#8-evaluating-expressions)
9. [Monotonic stack](#9-the-monotonic-stack)
10. [Histogram mein sabse bada rectangle](#10-largest-rectangle)
11. [Min stack aur doosre augmented stacks](#11-min-stack)
12. [Undo / redo](#12-undo-redo)

**Part B — Queues**

13. [Queue kya hai?](#13-what-is-a-queue)
14. [Seedhi array queue fail kyun hoti hai](#14-naive-array-queue)
15. [Circular queue (ring buffer)](#15-circular-queue)
16. [Embedded systems mein ring buffers](#16-embedded-ring-buffer)
17. [Linked-list queue](#17-linked-list-queue)
18. [Deque](#18-deque)
19. [Ek se doosra banana](#19-queue-from-stacks-and-vice-versa)
20. [Priority queues (pehli nazar)](#20-priority-queues)
21. [BFS: queue ka sabse dhaansu upyog](#21-bfs)
22. [Saaraansh aur aam bugs](#22-summary-and-common-bugs)
23. [Phase 7 checklist](#23-phase-7-checklist)

---

# Part A — Stacks

<a id="1-what-is-a-stack"></a>
## 1. Stack kya hai?

📄 Udaharan: `examples/01_stack_array.c`

> **Stack** ek aisi list hai jismein aap sirf **ek sire**, yaani **top**, par jod aur hata sakte ho.
> Aakhir mein daala item pehle nikalta hai: **LIFO** (Last In, First Out).

> 🏠 **Asli zindagi ka udaharan:** shaadi ke buffet mein plates ka dher. Saaf plates upar rakhi jaati hain, aur mehmaan
> upar se lete hain. Sabse neeche wali plate pehle rakhi gayi thi aur aakhir mein li jaayegi.

| Operation | Matlab | Keemat |
|-----------|---------|------|
| `push(x)` | x ko upar rakho | O(1) |
| `pop()` | top hatao aur return karo | O(1) |
| `peek()` / `top()` | top ko bina hataye dekho | O(1) |
| `is_empty()` | kya stack khaali hai? | O(1) |

```mermaid
flowchart LR
    subgraph S["stack (top right mein)"]
        direction LR
        A["10"] --- B["20"] --- C["30 ← top"]
    end
    P["push(40)"] -- "upar jaata hai" --> C
    C -- "pop() 30 return karta hai" --> Q["30"]
```

---

## 2. Array-based stack

```c
typedef struct { int items[CAP]; int top; } Stack;   // top = items ki sankhya

push: items[top++] = x;      // store karo, phir top upar le jao
pop : x = items[--top];      // top neeche le jao, phir padho
```

```
index:  0    1    2    3
      [ 10 | 20 | 30 |    ]     top = 3 → agli khaali jagah; top item items[2] hai
```

Hamesha do error cases sambhalo:
- **overflow**: jab `top == CAP` ho tab push
- **underflow**: jab `top == 0` ho tab pop ya peek

Functions safalta/vifalta ke liye `1`/`0` return karte hain aur values output pointer se dete hain: is course mein har jagah yahi API style hai.

---

<a id="3-growable-and-linked-stacks"></a>
## 3. Badhne wale aur linked stacks

📄 Udaharan: `examples/02_stack_dynamic.c`, `examples/03_stack_linked.c`

| Implementation | Push | Memory | Notes |
|----------------|------|--------|-------|
| fixed array | O(1) | fixed | sabse saral; overflow ho sakta hai; embedded ke liye behtareen |
| dynamic array (bharne par double) | amortised O(1) | badhta hai | aam vikalp; cache-friendly |
| linked list (head = top) | O(1) | har item ka ek node | kabhi bharta nahi; har push par malloc |

---

<a id="4-where-stacks-appear"></a>
## 4. Stacks kahan dikhte hain

| Upyog | Stack kyun |
|-----|-------------|
| **function calls** (call stack, Phase 4) | sabse haal ki call pehle return hoti hai |
| bracket matching, HTML/XML tag matching | sabse haal ka na band bracket pehle band hona chahiye |
| expression conversion aur evaluation | operators apne operands ka intezaar karte hain |
| undo/redo, browser back button | sabse haal ka kaam pehle undo hota hai |
| DFS (Phase 10), backtracking | gehra jao, sabse haal ke mod par wapas aao |
| kuch bhi ulatna | sab push karo, ulte kram mein pop karo |
| "sabse paas ka bada/chhota" problems | monotonic stack |

---

## 5. Balanced brackets

📄 Udaharan: `examples/04_balanced_brackets.c`

```mermaid
flowchart TD
    A["agla character c padho"] --> B{"c opening bracket hai?"}
    B -- Haan --> C["c push karo"] --> A
    B -- Nahi --> D{"c closing bracket hai?"}
    D -- Nahi --> A
    D -- Haan --> E{"stack khaali, ya top<br/>c se match nahi karta?"}
    E -- Haan --> F["is position par ERROR"]
    E -- Nahi --> G["pop"] --> A
    A -- "string ka aakhir" --> H{"stack khaali?"}
    H -- Haan --> I["balanced ✔"]
    H -- Nahi --> J["ERROR: band na hua bracket"]
```

> 🏠 **Asli zindagi ka udaharan:** ek ke andar ek dibbe. Baad mein khola dibba use rakhne wale dibbe se **pehle** band hona chahiye.
> `{ [ ( ) ] }` theek hai, par `( [ ) ]` andar wala khula rehte hue bahar wala dibba band karne ki koshish karta hai.

Example **pehli error ka index** report karta hai, jo compiler karta hai jab woh kehta hai "line 42 par `}` gayab".

---

## 6. Infix, prefix, postfix

| Notation | Udaharan | Operator ki jagah | Kaun use karta hai |
|----------|---------|-------------------|---------|
| **Infix** | `a + b * c` | operands ke beech | insaan (precedence niyam aur brackets chahiye) |
| **Prefix** (Polish) | `+ a * b c` | operands se pehle | Lisp |
| **Postfix** (Reverse Polish) | `a b c * +` | operands ke baad | stack machines, purane HP calculators, JVM, compilers |

Postfix aur prefix ko **kabhi brackets ya precedence niyam nahi chahiye**: tokens ka kram sab batata hai.
Postfix mein `(a + b) * c` bas `a b + c *` hai.

**Precedence aur associativity** (C mein, aur is course mein):

| Operator | Precedence | Associativity |
|----------|-----------|---------------|
| `^` (power) | 3 | **right** (`a^b^c = a^(b^c)`) |
| `*` `/` | 2 | left (`a/b/c = (a/b)/c`) |
| `+` `-` | 1 | left |

---

## 7. Shunting-yard

📄 Udaharan: `examples/05_infix_to_postfix.c`

Dijkstra ka algorithm **ek operator stack** se infix ko postfix mein badalta hai.

> 🏠 **Asli zindagi ka udaharan:** naam railway ke **shunting yard** se aaya hai. Wagons (operands) seedhe
> jaane wali train mein jaate hain, jabki engines (operators) side track (stack) par apni baari aane tak intezaar karte hain.

```mermaid
flowchart TD
    A["agla token t"] --> B{"t ka type?"}
    B -- "operand" --> C["output mein likho"]
    B -- "(" --> D["push"]
    B -- ")" --> E["'(' tak operators output mein pop karo<br/>'(' phenk do"]
    B -- "operator" --> F["jab tak top ZYADA precedence wala operator ho,<br/>ya BARABAR precedence aur t left-associative ho:<br/>use output mein pop karo"]
    F --> G["t push karo"]
    C --> A
    D --> A
    E --> A
    G --> A
    A -- "input ka aakhir" --> H["bache saare operators output mein pop karo"]
```

**`a + b * c` ka trace:**

| Token | Kaam | Stack | Output |
|-------|--------|-------|--------|
| a | output | | a |
| + | push | + | a |
| b | output | + | a b |
| * | `*` `+` ko harata hai, isliye push | + * | a b |
| c | output | + * | a b c |
| end | sab pop | | a b c * + |

---

<a id="8-evaluating-expressions"></a>
## 8. Expressions evaluate karna

📄 Udaharan: `examples/06_postfix_prefix_eval.c`, `examples/07_infix_eval_two_stacks.c`

**Postfix: ek number stack ke saath left se right scan karo.**

```
"2 3 4 * +"
2 → [2]      3 → [2 3]     4 → [2 3 4]
* → pop 4, pop 3, push 12 → [2 12]
+ → pop 12, pop 2, push 14 → [14]     answer 14
```

> ⚠️ **`-` aur `/` ke liye kram maayne rakhta hai:** pehle pop ki gayi value **right** operand hai.
> `7 2 -` ka matlab 7 − 2: pop b = 2, pop a = 7, a − b nikaalo.

**Prefix:** **right se left** scan karo. Pehle pop ki gayi value ab **left** operand hai.

**Seedha infix:** **do stacks** use karo, ek numbers ke liye aur ek operators ke liye. Shunting-yard chalao, par jab bhi woh
operator output karta, uski jagah use upar ke do numbers par **lagao**. Example kai-digit numbers aur **unary minus**
(`-5 + 3`, `2 * (-3 + 10)`) bhi sambhalta hai, jahan operand ki ummeed ho wahan aaye `-` ko `0 −` maankar.

**Har evaluator ko chahiye error checks:** operator ke liye bahut kam operands, aakhir mein bache operands, zero se bhaag, aur
mismatched brackets.

---

<a id="9-the-monotonic-stack"></a>
## 9. Monotonic stack

📄 Udaharan: `examples/08_monotonic_stack.c`

**Problem:** har element ke liye, uske right mein **next greater element** dhoondho. Brute force O(n²) hai.

**Idea:** un elements ka stack rakho jo apne jawab ka **abhi bhi intezaar kar rahe** hain. Unki values neeche se upar
**ghatti** hain. Jab badi value aati hai, woh har chhote intezaar karte element ka jawab hai, isliye sabko pop karo.

> 🏠 **Asli zindagi ka udaharan:** right ki taraf dekhte hue ek row mein khade log, har koi apne se lambe pehle insaan ko
> dekhna chahta hai. Jab right se koi lamba insaan aata hai, abhi bhi intezaar karte saare chhote logon ko aakhirkaar jawab mil jaata hai aur woh
> intezaar karne wale group se chale jaate hain.

```mermaid
flowchart TD
    A["har index i ke liye"] --> B{"stack khaali nahi AUR<br/>a[top], a[i] se kam ?"}
    B -- Haan --> C["answer[top] = a[i]<br/>pop"] --> B
    B -- Nahi --> D["i push karo"]
    D --> A
    A -- "ho gaya" --> E["stack mein abhi bhi jo hai:<br/>answer = −1 (koi nahi)"]
```

```
a = [4 5 2 25]
i=0 (4):  stack [4]
i=1 (5):  5 > 4 → NGE(4)=5, pop;  stack [5]
i=2 (2):  stack [5 2]
i=3 (25): 25 > 2 → NGE(2)=25; 25 > 5 → NGE(5)=25; stack [25]
end:      NGE(25) = −1
```

Har index ek baar push aur zyada se zyada ek baar pop hota hai → **O(n)**.

| Sawaal | Stack rakhta hai | Scan disha / kab pop |
|----------|-------------|---------------------------|
| right mein agla bada | ghatti values | jab tak top < current pop |
| right mein agla chhota | badhti values | jab tak top > current pop |
| pichhla bada (jaise **stock span**) | ghatta | jab tak top ≤ current pop; jawab = naya top |
| pichhla chhota | badhta | jab tak top ≥ current pop |
| circular array | — | i ko 0..2n−1 par loop, a[i % n] use karke |

**Stock span:** aaj tak lagaatar kitne din keemat ≤ aaj ki thi? Ye **pichhli badi** keemat tak ki doori hai.

---

<a id="10-largest-rectangle"></a>
## 10. Sabse bada rectangle

📄 Udaharan: `examples/09_largest_rectangle.c`

Heights `[2 1 5 6 2 3]` ke bars: unke neeche fit hone wala sabse bada rectangle kya hai? (Jawab: **10**, bars 5 aur 6, chaudaai 2.)

Har bar ke liye, **uski poori height** ka sabse chauda rectangle left aur right tab tak phailta hai jab tak **chhota** bar na mile. Dono
seemaayein **badhti** heights ke monotonic stack se aati hain:

- jab index i par chhota bar aaye, bar j pop karo: uski right seema i hai
- uski left seema stack ka naya top hai
- area = h[j] × (i − left − 1)

Aakhir mein height-0 ka bar jodo taaki sab pop ho jaaye. O(n). Ye **binary
matrix mein maximal rectangle** ka bhi mool hai (har row ko histogram ka base maano; Problem 20).

---

## 11. Min stack

📄 Udaharan: `examples/10_min_stack.c`

**O(1) mein minimum** return karne ke liye, ek doosra stack rakho jahan `mins[i]` = `items[0..i]` ka minimum.

```
push 5: items [5]        mins [5]
push 3: items [5 3]      mins [5 3]
push 7: items [5 3 7]    mins [5 3 3]
push 2: items [5 3 7 2]  mins [5 3 3 2]   ← get_min = 2
pop   : items [5 3 7]    mins [5 3 3]     ← get_min = 3 phir se
```

Wahi "har item ke saath extra jaankari rakho" idea max-stack deta hai, ya aisa stack jo O(1) mein apna jod ya average batata hai.

---

## 12. Undo redo

📄 Udaharan: `examples/19_undo_redo.c`

```mermaid
flowchart LR
    T["naya kaam"] -- "push" --> U["UNDO stack"]
    T -. "saaf karta hai" .-> R["REDO stack"]
    U -- "undo: pop, asar ulto" --> R
    R -- "redo: pop, phir lagao" --> U
```

> 🏠 **Asli zindagi ka udaharan:** kisi bhi editor mein Ctrl+Z / Ctrl+Y. Do baar undo karke phir kuch naya type karne par, woh do
> undo kiye kaam phir redo nahi ho sakte, kyunki redo stack saaf ho gaya.

---

# Part B — Queues

<a id="13-what-is-a-queue"></a>
## 13. Queue kya hai?

> **Queue** **rear** par jodta hai aur **front** se hatata hai. Pehle aaya item pehle nikalta hai: **FIFO** (First In, First Out).

> 🏠 **Asli zindagi ka udaharan:** railway ticket counter ki line. Naye log peeche judte hain, aur aage wale insaan
> ko pehle seva milti hai. Koi line nahi tod sakta.

| Operation | Matlab | Keemat |
|-----------|---------|------|
| `enqueue(x)` | rear par x jodo | O(1) |
| `dequeue()` | front se hatao | O(1) |
| `front()` | front dekho | O(1) |

```mermaid
flowchart LR
    IN["enqueue(40)"] --> R["rear: 30"]
    subgraph Q["queue"]
        direction RL
        R --- M["20"] --- F["front: 10"]
    end
    F --> OUT["dequeue() → 10"]
```

---

<a id="14-naive-array-queue"></a>
## 14. Seedhi array queue

📄 Udaharan: `examples/11_queue_naive_vs_circular.c`

Agar `front` aur `rear` sirf right hi jaate hain, to queue array ke aakhir ki taraf **khisakti** hai:

```
[ _ _ _ _ 7 8 ]    front = 4, rear = 6 = CAP → 4 khaali jagah ke saath "bhari" batati hai!
```

Har dequeue par har element left khiskaane se ye theek hota hai, par dequeue O(n) ho jaata hai. Asli sudhaar hai **wrap around** karna.

---

## 15. Circular queue

📄 Udaharan: `examples/11_queue_naive_vs_circular.c`

Array ko ek **ring** maano: aakhri slot ke baad phir slot 0 aata hai (`% CAP`).

```mermaid
flowchart LR
    S0["slot 0"] --> S1["slot 1"] --> S2["slot 2"] --> S3["slot 3"] --> S4["slot 4"] --> S5["slot 5"] --> S0
```

```c
enqueue: data[(front + count) % CAP] = x;  count++;
dequeue: x = data[front];  front = (front + 1) % CAP;  count--;
full  : count == CAP        empty: count == 0
```

> 🏠 **Asli zindagi ka udaharan:** 6 seats wala jhoola. Jab ride seat 6 ke aage jaati hai to wapas seat 1 par aati hai. Kabhi kuch
> khiskaane ki zaroorat nahi padti.

**Bhari aur khaali mein farq karna:** sirf `front` aur `rear` ke saath, dono sthitiyan `front == rear` jaisi dikhti hain. Ek **count** rakhkar
(jaise yahan), ek slot hamesha khaali chhodkar, ya free-running counters se (agla section) theek karo.

---

## 16. Embedded ring buffer

📄 Udaharan: `examples/12_ring_buffer.c`

Microcontroller par classic **UART receive buffer**: ek interrupt (producer) aane wale bytes likhta hai, aur main loop
(consumer) unhe padhta hai.

```mermaid
sequenceDiagram
    participant ISR as UART interrupt (producer)
    participant RB as ring buffer
    participant MAIN as main loop (consumer)
    ISR->>RB: put(byte) at head, head++
    ISR->>RB: put(byte) at head, head++
    MAIN->>RB: get() at tail, tail++
    Note over RB: count = head − tail<br/>(counters overflow hone ke baad bhi kaam karta hai)
    ISR->>RB: put(byte) — agar count == SIZE: overrun, byte chhoda
```

Asli firmware mein use hone wali tricks:
- **Size = do ki power**, isliye `i % SIZE` ban jaata hai `i & (SIZE − 1)`. Ye ek AND instruction hai, bina bhaag ke.
- **Free-running unsigned counters** jo kabhi reset nahi hote: `count = head − tail` 2³² wrap-around ke baad bhi sahi rehta hai (unsigned
  arithmetic modulo 2³² hai). Example jaan-boojhkar counters ko 2³² ke paas shuru karta hai ise saabit karne ke liye.
- **Ek producer aur ek consumer** ke saath, har side sirf apna index likhti hai. Asli hardware par, indices ko `volatile` bhi banao
  aur sahi memory barriers use karo.

---

## 17. Linked-list queue

📄 Udaharan: `examples/13_queue_linked.c`

`front` aur `rear` pointers rakho (Phase 6, section 8): enqueue = rear par jodo, dequeue = front hatao, dono O(1).
**Jab aakhri node jaaye, `rear = NULL` bhi set karo.** Ise bhoolna classic bug hai.

---

## 18. Deque

📄 Udaharan: `examples/14_deque_circular.c`

**Double-ended queue** O(1) mein **dono** siron par insert aur remove support karti hai. Ise circular array se implement karo
(push_front ke liye `front = (front − 1 + CAP) % CAP`) ya doubly linked list se (Phase 6, problem 35).

> 🏠 **Asli zindagi ka udaharan:** dono siron par darwaze wali train. Yatri aage ya peeche se chadh ya utar sakte hain.

Deque stack *ya* queue ki tarah kaam kar sakti hai, aur **sliding window maximum** (monotonic deque, Phase 3) aur 0-1 BFS (Phase 10) chalati hai.

---

<a id="19-queue-from-stacks-and-vice-versa"></a>
## 19. Stacks se queue, aur ulta

📄 Udaharan: `examples/15_queue_two_stacks.c`, `examples/16_stack_using_queue.c`

**Do stacks se queue:** `in` mein push karo. Dequeue ke liye, `out` se pop karo. Jab `out` khaali ho, `in` ka **sab** `out` mein daalo,
jo kram ulat deta hai taaki sabse purana item upar aa jaaye.

```mermaid
flowchart LR
    E["enqueue"] --> IN["IN stack<br/>[1 2 3]"]
    IN -- "sirf jab OUT khaali ho:<br/>sab daalo (kram ulta)" --> OUT["OUT stack<br/>[3 2 1]"]
    OUT --> D["dequeue → 1"]
```

Har item `in` se `out` mein **zyada se zyada ek baar** jaata hai, isliye keemat **amortised O(1)** hai (Phase 1, section 13). Example
moves ginta hai: 99,999 items ke liye 99,999 moves.

**Ek queue se stack:** x enqueue karne ke baad, purane items ko uske peeche ghumao (dequeue + enqueue, size − 1 baar). Push O(n) hai, pop O(1).

---

## 20. Priority queues

📄 Udaharan: `examples/17_priority_queue_array.c`

**Priority queue** sabse purane ki jagah **sabse oonchi priority** wala item hatati hai.

> 🏠 **Asli zindagi ka udaharan:** hospital ka emergency room. Heart attack wale mareez ka ilaaj moch wale se pehle hota hai,
> chahe moch wala pehle aaya ho.

| Implementation | Insert | Max hatao |
|----------------|--------|------------|
| unsorted array | O(1) | O(n) |
| sorted array | O(n) | O(1) |
| **binary heap** (Phase 9) | **O(log n)** | **O(log n)** |

Dijkstra ke shortest paths, CPU scheduling, Huffman coding, event simulation aur top-k problems mein use hota hai.

---

## 21. BFS

📄 Udaharan: `examples/18_bfs_grid_queue.c`

**Breadth-first search** queue use karke grid ya graph ko **level dar level** explore karta hai. Unweighted grid ya graph mein, ye
**shortest paths** (sabse kam steps) dhoondhta hai.

> 🏠 **Asli zindagi ka udaharan:** taalaab mein gira patthar. Lehar pehle doori 1 ke har point tak pahunchti hai, phir
> doori 2 ke har point tak, aur aage. Queue BFS ko theek isi kram mein phailaati hai.

```mermaid
flowchart TD
    A["dist[start] = 0, start enqueue karo"] --> B{"queue khaali?"}
    B -- Haan --> Z["ho gaya: dist[] mein sabse chhote steps hain"]
    B -- Nahi --> C["cell = dequeue()"]
    C --> D["har khule padosi ke liye<br/>jo abhi dekha nahi"]
    D --> E["dist[nb] = dist[cell] + 1<br/>visited mark karo, nb enqueue karo"]
    E --> B
```

```
S . . # .        doori:       0  1  2  #  8
# # . # .                     #  #  3  #  7
. . . . .                     6  5  4  5  6
. # # # T                     7  #  #  #  7    → T tak sabse chhota raasta = 7
```

**Cell ko enqueue karte waqt visited mark karo, dequeue karte waqt nahi.** Warna wahi cell queue mein kai baar aata hai.
Phase 10 ise graphs, multi-source BFS aur 0-1 BFS ke liye aage badhata hai.

---

<a id="22-summary-and-common-bugs"></a>
## 22. Saaraansh aur aam bugs

| Structure | Insert | Remove | Peek | Aam implementation |
|-----------|--------|--------|------|------------------------|
| Stack | push O(1) | pop O(1) | top O(1) | array ya linked list (head = top) |
| Queue | enqueue O(1) | dequeue O(1) | front O(1) | circular array ya rear pointer wali linked list |
| Deque | dono sire O(1) | dono sire O(1) | dono sire O(1) | circular array ya doubly linked list |
| Priority queue | O(log n) | O(log n) | O(1) | binary heap (Phase 9) |

```mermaid
flowchart TD
    Q{"items kis kram mein niklein?"}
    Q -- "sabse haal ka pehle" --> S["STACK<br/>undo, DFS, brackets, recursion"]
    Q -- "sabse purana pehle" --> QU["QUEUE<br/>BFS, buffers, scheduling"]
    Q -- "koi bhi sira" --> D["DEQUE<br/>sliding window, 0-1 BFS"]
    Q -- "sabse zaroori pehle" --> P["PRIORITY QUEUE<br/>Dijkstra, scheduling, top-k"]
```

| Bug | Sudhaar |
|-----|-----|
| khaali stack se pop / khaali queue se dequeue | check karo aur underflow report karo |
| bhare fixed-size stack ya queue mein push | check karo aur overflow report karo (ya badhao) |
| postfix mein `-` aur `/` ke liye galat operand kram | pehle pop hui value **right** operand hai |
| circular queue mein bhari aur khaali ek jaisi dikhti hain | count rakho, ek slot chhodo, ya free-running counters use karo |
| linked queue khaali hone par `rear` latakta reh gaya | `rear = NULL` set karo |
| BFS dequeue par visited mark karta hai | enqueue karte waqt mark karo |
| monotonic stack jo values compare karta hai par kuch kaam ka store nahi karta | **indices** store karo, taaki doori aur chaudaai nikaal sako |

---

## 23. Phase 7 checklist

- [ ] Fixed array, badhne wale array aur linked list se stack implement karo, overflow/underflow handling ke saath
- [ ] Balanced brackets check karo aur pehli error ki position batao
- [ ] Shunting-yard se infix → postfix badlo, precedence aur right-associative `^` samet
- [ ] Postfix aur prefix evaluate karo (sahi operand kram), aur do stacks se infix, unary minus samet
- [ ] Monotonic stack se O(n) mein next greater element, stock span aur largest rectangle hal karo
- [ ] O(1) get_min ke saath min stack banao
- [ ] Samjhao seedhi array queue kyun khisakti hai, aur circular queue banao
- [ ] Embedded-style ring buffer banao (power-of-two mask, free-running counters)
- [ ] Linked queue aur circular deque implement karo
- [ ] Do stacks se queue banao aur amortised O(1) keemat samjhao
- [ ] Samjhao stack, queue, deque ya priority queue kab use karein
- [ ] Grid par BFS chalao aur samjhao ye shortest paths kyun deta hai
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 8 — Hashing.
