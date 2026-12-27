# Phase 7 — Stacks & Queues

> **Goal of this phase:** implement stacks, queues, circular buffers, deques and simple priority
> queues in several ways, and learn their classic applications: bracket matching, expression
> conversion and evaluation, the **monotonic stack** (next greater element, histogram), undo/redo,
> ring buffers for embedded I/O, and **BFS**. These two "restricted" lists are among the most-used
> structures in all of computing.
>
> **Estimated time:** 1.5 weeks
>
> **Prerequisites:** Phase 0 (arrays, structs), Phase 3 (sliding window, deque idea), Phase 6 (linked lists).

---

## How to use this folder

```
phase-07-stacks-queues/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 19 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions, verified against brute force / reference models
└── Makefile             <- make / make test / make clean
```

---

## Table of Contents

**Part A — Stacks**
1. [What is a stack?](#1-what-is-a-stack)
2. [Array-based stack](#2-array-based-stack)
3. [Growable and linked-list stacks](#3-growable-and-linked-stacks)
4. [Where stacks appear](#4-where-stacks-appear)
5. [Balanced brackets](#5-balanced-brackets)
6. [Infix, prefix, postfix](#6-infix-prefix-postfix)
7. [Infix → postfix (shunting-yard)](#7-shunting-yard)
8. [Evaluating expressions](#8-evaluating-expressions)
9. [The monotonic stack](#9-the-monotonic-stack)
10. [Largest rectangle in a histogram](#10-largest-rectangle)
11. [Min stack and other augmented stacks](#11-min-stack)
12. [Undo / redo](#12-undo-redo)

**Part B — Queues**

13. [What is a queue?](#13-what-is-a-queue)
14. [Why a naive array queue fails](#14-naive-array-queue)
15. [Circular queue (ring buffer)](#15-circular-queue)
16. [Ring buffers in embedded systems](#16-embedded-ring-buffer)
17. [Linked-list queue](#17-linked-list-queue)
18. [Deque](#18-deque)
19. [Building one from the other](#19-queue-from-stacks-and-vice-versa)
20. [Priority queues (first look)](#20-priority-queues)
21. [BFS: the queue's killer application](#21-bfs)
22. [Summary and common bugs](#22-summary-and-common-bugs)
23. [Phase 7 checklist](#23-phase-7-checklist)

---

# Part A — Stacks

## 1. What is a stack?

📄 Example: `examples/01_stack_array.c`

> A **stack** is a list where you can only add and remove at **one end**, the **top**.
> The last item put in is the first one taken out: **LIFO** (Last In, First Out).

> 🏠 **Real-life example:** a stack of plates in a wedding buffet. Clean plates are placed on top, and guests take
> from the top. The plate at the bottom was placed first and will be taken last.

| Operation | Meaning | Cost |
|-----------|---------|------|
| `push(x)` | put x on top | O(1) |
| `pop()` | remove and return the top | O(1) |
| `peek()` / `top()` | look at the top without removing it | O(1) |
| `is_empty()` | is the stack empty? | O(1) |

```mermaid
flowchart LR
    subgraph S["stack (top on the right)"]
        direction LR
        A["10"] --- B["20"] --- C["30 ← top"]
    end
    P["push(40)"] -- "goes on top" --> C
    C -- "pop() returns 30" --> Q["30"]
```

---

## 2. Array-based stack

```c
typedef struct { int items[CAP]; int top; } Stack;   // top = number of items

push: items[top++] = x;      // store, then move top up
pop : x = items[--top];      // move top down, then read
```

```
index:  0    1    2    3
      [ 10 | 20 | 30 |    ]     top = 3 → the next free slot; the top item is items[2]
```

Always handle the two error cases:
- **overflow**: push when `top == CAP`
- **underflow**: pop or peek when `top == 0`

Functions return `1`/`0` for success/failure and give values through an output pointer: the API style used throughout this course.

---

## 3. Growable and linked stacks

📄 Examples: `examples/02_stack_dynamic.c`, `examples/03_stack_linked.c`

| Implementation | Push | Memory | Notes |
|----------------|------|--------|-------|
| fixed array | O(1) | fixed | simplest; can overflow; great for embedded |
| dynamic array (double when full) | amortised O(1) | grows | the usual choice; cache-friendly |
| linked list (head = top) | O(1) | one node per item | never full; a malloc per push |

---

## 4. Where stacks appear

| Use | Why a stack |
|-----|-------------|
| **function calls** (the call stack, Phase 4) | the most recent call returns first |
| bracket matching, HTML/XML tag matching | the most recent unclosed bracket must close first |
| expression conversion and evaluation | operators wait for their operands |
| undo/redo, browser back button | the most recent action is undone first |
| DFS (Phase 10), backtracking | go deep, come back to the most recent junction |
| reversing anything | push everything, pop it back in reverse |
| "nearest greater/smaller" problems | monotonic stack |

---

## 5. Balanced brackets

📄 Example: `examples/04_balanced_brackets.c`

```mermaid
flowchart TD
    A["read next character c"] --> B{"c is an opening bracket?"}
    B -- Yes --> C["push c"] --> A
    B -- No --> D{"c is a closing bracket?"}
    D -- No --> A
    D -- Yes --> E{"stack empty, or top<br/>doesn't match c?"}
    E -- Yes --> F["ERROR at this position"]
    E -- No --> G["pop"] --> A
    A -- "end of string" --> H{"stack empty?"}
    H -- Yes --> I["balanced ✔"]
    H -- No --> J["ERROR: unclosed bracket"]
```

> 🏠 **Real-life example:** nested boxes. A box opened later must be closed **before** the box that contains it.
> `{ [ ( ) ] }` is fine, but `( [ ) ]` tries to close the outer box while the inner one is still open.

The example reports the **index of the first error**, which is what a compiler does when it says "missing `}` at line 42".

---

## 6. Infix, prefix, postfix

| Notation | Example | Operator position | Used by |
|----------|---------|-------------------|---------|
| **Infix** | `a + b * c` | between the operands | humans (needs precedence rules and brackets) |
| **Prefix** (Polish) | `+ a * b c` | before the operands | Lisp |
| **Postfix** (Reverse Polish) | `a b c * +` | after the operands | stack machines, old HP calculators, the JVM, compilers |

Postfix and prefix **never need brackets or precedence rules**: the order of the tokens says everything.
`(a + b) * c` in postfix is simply `a b + c *`.

**Precedence and associativity** (in C, and in this course):

| Operator | Precedence | Associativity |
|----------|-----------|---------------|
| `^` (power) | 3 | **right** (`a^b^c = a^(b^c)`) |
| `*` `/` | 2 | left (`a/b/c = (a/b)/c`) |
| `+` `-` | 1 | left |

---

## 7. Shunting-yard

📄 Example: `examples/05_infix_to_postfix.c`

Dijkstra's algorithm converts infix to postfix with **one operator stack**.

> 🏠 **Real-life example:** the name comes from a railway **shunting yard**. Wagons (operands) go straight through to the
> outgoing train, while engines (operators) wait on a side track (the stack) until it is their turn to join.

```mermaid
flowchart TD
    A["next token t"] --> B{"type of t?"}
    B -- "operand" --> C["write it to the output"]
    B -- "(" --> D["push"]
    B -- ")" --> E["pop operators to the output<br/>until '(' ; discard the '('"]
    B -- "operator" --> F["while top is an operator with HIGHER precedence,<br/>or EQUAL precedence and t is left-associative:<br/>pop it to the output"]
    F --> G["push t"]
    C --> A
    D --> A
    E --> A
    G --> A
    A -- "end of input" --> H["pop all remaining operators to the output"]
```

**Trace of `a + b * c`:**

| Token | Action | Stack | Output |
|-------|--------|-------|--------|
| a | output | | a |
| + | push | + | a |
| b | output | + | a b |
| * | `*` beats `+`, so push | + * | a b |
| c | output | + * | a b c |
| end | pop all | | a b c * + |

---

## 8. Evaluating expressions

📄 Examples: `examples/06_postfix_prefix_eval.c`, `examples/07_infix_eval_two_stacks.c`

**Postfix: scan left to right with one number stack.**

```
"2 3 4 * +"
2 → [2]      3 → [2 3]     4 → [2 3 4]
* → pop 4, pop 3, push 12 → [2 12]
+ → pop 12, pop 2, push 14 → [14]     answer 14
```

> ⚠️ **Order matters for `-` and `/`:** the first value popped is the **right** operand.
> `7 2 -` means 7 − 2: pop b = 2, pop a = 7, compute a − b.

**Prefix:** scan **right to left**. The first value popped is now the **left** operand.

**Infix directly:** use **two stacks**, one for numbers and one for operators. Run shunting-yard, but whenever it would output
an operator, **apply** it to the top two numbers instead. The example also handles multi-digit numbers and **unary minus**
(`-5 + 3`, `2 * (-3 + 10)`), by treating a `-` that appears where an operand is expected as `0 −`.

**Error checks every evaluator needs:** too few operands for an operator, leftover operands at the end, division by zero, and
mismatched brackets.

---

## 9. The monotonic stack

📄 Example: `examples/08_monotonic_stack.c`

**Problem:** for every element, find the **next greater element** to its right. Brute force is O(n²).

**Idea:** keep a stack of elements that are **still waiting** for their answer. Their values are **decreasing** from bottom
to top. When a bigger value arrives, it is the answer for every smaller waiting element, so pop them all.

> 🏠 **Real-life example:** people standing in a row looking to the right, each wanting to see the first person taller than
> them. When a tall person walks in on the right, everyone shorter who is still waiting finally has their answer and leaves the
> waiting group.

```mermaid
flowchart TD
    A["for each index i"] --> B{"stack not empty AND<br/>a[top] less than a[i] ?"}
    B -- Yes --> C["answer[top] = a[i]<br/>pop"] --> B
    B -- No --> D["push i"]
    D --> A
    A -- "done" --> E["everything still in the stack:<br/>answer = −1 (none)"]
```

```
a = [4 5 2 25]
i=0 (4):  stack [4]
i=1 (5):  5 > 4 → NGE(4)=5, pop;  stack [5]
i=2 (2):  stack [5 2]
i=3 (25): 25 > 2 → NGE(2)=25; 25 > 5 → NGE(5)=25; stack [25]
end:      NGE(25) = −1
```

Every index is pushed once and popped at most once → **O(n)**.

| Question | Stack keeps | Scan direction / pop when |
|----------|-------------|---------------------------|
| next greater to the right | decreasing values | pop while top < current |
| next smaller to the right | increasing values | pop while top > current |
| previous greater (e.g. **stock span**) | decreasing | pop while top ≤ current; answer = new top |
| previous smaller | increasing | pop while top ≥ current |
| circular array | — | loop i over 0..2n−1, using a[i % n] |

**Stock span:** how many consecutive days up to today had a price ≤ today's? That's the distance to the **previous greater** price.

---

## 10. Largest rectangle

📄 Example: `examples/09_largest_rectangle.c`

Bars of heights `[2 1 5 6 2 3]`: what is the largest rectangle that fits under them? (Answer: **10**, bars 5 and 6, width 2.)

For each bar, the widest rectangle of **its full height** extends left and right until it meets a **shorter** bar. Both
limits come from a monotonic stack of **increasing** heights:

- when a shorter bar arrives at index i, pop bar j: its right limit is i
- its left limit is the new top of the stack
- area = h[j] × (i − left − 1)

Add a height-0 bar at the end so that everything gets popped. O(n). This is also the core of **maximal rectangle in a binary
matrix** (treat each row as the base of a histogram; Problem 20).

---

## 11. Min stack

📄 Example: `examples/10_min_stack.c`

To return the **minimum in O(1)**, keep a second stack where `mins[i]` = the minimum of `items[0..i]`.

```
push 5: items [5]        mins [5]
push 3: items [5 3]      mins [5 3]
push 7: items [5 3 7]    mins [5 3 3]
push 2: items [5 3 7 2]  mins [5 3 3 2]   ← get_min = 2
pop   : items [5 3 7]    mins [5 3 3]     ← get_min = 3 again
```

The same "store extra information alongside each item" idea gives a max-stack, or a stack that reports its sum or average in O(1).

---

## 12. Undo redo

📄 Example: `examples/19_undo_redo.c`

```mermaid
flowchart LR
    T["new action"] -- "push" --> U["UNDO stack"]
    T -. "clears" .-> R["REDO stack"]
    U -- "undo: pop, reverse the effect" --> R
    R -- "redo: pop, apply again" --> U
```

> 🏠 **Real-life example:** Ctrl+Z / Ctrl+Y in any editor. After you undo twice and then type something new, the two
> undone actions can no longer be redone, because the redo stack was cleared.

---

# Part B — Queues

## 13. What is a queue?

> A **queue** adds at the **rear** and removes from the **front**. The first item in is the first item out: **FIFO** (First In, First Out).

> 🏠 **Real-life example:** the queue at a railway ticket counter. New people join at the back, and the person at the
> front is served first. Nobody may jump the line.

| Operation | Meaning | Cost |
|-----------|---------|------|
| `enqueue(x)` | add x at the rear | O(1) |
| `dequeue()` | remove from the front | O(1) |
| `front()` | look at the front | O(1) |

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

## 14. Naive array queue

📄 Example: `examples/11_queue_naive_vs_circular.c`

If `front` and `rear` only ever move right, the queue **drifts** towards the end of the array:

```
[ _ _ _ _ 7 8 ]    front = 4, rear = 6 = CAP → reports "full" with 4 empty slots!
```

Shifting every element left on each dequeue fixes it, but makes dequeue O(n). The real fix is to **wrap around**.

---

## 15. Circular queue

📄 Example: `examples/11_queue_naive_vs_circular.c`

Treat the array as a **ring**: after the last slot comes slot 0 again (`% CAP`).

```mermaid
flowchart LR
    S0["slot 0"] --> S1["slot 1"] --> S2["slot 2"] --> S3["slot 3"] --> S4["slot 4"] --> S5["slot 5"] --> S0
```

```c
enqueue: data[(front + count) % CAP] = x;  count++;
dequeue: x = data[front];  front = (front + 1) % CAP;  count--;
full  : count == CAP        empty: count == 0
```

> 🏠 **Real-life example:** a merry-go-round with 6 seats. When the ride moves past seat 6 it comes back to seat 1. Nothing
> ever needs to be shifted.

**Telling full from empty:** with only `front` and `rear`, both states look like `front == rear`. Fix it by keeping a **count**
(as here), by leaving one slot always empty, or by using free-running counters (next section).

---

## 16. Embedded ring buffer

📄 Example: `examples/12_ring_buffer.c`

The classic **UART receive buffer** on a microcontroller: an interrupt (producer) writes incoming bytes, and the main loop
(consumer) reads them.

```mermaid
sequenceDiagram
    participant ISR as UART interrupt (producer)
    participant RB as ring buffer
    participant MAIN as main loop (consumer)
    ISR->>RB: put(byte) at head, head++
    ISR->>RB: put(byte) at head, head++
    MAIN->>RB: get() at tail, tail++
    Note over RB: count = head − tail<br/>(works even after the counters overflow)
    ISR->>RB: put(byte) — if count == SIZE: overrun, byte dropped
```

Tricks used by real firmware:
- **Size = a power of two**, so `i % SIZE` becomes `i & (SIZE − 1)`. That is a single AND instruction, with no division.
- **Free-running unsigned counters** that are never reset: `count = head − tail` stays correct after 2³² wrap-around (unsigned
  arithmetic is modulo 2³²). The example deliberately starts the counters near 2³² to prove it.
- With **one producer and one consumer**, each side writes only its own index. On real hardware, also make the indices `volatile`
  and use the proper memory barriers.

---

## 17. Linked-list queue

📄 Example: `examples/13_queue_linked.c`

Keep `front` and `rear` pointers (Phase 6, section 8): enqueue = append at the rear, dequeue = remove the front, both O(1).
**When the last node leaves, set `rear = NULL` too.** Forgetting this is the classic bug.

---

## 18. Deque

📄 Example: `examples/14_deque_circular.c`

A **double-ended queue** supports insert and remove at **both** ends in O(1). Implement it with a circular array
(`front = (front − 1 + CAP) % CAP` for push_front) or a doubly linked list (Phase 6, problem 35).

> 🏠 **Real-life example:** a train with doors at both ends. Passengers can board or leave at the front or the back.

A deque can act as a stack *or* a queue, and it powers the **sliding window maximum** (monotonic deque, Phase 3) and 0-1 BFS (Phase 10).

---

## 19. Queue from stacks, and vice versa

📄 Examples: `examples/15_queue_two_stacks.c`, `examples/16_stack_using_queue.c`

**Queue with two stacks:** push into `in`. To dequeue, pop from `out`. When `out` is empty, pour **all** of `in` into `out`,
which reverses the order so the oldest item ends up on top.

```mermaid
flowchart LR
    E["enqueue"] --> IN["IN stack<br/>[1 2 3]"]
    IN -- "only when OUT is empty:<br/>pour everything (reverses order)" --> OUT["OUT stack<br/>[3 2 1]"]
    OUT --> D["dequeue → 1"]
```

Each item moves from `in` to `out` **at most once**, so the cost is **amortised O(1)** (Phase 1, section 13). The example
counts the moves: 99,999 moves for 99,999 items.

**Stack with one queue:** after enqueuing x, rotate the older items behind it (dequeue + enqueue, size − 1 times). Push is O(n), pop is O(1).

---

## 20. Priority queues

📄 Example: `examples/17_priority_queue_array.c`

A **priority queue** removes the item with the **highest priority**, not the oldest one.

> 🏠 **Real-life example:** a hospital emergency room. A patient with a heart attack is treated before someone with a sprained
> ankle, even if the sprain arrived first.

| Implementation | Insert | Remove max |
|----------------|--------|------------|
| unsorted array | O(1) | O(n) |
| sorted array | O(n) | O(1) |
| **binary heap** (Phase 9) | **O(log n)** | **O(log n)** |

Used in Dijkstra's shortest paths, CPU scheduling, Huffman coding, event simulation and top-k problems.

---

## 21. BFS

📄 Example: `examples/18_bfs_grid_queue.c`

**Breadth-first search** explores a grid or graph **level by level**, using a queue. In an unweighted grid or graph, it finds
**shortest paths** (fewest steps).

> 🏠 **Real-life example:** a stone dropped in a pond. The ripple reaches every point at distance 1 first, then every point at
> distance 2, and so on. The queue makes BFS spread out in exactly this order.

```mermaid
flowchart TD
    A["dist[start] = 0, enqueue start"] --> B{"queue empty?"}
    B -- Yes --> Z["done: dist[] holds the shortest steps"]
    B -- No --> C["cell = dequeue()"]
    C --> D["for each open neighbour<br/>not yet visited"]
    D --> E["dist[nb] = dist[cell] + 1<br/>mark visited, enqueue nb"]
    E --> B
```

```
S . . # .        distances:   0  1  2  #  8
# # . # .                     #  #  3  #  7
. . . . .                     6  5  4  5  6
. # # # T                     7  #  #  #  7    → shortest path to T = 7
```

**Mark a cell visited when you enqueue it, not when you dequeue it.** Otherwise the same cell enters the queue many times.
Phase 10 builds on this for graphs, multi-source BFS and 0-1 BFS.

---

## 22. Summary and common bugs

| Structure | Insert | Remove | Peek | Typical implementation |
|-----------|--------|--------|------|------------------------|
| Stack | push O(1) | pop O(1) | top O(1) | array or linked list (head = top) |
| Queue | enqueue O(1) | dequeue O(1) | front O(1) | circular array or linked list with a rear pointer |
| Deque | both ends O(1) | both ends O(1) | both ends O(1) | circular array or doubly linked list |
| Priority queue | O(log n) | O(log n) | O(1) | binary heap (Phase 9) |

```mermaid
flowchart TD
    Q{"what order should items come out?"}
    Q -- "most recent first" --> S["STACK<br/>undo, DFS, brackets, recursion"]
    Q -- "oldest first" --> QU["QUEUE<br/>BFS, buffers, scheduling"]
    Q -- "either end" --> D["DEQUE<br/>sliding window, 0-1 BFS"]
    Q -- "most important first" --> P["PRIORITY QUEUE<br/>Dijkstra, scheduling, top-k"]
```

| Bug | Fix |
|-----|-----|
| popping an empty stack / dequeuing an empty queue | check and report underflow |
| pushing into a full fixed-size stack or queue | check and report overflow (or grow) |
| wrong operand order for `-` and `/` in postfix | the first value popped is the **right** operand |
| full and empty look the same in a circular queue | keep a count, waste one slot, or use free-running counters |
| `rear` left dangling when a linked queue becomes empty | set `rear = NULL` |
| BFS marks visited on dequeue | mark when enqueuing |
| a monotonic stack that compares values but stores nothing useful | store **indices**, so you can compute distances and widths |

---

## 23. Phase 7 checklist

- [ ] Implement a stack with a fixed array, a growable array and a linked list, with overflow/underflow handling
- [ ] Check balanced brackets and report the position of the first error
- [ ] Convert infix → postfix with shunting-yard, including precedence and right-associative `^`
- [ ] Evaluate postfix and prefix (correct operand order), and infix with two stacks, including unary minus
- [ ] Solve next greater element, stock span and largest rectangle with a monotonic stack in O(n)
- [ ] Build a min stack with O(1) get_min
- [ ] Explain why a naive array queue drifts, and build a circular queue
- [ ] Build an embedded-style ring buffer (power-of-two mask, free-running counters)
- [ ] Implement a linked queue and a circular deque
- [ ] Build a queue from two stacks and explain the amortised O(1) cost
- [ ] Explain when to use a stack, queue, deque or priority queue
- [ ] Run BFS on a grid and explain why it gives shortest paths
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 8 — Hashing.
