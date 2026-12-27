# Phase 3 — Arrays & Strings
<!-- visual-update-v1 -->

> **Goal of this phase:** learn the core *techniques* that turn slow O(n²) or O(n³) array and string
> solutions into O(n) or O(n log n) ones: prefix sums, difference arrays, two pointers, sliding
> windows, Kadane's algorithm, partitioning, and the classic string-matching algorithms (KMP,
> Rabin-Karp, Z). Roughly 40% of all interview questions are array/string questions built on these patterns.
>
> **Estimated time:** 2 weeks
>
> **Prerequisites:** Phase 0 (arrays, strings, pointers), Phase 1 (complexity), Phase 2 (modular arithmetic for hashing).

---

## How to use this folder

```
phase-03-arrays-strings/
├── README.md            <- theory (this file)
├── examples/            <- 18 example programs (each one self-checks with assert)
├── problems/
│   └── PROBLEMS.md      <- 39 problems with hints
├── solutions/           <- 39 solutions, most cross-checked against brute force
└── Makefile             <- make / make test / make clean
```

**The big idea of this phase:** for almost every problem, first write the **brute force**, then ask:
*"What work am I repeating?"* Every technique below removes a specific kind of repeated work.

| Repeated work | Technique that removes it |
|---------------|---------------------------|
| re-summing ranges | prefix sums |
| re-applying range updates | difference array |
| trying all pairs in sorted data | two pointers |
| recomputing every window | sliding window |
| restarting the subarray search | Kadane |
| re-reading the text after a mismatch | KMP / Z-algorithm |
| re-comparing characters of every substring | rolling hash (Rabin-Karp) |

---

## Table of Contents

