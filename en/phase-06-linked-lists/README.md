# Phase 6 — Linked Lists

> **Goal of this phase:** build every kind of linked list from scratch (singly, doubly, circular,
> array-based), handle pointers without losing nodes or leaking memory, and master the classic
> techniques: dummy nodes, pointer-to-pointer, reversal, fast/slow pointers and merging.
> Linked lists are the first truly **pointer-based** data structure. Stacks, queues (Phase 7),
> hash-table chaining (Phase 8), trees (Phase 9) and adjacency lists (Phase 10) are all built from these ideas.
>
> **Estimated time:** 1.5–2 weeks
>
> **Prerequisites:** Phase 0 (structs, `malloc`/`free`, `**`, valgrind), Phase 4 (recursion).

---

## How to use this folder

```
phase-06-linked-lists/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 programs + list_util.h (shared helpers)
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions, all run under valgrind (no leaks allowed!)
└── Makefile             <- make / make test / make clean
```

**Golden rule for this phase: draw boxes and arrows on paper for every pointer change.** Almost every
linked-list bug comes from changing links in the wrong order.

---

## Table of Contents

1. [Why linked lists?](#1-why-linked-lists)
2. [The node and the list](#2-the-node-and-the-list)
3. [Traversal](#3-traversal)
4. [Insertion](#4-insertion)
5. [Deletion](#5-deletion)
6. [The pointer-to-pointer technique](#6-pointer-to-pointer)
7. [The dummy (sentinel) node](#7-the-dummy-node)
8. [Keeping a tail pointer and a size](#8-tail-pointer-and-size)
9. [Doubly linked lists](#9-doubly-linked-lists)
10. [Circular linked lists](#10-circular-linked-lists)
11. [Reversal](#11-reversal)
12. [Fast and slow pointers](#12-fast-and-slow-pointers)
13. [Cycle detection (Floyd)](#13-cycle-detection)
14. [Merging and sorting lists](#14-merging-and-sorting)
15. [Combining techniques: classic problems](#15-classic-problems)
16. [Linked lists without malloc (static pools)](#16-static-pools)
17. [Real-world uses: LRU cache, polynomials, big numbers](#17-real-world-uses)
18. [Arrays vs linked lists](#18-arrays-vs-linked-lists)
19. [Common bugs and how to avoid them](#19-common-bugs)
20. [Phase 6 checklist](#20-phase-6-checklist)

---

## 1. Why linked lists?

An array keeps its elements **side by side** in memory. That gives O(1) access by index, but inserting in the
middle means shifting everything after it (O(n)), and growing it means reallocating.

A linked list keeps each element in its own **node** anywhere in memory. Each node stores the **address of the
next one**.

> 🏠 **Real-life example:** a train. Each coach (node) carries passengers (data) and is coupled to the next
> coach (pointer). Adding a coach in the middle only needs two couplings changed. Nobody else moves. But to
> reach coach 12, you have to walk through coaches 1 to 11, because you can't jump.

```mermaid
flowchart LR
    H(["head"]) --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | next"]
    C --> N(["NULL"])
```

| | Array | Linked list |
|---|---|---|
| access k-th element | **O(1)** | O(k) |
| insert/delete at the front | O(n) | **O(1)** |
| insert/delete after a known node | O(n) | **O(1)** |
| grow | realloc + copy | allocate one node |
| memory per element | just the value | value + pointer(s) |
| cache friendliness | excellent | poor (nodes are scattered) |

---

## 2. The node and the list

📄 Examples: `examples/01_singly_basics.c`, `examples/list_util.h`

```c
typedef struct node {
    int data;
    struct node *next;     // must say 'struct node': the typedef isn't finished yet
} Node;

Node *head = NULL;         // an EMPTY list is just a NULL head
```

Nodes **must live on the heap** (`malloc`). A node created as a local variable dies when its function returns,
leaving a dangling pointer in the list (Phase 0, section 14).

`list_util.h` gives every example and solution the same helpers: `new_node`, `from_array`, `to_array`,
`equals_array`, `print_list`, `free_list` and a test random generator `rnd`.

---

## 3. Traversal

**Memorise this loop.** Almost every list function starts with it:

```c
for (Node *cur = head; cur != NULL; cur = cur->next) {
    /* use cur->data */
}
```

| Task | Body of the loop |
|------|------------------|
| length | `n++` |
| sum | `s += cur->data` |
| search | `if (cur->data == key) return cur;` |
| k-th node | stop after k steps |
| last node | loop `while (cur->next)` instead |

**Freeing:** save `next` **before** calling `free(cur)`, because after the free you must not read `cur->next`:

```c
while (cur) { Node *nx = cur->next; free(cur); cur = nx; }
```

---

## 4. Insertion

📄 Example: `examples/02_insert_operations.c`

**Inserting after a node `prev`. The order of the two steps matters:**

```mermaid
flowchart LR
    subgraph before["Before"]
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

If you do step 2 first, `prev->next` no longer points at 20, and the rest of the list is **lost forever** (and leaked).

| Insert | Cost | Notes |
|--------|------|-------|
| at the head | O(1) | `n->next = head; head = n;` — the caller's head changes, so pass `Node **` |
| at the tail | O(n), or **O(1) with a tail pointer** | walk to the last node; an empty list is a special case |
| at position k | O(k) | walk to node k−1 |
| into a sorted list | O(n) | stop before the first bigger value |

**Why `Node **head`?** C passes arguments by value. A function receiving `Node *head` gets a **copy** of
the pointer, so making the copy point at a new node doesn't change the caller's list. You pass the address of the head:

```c
void push_front(Node **head, int v) {
    Node *n = new_node(v);
    n->next = *head;      // *head is the caller's head pointer
    *head = n;            // change the caller's head
}
push_front(&list, 5);
```

---

## 5. Deletion

📄 Example: `examples/03_delete_operations.c`

To delete a node you need its **predecessor**, because the predecessor's `next` must skip over it:

```mermaid
flowchart LR
    A["prev: 10"] -- "prev->next = victim->next" --> C["30"]
    B["victim: 20<br/>free it LAST"] -.-> C
```

```c
Node *victim = prev->next;
prev->next = victim->next;   // 1. bypass
free(victim);                // 2. free only after you no longer need victim->next
```

Special cases to handle: an **empty** list, deleting the **head** (the caller's head changes), deleting the
**last** node (its predecessor's next becomes NULL), and a value that is **not found**.

> 🏠 **Real-life example:** removing a person from a chain of people holding hands. The person before them
> must first grab the hand of the person after them. Only then can the middle person walk away. If they let go
> first, the chain breaks.

---

## 6. Pointer to pointer

📄 Examples: `examples/02_insert_operations.c` (`insert_sorted`), `examples/03_delete_operations.c` (`delete_all`)

Instead of tracking the **previous node**, track **the pointer you might need to change**: first `head` itself,
then some node's `next` field.

```c
Node **link = &head;                       // points at the head pointer
while (*link && (*link)->data != v)
    link = &(*link)->next;                 // points at the 'next' field of the current node
if (*link) {                               // found: *link is the pointer that points at the victim
    Node *victim = *link;
    *link = victim->next;                  // works for the head AND for middle nodes
    free(victim);
}
```

```mermaid
flowchart LR
    L(["link"]) -.-> HP["head (pointer)"]
    HP --> A["10 | next"]
    A --> B["20 | next"]
    L2(["link after one step"]) -.-> AN["the 'next' field<br/>inside node 10"]
```

No `prev` variable and **no special case for the head**. The Linux kernel uses this style.

---

## 7. The dummy node

📄 Example: `examples/04_dummy_node.c`

A **dummy node** is a fake node placed **before** the real head, usually a local variable on the stack. Every real
node then has a predecessor, so insert/delete code needs **no special case for the head**. When you're done, the
real list starts at `dummy.next`.

```c
Node dummy = {0, head};     // dummy.next = head
Node *prev = &dummy;
/* ... uniform code using prev->next ... */
return dummy.next;          // the possibly-changed head
```

```mermaid
flowchart LR
    D["dummy<br/>(on the stack,<br/>never freed)"] --> A["6"] --> B["1"] --> C["6"] --> E["2"] --> N(["NULL"])
```

> 🏠 **Real-life example:** the engine of a train. Even if every passenger coach changes, the engine stays at the
> front, so "attach a coach after X" works the same way for the first coach too.

**Use a dummy whenever the head might change:** removing elements, merging lists, partitioning, building a new
list node by node, and reversing groups.

---

## 8. Tail pointer and size

📄 Example: `examples/05_list_with_tail.c`

Wrap the list in a struct:

```c
typedef struct { Node *head, *tail; int size; } List;
```

- `push_back` becomes **O(1)** (no walking to the end), and the length becomes O(1).
- The price: **every** operation must keep `tail` and `size` correct. The classic bugs are forgetting to set
  `tail = NULL` when the last node is removed, and forgetting `head = tail = n` when the first node is added.
- O(1) `push_back` + O(1) `pop_front` = a **queue** (Phase 7).

---

## 9. Doubly linked lists

📄 Example: `examples/06_doubly_linked.c`

Each node also points to its **previous** node.

```mermaid
flowchart LR
    N1(["NULL"]) --- A
    A["prev | 10 | next"] <--> B["prev | 20 | next"]
    B <--> C["prev | 30 | next"]
    C --- N2(["NULL"])
```

> 🏠 **Real-life example:** the back/forward buttons of a web browser, or a music playlist with "previous" and
> "next" buttons. From any song you can move either way.

| Gain | Cost |
|------|------|
| traverse backwards | one extra pointer per node |
| delete a node in **O(1)** when you hold a pointer to it | **four** links to update on insert, two on delete |
| O(1) operations at both ends (with head + tail) | more chances for link bugs |

**Delete node x:**
```c
if (x->prev) x->prev->next = x->next; else head = x->next;
if (x->next) x->next->prev = x->prev; else tail = x->prev;
free(x);
```

The example includes a `check()` function that walks the list and asserts `c->prev == previous node` for every
node. Write such a checker whenever you build a tricky structure.

**Sentinel trick for doubly linked lists:** keep fixed `head` and `tail` sentinel nodes (as in the LRU example). Then
every real node always has both neighbours, and all the `if (x->prev)` checks disappear.

---

## 10. Circular linked lists

📄 Example: `examples/07_circular_list.c`

The last node points back to the **first**, so there is no NULL.

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3"] --> D["4<br/>(tail)"]
    D --> A
```

> 🏠 **Real-life example:** players sitting around a table for a card game. After the last player, it's the
> first player's turn again. Round-robin CPU scheduling works the same way.

- Keep a **tail** pointer. The head is `tail->next`, so you get O(1) access to both ends.
- Traversal: `do { … c = c->next; } while (c != tail->next);`. Don't stop at NULL, because there is no NULL.
- To free it: break the circle first (`tail->next = NULL`), then free it like a normal list.
- The **Josephus problem** is a natural fit: delete every k-th node until one is left.

---

## 11. Reversal

📄 Example: `examples/08_reverse.c`

The most frequently asked linked-list question. **Three pointers**, O(n) time, O(1) space:

```c
Node *prev = NULL, *cur = head;
while (cur) {
    Node *next = cur->next;   // 1. save the rest
    cur->next = prev;         // 2. turn this arrow around
    prev = cur;               // 3. move prev forward
    cur = next;               // 4. move cur forward
}
head = prev;
```

```mermaid
flowchart TD
    S0["NULL ← 1 → 2 → 3<br/>(start: prev=NULL, cur=1)"] --> S1["NULL ← 1   2 → 3<br/>prev=1, cur=2"]
    S1 --> S2["NULL ← 1 ← 2   3<br/>prev=2, cur=3"]
    S2 --> S3["NULL ← 1 ← 2 ← 3<br/>prev=3, cur=NULL: head = 3"]
```

> 🏠 **Real-life example:** a queue of people all facing forward, each with a hand on the shoulder in front.
> To reverse it, each person turns around one at a time and puts their hand on the person who used to be
> behind them.

**Recursive version** (leap of faith, Phase 4): reverse everything after the head, then make the old second node point back to the head:

```c
Node *rest = reverse(head->next);
head->next->next = head;
head->next = NULL;
return rest;
```

Variants: reverse between positions m and n, reverse in groups of k (`examples/13_reverse_k_group.c`), and swap pairs.

---

## 12. Fast and slow pointers

📄 Example: `examples/09_fast_slow_middle.c`

Two pointers move at **different speeds** through the same list.

| Goal | Setup | Result |
|------|-------|--------|
| middle node | slow +1, fast +2 | when fast ends, slow is in the middle |
| first middle (to split a list) | start fast at head->next | slow ends at the first middle |
| n-th node from the end | lead starts n nodes ahead, then both +1 | when lead falls off, trail is the answer |
| cycle detection | slow +1, fast +2 | they meet if and only if there is a cycle |

> 🏠 **Real-life example:** two friends run on a track, one twice as fast as the other. When the fast one finishes
> the track, the slow one is exactly at the halfway mark. If the track is a **loop**, the fast one eventually
> catches up with the slow one from behind.

All of these take **one pass** and O(1) extra space, without first computing the length.

---

## 13. Cycle detection

📄 Example: `examples/10_floyd_cycle.c`

A bug, or a deliberate structure, can make the last node point back into the list. Then a normal traversal **never ends**.

```mermaid
flowchart LR
    A["1"] --> B["2"] --> C["3<br/>(cycle start)"] --> D["4"] --> E["5"]
    E --> C
```

**Floyd's algorithm (tortoise and hare):**

```mermaid
flowchart TD
    A["slow = fast = head"] --> B{"fast and fast->next<br/>not NULL?"}
    B -- No --> N["no cycle"]
    B -- Yes --> C["slow = slow->next<br/>fast = fast->next->next"]
    C --> D{"slow == fast ?"}
    D -- No --> B
    D -- Yes --> E["cycle exists"]
    E --> F["p = head<br/>move p and slow one step at a time"]
    F --> G["where they meet = start of the cycle"]
```

**Why the second phase finds the start:** let a = the distance from the head to the cycle start, b = the distance
from the start to the meeting point, and c = the cycle length. Fast has walked twice as far as slow:
2(a + b) = a + b + k·c, so **a = k·c − b**. Walking a steps from the meeting point therefore lands exactly on the
cycle start, which is also where a pointer from the head arrives after a steps.

The example verifies this for **every** list length 1–15 and every possible cycle position. Remember to **break the
cycle before freeing** a list that has one.

---

## 14. Merging and sorting

📄 Examples: `examples/11_merge_sorted.c`, `examples/12_merge_sort_list.c`

**Merging two sorted lists** relinks the existing nodes, with no copying: O(n + m) time and O(1) extra space.
Use a dummy node plus a tail pointer.

**Merge sort is the best sort for linked lists:**
- it needs no random access (quick sort and heap sort do)
- merging just relinks, so no O(n) buffer is needed (unlike arrays)
- it is stable and always O(n log n)

```mermaid
flowchart TD
    A["sort(list)"] --> B{"0 or 1 node?"}
    B -- Yes --> R["return it"]
    B -- No --> C["find the FIRST middle (slow/fast)<br/>cut: middle->next = NULL"]
    C --> D["left = sort(first half)"]
    C --> E["right = sort(second half)"]
    D --> F["return merge(left, right)"]
    E --> F
```

---

## 15. Classic problems

📄 Examples: `examples/14_palindrome_list.c`, `examples/13_reverse_k_group.c`

Many interview problems are **combinations** of the techniques above:

| Problem | Recipe |
|---------|--------|
| palindrome list, O(1) space | middle → reverse the second half → compare → reverse it back |
| reorder L0 Ln L1 Ln−1 … | middle → reverse the second half → interleave |
| intersection of two lists | walk both; when one ends, jump to the other list's head; they meet at the junction |
| remove the n-th node from the end | lead/trail pointers + a dummy node |
| rotate by k | find the length, connect the tail to the head, cut at length − k |
| add two numbers | walk both with a carry (digits in reverse order) |
| partition around x | build two lists with two dummies, then join them |
| copy a list with random pointers | interleave copies (A A' B B' …), set the randoms, then split |
| find a duplicate in an array of 1..n | treat `i → a[i]` as a linked list and run Floyd |

---

## 16. Static pools

📄 Example: `examples/17_static_pool_list.c`

In embedded firmware (microcontrollers, real-time systems) `malloc` is often **not allowed**: the heap can
fragment, allocation time is unpredictable, and there may be no heap at all. Instead:

- all nodes live in a fixed **array** (the pool)
- `next` is an **index** into the array (−1 means NULL)
- unused slots are chained into a **free list**: allocate = pop from the free list, release = push back

```mermaid
flowchart LR
    subgraph pool["pool[ ] array"]
        direction LR
        S0["slot 0<br/>data 10<br/>next = −1"]
        S1["slot 1<br/>data 20<br/>next = 0"]
        S2["slot 2<br/>(free)<br/>next = 3"]
        S3["slot 3<br/>(free)<br/>next = −1"]
    end
    HEAD(["list head = 1"]) -.-> S1
    FREE(["free head = 2"]) -.-> S2
```

O(1) allocation, predictable memory, no fragmentation. Running out of slots is reported, not a crash.

---

## 17. Real-world uses

📄 Examples: `examples/18_lru_cache_preview.c`, `examples/16_polynomial.c`, `examples/15_add_two_numbers.c`

| Use | Why a linked list |
|-----|-------------------|
| **LRU cache** (browsers, databases, OS page cache) | a doubly linked list in usage order: move to front O(1), evict from back O(1) |
| **polynomials / sparse data** | store only the non-zero terms: x¹⁰⁰⁰ + 1 needs 2 nodes, not 1001 slots |
| **big integers** | one digit per node, unlimited length |
| undo/redo history, browser history | doubly linked list |
| OS process lists, free-memory blocks | insert/remove anywhere in O(1) |
| hash-table chaining (Phase 8), adjacency lists (Phase 10) | a short list per bucket/vertex |

**The LRU cache** (Least Recently Used): when the cache is full, throw out the item that hasn't been used for the
longest time.

```mermaid
flowchart LR
    H["head sentinel"] <--> A["key 4<br/>most recent"] <--> B["key 3"] <--> C["key 1<br/>least recent"] <--> T["tail sentinel"]
```

- `get(k)`: look the node up (array/hash table → O(1)), then move it to the front.
- `put(k)`: insert at the front. If the cache is over capacity, remove `tail.prev`.

> 🏠 **Real-life example:** a small bookshelf next to your study desk that holds only 5 books. Each time you use a
> book, you put it back at the left end. When you bring a new book and the shelf is full, the book at the right
> end (the one you haven't touched for the longest time) goes back to the big cupboard.

---

## 18. Arrays vs linked lists

| Need | Prefer |
|------|--------|
| random access by index | array |
| frequent insert/delete at the front or middle (with a node pointer) | linked list |
| unknown size, many insertions | linked list (or a dynamic array) |
| speed of iteration (cache) | array |
| memory per element | array |
| stable node addresses (other structures point at nodes) | linked list |
| no malloc allowed (embedded) | static pool list |

In practice, **dynamic arrays win for most everyday tasks** because CPUs love contiguous memory. Linked lists
win when you hold pointers to nodes and splice them around (LRU, schedulers, allocators), and as building blocks
for other structures.

---

## 19. Common bugs

| Bug | Symptom | Prevention |
|-----|---------|------------|
| losing the rest of the list (links changed in the wrong order) | nodes vanish, leak | set the new node's next **before** redirecting the old link |
| `free(cur)` then `cur = cur->next` | use after free (valgrind: invalid read) | save `next` first |
| dereferencing NULL (`head->next` on an empty list) | segfault | check `head` / `cur->next` before using them |
| function changes a *copy* of the head | caller's list unchanged | pass `Node **` or return the new head |
| tail/size not updated | append goes to a freed node | update tail on every insert/delete at the end |
| infinite loop on a circular or corrupted list | program hangs | stop conditions for circular lists; Floyd for detection |
| forgetting to break a cycle before freeing | double free | `tail->next = NULL` first |
| not freeing nodes | memory leak | `free_list` at the end; check with valgrind |
| naming your function like a library one (`cfree`, `index`) | strange crashes / tool confusion | use distinctive names (the example hit this with `cfree`!) |

**Debugging routine:** print the list after each operation; use `assert` checkers like `check()` for doubly linked
lists; and **always** run valgrind. The Makefile does this for every program in this phase.

---

## 20. Phase 6 checklist

- [ ] Explain the array vs linked list trade-offs
- [ ] Build, traverse, search and free a singly linked list
- [ ] Insert at the head, the tail, a position, and into a sorted list, with links changed in the right order
- [ ] Delete the head, the tail, by value, by position, and all occurrences, without leaks
- [ ] Explain why functions that change the head take `Node **`
- [ ] Use the pointer-to-pointer technique and the dummy-node technique
- [ ] Maintain a List struct with head, tail and size correctly
- [ ] Implement a doubly linked list with O(1) delete of a known node, plus a link checker
- [ ] Implement a circular list with a tail pointer, and solve Josephus with it
- [ ] Reverse a list iteratively and recursively, and in groups of k
- [ ] Find the middle and the n-th node from the end in one pass
- [ ] Detect a cycle, find its start and length, and explain why Floyd works
- [ ] Merge two sorted lists, and merge-sort a list
- [ ] Combine techniques: palindrome, reorder, intersection, rotate
- [ ] Build a malloc-free list with a static pool and a free list
- [ ] Build an LRU cache with a doubly linked list
- [ ] Run everything under valgrind with zero errors and zero leaks
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 7 — Stacks & Queues.
