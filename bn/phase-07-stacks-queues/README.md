# Phase 7 — Stacks আর Queues

> **এই ধাপের লক্ষ্য:** stack, queue, circular buffer, deque আর সাধারণ priority
> queue নানাভাবে বানানো, আর তাদের চিরাচরিত প্রয়োগ শেখা: bracket matching, expression
> conversion আর evaluation, **monotonic stack** (next greater element, histogram), undo/redo,
> embedded I/O-র ring buffer, আর **BFS**। এই দুটি "সীমাবদ্ধ" list কম্পিউটিংয়ের সবচেয়ে বেশি
> ব্যবহৃত structure-এর মধ্যে।
>
> **আনুমানিক সময়:** 1.5 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 0 (অ্যারে, struct), Phase 3 (sliding window, deque ভাবনা), Phase 6 (linked list)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-07-stacks-queues/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 19টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান, brute force / reference model দিয়ে যাচাই
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## সূচিপত্র

**ভাগ A — Stacks**
1. [Stack কী?](#1-what-is-a-stack)
2. [অ্যারে-ভিত্তিক stack](#2-array-based-stack)
3. [বাড়ন্ত আর linked-list stack](#3-growable-and-linked-stacks)
4. [Stack কোথায় দেখা যায়](#4-where-stacks-appear)
5. [সুষম বন্ধনী](#5-balanced-brackets)
6. [Infix, prefix, postfix](#6-infix-prefix-postfix)
7. [Infix → postfix (shunting-yard)](#7-shunting-yard)
8. [Expression evaluate করা](#8-evaluating-expressions)
9. [Monotonic stack](#9-the-monotonic-stack)
10. [Histogram-এ বৃহত্তম আয়তক্ষেত্র](#10-largest-rectangle)
11. [Min stack আর অন্যান্য augmented stack](#11-min-stack)
12. [Undo / redo](#12-undo-redo)

**ভাগ B — Queues**

13. [Queue কী?](#13-what-is-a-queue)
14. [সরল অ্যারে queue কেন ব্যর্থ](#14-naive-array-queue)
15. [Circular queue (ring buffer)](#15-circular-queue)
16. [Embedded system-এ ring buffer](#16-embedded-ring-buffer)
17. [Linked-list queue](#17-linked-list-queue)
18. [Deque](#18-deque)
19. [একটি থেকে অন্যটি বানানো](#19-queue-from-stacks-and-vice-versa)
20. [Priority queue (প্রথম দেখা)](#20-priority-queues)
21. [BFS: queue-এর সেরা প্রয়োগ](#21-bfs)
22. [সারসংক্ষেপ আর সাধারণ bug](#22-summary-and-common-bugs)
23. [Phase 7 চেকলিস্ট](#23-phase-7-checklist)

---

# ভাগ A — Stacks

<a id="1-what-is-a-stack"></a>
## 1. Stack কী?

📄 উদাহরণ: `examples/01_stack_array.c`

> **Stack** এমন list যেখানে শুধু **এক প্রান্তে**, মানে **top**-এ, যোগ ও সরানো যায়।
> শেষে রাখা বস্তু আগে বের হয়: **LIFO** (Last In, First Out)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** বিয়ের বুফেতে প্লেটের স্তূপ। পরিষ্কার প্লেট ওপরে রাখা হয়, আর অতিথিরা
> ওপর থেকে নেন। সবচেয়ে নিচের প্লেট প্রথমে রাখা, নেওয়া হবে সবশেষে।

| অপারেশন | অর্থ | খরচ |
|-----------|---------|------|
| `push(x)` | x ওপরে রাখো | O(1) |
| `pop()` | top সরিয়ে ফেরত দাও | O(1) |
| `peek()` / `top()` | top না সরিয়ে দেখো | O(1) |
| `is_empty()` | stack কি ফাঁকা? | O(1) |

```mermaid
flowchart LR
    subgraph S["stack (top ডানে)"]
        direction LR
        A["10"] --- B["20"] --- C["30 ← top"]
    end
    P["push(40)"] -- "ওপরে যায়" --> C
    C -- "pop() 30 ফেরত দেয়" --> Q["30"]
```

---

<a id="2-array-based-stack"></a>
## 2. অ্যারে-ভিত্তিক stack

```c
typedef struct { int items[CAP]; int top; } Stack;   // top = বস্তুর সংখ্যা

push: items[top++] = x;      // রাখো, তারপর top ওপরে নাও
pop : x = items[--top];      // top নিচে নাও, তারপর পড়ো
```

```
index:  0    1    2    3
      [ 10 | 20 | 30 |    ]     top = 3 → পরের ফাঁকা ঘর; top বস্তু items[2]
```

সবসময় দুটি error ক্ষেত্র সামলাও:
- **overflow**: `top == CAP` অবস্থায় push
- **underflow**: `top == 0` অবস্থায় pop বা peek

ফাংশন সাফল্য/ব্যর্থতায় `1`/`0` ফেরত দেয় আর মান output পয়েন্টারে দেয়: এই কোর্সে সর্বত্র এই API শৈলী।

---

<a id="3-growable-and-linked-stacks"></a>
## 3. বাড়ন্ত আর linked stack

📄 উদাহরণ: `examples/02_stack_dynamic.c`, `examples/03_stack_linked.c`

| Implementation | Push | মেমরি | টীকা |
|----------------|------|--------|-------|
| স্থির অ্যারে | O(1) | স্থির | সবচেয়ে সরল; overflow হতে পারে; embedded-এ দারুণ |
| dynamic অ্যারে (ভরলে দ্বিগুণ) | amortised O(1) | বাড়ে | সাধারণ বিকল্প; cache-friendly |
| linked list (head = top) | O(1) | প্রতি বস্তুতে একটি node | কখনো ভরে না; প্রতি push-এ malloc |

---

<a id="4-where-stacks-appear"></a>
## 4. Stack কোথায় দেখা যায়

| ব্যবহার | Stack কেন |
|-----|-------------|
| **function call** (call stack, Phase 4) | সাম্প্রতিকতম call আগে ফেরে |
| bracket matching, HTML/XML tag matching | সাম্প্রতিকতম খোলা বন্ধনী আগে বন্ধ হতে হবে |
| expression conversion আর evaluation | operator তাদের operand-এর অপেক্ষা করে |
| undo/redo, browser back বোতাম | সাম্প্রতিকতম কাজ আগে undo হয় |
| DFS (Phase 10), backtracking | গভীরে যাও, সাম্প্রতিকতম মোড়ে ফিরে এসো |
| যেকোনো কিছু উল্টানো | সব push করো, উল্টো ক্রমে pop করো |
| "নিকটতম বড়/ছোট" সমস্যা | monotonic stack |

---

<a id="5-balanced-brackets"></a>
## 5. সুষম বন্ধনী

📄 উদাহরণ: `examples/04_balanced_brackets.c`

```mermaid
flowchart TD
    A["পরের অক্ষর c পড়ো"] --> B{"c কি খোলা বন্ধনী?"}
    B -- হ্যাঁ --> C["c push করো"] --> A
    B -- না --> D{"c কি বন্ধ বন্ধনী?"}
    D -- না --> A
    D -- হ্যাঁ --> E{"stack ফাঁকা, বা top<br/>c-এর সাথে মেলে না?"}
    E -- হ্যাঁ --> F["এই অবস্থানে ERROR"]
    E -- না --> G["pop"] --> A
    A -- "স্ট্রিংয়ের শেষ" --> H{"stack ফাঁকা?"}
    H -- হ্যাঁ --> I["সুষম ✔"]
    H -- না --> J["ERROR: বন্ধ না হওয়া বন্ধনী"]
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** একটির ভেতর আরেকটি বাক্স। পরে খোলা বাক্স তাকে ধারণকারী বাক্সের **আগে** বন্ধ করতে হবে।
> `{ [ ( ) ] }` ঠিক, কিন্তু `( [ ) ]` ভেতরেরটা খোলা থাকতেই বাইরেরটা বন্ধ করতে চায়।

উদাহরণ **প্রথম error-এর index** জানায়, যেমন compiler বলে "line 42-এ `}` নেই"।

---

## 6. Infix, prefix, postfix

| Notation | উদাহরণ | Operator-এর অবস্থান | কে ব্যবহার করে |
|----------|---------|-------------------|---------|
| **Infix** | `a + b * c` | operand-এর মাঝে | মানুষ (precedence নিয়ম আর বন্ধনী লাগে) |
| **Prefix** (Polish) | `+ a * b c` | operand-এর আগে | Lisp |
| **Postfix** (Reverse Polish) | `a b c * +` | operand-এর পরে | stack machine, পুরোনো HP calculator, JVM, compiler |

Postfix আর prefix-এ **কখনো বন্ধনী বা precedence নিয়ম লাগে না**: token-এর ক্রমই সব বলে।
Postfix-এ `(a + b) * c` শুধু `a b + c *`।

**Precedence আর associativity** (C-তে, আর এই কোর্সে):

| অপারেটর | Precedence | Associativity |
|----------|-----------|---------------|
| `^` (power) | 3 | **right** (`a^b^c = a^(b^c)`) |
| `*` `/` | 2 | left (`a/b/c = (a/b)/c`) |
| `+` `-` | 1 | left |

---

## 7. Shunting-yard

📄 উদাহরণ: `examples/05_infix_to_postfix.c`

Dijkstra-র অ্যালগরিদম **একটি operator stack** দিয়ে infix-কে postfix-এ বদলায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** নামটি রেলের **shunting yard** থেকে। ওয়াগন (operand) সোজা
> বেরোনো ট্রেনে যায়, আর ইঞ্জিন (operator) side track-এ (stack) পালা আসা পর্যন্ত অপেক্ষা করে।

```mermaid
flowchart TD
    A["পরের token t"] --> B{"t-এর ধরন?"}
    B -- "operand" --> C["output-এ লেখো"]
    B -- "(" --> D["push"]
    B -- ")" --> E["'(' পর্যন্ত operator output-এ pop করো<br/>'(' ফেলে দাও"]
    B -- "operator" --> F["যতক্ষণ top বেশি precedence-এর operator,<br/>বা সমান precedence আর t left-associative:<br/>তাকে output-এ pop করো"]
    F --> G["t push করো"]
    C --> A
    D --> A
    E --> A
    G --> A
    A -- "ইনপুটের শেষ" --> H["বাকি সব operator output-এ pop করো"]
```

**`a + b * c`-এর trace:**

| Token | কাজ | Stack | Output |
|-------|--------|-------|--------|
| a | output | | a |
| + | push | + | a |
| b | output | + | a b |
| * | `*` `+`-কে হারায়, তাই push | + * | a b |
| c | output | + * | a b c |
| end | সব pop | | a b c * + |

---

<a id="8-evaluating-expressions"></a>
## 8. Expression evaluate করা

📄 উদাহরণ: `examples/06_postfix_prefix_eval.c`, `examples/07_infix_eval_two_stacks.c`

**Postfix: একটি number stack দিয়ে বাঁ থেকে ডানে স্ক্যান করো।**

```
"2 3 4 * +"
2 → [2]      3 → [2 3]     4 → [2 3 4]
* → pop 4, pop 3, push 12 → [2 12]
+ → pop 12, pop 2, push 14 → [14]     answer 14
```

> ⚠️ **`-` আর `/`-এ ক্রম গুরুত্বপূর্ণ:** প্রথমে pop করা মান **ডান** operand।
> `7 2 -` মানে 7 − 2: pop b = 2, pop a = 7, a − b বের করো।

**Prefix:** **ডান থেকে বাঁয়ে** স্ক্যান করো। প্রথমে pop করা মান এখন **বাম** operand।

**সরাসরি infix:** **দুটি stack** ব্যবহার করো, একটি সংখ্যার, একটি operator-এর। Shunting-yard চালাও, কিন্তু যখনই সেটা
operator output করত, বদলে তাকে ওপরের দুটি সংখ্যায় **প্রয়োগ** করো। উদাহরণ বহু-অঙ্কের সংখ্যা আর **unary minus**
(`-5 + 3`, `2 * (-3 + 10)`)-ও সামলায়, operand প্রত্যাশিত জায়গায় আসা `-`-কে `0 −` ধরে।

**প্রতিটি evaluator-এর দরকারি error যাচাই:** operator-এর জন্য খুব কম operand, শেষে বাকি operand, শূন্য দিয়ে ভাগ, আর
অমিল বন্ধনী।

---

<a id="9-the-monotonic-stack"></a>
## 9. Monotonic stack

📄 উদাহরণ: `examples/08_monotonic_stack.c`

**সমস্যা:** প্রতিটি উপাদানের ডানে **next greater element** খোঁজো। Brute force O(n²)।

**ভাবনা:** যে উপাদানগুলো উত্তরের **এখনো অপেক্ষায়** তাদের stack রাখো। তাদের মান নিচ থেকে ওপরে
**কমে**। বড় মান এলে সেটাই প্রতিটি ছোট অপেক্ষমাণ উপাদানের উত্তর, তাই সবগুলো pop করো।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ডানদিকে তাকিয়ে সারিতে দাঁড়ানো মানুষ, প্রত্যেকে নিজের চেয়ে লম্বা প্রথম জনকে
> দেখতে চায়। ডান দিক থেকে কোনো লম্বা মানুষ এলে এখনো অপেক্ষমাণ সব খাটো মানুষ শেষমেশ উত্তর পায় আর
> অপেক্ষমাণ দল ছেড়ে চলে যায়।

```mermaid
flowchart TD
    A["প্রতিটি index i-এ"] --> B{"stack ফাঁকা নয় এবং<br/>a[top] কি a[i]-এর চেয়ে কম ?"}
    B -- হ্যাঁ --> C["answer[top] = a[i]<br/>pop"] --> B
    B -- না --> D["i push করো"]
    D --> A
    A -- "শেষ" --> E["stack-এ এখনো যা আছে:<br/>answer = −1 (নেই)"]
```

```
a = [4 5 2 25]
i=0 (4):  stack [4]
i=1 (5):  5 > 4 → NGE(4)=5, pop;  stack [5]
i=2 (2):  stack [5 2]
i=3 (25): 25 > 2 → NGE(2)=25; 25 > 5 → NGE(5)=25; stack [25]
end:      NGE(25) = −1
```

প্রতিটি index একবার push আর সর্বোচ্চ একবার pop হয় → **O(n)**।

| প্রশ্ন | Stack রাখে | স্ক্যান দিক / কখন pop |
|----------|-------------|---------------------------|
| ডানে পরের বড় | অবরোহী মান | top < current হলে pop |
| ডানে পরের ছোট | ঊর্ধ্বমুখী মান | top > current হলে pop |
| আগের বড় (যেমন **stock span**) | অবরোহী | top ≤ current হলে pop; উত্তর = নতুন top |
| আগের ছোট | ঊর্ধ্বমুখী | top ≥ current হলে pop |
| circular অ্যারে | — | i-কে 0..2n−1-এ লুপ, a[i % n] ব্যবহার করে |

**Stock span:** আজ পর্যন্ত পরপর কত দিন দাম ≤ আজকের? এটা **আগের বড়** দাম পর্যন্ত দূরত্ব।

---

<a id="10-largest-rectangle"></a>
## 10. বৃহত্তম আয়তক্ষেত্র

📄 উদাহরণ: `examples/09_largest_rectangle.c`

উচ্চতা `[2 1 5 6 2 3]`-এর বার: তাদের নিচে ধরা বৃহত্তম আয়তক্ষেত্র কী? (উত্তর: **10**, বার 5 আর 6, প্রস্থ 2।)

প্রতিটি বারে **তার পূর্ণ উচ্চতার** সবচেয়ে চওড়া আয়তক্ষেত্র বাঁ-ডানে ছড়ায় যতক্ষণ না **ছোট** বার মেলে। দুই
সীমাই আসে **ঊর্ধ্বমুখী** উচ্চতার monotonic stack থেকে:

- index i-তে ছোট বার এলে বার j pop করো: তার ডান সীমা i
- তার বাম সীমা stack-এর নতুন top
- ক্ষেত্রফল = h[j] × (i − left − 1)

শেষে উচ্চতা-0-এর একটি বার যোগ করো যাতে সব pop হয়। O(n)। এটি **binary
matrix-এ maximal rectangle**-এরও মূল (প্রতিটি সারিকে histogram-এর ভিত্তি ধরো; সমস্যা 20)।

---

## 11. Min stack

📄 উদাহরণ: `examples/10_min_stack.c`

**O(1)-এ ন্যূনতম** ফেরত দিতে আরেকটি stack রাখো যেখানে `mins[i]` = `items[0..i]`-এর ন্যূনতম।

```
push 5: items [5]        mins [5]
push 3: items [5 3]      mins [5 3]
push 7: items [5 3 7]    mins [5 3 3]
push 2: items [5 3 7 2]  mins [5 3 3 2]   ← get_min = 2
pop   : items [5 3 7]    mins [5 3 3]     ← get_min = 3 আবার
```

একই "প্রতিটি বস্তুর সাথে বাড়তি তথ্য রাখো" ভাবনা max-stack দেয়, বা এমন stack যা O(1)-এ যোগফল বা গড় জানায়।

---

## 12. Undo redo

📄 উদাহরণ: `examples/19_undo_redo.c`

```mermaid
flowchart LR
    T["নতুন কাজ"] -- "push" --> U["UNDO stack"]
    T -. "খালি করে" .-> R["REDO stack"]
    U -- "undo: pop, প্রভাব উল্টাও" --> R
    R -- "redo: pop, আবার প্রয়োগ" --> U
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** যেকোনো editor-এ Ctrl+Z / Ctrl+Y। দুবার undo করে নতুন কিছু টাইপ করলে সেই দুটি
> undo করা কাজ আর redo করা যায় না, কারণ redo stack খালি হয়ে গেছে।

---

# ভাগ B — Queues

<a id="13-what-is-a-queue"></a>
## 13. Queue কী?

> **Queue** **rear**-এ যোগ করে আর **front** থেকে সরায়। আগে আসা বস্তু আগে বের হয়: **FIFO** (First In, First Out)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** রেলের টিকিট কাউন্টারের লাইন। নতুন মানুষ পেছনে যোগ দেয়, আর সামনের জন
> আগে পরিষেবা পায়। কেউ লাইন ভাঙতে পারে না।

| অপারেশন | অর্থ | খরচ |
|-----------|---------|------|
| `enqueue(x)` | rear-এ x যোগ করো | O(1) |
| `dequeue()` | front থেকে সরাও | O(1) |
| `front()` | front দেখো | O(1) |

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
## 14. সরল অ্যারে queue

📄 উদাহরণ: `examples/11_queue_naive_vs_circular.c`

`front` আর `rear` শুধু ডানে গেলে queue অ্যারের শেষের দিকে **সরে যায়**:

```
[ _ _ _ _ 7 8 ]    front = 4, rear = 6 = CAP → 4টি ফাঁকা ঘর থাকতেও "ভরা" বলে!
```

প্রতি dequeue-তে সব উপাদান বাঁয়ে সরালে ঠিক হয়, কিন্তু dequeue O(n) হয়। আসল সমাধান **ঘুরে আসা** (wrap around)।

---

## 15. Circular queue

📄 উদাহরণ: `examples/11_queue_naive_vs_circular.c`

অ্যারেকে একটি **ring** ধরো: শেষ slot-এর পর আবার slot 0 (`% CAP`)।

```mermaid
flowchart LR
    S0["slot 0"] --> S1["slot 1"] --> S2["slot 2"] --> S3["slot 3"] --> S4["slot 4"] --> S5["slot 5"] --> S0
```

```c
enqueue: data[(front + count) % CAP] = x;  count++;
dequeue: x = data[front];  front = (front + 1) % CAP;  count--;
full  : count == CAP        empty: count == 0
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** 6 আসনের নাগরদোলা। আসন 6 পেরোলে আবার আসন 1-এ আসে। কখনো কিছু
> সরাতে হয় না।

**ভরা আর ফাঁকা আলাদা করা:** শুধু `front` আর `rear`-এ দুই অবস্থাই `front == rear` দেখায়। একটি **count** রেখে
(এখানের মতো), একটি slot সবসময় ফাঁকা রেখে, বা free-running counter দিয়ে (পরের অংশ) ঠিক করো।

---

## 16. Embedded ring buffer

📄 উদাহরণ: `examples/12_ring_buffer.c`

Microcontroller-এ চিরাচরিত **UART receive buffer**: একটি interrupt (producer) আগত byte লেখে, আর main loop
(consumer) সেগুলো পড়ে।

```mermaid
sequenceDiagram
    participant ISR as UART interrupt (producer)
    participant RB as ring buffer
    participant MAIN as main loop (consumer)
    ISR->>RB: put(byte) at head, head++
    ISR->>RB: put(byte) at head, head++
    MAIN->>RB: get() at tail, tail++
    Note over RB: count = head − tail<br/>(counter overflow হলেও কাজ করে)
    ISR->>RB: put(byte) — count == SIZE হলে: overrun, byte বাদ
```

আসল firmware-এর কৌশল:
- **Size = দুইয়ের ঘাত**, তাই `i % SIZE` হয় `i & (SIZE − 1)`। এটি একটি AND নির্দেশ, ভাগ ছাড়া।
- **Free-running unsigned counter** যা কখনো reset হয় না: `count = head − tail` 2³² wrap-around-এর পরেও ঠিক থাকে (unsigned
  গাণিতিক modulo 2³²)। উদাহরণ ইচ্ছাকৃতভাবে counter 2³²-এর কাছে শুরু করে প্রমাণ করতে।
- **একটি producer আর একটি consumer** থাকলে প্রতিটি দিক শুধু নিজের index লেখে। আসল hardware-এ index `volatile`-ও করো
  আর সঠিক memory barrier ব্যবহার করো।

---

## 17. Linked-list queue

📄 উদাহরণ: `examples/13_queue_linked.c`

`front` আর `rear` পয়েন্টার রাখো (Phase 6, অংশ 8): enqueue = rear-এ যোগ, dequeue = front সরাও, দুটোই O(1)।
**শেষ node চলে গেলে `rear = NULL`-ও সেট করো।** এটা ভোলা চিরাচরিত bug।

---

## 18. Deque

📄 উদাহরণ: `examples/14_deque_circular.c`

**Double-ended queue** O(1)-এ **দুই** প্রান্তে insert আর remove সমর্থন করে। circular অ্যারে দিয়ে বানাও
(push_front-এ `front = (front − 1 + CAP) % CAP`) বা doubly linked list দিয়ে (Phase 6, সমস্যা 35)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** দুই প্রান্তে দরজাওয়ালা ট্রেন। যাত্রী সামনে বা পেছন দিয়ে উঠতে বা নামতে পারে।

Deque stack *বা* queue হিসেবে কাজ করতে পারে, আর **sliding window maximum** (monotonic deque, Phase 3) আর 0-1 BFS (Phase 10) চালায়।

---

<a id="19-queue-from-stacks-and-vice-versa"></a>
## 19. Stack থেকে queue, আর উল্টোটা

📄 উদাহরণ: `examples/15_queue_two_stacks.c`, `examples/16_stack_using_queue.c`

**দুটি stack দিয়ে queue:** `in`-এ push করো। Dequeue-তে `out` থেকে pop করো। `out` ফাঁকা হলে `in`-এর **সব** `out`-এ ঢালো,
যা ক্রম উল্টে দেয় যাতে পুরোনোতম বস্তু ওপরে আসে।

```mermaid
flowchart LR
    E["enqueue"] --> IN["IN stack<br/>[1 2 3]"]
    IN -- "শুধু OUT ফাঁকা হলে:<br/>সব ঢালো (ক্রম উল্টে)" --> OUT["OUT stack<br/>[3 2 1]"]
    OUT --> D["dequeue → 1"]
```

প্রতিটি বস্তু `in` থেকে `out`-এ **সর্বোচ্চ একবার** যায়, তাই খরচ **amortised O(1)** (Phase 1, অংশ 13)। উদাহরণ
move গোনে: 99,999টি বস্তুতে 99,999টি move।

**একটি queue দিয়ে stack:** x enqueue-এর পর পুরোনো বস্তু তার পেছনে ঘোরাও (dequeue + enqueue, size − 1 বার)। Push O(n), pop O(1)।

---

## 20. Priority queues

📄 উদাহরণ: `examples/17_priority_queue_array.c`

**Priority queue** পুরোনোতম নয়, **সর্বোচ্চ priority**-র বস্তু সরায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** হাসপাতালের জরুরি বিভাগ। হার্ট অ্যাটাকের রোগীর চিকিৎসা মচকানো রোগীর আগে হয়,
> মচকানো রোগী আগে এলেও।

| Implementation | Insert | Max সরাও |
|----------------|--------|------------|
| unsorted array | O(1) | O(n) |
| sorted array | O(n) | O(1) |
| **binary heap** (Phase 9) | **O(log n)** | **O(log n)** |

Dijkstra-র shortest path, CPU scheduling, Huffman coding, event simulation আর top-k সমস্যায় ব্যবহৃত।

---

## 21. BFS

📄 উদাহরণ: `examples/18_bfs_grid_queue.c`

**Breadth-first search** queue দিয়ে গ্রিড বা graph **স্তরে স্তরে** explore করে। Unweighted গ্রিড বা graph-এ এটি
**shortest path** (সবচেয়ে কম ধাপ) খুঁজে পায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** পুকুরে পড়া ঢিল। ঢেউ আগে দূরত্ব 1-এর প্রতিটি বিন্দুতে পৌঁছায়, তারপর
> দূরত্ব 2-এর প্রতিটি বিন্দুতে, এভাবে। Queue BFS-কে ঠিক এই ক্রমে ছড়ায়।

```mermaid
flowchart TD
    A["dist[start] = 0, start enqueue করো"] --> B{"queue ফাঁকা?"}
    B -- হ্যাঁ --> Z["শেষ: dist[]-এ সবচেয়ে কম ধাপ"]
    B -- না --> C["cell = dequeue()"]
    C --> D["প্রতিটি খোলা প্রতিবেশী<br/>যা এখনো দেখা হয়নি"]
    D --> E["dist[nb] = dist[cell] + 1<br/>visited চিহ্নিত করো, nb enqueue করো"]
    E --> B
```

```
S . . # .        দূরত্ব:      0  1  2  #  8
# # . # .                     #  #  3  #  7
. . . . .                     6  5  4  5  6
. # # # T                     7  #  #  #  7    → T পর্যন্ত সবচেয়ে ছোট পথ = 7
```

**ঘর enqueue করার সময় visited চিহ্নিত করো, dequeue-এর সময় নয়।** নইলে একই ঘর queue-তে বহুবার ঢোকে।
Phase 10 এটা graph, multi-source BFS আর 0-1 BFS-এ বিস্তৃত করে।

---

<a id="22-summary-and-common-bugs"></a>
## 22. সারসংক্ষেপ আর সাধারণ bug

| Structure | Insert | Remove | Peek | সাধারণ implementation |
|-----------|--------|--------|------|------------------------|
| Stack | push O(1) | pop O(1) | top O(1) | অ্যারে বা linked list (head = top) |
| Queue | enqueue O(1) | dequeue O(1) | front O(1) | circular অ্যারে বা rear পয়েন্টারসহ linked list |
| Deque | দুই প্রান্ত O(1) | দুই প্রান্ত O(1) | দুই প্রান্ত O(1) | circular অ্যারে বা doubly linked list |
| Priority queue | O(log n) | O(log n) | O(1) | binary heap (Phase 9) |

```mermaid
flowchart TD
    Q{"বস্তু কোন ক্রমে বেরোবে?"}
    Q -- "সাম্প্রতিকতম আগে" --> S["STACK<br/>undo, DFS, brackets, recursion"]
    Q -- "পুরোনোতম আগে" --> QU["QUEUE<br/>BFS, buffers, scheduling"]
    Q -- "যেকোনো প্রান্ত" --> D["DEQUE<br/>sliding window, 0-1 BFS"]
    Q -- "সবচেয়ে গুরুত্বপূর্ণ আগে" --> P["PRIORITY QUEUE<br/>Dijkstra, scheduling, top-k"]
```

| Bug | সমাধান |
|-----|-----|
| ফাঁকা stack থেকে pop / ফাঁকা queue থেকে dequeue | যাচাই করে underflow জানাও |
| ভরা স্থির-আকার stack বা queue-তে push | যাচাই করে overflow জানাও (বা বাড়াও) |
| postfix-এ `-` আর `/`-এ ভুল operand ক্রম | প্রথমে pop হওয়া মান **ডান** operand |
| circular queue-তে ভরা আর ফাঁকা একই দেখায় | count রাখো, একটি slot ছাড়ো, বা free-running counter ব্যবহার করো |
| linked queue ফাঁকা হলে `rear` ঝুলে থাকে | `rear = NULL` সেট করো |
| BFS dequeue-তে visited চিহ্নিত করে | enqueue-এর সময় চিহ্নিত করো |
| monotonic stack যা মান তুলনা করে কিন্তু কাজের কিছু রাখে না | **index** রাখো, যাতে দূরত্ব আর প্রস্থ বের করা যায় |

---

<a id="23-phase-7-checklist"></a>
## 23. Phase 7 চেকলিস্ট

- [ ] স্থির অ্যারে, বাড়ন্ত অ্যারে আর linked list দিয়ে stack বানাও, overflow/underflow সামলে
- [ ] সুষম বন্ধনী যাচাই করো আর প্রথম error-এর অবস্থান জানাও
- [ ] Shunting-yard দিয়ে infix → postfix করো, precedence আর right-associative `^`-সহ
- [ ] Postfix আর prefix evaluate করো (সঠিক operand ক্রম), আর দুটি stack দিয়ে infix, unary minus-সহ
- [ ] Monotonic stack দিয়ে O(n)-এ next greater element, stock span আর largest rectangle সমাধান করো
- [ ] O(1) get_min-সহ min stack বানাও
- [ ] ব্যাখ্যা করো সরল অ্যারে queue কেন সরে যায়, আর circular queue বানাও
- [ ] Embedded-ধাঁচের ring buffer বানাও (power-of-two mask, free-running counter)
- [ ] Linked queue আর circular deque বানাও
- [ ] দুটি stack দিয়ে queue বানাও আর amortised O(1) খরচ ব্যাখ্যা করো
- [ ] ব্যাখ্যা করো কখন stack, queue, deque বা priority queue ব্যবহার করবে
- [ ] গ্রিডে BFS চালাও আর ব্যাখ্যা করো কেন এটা shortest path দেয়
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 8 — Hashing।