**Part A — Arrays**
1. [Arrays: memory and operation costs](#1-arrays-memory-and-costs)
2. [In-place modification](#2-in-place-modification)
3. [Prefix sums (1D and 2D)](#3-prefix-sums)
4. [Difference arrays](#4-difference-arrays)
5. [Two pointers: opposite ends](#5-two-pointers-opposite-ends)
6. [Two pointers: same direction (read/write)](#6-two-pointers-same-direction)
7. [Sliding window: fixed size](#7-sliding-window-fixed-size)
8. [Sliding window: variable size](#8-sliding-window-variable-size)
9. [Monotonic deque: window maximum](#9-monotonic-deque)
10. [Kadane's algorithm](#10-kadanes-algorithm)
11. [Partitioning: Dutch National Flag](#11-dutch-national-flag)
12. [Boyer–Moore majority vote](#12-majority-vote)
13. [Sorting as a tool: intervals](#13-sorting-as-a-tool)
14. [Matrices](#14-matrices)

**Part B — Strings**

15. [String essentials recap](#15-string-essentials)
16. [Frequency counting](#16-frequency-counting)
17. [Palindromes: expand around centre](#17-palindromes)
18. [Pattern matching: the naive way](#18-naive-pattern-matching)
19. [KMP and the prefix function](#19-kmp)
20. [Rabin–Karp and rolling hashes](#20-rabinkarp)
21. [Z-algorithm](#21-z-algorithm)
22. [Choosing a technique](#22-choosing-a-technique)
23. [Phase 3 checklist](#23-phase-3-checklist)

---

# Part A — Arrays

## 1. Arrays: memory and costs

📄 Example: `examples/01_array_operations.c`

> 🏠 **Real-life example:** people standing in a queue at a ticket counter. Finding the 5th person is
> instant (count 5 places). But if someone needs to be **inserted at position 2**, everybody from
> position 2 onwards has to take one step back, which is O(n). Joining at the **end** of the queue costs nothing.

An array is a **contiguous** block of equal-sized elements. Element i lives at
`base + i * sizeof(element)`, so access is O(1). Contiguity is also why arrays are **cache-friendly**:
the CPU loads neighbouring elements together, which makes array loops very fast in practice.

| Operation | Cost | Why |
|-----------|------|-----|
| read / write `a[i]` | O(1) | address arithmetic |
| search (unsorted) | O(n) | must look at everything |
| search (sorted) | O(log n) | binary search (Phase 5) |
| insert at position p | O(n) | shift `a[p..n-1]` right, **starting from the back** |
| delete at position p | O(n) | shift `a[p+1..n-1]` left |
| insert / delete at the end | O(1) | nothing to shift (amortised O(1) for a dynamic array) |

```
insert 99 at index 2:
[10 20 30 40 __]   shift from the back:  a[4]=a[3], a[3]=a[2]
[10 20 30 30 40]
[10 20 99 30 40]   then write a[2]
```

> ⚠️ If you shift right starting from the **front**, you overwrite values before copying them.

**Deleting many elements:** calling delete n times is O(n²). One read/write pass is O(n) (section 6).

---

## 2. In-place modification

"In place" means using O(1) extra memory: you rearrange the input itself rather than building a copy.
Interviewers often ask for it. The tools:

- **swap** two positions
- **reverse** a range with two pointers (P0 problem 7)
- **overwrite** with a write pointer (section 6)
- **encode extra information** in existing values (e.g. mark index i as visited by making `a[i]` negative,
  when all values are positive; see Problem 5)

**Reversal trick:** rotating an array by k = three reversals (P0 problem 12). Reversing words in a sentence =
reverse the whole string, then reverse each word (P0 problem 19).

---

## 3. Prefix sums

📄 Example: `examples/02_prefix_sum.c`

> 🏠 **Real-life example:** a **bank passbook**. It doesn't just list the deposits and withdrawals; it also
> shows the running balance after each entry. To find out how much money came in between 1 March and 31 March,
> you don't add up every entry. You take (balance on 31 March) − (balance on 28 February). That subtraction is
> exactly P[r+1] − P[l].

```mermaid
flowchart LR
    A["a = 3, 1, 4, 1, 5, 9"] --> B["build once, O(n)<br/>P = 0, 3, 4, 8, 9, 14, 23"]
    B --> C["query sum(2..4)<br/>= P[5] − P[2]<br/>= 14 − 4 = 10"]
    B --> D["query sum(0..5)<br/>= P[6] − P[0] = 23"]
```

**Problem:** many queries "sum of a[l..r]". Summing each range from scratch is O(n) per query.

**Precompute** P[i] = a[0] + a[1] + … + a[i−1], with **P[0] = 0**:

```
index:     0   1   2   3   4   5
a     =  [ 3,  1,  4,  1,  5,  9 ]
P     =  [0, 3,  4,  8,  9, 14, 23]

sum(l..r) = P[r+1] − P[l]
sum(2..4) = P[5] − P[2] = 14 − 4 = 10      (4 + 1 + 5)
```

Setup is O(n), and each query is **O(1)**. The leading 0 removes the special case l = 0.

### Things prefix sums unlock

| Question | How |
|----------|-----|
| equilibrium index (left sum = right sum) | left = P[i], right = total − P[i+1] |
| subarrays whose sum is even | P[r+1] − P[l] is even ⇔ P[r+1] and P[l] have the same parity → count pairs (Problem 8) |
| longest subarray with equal 0s and 1s | map 0 → −1, then find two equal prefix sums as far apart as possible (Problem 9) |
| subarrays with sum = k | count pairs P[j] − P[i] = k, which needs a hash map (Phase 8) |
| prefix products, prefix XOR, prefix max | same idea with a different operation |

### 2D prefix sums

S[i][j] = sum of the rectangle from (0,0) to (i−1, j−1). Build with **inclusion–exclusion**:

```
S[i][j] = g[i-1][j-1] + S[i-1][j] + S[i][j-1] − S[i-1][j-1]
                       (top part) (left part) (counted twice, remove once)
```

Sum of rectangle (r1, c1)–(r2, c2):

```
S[r2+1][c2+1] − S[r1][c2+1] − S[r2+1][c1] + S[r1][c1]
```

```
┌────────────┬─────────┐
│     A      │    B    │     rectangle D = whole − (A+B) − (A+C) + A
├────────────┼─────────┤
│     C      │    D    │
└────────────┴─────────┘
```

O(R·C) setup, O(1) per rectangle query.

---

## 4. Difference arrays

📄 Example: `examples/03_difference_array.c`

> 🏠 **Real-life example:** a train conductor doesn't count everyone on board at every station. He just notes
> "+30 boarded at station 2" and "−30 got off at station 6". Adding up those notes station by station gives
> the number of people on board everywhere. Each group of passengers is recorded with only **2 notes**,
> however many stations they travel.

```mermaid
flowchart LR
    U["update: add v to a[l..r]"] --> D1["D[l] += v"]
    U --> D2["D[r+1] −= v"]
    D1 --> R["after all updates:<br/>a = prefix sum of D"]
    D2 --> R
```

The reverse problem: many **updates** "add v to a[l..r]", then read the final array once.

```
D[l] += v;      D[r + 1] -= v;          (D has size n + 1)
then a[i] = D[0] + D[1] + ... + D[i]    (prefix sum of D)
```

```
n = 6, updates +2 on [1,3], +5 on [2,5]
D = [0, 2, 5, 0, −2, 0, −5]
a = [0, 2, 7, 7,  5, 5]
```

Each update is O(1), and the rebuild is O(n). Classic uses: flight bookings, car pooling, counting how many
intervals cover each point, and the maximum overlap of meetings (Problem 7).

**Prefix sum and difference array are inverses**: the difference of a prefix-sum array gives back the
original array, and vice versa.

---

## 5. Two pointers: opposite ends

📄 Example: `examples/04_two_pointers.c`

> 🏠 **Real-life example:** a shelf of gift items sorted by price, and a budget of exactly ₹900 for two gifts.
> One friend starts at the cheapest end and another at the costliest end. If the two prices add up to more than
> ₹900, the costly one can't pair with anything, so that friend moves one step left. If the total is too
> low, the cheap one moves right. They meet in the middle after at most n steps.

```mermaid
flowchart TD
    A["l = 0, r = n − 1"] --> B{"l less than r ?"}
    B -- No --> N["no pair found"]
    B -- Yes --> C["s = a[l] + a[r]"]
    C --> D{"compare s with target"}
    D -- "equal" --> F["found the pair"]
    D -- "s smaller" --> G["l++<br/>(need a bigger sum)"] --> B
    D -- "s bigger" --> H["r--<br/>(need a smaller sum)"] --> B
```

Put `l` at the start and `r` at the end, then move them toward each other. This works when **each comparison
lets you discard one end for good**, which is usually true in sorted arrays.

**Pair with sum = target (sorted array):**

```
a = [1 2 4 5 7 11], target 9
l=0 (1), r=5 (11): 12 > 9  → r--   (11 is too big for ANY partner, discard it)
l=0 (1), r=4 (7) :  8 < 9  → l++   (1 is too small for ANY partner)
l=1 (2), r=4 (7) :  9      → found
```

**Why it is correct:** if a[l] + a[r] > target, then a[r] plus anything ≥ a[l] is also too big. Since a[r] can't be
part of any remaining pair, discarding it is safe. The same argument works for the other direction.

Every step moves a pointer → at most n steps → **O(n) time, O(1) space** (vs O(n²) for brute force).

| Problem | Moving rule |
|---------|-------------|
| pair sum (sorted) | sum < target → l++, sum > target → r-- |
| 3Sum | fix i, then run pair-sum on the rest → O(n²) (Problem 10) |
| container with most water | move the **shorter** wall (Problem 11) |
| trapping rain water | move the side with the smaller max (Problem 12) |
| reverse / palindrome check | compare/swap, then move both |
| squares of a sorted array | the largest square is at one of the two ends (Problem 14) |

### Two pointers on two arrays

**Merge** two sorted arrays: one pointer in each, and take the smaller each time (merge sort's merge step).
To merge **in place** into an array that has spare room at the end, fill **from the back** so nothing is overwritten (Problem 13).

---

## 6. Two pointers: same direction

📄 Example: `examples/05_fast_slow_pointers.c`

> 🏠 **Real-life example:** sorting good mangoes from a basket into a crate. Your **read** hand picks up every
> mango one by one. Your **write** hand places only the good ones, side by side from the left of the crate.
> Bad mangoes are simply never placed. The good ones stay in their original order.

```mermaid
flowchart TD
    A["write = 0"] --> B["for read = 0 .. n−1"]
    B --> C{"keep a[read]?"}
    C -- Yes --> D["a[write] = a[read]<br/>write++"]
    C -- No --> E["skip it"]
    D --> B
    E --> B
    B -- "loop finished" --> F["new length = write"]
```

A `read` pointer visits every element. A `write` pointer marks where the next **kept** element goes.

```
move zeros: [0 1 0 3 12]
read=1 (1)  → a[0]=1, write=1
read=3 (3)  → a[1]=3, write=2
read=4 (12) → a[2]=12, write=3
fill the rest with zeros → [1 3 12 0 0]
```

O(n), O(1) space, and it is **stable** (kept elements keep their order).

Variations:
- remove duplicates from a sorted array (P0 problem 13)
- keep at most k copies: keep a[read] if `write < k || a[read] != a[write - k]`
- partition by a condition using swaps (not stable, but no fill step needed)
- **fast/slow pointers on linked lists** (cycle detection, the middle node) come in Phase 6

---

## 7. Sliding window: fixed size

📄 Example: `examples/06_sliding_window_fixed.c`

> 🏠 **Real-life example:** a 7-day moving average of rainfall. Each new day, you add today's rainfall and
> drop the reading from 7 days ago. You never re-add all 7 days.

For every window of exactly k consecutive elements, don't recompute the window from scratch. **Slide** it:
add the element that enters on the right and remove the one that leaves on the left.

```
a = [2 1 5 1 3 2], k = 3
[2 1 5] 1 3 2      sum 8
 2[1 5 1]3 2       sum 8 + 1 − 2 = 7
 2 1[5 1 3]2       sum 7 + 3 − 1 = 9   ← max
 2 1 5[1 3 2]      sum 9 + 2 − 5 = 6
```

```c
for (i = 0; i < k; i++) add(a[i]);       // first window
record();
for (i = k; i < n; i++) {
    add(a[i]);                           // enters
    remove(a[i - k]);                    // leaves
    record();
}
```

**O(n)** instead of O(n·k). The window can maintain any state that supports add and remove: a sum,
a count of vowels, a frequency array (anagram search, Problem 20), and so on.

---

## 8. Sliding window: variable size

📄 Example: `examples/07_sliding_window_variable.c`

> 🏠 **Real-life example:** a **caterpillar** moving along a branch. Its head (r) moves forward to eat more
> leaves. When it has eaten too much (the window is invalid), its tail (l) catches up until it feels fine again.
> Neither end ever moves backwards, so the caterpillar crosses the branch in O(n) moves.

```mermaid
flowchart TD
    A["l = 0, best = 0"] --> B["for r = 0 .. n−1"]
    B --> C["add a[r] to the window"]
    C --> D{"is the window valid?"}
    D -- No --> E["remove a[l]<br/>l++"] --> D
    D -- Yes --> F["best = max(best, r − l + 1)"]
    F --> B
    B -- "loop finished" --> G["answer = best"]
```

**Which window template to use?**

```mermaid
flowchart TD
    Q{"what does the problem ask?"} -- "every window of size k" --> FX["fixed window<br/>add right, remove left"]
    Q -- "LONGEST window that satisfies X" --> LG["grow r, shrink l<br/>while INVALID,<br/>then record"]
    Q -- "SHORTEST window that satisfies X" --> SH["grow r, and while VALID:<br/>record, then shrink l"]
    Q -- "condition breaks when shrinking<br/>(e.g. negative numbers, sum = k)" --> NO["sliding window FAILS<br/>use prefix sums + hashing"]
```

Now the window [l, r] **grows** (r++) and **shrinks** (l++) to keep a condition true.

**Template: longest valid window**
```c
l = 0;
for (r = 0; r < n; r++) {
    add(a[r]);
    while (!valid()) remove(a[l++]);     // shrink until valid again
    best = max(best, r - l + 1);
}
```

**Template: shortest valid window**
```c
l = 0;
for (r = 0; r < n; r++) {
    add(a[r]);
    while (valid()) {                    // valid: record it, then try to shrink
        best = min(best, r - l + 1);
        remove(a[l++]);
    }
}
```

**Why O(n) despite the nested loop:** l only moves forward, and it can move at most n times in total across
the whole run. So the total work is ≤ 2n.

**When does it work?** The condition must be **monotone**: shrinking a valid window keeps it valid (or growing an
invalid one keeps it invalid). Examples:
- ✅ "sum ≥ target" with **non-negative** numbers
- ✅ "no repeated characters", "at most k zeros", "contains all characters of t"
- ❌ "sum = k" with negative numbers. Shrinking might increase the sum, so use prefix sums + hashing (Phase 8) instead.

**Longest substring without repeating characters** (`"abcabcbb"` → 3):
```
r adds a char; while that char's count > 1, remove s[l++]
a b c → window "abc" (3) → a repeats → drop 'a' → "bca" ...
```

---

## 9. Monotonic deque

📄 Example: `examples/18_sliding_window_max.c`

> 🏠 **Real-life example:** a queue to see the tallest player in a moving group photo. When a taller person
> joins at the back, everyone shorter in front of them **can never be the tallest** again while the taller one
> is present, so they leave. The person at the front is always the tallest among those still in the photo window.

**Maximum of every window of size k.** A plain sliding window can't do this: when the maximum leaves the window, what is the new maximum?

Keep a **deque of indices whose values decrease from front to back**:
1. Before adding i, pop every back index with `a[back] <= a[i]`. Those elements are older *and* not bigger, so they can never be the maximum again.
2. Push i at the back.
3. If the front index has left the window (`front <= i - k`), pop it.
4. The front is the maximum.

```
a = [1 3 −1 −3 5 3 6 7], k = 3
i=0 (1):  dq=[1]
i=1 (3):  pop 1, dq=[3]
i=2 (−1): dq=[3,−1]        → max 3
i=3 (−3): dq=[3,−1,−3]     → max 3
i=4 (5):  pop all, dq=[5]  → max 5
i=5 (3):  dq=[5,3]         → max 5
i=6 (6):  pop all, dq=[6]  → max 6
i=7 (7):  dq=[7]           → max 7
```

Each index is pushed once and popped at most once → **O(n)**. The same "monotonic" idea gives the **monotonic
stack** in Phase 7 (next greater element, stock span, largest rectangle).

---

## 10. Kadane's algorithm

📄 Example: `examples/08_kadane.c` (and Phase 1, example 07)

> 🏠 **Real-life example:** you run a shop and record daily profit or loss. You want the best stretch of
> consecutive days. Walk through the days carrying your running total. If the running total ever goes
> **negative**, the past is only dragging you down, so start fresh from the next day. Keep note of the best total you ever saw.

```mermaid
flowchart TD
    A["cur = a[0], best = a[0]"] --> B["for i = 1 .. n−1"]
    B --> C{"cur + a[i] less than a[i] ?<br/>(the past is a burden)"}
    C -- Yes --> D["cur = a[i]<br/>(start fresh here)"]
    C -- No --> E["cur = cur + a[i]<br/>(extend)"]
    D --> F["best = max(best, cur)"]
    E --> F
    F --> B
    B -- "loop finished" --> G["answer = best"]
```

**Maximum sum of a contiguous subarray.** Let `cur` = the best sum of a subarray **ending at** index i:

> cur = max(a[i], cur + a[i])     best = max(best, cur)

```
a    = [−2  1 −3  4 −1  2  1 −5  4]
cur  = [−2  1 −2  4  3  5  6  1  5]
best = 6 (subarray 4 −1 2 1)
```

Why: a subarray ending at i either is just `a[i]`, or extends the best subarray ending at i−1. If that best is
negative, extending it only makes things worse, so we start fresh.

This is the simplest **dynamic programming** you'll meet (Phase 12). Variants:

| Variant | Trick |
|---------|-------|
| return the indices | remember where the current run started |
| all negative numbers | answer = the largest single element (the template above handles it) |
| circular array | max(normal Kadane, total − minimum subarray) — unless all are negative (Problem 24) |
| maximum **product** subarray | track both max and min ending at i, because a negative times the min can become the max (Problem 23) |
| at least / at most length k | combine with prefix sums |

---

## 11. Dutch National Flag

📄 Example: `examples/09_dutch_flag.c`

> 🏠 **Real-life example:** sorting laundry into three piles in one pass: whites go to the left wall, colours stay
> in the middle, darks go to the right wall. You look at one cloth at a time (`mid`). When you throw something to
> the right wall, you swap in an unchecked cloth from there, so you must look at the new cloth before moving on.

```mermaid
flowchart TD
    A["low = 0, mid = 0, high = n − 1"] --> B{"mid ≤ high ?"}
    B -- No --> Z["sorted"]
    B -- Yes --> C{"a[mid] ?"}
    C -- "0" --> D["swap(a[low], a[mid])<br/>low++, mid++"] --> B
    C -- "1" --> E["mid++"] --> B
    C -- "2" --> F["swap(a[mid], a[high])<br/>high--<br/>(do NOT move mid)"] --> B
```

Sort an array of 0s, 1s and 2s in **one pass, O(1) space**. Keep three pointers:

```
[ 0 0 0 | 1 1 1 | ? ? ? ? | 2 2 2 ]
          ^       ^       ^
         low     mid     high
```

| a[mid] | Action |
|--------|--------|
| 0 | swap(a[low], a[mid]); low++; mid++ |
| 1 | mid++ |
| 2 | swap(a[mid], a[high]); high-- (**don't** move mid: the swapped-in value hasn't been examined yet) |

Loop while `mid <= high`. The same 3-way partition (< pivot, = pivot, > pivot) makes Quick Sort fast on inputs
with many duplicates (Phase 5).

---

## 12. Majority vote

📄 Example: `examples/10_majority_vote.c`

> 🏠 **Real-life example:** an election where every voter of party X can cancel exactly one voter of any other
> party (both leave the hall). If X has **more than half** of all voters, some X voters are still in the hall at
> the end, whatever order people arrive in. The algorithm simulates this cancelling with a single counter.

Find the element occurring **more than n/2 times** in O(n) time and O(1) space (Boyer–Moore):

```c
cand = ?, count = 0
for x in a:
    if count == 0: cand = x
    count += (x == cand) ? 1 : −1
```

**Intuition:** pair each majority element with a different element and cancel both. The majority has more than
half of all elements, so some of it survives. The survivor is the *only possible* majority, so check it with a second pass
when a majority might not exist.

**Generalisation:** elements occurring more than n/3 times. There are at most 2 of them, so keep **two**
candidates with two counters (Problem 25).

---

## 13. Sorting as a tool

📄 Example: `examples/11_merge_intervals.c`

> 🏠 **Real-life example:** merging meeting slots in a calendar. Once the meetings are listed by start time,
> you only ever compare each meeting with the **last merged block**, never with all the earlier ones.

```mermaid
flowchart TD
    A["sort intervals by start"] --> B["merged = first interval"]
    B --> C["for each next interval"]
    C --> D{"start ≤ end of the last merged?"}
    D -- Yes --> E["extend:<br/>last.end = max(last.end, end)"]
    D -- No --> F["start a new merged interval"]
    E --> C
    F --> C
```

Sorting costs O(n log n), but it often makes the rest O(n). Use the C library's `qsort` for now. Phase 5
teaches how sorting works.

| After sorting... | ...this becomes easy |
|------------------|----------------------|
| duplicates sit next to each other | find/remove duplicates |
| intervals are ordered by start | merging: an interval can only overlap the **last** merged one |
| pairs can use two pointers | pair sum, 3Sum |
| the k-th smallest is at index k−1 | order statistics |

**Merge intervals:**
```
[1,3] [8,10] [2,6] [15,18] → sort → [1,3] [2,6] [8,10] [15,18]
[1,3] + [2,6] overlap (2 ≤ 3) → [1,6]; [8,10] starts after 6 → new; ...
result: [1,6] [8,10] [15,18]
```

Comparator for structs (from Phase 0):
```c
int by_start(const void *x, const void *y) {
    const Interval *a = x, *b = y;
    return (a->start > b->start) - (a->start < b->start);
}
```

---

## 14. Matrices

📄 Example: `examples/12_matrix_ops.c`

| Operation | Method |
|-----------|--------|
| transpose (square, in place) | swap m[i][j] ↔ m[j][i] for j > i only |
| rotate 90° clockwise | transpose, then reverse each **row** |
| rotate 90° counter-clockwise | transpose, then reverse each **column** |
| spiral order | four boundaries top/bottom/left/right; walk → ↓ ← ↑ and shrink |
| search a row- and column-sorted matrix | start top-right: too big → go left, too small → go down → O(R + C) (Problem 30) |
| set rows/columns with a zero to zero, O(1) space | use the first row and first column as markers (Problem 31) |

```
1 2 3      transpose     1 4 7      reverse rows     7 4 1
4 5 6     ───────────►   2 5 8     ─────────────►    8 5 2
7 8 9                    3 6 9                       9 6 3
```

**Grid neighbours:** to visit the 4 neighbours of (r, c), use direction arrays:
```c
int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = c + dc[d]; if (in bounds) ... }
```
You'll use this all the time for grid BFS/DFS in Phase 10.

---

# Part B — Strings

## 15. String essentials

📄 Example: `examples/13_string_basics.c`

Recap from Phase 0: a C string is a `char` array ending with `'\0'`. A string of length n needs n + 1 bytes.

| Pitfall | Fix |
|---------|-----|
| `strlen` inside a loop condition → O(n²) | store the length once |
| `strcat` in a loop → O(n²) | keep a write index, or use a StringBuilder (P0 problem 31) |
| `char` may be signed, so `count[s[i]]` with a negative index crashes for non-ASCII | index with `(unsigned char)s[i]` |
| `strtok` modifies the string and skips empty fields | copy first, or write a manual tokeniser |
| comparing with `==` compares pointers | use `strcmp` |
| `snprintf` can truncate | check its return value |

Building output safely: `snprintf(buf + k, cap - k, "%c%d", ch, count)` returns how many characters it wanted to write.

---

## 16. Frequency counting

For lowercase strings, `int count[26]` indexed by `c - 'a'`. For any byte, `int count[256]` indexed by `(unsigned char)c`.
Frequency arrays act as a **hash map for small alphabets**, with O(1) per update.

| Problem | Idea |
|---------|------|
| anagram check | +1 for s, −1 for t, then all counts must be zero |
| first non-repeating char | count, then a second pass for the first count == 1 |
| all anagrams of p in s | fixed window of size \|p\|, compare the two count arrays (or keep a "matches" counter) (Problem 20) |
| minimum window containing all of t | variable window plus a count of satisfied characters (Problem 18) |
| run-length encoding | scan runs of equal characters (Problem 33) |

---

## 17. Palindromes

📄 Example: `examples/14_palindromes.c`

> 🏠 **Real-life example:** dropping a stone in a still pond. The ripple spreads equally in both directions.
> Expanding around a centre is the same: grow left and right **together** while both sides match.

**Checking** a palindrome: two pointers from both ends (P0 problem 17).

**Longest palindromic substring — expand around centre:** every palindrome has a centre, which is either a character
(odd length) or a gap (even length). That gives 2n − 1 centres. Expand outward from each while the ends match:

```
"babad", centre 1 ('a'): b·a·b ✔ → "bab" (3), then expand again: out of range
          centre 2 ('b'): a·b·a ✔ → "aba" (3)
```

O(n²) time, O(1) space. The brute force (check every substring) is O(n³). The same loop **counts** all palindromic
substrings. Manacher's algorithm does it in O(n) (Phase 13).

**Valid palindrome with at most one deletion:** at the first mismatch, try skipping the left character *or* the right
one, and check the rest (Problem 39).

---

## 18. Naive pattern matching

Find pattern p (length m) in text t (length n): try every start position and compare (P0 problem 21).

Worst case **O(n·m)**: t = `aaaaaaaa…a`, p = `aaab`. Every start matches m−1 characters before failing. After a
mismatch, the naive method shifts by one and **re-reads** characters it has already seen.

---

## 19. KMP

📄 Example: `examples/15_kmp.c`

> 🏠 **Real-life example:** you are typing a long password `abababc` and make a mistake at the last character
> after typing `ababab`. A clever system notices that the end of what you typed (`abab`) is already the
> **start** of the password, so you continue from there instead of retyping everything. The prefix function
> stores exactly "how much of the start is already done" for every position.

```mermaid
flowchart TD
    A["j = 0 (pattern chars matched)"] --> B["for each text char t[i]"]
    B --> C{"j greater than 0 AND<br/>t[i] != p[j] ?"}
    C -- Yes --> D["j = pi[j−1]<br/>(fall back, keep the border)"] --> C
    C -- No --> E{"t[i] == p[j] ?"}
    E -- Yes --> F["j++"]
    E -- No --> G
    F --> G{"j == m ?"}
    G -- Yes --> H["match ends at i<br/>j = pi[j−1]"] --> B
    G -- No --> B
```

**Knuth–Morris–Pratt:** O(n + m). The text pointer never moves backwards.

### The prefix function

> **π[i]** = length of the longest **proper** prefix of p[0..i] that is also a **suffix** of p[0..i].

```
p  = a  b  a  b  a  c  a
i  = 0  1  2  3  4  5  6
π  = 0  0  1  2  3  0  1

π[4] = 3: "ababa" — prefix "aba" == suffix "aba"
π[5] = 0: "ababac" — no prefix ends with 'c'
```

### Why it helps

Suppose j characters matched and then t[i] ≠ p[j]. We know the last j characters of the text equal p[0..j−1].
The longest prefix of p that is also a suffix of that block has length π[j−1], so we can **continue as if π[j−1]
characters had matched**, without re-reading the text:

```
text:     a b a b a b a c a
pattern:  a b a b a c a
                    ✗ (b ≠ c) after matching "ababa" (j = 5)
π[4] = 3 → keep "aba" matched:
text:     a b a b a b a c a
pattern:      a b a b a c a     ← shifted by 2, continue comparing at the same text position
```

### Computing π (the pattern matched against itself)

```c
pi[0] = 0; k = 0;
for (i = 1; i < m; i++) {
    while (k > 0 && p[i] != p[k]) k = pi[k - 1];   // fall back to a shorter border
    if (p[i] == p[k]) k++;
    pi[i] = k;
}
```

**Why O(m):** k increases by at most 1 per iteration, and each fallback decreases it. So the total number of
fallbacks is ≤ m. The search loop is the same argument over n.

### Uses of the prefix function beyond search

| Question | Answer |
|----------|--------|
| all occurrences of p in t | run π on `p + '#' + t`; every position where π = m is a match |
| smallest period of s | n − π[n−1]; s is made of repeats iff n % (n − π[n−1]) == 0 (Problem 35) |
| shortest palindrome by adding characters at the front | π of `s + '#' + reverse(s)` |
| count of each prefix's occurrences | accumulate counts along π links |

---

## 20. Rabin–Karp

📄 Example: `examples/16_rabin_karp.c`

> 🏠 **Real-life example:** checking whether two long documents are identical by first comparing their page
> counts and word counts (a quick "fingerprint"). Only if the fingerprints match do you read both word by word.
> Different documents *can* share a fingerprint (a collision), so the final word-by-word check is never skipped.

```mermaid
flowchart TD
    A["hash the pattern<br/>hash the first window"] --> B{"hashes equal?"}
    B -- Yes --> C{"characters equal?<br/>(memcmp)"}
    C -- Yes --> D["record a match"]
    C -- No --> E["collision: ignore"]
    B -- No --> F
    D --> F["roll: remove the left char,<br/>add the next char, O(1)"]
    E --> F
    F --> G{"more windows?"}
    G -- Yes --> B
    G -- No --> H["done"]
```

Treat a string as a number in base B, modulo a big prime M:

```
h(s[0..m−1]) = s[0]·B^(m−1) + s[1]·B^(m−2) + … + s[m−1]     (mod M)
```

**Rolling:** to slide the window one step, in O(1):

```
h_new = (h_old − s[i]·B^(m−1)) · B + s[i+m]        (mod M)
```

Compare hashes, and **only when they are equal** compare the actual characters. Different strings can share a
hash value (a **collision**).

- Expected time O(n + m). The worst case is O(n·m) if every window collides, which is very unlikely with a good M.
- Choose B larger than the alphabet (131, 257), and a prime M around 10⁹ (from Phase 2's modular arithmetic).
  For extra safety use **two different moduli** (a double hash).
- Watch the subtraction: add M before taking % so the value never goes negative.

**Where Rabin–Karp beats KMP:** comparing **many** substrings, e.g. "is this length-L substring repeated?" (Problem 36),
"longest repeated substring" (with binary search on L), and multi-pattern search with equal lengths.

---

## 21. Z-algorithm

📄 Example: `examples/17_z_algorithm.c`

> **Z[i]** = length of the longest substring starting at i that matches a **prefix** of s.

```
s = a a b x a a b
Z = - 1 0 0 3 1 0
```

The algorithm maintains the rightmost window [l, r) that matches the prefix. For i inside it, Z[i] ≥ min(r − i, Z[i − l])
comes for free (that part mirrors the prefix). Then it extends by direct comparison. r only moves right, so the total is **O(n)**.

**Search:** compute Z on `p + sep + t`, where sep is a character that appears in neither string. Every i with Z[i] ≥ m is a match.

KMP's π and Z carry equivalent information. Pick whichever feels more natural: Z is often easier to reason about for
"prefix matches at position i" questions.

| | Naive | KMP | Rabin–Karp | Z |
|---|---|---|---|---|
| Time | O(nm) | O(n+m) | O(n+m) expected | O(n+m) |
| Extra space | O(1) | O(m) | O(1) | O(n+m) |
| Deterministic | ✅ | ✅ | ❌ (collisions) | ✅ |
| Best for | tiny inputs | single pattern, streaming text | many substrings / many patterns | prefix-match questions |

---

## 22. Choosing a technique

```mermaid
flowchart TD
    S["array / string problem"] --> Q1{"many range-sum<br/>queries or updates?"}
    Q1 -- "queries" --> PS["prefix sums"]
    Q1 -- "updates" --> DA["difference array"]
    Q1 -- No --> Q2{"contiguous<br/>subarray / substring?"}
    Q2 -- Yes --> Q3{"size fixed (k)?"}
    Q3 -- Yes --> FW["fixed sliding window<br/>(deque for max/min)"]
    Q3 -- No --> Q4{"max sum or product?"}
    Q4 -- Yes --> KD["Kadane"]
    Q4 -- No --> VW["variable sliding window<br/>(if the condition is monotone)"]
    Q2 -- No --> Q5{"sorted, or can you sort?<br/>pairs or triplets?"}
    Q5 -- Yes --> TP["two pointers"]
    Q5 -- No --> Q6{"pattern search in text?"}
    Q6 -- Yes --> KMP["KMP / Z / Rabin–Karp"]
    Q6 -- No --> Q7{"intervals?"}
    Q7 -- Yes --> SI["sort by start, then merge"]
    Q7 -- No --> BF["write the brute force,<br/>find the repeated work"]
```

| If the problem says... | Think... |
|------------------------|----------|
| "sum of a range", many queries | prefix sums |
| "add to a range", many updates | difference array |
| sorted array + "pair/triplet with sum" | two pointers |
| "remove/move elements in place" | read/write pointers |
| "subarray/substring of size k" | fixed sliding window |
| "longest/shortest subarray such that…" (monotone condition) | variable sliding window |
| "max/min of each window" | monotonic deque |
| "maximum subarray sum/product" | Kadane |
| "0s, 1s and 2s" / "partition around a value" | Dutch National Flag |
| "appears more than n/2 (n/3) times" | Boyer–Moore vote |
| "intervals", "meetings", "overlaps" | sort by start (+ difference array) |
| "find pattern in text" | KMP / Z (or Rabin–Karp) |
| "palindromic substring" | expand around centre |
| "anagram", "permutation of" | frequency array (+ window) |

---

## 23. Phase 3 checklist

- [ ] Explain why insert/delete in an array costs O(n), and shift in the correct direction
- [ ] Build 1D and 2D prefix sums, including the inclusion–exclusion formula
- [ ] Apply range updates with a difference array
- [ ] Prove why two pointers on a sorted array never miss a pair
- [ ] Use read/write pointers to filter in place, keeping the order
- [ ] Write both sliding-window templates, and explain why they are O(n) and when they fail (negative numbers)
- [ ] Implement the window maximum with a monotonic deque
- [ ] Write Kadane's algorithm with indices, plus the circular and product variants
- [ ] Implement the Dutch National Flag and Boyer–Moore majority vote
- [ ] Merge intervals with qsort
- [ ] Rotate, transpose and spiral-walk a matrix
- [ ] Count characters with `count[(unsigned char)c]`
- [ ] Find the longest palindromic substring by expanding around centres
- [ ] Compute the KMP prefix function by hand for a pattern like `aabaaab`, and code KMP from memory
- [ ] Implement Rabin–Karp with a correct rolling update and collision check
- [ ] Compute Z arrays and use them for search
- [ ] Solve at least 30 of the 39 problems in `problems/PROBLEMS.md`

**Next:** Phase 4 — Recursion & Backtracking.
