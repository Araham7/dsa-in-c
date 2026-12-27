# Phase 5 — Searching & Sorting

> **Goal of this phase:** master binary search in all its forms (including "binary search on the
> answer"), and understand every important sorting algorithm: how it works, its cost, whether it is
> stable or in place, and when to pick it. Sorting + binary search together solve a huge share of
> real problems.
>
> **Estimated time:** 2 weeks
>
> **Prerequisites:** Phase 1 (complexity, Master Theorem), Phase 3 (two pointers, Dutch flag),
> Phase 4 (recursion, divide and conquer).

---

## How to use this folder

```
phase-05-searching-sorting/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 19 example programs + sort_check.h (test helpers)
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions, verified against brute force / qsort
└── Makefile             <- make / make test / make clean
```

---

## Table of Contents

**Part A — Searching**
1. [Linear search](#1-linear-search)
2. [Binary search: the idea](#2-binary-search)
3. [Writing binary search without bugs](#3-writing-binary-search-without-bugs)
4. [Lower bound and upper bound](#4-lower-bound-and-upper-bound)
5. [Binary search on modified arrays](#5-binary-search-on-modified-arrays)
6. [Binary search on the answer](#6-binary-search-on-the-answer)
7. [Other searches](#7-other-searches)

**Part B — Sorting**

8. [Sorting vocabulary](#8-sorting-vocabulary)
9. [Bubble sort](#9-bubble-sort)
10. [Selection sort](#10-selection-sort)
11. [Insertion sort](#11-insertion-sort)
12. [Shell sort](#12-shell-sort)
13. [Merge sort](#13-merge-sort)
14. [Quick sort](#14-quick-sort)
15. [Quickselect](#15-quickselect)
16. [Heap sort](#16-heap-sort)
17. [Why comparison sorts can't beat n log n](#17-the-n-log-n-lower-bound)
18. [Counting, radix and bucket sort](#18-non-comparison-sorts)
19. [Stability in practice](#19-stability)
20. [Choosing a sort](#20-choosing-a-sort)
21. [qsort and bsearch in C](#21-qsort-and-bsearch)
22. [Phase 5 checklist](#22-phase-5-checklist)

---

# Part A — Searching

## 1. Linear search

📄 Example: `examples/01_linear_search.c`

Check every element one by one: **O(n)**. It works on **any** data (unsorted arrays, linked lists),
which is why it's the default when nothing better applies.

> 🏠 **Real-life example:** looking for your friend's face in a crowd at a railway station. With no order
> in the crowd, you must look at people one at a time.

**Sentinel trick:** put the key in an extra slot at the end. The loop is then guaranteed to stop, so it
doesn't need the `i < n` check: one comparison per step instead of two.

---

## 2. Binary search

📄 Example: `examples/02_binary_search_iterative.c`

For a **sorted** array: look at the middle element and throw away the half that can't contain the key.

> 🏠 **Real-life example:** finding a word in a printed dictionary. You open it near the middle, see "M",
> and know "Python" must be in the right half. You never read the left half at all. A 1,000-page dictionary
> needs at most 10 such openings.

```mermaid
flowchart TD
    A["lo = 0, hi = n − 1"] --> B{"lo ≤ hi ?"}
    B -- No --> N["not found"]
    B -- Yes --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"compare a[mid] with key"}
    D -- "equal" --> F["found at mid"]
    D -- "a[mid] smaller" --> G["lo = mid + 1<br/>(key is on the right)"] --> B
    D -- "a[mid] bigger" --> H["hi = mid − 1<br/>(key is on the left)"] --> B
```

```
a = [2 5 8 12 16 23 38 56 72 91], key = 23
lo=0 hi=9 mid=4 (16) < 23 → lo = 5
lo=5 hi=9 mid=7 (56) > 23 → hi = 6
lo=5 hi=6 mid=5 (23) found
```

The range halves every step, so binary search does at most ⌊log₂ n⌋ + 1 comparisons: **21 for a million elements**.

---

## 3. Writing binary search without bugs

Binary search is famous for off-by-one bugs. Make every decision deliberately:

**1. State the invariant.** It's the promise every iteration keeps. For the classic search it is:
*"if the key exists, it is in a[lo..hi]"*. Each update must keep this promise.

**2. Choose a range style and stick to it:**

| Style | Range | Loop | Shrinking |
|-------|-------|------|-----------|
| closed | [lo, hi] | `while (lo <= hi)` | `lo = mid + 1`, `hi = mid − 1` |
| half-open | [lo, hi) | `while (lo < hi)` | `lo = mid + 1`, `hi = mid` |

**3. Compute mid safely:** `mid = lo + (hi − lo) / 2`. `(lo + hi) / 2` overflows when both are near `INT_MAX`.

**4. Make sure the range always shrinks.** With `lo = mid` (no +1), you need `mid = lo + (hi − lo + 1) / 2`
(round up), otherwise `lo` gets stuck when hi = lo + 1.

**5. Test the edge cases:** an empty array, one element, the key smaller than everything, larger than
everything, the first element, the last element, and duplicates.

---

## 4. Lower bound and upper bound

📄 Example: `examples/03_lower_upper_bound.c`

The most useful binary searches don't stop at "found". They find a **boundary**:

| Function | Returns | For [1 2 2 2 5 7], key 2 |
|----------|---------|--------------------------|
| `lower_bound(key)` | first index with a[i] **≥** key | 1 |
| `upper_bound(key)` | first index with a[i] **>** key | 4 |
| first occurrence | lower_bound (if a[lb] == key) | 1 |
| last occurrence | upper_bound − 1 (if it matches) | 3 |
| count of key | upper_bound − lower_bound | 3 |
| insert position (keeping order) | lower_bound | 1 |

Think of the array as a row of **yes/no answers** to "is a[i] ≥ key?":

```
index:   0   1   2   3   4   5
a:       1   2   2   2   5   7
≥ 2 ?    no  YES YES YES YES YES     ← lower_bound finds the first YES
```

```c
int lower_bound(const int *a, int n, int key) {
    int lo = 0, hi = n;              // the answer can be n ("not present, would go at the end")
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;   // mid is a "no": the answer is after it
        else              hi = mid;       // mid is a "yes": it could be the answer
    }
    return lo;
}
```

`upper_bound` is the same with `<=` instead of `<`.

> **The universal pattern:** whenever you can turn a question into a sequence that goes
> **no no no … yes yes yes**, binary search finds the first "yes" in O(log n). Sections 5 and 6 are this one idea.

---

## 5. Binary search on modified arrays

📄 Example: `examples/04_rotated_array.c`

**Rotated sorted array** `[4 5 6 7 0 1 2]`: cut it at mid, and **at least one half is sorted**.

```mermaid
flowchart TD
    A["mid = middle of lo..hi"] --> B{"a[mid] == key ?"}
    B -- Yes --> F["found"]
    B -- No --> C{"a[lo] ≤ a[mid] ?"}
    C -- "Yes: left half sorted" --> D{"a[lo] ≤ key and key less than a[mid] ?"}
    D -- Yes --> L["search left: hi = mid − 1"]
    D -- No --> R["search right: lo = mid + 1"]
    C -- "No: right half sorted" --> E{"a[mid] less than key and key ≤ a[hi] ?"}
    E -- Yes --> R
    E -- No --> L
```

Other variants built on the same "which side can I throw away?" reasoning:

| Problem | Decision at mid |
|---------|-----------------|
| minimum of a rotated array | a[mid] > a[hi] → the minimum is to the right; else at mid or left |
| peak element | a[mid] < a[mid+1] → a peak exists to the right |
| single element among pairs | is mid paired correctly? (indices 2k and 2k+1 should hold equal values) |
| search in a 2D sorted matrix | treat it as one flat array: index → (i / cols, i % cols) |
| mountain array | first find the peak, then binary search each side |

---

## 6. Binary search on the answer

📄 Example: `examples/05_binary_search_on_answer.c`

Sometimes we don't search **in** an array. We search over the **possible answers**, using a yes/no
**feasibility test** that is **monotone**: once it says yes, it says yes for every bigger value.

> 🏠 **Real-life example:** a courier company must deliver parcels (in order) within 5 days and wants the
> **smallest truck** that can do it. Testing a truck size is easy: load parcels until the next one won't fit,
> then start a new day, and count the days. A bigger truck never needs *more* days. So instead of trying every
> size 1, 2, 3, …, binary search the truck size.

```
capacity :  10  11  12  13  14  15  16  17 ...
can ship?:  no  no  no  no  no  YES YES YES ...   ← binary search the first YES
```

```mermaid
flowchart TD
    A["lo = smallest possible answer<br/>hi = largest possible answer"] --> B{"lo less than hi ?"}
    B -- No --> Z["answer = lo"]
    B -- Yes --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"feasible(mid) ?"}
    D -- "Yes" --> E["hi = mid<br/>(mid works; maybe smaller works too)"] --> B
    D -- "No" --> F["lo = mid + 1<br/>(need more)"] --> B
```

**Recognising these problems:** "minimise the maximum…", "maximise the minimum…", "smallest X such that…",
and the feasibility check is a simple greedy O(n) scan.

| Problem | Answer searched | Feasibility test |
|---------|-----------------|------------------|
| ship within D days | capacity | greedy day count ≤ D |
| Koko eating bananas | eating speed | Σ ⌈pile/speed⌉ ≤ H |
| aggressive cows | minimum gap | can we place k cows with gaps ≥ g? |
| book allocation / split array | maximum pages per student | greedy split count ≤ k |
| bouquets | number of days | count adjacent bloomed flowers |
| k-th smallest in a sorted matrix | a value | count of elements ≤ value ≥ k |

Cost: O(n · log(range)).

---

## 7. Other searches

📄 Example: `examples/06_other_searches.c`

| Search | Idea | Time | Use when |
|--------|------|------|----------|
| **Exponential** | probe 1, 2, 4, 8, … until passing the key, then binary search | O(log i) | size unknown or infinite; key near the front |
| **Interpolation** | guess the position from the value: lo + (key−a[lo])·(hi−lo)/(a[hi]−a[lo]) | O(log log n) avg, O(n) worst | uniformly distributed values |
| **Jump** | jump √n steps, then scan back | O(√n) | stepping back is expensive (tapes, linked blocks) |
| **Ternary** | split into three, discard one third | O(log n) | the max/min of a **unimodal** function |

> 🏠 **Real-life example for interpolation search:** to find "Zebra" in a dictionary you open it near the
> **end**, not the middle. You use the value to estimate the position.

Measured in the example on 1,000,000 evenly spaced values: interpolation search found the key in **1 probe**,
exponential search in 27, and jump search in 580.

---

# Part B — Sorting

## 8. Sorting vocabulary

| Term | Meaning |
|------|---------|
| **In place** | uses O(1) (or O(log n)) extra memory |
| **Stable** | equal keys keep their original relative order |
| **Adaptive** | runs faster on input that is already nearly sorted |
| **Comparison sort** | only learns about the data by comparing two elements |
| **Online** | can sort items as they arrive (insertion sort) |
| **Inversion** | a pair i < j with a[i] > a[j]; the number of inversions measures how unsorted the data is |

---

## 9. Bubble sort

📄 Example: `examples/07_elementary_sorts.c`

Walk through the array swapping **adjacent** out-of-order pairs. After pass k, the k largest elements have
"bubbled" to the end. Stop early if a pass makes no swaps.

> 🏠 **Real-life example:** students lined up for a photo, where neighbours swap places if the taller one is
> on the left. After the first round the tallest student has drifted to the right end.

```
pass 1: [5 1 4 2 8] → [1 5 4 2 8] → [1 4 5 2 8] → [1 4 2 5 8] → [1 4 2 5 8]   (8 settled)
pass 2: [1 4 2 5 | 8] → [1 2 4 5 | 8]                                          (5 settled)
pass 3: no swaps → stop
```

O(n²) worst/average, **O(n) best** (sorted input, with the early exit). Stable, in place. Mostly of teaching value.

---

## 10. Selection sort

Find the **minimum** of the unsorted part and swap it to the front.

> 🏠 **Real-life example:** a cricket coach picks the team batting order by repeatedly choosing the best
> remaining batsman for the next slot.

Always n(n−1)/2 comparisons, even on sorted input, but **at most n − 1 swaps**. Useful when writing to memory is
very expensive (flash memory, EEPROM). Not stable: a long-distance swap can jump an element over its equal twin (example 17).

---

## 11. Insertion sort

Take the next element and **slide it left** into its place in the already-sorted part.

> 🏠 **Real-life example:** sorting playing cards in your hand. You pick up one card at a time and insert it
> into the right place among the cards you already hold.

```mermaid
flowchart TD
    A["i = 1"] --> B{"i less than n ?"}
    B -- No --> Z["sorted"]
    B -- Yes --> C["key = a[i], j = i − 1"]
    C --> D{"j ≥ 0 and a[j] > key ?"}
    D -- Yes --> E["a[j+1] = a[j]<br/>(shift right), j−−"] --> D
    D -- No --> F["a[j+1] = key<br/>i++"] --> B
```

| Input | Comparisons (n = 1000, measured) |
|-------|------------------------------|
| already sorted | 999 → **O(n)** |
| random | ~249,550 ≈ n²/4 |
| reversed | 499,500 = n(n−1)/2 |

Its running time is O(n + number of inversions), so it's **excellent for small or nearly-sorted arrays**. That's
why real libraries switch to insertion sort for sub-arrays of about 16 elements or fewer. Stable, in place, adaptive, online.

---

## 12. Shell sort

📄 Example: `examples/08_shell_sort.c`

Insertion sort is slow because elements move **one step at a time**. Shell sort first runs insertion sort on elements
that are **gap** apart (e.g. 40, then 13, then 4, then 1), so far-away elements jump quickly. The final gap-1 pass is a
normal insertion sort on almost-sorted data, which is fast.

About O(n^1.5) with Knuth's gaps (1, 4, 13, 40, …). In place, not stable. Simple code, decent speed: popular in embedded systems.

---

## 13. Merge sort

📄 Examples: `examples/09_merge_sort.c`, `examples/10_count_inversions.c`

**Divide and conquer:** split into halves, sort each half recursively, then **merge** the two sorted halves.

> 🏠 **Real-life example:** two teachers each hold a pile of answer sheets already sorted by roll number. To
> combine them, they repeatedly compare the top sheets of the two piles and put the smaller one on the result
> pile. Nobody ever needs to look deeper than the top sheet of each pile.

```mermaid
flowchart TD
    A["38 27 43 3 9 82 10"] --> B["38 27 43 3"]
    A --> C["9 82 10"]
    B --> D["38 27"]
    B --> E["43 3"]
    C --> F["9 82"]
    C --> G["10"]
    D --> D2["27 38"]
    E --> E2["3 43"]
    F --> F2["9 82"]
    D2 --> H["3 27 38 43"]
    E2 --> H
    F2 --> I["9 10 82"]
    G --> I
    H --> J["3 9 10 27 38 43 82"]
    I --> J
```

- T(n) = 2T(n/2) + O(n) = **O(n log n) in every case**: best, average and worst.
- Needs an **O(n) buffer** (allocate it once, not in every call).
- **Stable** if the merge takes from the left half on ties (`<=`).
- Bottom-up version: merge runs of width 1, 2, 4, 8, … with plain loops and no recursion.
- The best choice for **linked lists** (no random access needed; Phase 6) and for **external sorting** (data bigger than RAM).
- **Counting inversions:** while merging, when an element from the right half is taken before the remaining
  elements of the left half, it forms an inversion with each of them (`mid − i + 1` at once).

---

## 14. Quick sort

📄 Example: `examples/11_quick_sort.c`

Pick a **pivot**, **partition** the array so smaller elements go left and larger ones go right, then sort both
sides recursively. No merge step is needed: after partitioning, the pivot is already in its final place.

> 🏠 **Real-life example:** a teacher sorting a class by height picks one student (the pivot) and says
> "everyone shorter, stand on my left; everyone taller, on my right". Then each group repeats this with its own
> pivot, until every group has one student.

```mermaid
flowchart TD
    A["quick_sort(lo, hi)"] --> B{"lo less than hi ?"}
    B -- No --> Z["done (0 or 1 element)"]
    B -- Yes --> C["choose a pivot<br/>(random / median-of-3)"]
    C --> D["partition:<br/>smaller | pivot | larger"]
    D --> E["quick_sort(left part)"]
    D --> F["quick_sort(right part)"]
```

| Case | When | Time |
|------|------|------|
| best / average | pivot splits roughly in half | O(n log n) |
| **worst** | pivot is always the min or max (e.g. first-element pivot on **sorted** input) | **O(n²)** |

Measured in the example: Lomuto (last-element pivot) on 3,000 **already sorted** values made **4,498,500** comparisons
(exactly n²/2). The random-pivot version made about **40,000**.

**Partition schemes:**

| Scheme | Idea | Notes |
|--------|------|-------|
| Lomuto | pivot = last; one pointer collects the smaller elements | simple; slow with many equal keys |
| Hoare | two pointers from both ends, swapping misplaced pairs | ~3× fewer swaps; recurse on [lo, p] and [p+1, hi] |
| 3-way (Dutch flag) | < pivot \| = pivot \| > pivot | equal keys are finished in one pass |

**Making quick sort robust:**
- **Random pivot** (or median-of-three) makes the worst case astronomically unlikely.
- **3-way partition** handles duplicates.
- **Recurse on the smaller part and loop on the larger part**, which keeps the stack depth O(log n).
- **Switch to insertion sort** for tiny sub-arrays.

Quick sort is in place and usually the **fastest in practice** (cache-friendly), but **not stable**.
**Introsort** (used by many C/C++ libraries) is quick sort that switches to heap sort if the recursion gets too deep,
so it guarantees O(n log n).

---

## 15. Quickselect

📄 Example: `examples/12_quickselect.c`

To find the **k-th smallest** element, partition like quick sort but recurse into **only the side containing index k**.

Average work: n + n/2 + n/4 + … = **O(n)** (a geometric series, from Phase 1). The worst case is O(n²) with bad pivots,
so use random pivots. Uses: the median, top-k elements, percentiles. Sorting would cost O(n log n).

---

## 16. Heap sort

📄 Example: `examples/13_heap_sort.c`

View the array as a binary tree (children of i are 2i+1 and 2i+2). Make it a **max-heap**, where every parent ≥ its children,
so the maximum sits at index 0. Then repeatedly:
1. swap a[0] (the maximum) with the last element of the heap
2. shrink the heap by one
3. **sift down** the new root to restore the heap

```mermaid
flowchart LR
    A["build max-heap<br/>O(n)"] --> B["swap root (max)<br/>with the last element"]
    B --> C["heap size − 1"]
    C --> D["sift down the root<br/>O(log n)"]
    D --> E{"heap size > 1 ?"}
    E -- Yes --> B
    E -- No --> F["sorted"]
```

**O(n log n) in every case, O(1) extra memory**, not stable. Typically slower than quick sort in practice (poor cache use), but it has
no bad worst case. Heaps get a full treatment in Phase 9.

---

## 17. The n log n lower bound

Every comparison sort can be drawn as a **decision tree**: each node is one comparison "a[i] < a[j]?", and each leaf
is one possible ordering of the input.

```mermaid
flowchart TD
    A{"a < b ?"} -- yes --> B{"b < c ?"}
    A -- no --> C{"a < c ?"}
    B -- yes --> L1["a b c"]
    B -- no --> D{"a < c ?"}
    D -- yes --> L2["a c b"]
    D -- no --> L3["c a b"]
    C -- yes --> L4["b a c"]
    C -- no --> E{"b < c ?"}
    E -- yes --> L5["b c a"]
    E -- no --> L6["c b a"]
```

There are n! possible orderings, so the tree needs at least n! leaves. A binary tree of height h has at most 2ʰ leaves, so
2ʰ ≥ n!, which gives h ≥ log₂(n!) ≈ n log₂ n. **No comparison sort can beat Ω(n log n) in the worst case.**
Merge sort and heap sort are therefore optimal. The only way to go faster is to **not compare**, using the structure of the keys instead.

---

## 18. Non-comparison sorts

📄 Examples: `examples/14_counting_sort.c`, `examples/15_radix_sort.c`, `examples/16_bucket_sort.c`

### Counting sort: O(n + k)

For integer keys in a small range of k values:
1. `count[v]` = how many times value v appears
2. prefix sums: `count[v]` = how many values are ≤ v
3. walk the input **from the right** and put each value at `--count[v]`. Walking right-to-left keeps it **stable**.

> 🏠 **Real-life example:** a teacher sorting 500 exam papers by marks (0–100) doesn't compare papers.
> She makes 101 labelled piles and drops each paper on its pile, then stacks the piles in order.

### Radix sort: O(d · (n + b))

Sort by the **least significant digit first** with a stable counting sort, then the next digit, and so on.
Stability preserves the work done on earlier digits.

```
[170 45 75 90 802 24 2 66]
by 1s  : 170 90 802 2 24 45 75 66
by 10s : 802 2 24 45 66 170 75 90
by 100s: 2 24 45 66 75 90 170 802
```

The example uses base 256 (one byte per pass), so 32-bit integers need 4 passes. It handles negative numbers by flipping the sign bit.

> 🏠 **Real-life example:** a post office sorts letters by PIN code: first into bins by the last digit,
> then (keeping that order) by the second-last digit, and so on.

### Bucket sort: O(n) expected

For values spread evenly over a range: drop each value into one of n buckets by value, sort each tiny bucket with
insertion sort, and concatenate. It degrades to O(n²) if the values cluster into one bucket.

| Sort | Time | Space | Stable | Requirement |
|------|------|-------|--------|-------------|
| Counting | O(n + k) | O(n + k) | ✅ | small integer range k |
| Radix (LSD) | O(d(n + b)) | O(n + b) | ✅ | fixed-length keys (ints, strings of equal length) |
| Bucket | O(n) expected | O(n) | ✅ (if buckets are sorted stably) | uniformly distributed values |

---

## 19. Stability

📄 Example: `examples/17_stability_demo.c`

**Why stability matters:** sorting by several keys. Students are already in alphabetical order. Sort them by marks
with a **stable** sort, and students with equal marks stay alphabetical. The result is "sorted by marks, then by name"
for free.

```
input (by name):      Amit(80) Bina(70) Chen(80) Dev(70) Esha(90)
insertion (stable):   Bina(70) Dev(70) Amit(80) Chen(80) Esha(90)    ← Amit before Chen ✔
selection (unstable): Bina(70) Dev(70) Chen(80) Amit(80) Esha(90)    ← order broken ✘
```

**Rule for multi-key sorting with a stable sort:** sort by the **least important key first**, then by more important
keys. Spreadsheets work this way.

Any sort can be made stable by adding the original index as a final tie-breaker in the comparator.

---

## 20. Choosing a sort

| Algorithm | Best | Average | Worst | Extra space | Stable | In place |
|-----------|------|---------|-------|-------------|--------|----------|
| Bubble | n | n² | n² | 1 | ✅ | ✅ |
| Selection | n² | n² | n² | 1 | ❌ | ✅ |
| Insertion | n | n² | n² | 1 | ✅ | ✅ |
| Shell | n log n | ~n^1.3 | n^1.5 | 1 | ❌ | ✅ |
| Merge | n log n | n log n | n log n | n | ✅ | ❌ |
| Quick | n log n | n log n | n² | log n | ❌ | ✅ |
| Heap | n log n | n log n | n log n | 1 | ❌ | ✅ |
| Counting | n + k | n + k | n + k | n + k | ✅ | ❌ |
| Radix | d(n+b) | d(n+b) | d(n+b) | n + b | ✅ | ❌ |

```mermaid
flowchart TD
    A["need to sort"] --> B{"small n (under ~20)<br/>or nearly sorted?"}
    B -- Yes --> INS["insertion sort"]
    B -- No --> C{"integer keys in<br/>a small range?"}
    C -- Yes --> CNT["counting sort<br/>(or radix for wider keys)"]
    C -- No --> D{"need stability?"}
    D -- Yes --> MRG["merge sort"]
    D -- No --> E{"memory very tight<br/>or worst case must be n log n?"}
    E -- Yes --> HEAP["heap sort"]
    E -- No --> QS["quick sort<br/>(random pivot, 3-way)<br/>or the library qsort"]
    A --> F{"linked list?"}
    F -- Yes --> MRG
```

Measured times in the example (random ints, `-O2`):

```
algorithm               n=1e3      n=1e4      n=1e5
insertion O(n^2)      0.0001s    0.0164s   (skipped)
merge O(n log n)      0.0001s    0.0008s    0.0102s
qsort (library)       0.0001s    0.0010s    0.0131s
counting O(n+k)       0.0021s    0.0011s    0.0025s
```

---

## 21. qsort and bsearch

📄 Example: `examples/19_stdlib_qsort_bsearch.c`

```c
qsort(base, n, sizeof base[0], cmp);                  // any array
T *hit = bsearch(&key, base, n, sizeof base[0], cmp); // pointer to a match, or NULL
```

| Pitfall | Fix |
|---------|-----|
| comparator `return x - y;` overflows for large values (it really reports INT_MAX < INT_MIN) | `return (x > y) - (x < y);` |
| assuming `qsort` is stable | it isn't guaranteed; add a tie-breaker if you need stability |
| `bsearch` with duplicates | returns *some* match, not necessarily the first; use lower_bound for the first |
| calling `bsearch` on unsorted data, or with a different comparator than the sort used | sort first, with the **same** comparator |
| comparator for strings in a `char *arr[]` | it receives `char **`; dereference once (Phase 0, problem 26) |

---

## 22. Phase 5 checklist

- [ ] Write linear search, with the sentinel variant
- [ ] Write binary search with an explicit invariant, and avoid the `(lo+hi)/2` overflow
- [ ] Write lower_bound / upper_bound from memory, and derive first, last and count from them
- [ ] Search a rotated array, and find its minimum
- [ ] Recognise "binary search on the answer" problems and write the feasibility test
- [ ] Explain exponential, interpolation, jump and ternary search
- [ ] Implement bubble (with early exit), selection and insertion sort, and say when insertion sort shines
- [ ] Implement merge sort (top-down and bottom-up) and count inversions with it
- [ ] Implement quick sort with Lomuto, Hoare and 3-way partitions; explain its worst case and the fixes
- [ ] Implement quickselect and explain why it's O(n) on average
- [ ] Implement heap sort with sift-down
- [ ] Explain the Ω(n log n) lower bound with a decision tree
- [ ] Implement counting sort (stable) and radix sort
- [ ] Explain stability, and sort by multiple keys using it
- [ ] Choose the right sort for a situation
- [ ] Write correct qsort comparators, and use bsearch
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 6 — Linked Lists.
