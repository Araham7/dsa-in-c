# Phase 5 — Searching aur Sorting

> **Is phase ka lakshya:** binary search ke saare roopon mein maahir hona ("answer par
> binary search" samet), aur har zaroori sorting algorithm samajhna: woh kaise kaam karta hai, uski keemat, woh
> stable ya in place hai ya nahi, aur use kab chunein. Sorting + binary search milkar asli problems ka
> bahut bada hissa hal karte hain.
>
> **Andaazit samay:** 2 hafte
>
> **Pehle se zaroori:** Phase 1 (complexity, Master Theorem), Phase 3 (two pointers, Dutch flag),
> Phase 4 (recursion, divide and conquer).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-05-searching-sorting/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 19 example programs + sort_check.h (test helpers)
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions, brute force / qsort se verify kiye
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Searching**
1. [Linear search](#1-linear-search)
2. [Binary search: idea](#2-binary-search)
3. [Bina bugs ke binary search likhna](#3-writing-binary-search-without-bugs)
4. [Lower bound aur upper bound](#4-lower-bound-and-upper-bound)
5. [Badle hue arrays par binary search](#5-binary-search-on-modified-arrays)
6. [Answer par binary search](#6-binary-search-on-the-answer)
7. [Doosre searches](#7-other-searches)

**Part B — Sorting**

8. [Sorting ki shabdavali](#8-sorting-vocabulary)
9. [Bubble sort](#9-bubble-sort)
10. [Selection sort](#10-selection-sort)
11. [Insertion sort](#11-insertion-sort)
12. [Shell sort](#12-shell-sort)
13. [Merge sort](#13-merge-sort)
14. [Quick sort](#14-quick-sort)
15. [Quickselect](#15-quickselect)
16. [Heap sort](#16-heap-sort)
17. [Comparison sorts n log n ko kyun nahi hara sakte](#17-the-n-log-n-lower-bound)
18. [Counting, radix aur bucket sort](#18-non-comparison-sorts)
19. [Vyavhaar mein stability](#19-stability)
20. [Sort chunna](#20-choosing-a-sort)
21. [C mein qsort aur bsearch](#21-qsort-and-bsearch)
22. [Phase 5 checklist](#22-phase-5-checklist)

---

# Part A — Searching

## 1. Linear search

📄 Udaharan: `examples/01_linear_search.c`

Har element ek-ek karke check karo: **O(n)**. Ye **kisi bhi** data par kaam karta hai (unsorted arrays, linked lists),
isiliye jab kuch behtar na ho to yahi default hai.

> 🏠 **Asli zindagi ka udaharan:** railway station ki bheed mein apne dost ka chehra dhoondhna. Bheed mein koi kram
> nahi, isliye aapko logon ko ek-ek karke dekhna padta hai.

**Sentinel trick:** key ko aakhir mein ek extra jagah mein rakho. Tab loop ka rukna pakka hai, isliye use
`i < n` check ki zaroorat nahi: har step par do ki jagah ek comparison.

---

## 2. Binary search

📄 Udaharan: `examples/02_binary_search_iterative.c`

**Sorted** array ke liye: beech ka element dekho aur woh aadha phenk do jismein key nahi ho sakti.

> 🏠 **Asli zindagi ka udaharan:** chhapi dictionary mein ek word dhoondhna. Aap use beech ke paas kholte ho, "M" dekhte ho,
> aur jaante ho "Python" right aadhe mein hoga. Aap left aadha kabhi padhte hi nahi. 1,000-page ki dictionary
> ko zyada se zyada 10 aise baar kholna padta hai.

```mermaid
flowchart TD
    A["lo = 0, hi = n − 1"] --> B{"lo ≤ hi ?"}
    B -- Nahi --> N["nahi mila"]
    B -- Haan --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"a[mid] ko key se compare karo"}
    D -- "barabar" --> F["mid par mila"]
    D -- "a[mid] chhota" --> G["lo = mid + 1<br/>(key right mein hai)"] --> B
    D -- "a[mid] bada" --> H["hi = mid − 1<br/>(key left mein hai)"] --> B
```

```
a = [2 5 8 12 16 23 38 56 72 91], key = 23
lo=0 hi=9 mid=4 (16) < 23 → lo = 5
lo=5 hi=9 mid=7 (56) > 23 → hi = 6
lo=5 hi=6 mid=5 (23) mil gaya
```

Range har step aadhi hoti hai, isliye binary search zyada se zyada ⌊log₂ n⌋ + 1 comparisons karta hai: **das laakh elements ke liye 21**.

---

<a id="3-writing-binary-search-without-bugs"></a>
## 3. Bina bugs ke binary search likhna

Binary search off-by-one bugs ke liye mashhoor hai. Har faisla soch-samajhkar lo:

**1. Invariant batao.** Ye woh vaada hai jo har iteration nibhaati hai. Classic search ke liye ye hai:
*"agar key maujood hai, to woh a[lo..hi] mein hai"*. Har update ko ye vaada nibhana chahiye.

**2. Ek range style chuno aur usi par tike raho:**

| Style | Range | Loop | Ghataana |
|-------|-------|------|-----------|
| closed | [lo, hi] | `while (lo <= hi)` | `lo = mid + 1`, `hi = mid − 1` |
| half-open | [lo, hi) | `while (lo < hi)` | `lo = mid + 1`, `hi = mid` |

**3. mid safe tareeke se nikaalo:** `mid = lo + (hi − lo) / 2`. `(lo + hi) / 2` overflow hota hai jab dono `INT_MAX` ke paas hon.

**4. Pakka karo ki range hamesha ghate.** `lo = mid` (bina +1) ke saath, aapko `mid = lo + (hi − lo + 1) / 2` chahiye
(upar round karo), warna hi = lo + 1 hone par `lo` atak jaata hai.

**5. Edge cases test karo:** khaali array, ek element, key sabse chhota, sabse
bada, pehla element, aakhri element, aur duplicates.

---

<a id="4-lower-bound-and-upper-bound"></a>
## 4. Lower bound aur upper bound

📄 Udaharan: `examples/03_lower_upper_bound.c`

Sabse kaam ke binary searches "mil gaya" par nahi rukte. Woh ek **seema** dhoondhte hain:

| Function | Return karta hai | [1 2 2 2 5 7], key 2 ke liye |
|----------|---------|--------------------------|
| `lower_bound(key)` | a[i] **≥** key wala pehla index | 1 |
| `upper_bound(key)` | a[i] **>** key wala pehla index | 4 |
| pehli ghatna | lower_bound (agar a[lb] == key) | 1 |
| aakhri ghatna | upper_bound − 1 (agar match kare) | 3 |
| key ki ginti | upper_bound − lower_bound | 3 |
| insert position (kram rakhte hue) | lower_bound | 1 |

Array ko "kya a[i] ≥ key?" ke **haan/nahi jawabon** ki ek row samjho:

```
index:   0   1   2   3   4   5
a:       1   2   2   2   5   7
≥ 2 ?    no  YES YES YES YES YES     ← lower_bound finds the first YES
```

```c
int lower_bound(const int *a, int n, int key) {
    int lo = 0, hi = n;              // jawab n ho sakta hai ("maujood nahi, aakhir mein jaayega")
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;   // mid ek "nahi" hai: jawab uske baad hai
        else              hi = mid;       // mid ek "haan" hai: woh jawab ho sakta hai
    }
    return lo;
}
```

`upper_bound` wahi hai bas `<` ki jagah `<=`.

> **Saarvbhaumik pattern:** jab bhi aap kisi sawaal ko aise kram mein badal sako jo
> **nahi nahi nahi … haan haan haan** chale, binary search pehla "haan" O(log n) mein dhoondh leta hai. Sections 5 aur 6 yahi ek idea hain.

---

<a id="5-binary-search-on-modified-arrays"></a>
## 5. Badle hue arrays par binary search

📄 Udaharan: `examples/04_rotated_array.c`

**Rotated sorted array** `[4 5 6 7 0 1 2]`: ise mid par kaato, aur **kam se kam ek aadha sorted hai**.

```mermaid
flowchart TD
    A["mid = lo..hi ka beech"] --> B{"a[mid] == key ?"}
    B -- Haan --> F["mil gaya"]
    B -- Nahi --> C{"a[lo] ≤ a[mid] ?"}
    C -- "Haan: left aadha sorted" --> D{"a[lo] ≤ key aur key, a[mid] se kam ?"}
    D -- Haan --> L["left search: hi = mid − 1"]
    D -- Nahi --> R["right search: lo = mid + 1"]
    C -- "Nahi: right aadha sorted" --> E{"a[mid], key se kam aur key ≤ a[hi] ?"}
    E -- Haan --> R
    E -- Nahi --> L
```

Usi "kaunsa side phenk sakta hoon?" tark par bane doosre variants:

| Problem | mid par faisla |
|---------|-----------------|
| rotated array ka minimum | a[mid] > a[hi] → minimum right mein hai; warna mid par ya left |
| peak element | a[mid] < a[mid+1] → right mein ek peak hai |
| jodiyon mein akela element | kya mid sahi jodi mein hai? (indices 2k aur 2k+1 mein barabar values honi chahiye) |
| 2D sorted matrix mein search | use ek flat array maano: index → (i / cols, i % cols) |
| mountain array | pehle peak dhoondho, phir har side binary search |

---

<a id="6-binary-search-on-the-answer"></a>
## 6. Answer par binary search

📄 Udaharan: `examples/05_binary_search_on_answer.c`

Kabhi-kabhi hum array ke **andar** search nahi karte. Hum **sambhav jawabon** par search karte hain, ek haan/nahi
**feasibility test** use karke jo **monotone** ho: ek baar haan kahe, to har badi value ke liye haan kehta hai.

> 🏠 **Asli zindagi ka udaharan:** ek courier company ko parcels (kram mein) 5 din mein deliver karne hain aur use
> **sabse chhota truck** chahiye jo ye kar sake. Truck size test karna aasaan hai: parcels load karo jab tak agla fit na ho,
> phir naya din shuru karo, aur din gino. Bade truck ko kabhi *zyada* din nahi lagte. Isliye har
> size 1, 2, 3, … try karne ki jagah, truck size par binary search karo.

```
capacity :  10  11  12  13  14  15  16  17 ...
can ship?:  no  no  no  no  no  YES YES YES ...   ← binary search the first YES
```

```mermaid
flowchart TD
    A["lo = sabse chhota sambhav jawab<br/>hi = sabse bada sambhav jawab"] --> B{"lo, hi se kam ?"}
    B -- Nahi --> Z["jawab = lo"]
    B -- Haan --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"feasible(mid) ?"}
    D -- "Haan" --> E["hi = mid<br/>(mid chalta hai; shayad chhota bhi chale)"] --> B
    D -- "Nahi" --> F["lo = mid + 1<br/>(zyada chahiye)"] --> B
```

**In problems ko pehchaanna:** "maximum ko minimise karo…", "minimum ko maximise karo…", "sabse chhota X jismein…",
aur feasibility check ek saral greedy O(n) scan hota hai.

| Problem | Search kiya jawab | Feasibility test |
|---------|-----------------|------------------|
| D din mein ship | capacity | greedy din ginti ≤ D |
| Koko kele khaati hai | khaane ki speed | Σ ⌈pile/speed⌉ ≤ H |
| aggressive cows | minimum gap | kya hum gaps ≥ g ke saath k gaayein rakh sakte hain? |
| book allocation / split array | har student ke maximum pages | greedy split ginti ≤ k |
| bouquets | dinon ki sankhya | paas-paas khile phool gino |
| sorted matrix mein k-th sabse chhota | ek value | value se ≤ elements ki ginti ≥ k |

Keemat: O(n · log(range)).

---

<a id="7-other-searches"></a>
## 7. Doosre searches

📄 Udaharan: `examples/06_other_searches.c`

| Search | Idea | Time | Kab use karein |
|--------|------|------|----------|
| **Exponential** | 1, 2, 4, 8, … probe karo jab tak key paar na ho, phir binary search | O(log i) | size anjaan ya anant; key aage ke paas |
| **Interpolation** | value se position ka andaaza: lo + (key−a[lo])·(hi−lo)/(a[hi]−a[lo]) | O(log log n) avg, O(n) worst | ek samaan baante values |
| **Jump** | √n steps kood, phir peeche scan | O(√n) | peeche jaana mehenga hai (tapes, linked blocks) |
| **Ternary** | teen mein baanto, ek tihaai phenko | O(log n) | **unimodal** function ka max/min |

> 🏠 **Interpolation search ka asli zindagi ka udaharan:** dictionary mein "Zebra" dhoondhne ke liye aap use
> **aakhir** ke paas kholte ho, beech mein nahi. Aap value se position ka andaaza lagate ho.

Example mein 1,000,000 barabar doori wale values par maapa: interpolation search ne key **1 probe** mein dhoondhi,
exponential search ne 27 mein, aur jump search ne 580 mein.

---

# Part B — Sorting

<a id="8-sorting-vocabulary"></a>
## 8. Sorting ki shabdavali

| Shabd | Matlab |
|------|---------|
| **In place** | O(1) (ya O(log n)) extra memory use karta hai |
| **Stable** | barabar keys apna asli aapsi kram rakhti hain |
| **Adaptive** | lagbhag sorted input par tez chalta hai |
| **Comparison sort** | data ke baare mein sirf do elements compare karke jaanta hai |
| **Online** | items aate hi sort kar sakta hai (insertion sort) |
| **Inversion** | ek jodi i < j jismein a[i] > a[j]; inversions ki sankhya batati hai data kitna unsorted hai |

---

## 9. Bubble sort

📄 Udaharan: `examples/07_elementary_sorts.c`

Array mein chalo aur **paas-paas** ke galat kram wale jodon ko swap karo. Pass k ke baad, k sabse bade elements
aakhir tak "bulbule" ki tarah pahunch jaate hain. Agar kisi pass mein koi swap na ho to jaldi ruko.

> 🏠 **Asli zindagi ka udaharan:** photo ke liye line mein khade students, jahan padosi jagah badalte hain agar lamba wala
> left mein ho. Pehle round ke baad sabse lamba student right sire tak khisak jaata hai.

```
pass 1: [5 1 4 2 8] → [1 5 4 2 8] → [1 4 5 2 8] → [1 4 2 5 8] → [1 4 2 5 8]   (8 apni jagah)
pass 2: [1 4 2 5 | 8] → [1 2 4 5 | 8]                                          (5 apni jagah)
pass 3: koi swap nahi → ruko
```

O(n²) worst/average, **O(n) best** (sorted input, early exit ke saath). Stable, in place. Zyadatar padhaane ke kaam ka.

---

## 10. Selection sort

Unsorted hisse ka **minimum** dhoondho aur use aage swap karo.

> 🏠 **Asli zindagi ka udaharan:** cricket coach team ka batting order baar-baar agli jagah ke liye
> bache hue sabse acche batsman ko chunkar banata hai.

Hamesha n(n−1)/2 comparisons, sorted input par bhi, par **zyada se zyada n − 1 swaps**. Kaam ka jab memory mein likhna
bahut mehenga ho (flash memory, EEPROM). Stable nahi: lambi doori ka swap kisi element ko uske barabar judwa ke upar kood sakta hai (example 17).

---

## 11. Insertion sort

Agla element lo aur use pehle se sorted hisse mein uski jagah tak **left khiskao**.

> 🏠 **Asli zindagi ka udaharan:** haath mein taash ke patte sort karna. Aap ek baar mein ek patta uthate ho aur use
> pehle se pakde patton mein sahi jagah daalte ho.

```mermaid
flowchart TD
    A["i = 1"] --> B{"i, n se kam ?"}
    B -- Nahi --> Z["sorted"]
    B -- Haan --> C["key = a[i], j = i − 1"]
    C --> D{"j ≥ 0 aur a[j] > key ?"}
    D -- Haan --> E["a[j+1] = a[j]<br/>(right khiskao), j−−"] --> D
    D -- Nahi --> F["a[j+1] = key<br/>i++"] --> B
```

| Input | Comparisons (n = 1000, maape gaye) |
|-------|------------------------------|
| pehle se sorted | 999 → **O(n)** |
| random | ~249,550 ≈ n²/4 |
| ulta | 499,500 = n(n−1)/2 |

Iska running time O(n + inversions ki sankhya) hai, isliye ye **chhote ya lagbhag-sorted arrays ke liye behtareen** hai. Isiliye
asli libraries lagbhag 16 ya kam elements ke sub-arrays ke liye insertion sort par switch karti hain. Stable, in place, adaptive, online.

---

## 12. Shell sort

📄 Udaharan: `examples/08_shell_sort.c`

Insertion sort dheema hai kyunki elements **ek-ek kadam** hilte hain. Shell sort pehle un elements par insertion sort chalata hai
jo **gap** door hain (jaise 40, phir 13, phir 4, phir 1), taaki door ke elements jaldi kood sakein. Aakhri gap-1 pass
lagbhag-sorted data par saadhaaran insertion sort hai, jo tez hai.

Knuth ke gaps (1, 4, 13, 40, …) ke saath lagbhag O(n^1.5). In place, stable nahi. Saral code, theek speed: embedded systems mein lokpriya.

---

## 13. Merge sort

📄 Udaharan: `examples/09_merge_sort.c`, `examples/10_count_inversions.c`

**Divide and conquer:** aadhon mein todo, har aadha recursively sort karo, phir dono sorted aadhon ko **merge** karo.

> 🏠 **Asli zindagi ka udaharan:** do teachers ke paas roll number se sorted answer sheets ka ek-ek dher hai. Unhe
> milaane ke liye, woh baar-baar dono dheron ki upar wali sheets compare karte hain aur chhoti wali result
> dher par rakhte hain. Kisi ko kabhi har dher ki upar wali sheet se gehra dekhne ki zaroorat nahi padti.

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

- T(n) = 2T(n/2) + O(n) = **har case mein O(n log n)**: best, average aur worst.
- Ek **O(n) buffer** chahiye (ise ek baar allocate karo, har call mein nahi).
- **Stable** agar merge barabari par left aadhe se le (`<=`).
- Bottom-up version: width 1, 2, 4, 8, … ke runs saadhaaran loops se merge karo, bina recursion.
- **Linked lists** (random access nahi chahiye; Phase 6) aur **external sorting** (RAM se bada data) ke liye sabse accha vikalp.
- **Inversions ginna:** merge karte waqt, jab right aadhe ka element left aadhe ke bache
  elements se pehle liya jaata hai, woh unmein se har ek ke saath inversion banata hai (ek saath `mid − i + 1`).

---

## 14. Quick sort

📄 Udaharan: `examples/11_quick_sort.c`

Ek **pivot** chuno, array ko aise **partition** karo ki chhote elements left aur bade right jaayein, phir dono
sides recursively sort karo. Merge step ki zaroorat nahi: partition ke baad, pivot pehle se apni aakhri jagah par hai.

> 🏠 **Asli zindagi ka udaharan:** class ko height se sort karti teacher ek student (pivot) chunti hai aur kehti hai
> "sab chhote, meri left khade ho; sab lambe, meri right". Phir har group apne
> pivot ke saath yahi dohrata hai, jab tak har group mein ek student na rahe.

```mermaid
flowchart TD
    A["quick_sort(lo, hi)"] --> B{"lo, hi se kam ?"}
    B -- Nahi --> Z["ho gaya (0 ya 1 element)"]
    B -- Haan --> C["pivot chuno<br/>(random / median-of-3)"]
    C --> D["partition:<br/>chhote | pivot | bade"]
    D --> E["quick_sort(left hissa)"]
    D --> F["quick_sort(right hissa)"]
```

| Case | Kab | Time |
|------|------|------|
| best / average | pivot lagbhag aadha baant-ta hai | O(n log n) |
| **worst** | pivot hamesha min ya max (jaise **sorted** input par pehle-element pivot) | **O(n²)** |

Example mein maapa: 3,000 **pehle se sorted** values par Lomuto (aakhri-element pivot) ne **4,498,500** comparisons kiye
(theek n²/2). Random-pivot version ne lagbhag **40,000** kiye.

**Partition schemes:**

| Scheme | Idea | Notes |
|--------|------|-------|
| Lomuto | pivot = aakhri; ek pointer chhote elements ikattha karta hai | saral; bahut barabar keys ke saath dheema |
| Hoare | dono siron se do pointers, galat jagah ke jodon ko swap karte hue | ~3× kam swaps; [lo, p] aur [p+1, hi] par recurse |
| 3-way (Dutch flag) | < pivot \| = pivot \| > pivot | barabar keys ek pass mein khatam |

**Quick sort ko majboot banana:**
- **Random pivot** (ya median-of-three) worst case ko behad asambhav bana deta hai.
- **3-way partition** duplicates sambhalta hai.
- **Chhote hisse par recurse aur bade par loop**, jo stack depth O(log n) rakhta hai.
- Bahut chhote sub-arrays ke liye **insertion sort par switch** karo.

Quick sort in place hai aur aam taur par **vyavhaar mein sabse tez** (cache-friendly), par **stable nahi**.
**Introsort** (kai C/C++ libraries mein use) quick sort hai jo recursion bahut gehra hone par heap sort par switch karta hai,
isliye ye O(n log n) ki guarantee deta hai.

---

## 15. Quickselect

📄 Udaharan: `examples/12_quickselect.c`

**k-th sabse chhota** element dhoondhne ke liye, quick sort ki tarah partition karo par **sirf index k wale side** mein recurse karo.

Average kaam: n + n/2 + n/4 + … = **O(n)** (geometric series, Phase 1 se). Bure pivots ke saath worst case O(n²) hai,
isliye random pivots use karo. Upyog: median, top-k elements, percentiles. Sorting ki keemat O(n log n) hoti.

---

## 16. Heap sort

📄 Udaharan: `examples/13_heap_sort.c`

Array ko binary tree maano (i ke bachche 2i+1 aur 2i+2). Ise **max-heap** banao, jahan har parent ≥ uske bachche,
taaki maximum index 0 par baithe. Phir baar-baar:
1. a[0] (maximum) ko heap ke aakhri element se swap karo
2. heap ko ek se chhota karo
3. heap wapas banane ke liye naye root ko **sift down** karo

```mermaid
flowchart LR
    A["max-heap banao<br/>O(n)"] --> B["root (max) ko<br/>aakhri element se swap"]
    B --> C["heap size − 1"]
    C --> D["root ko sift down<br/>O(log n)"]
    D --> E{"heap size > 1 ?"}
    E -- Haan --> B
    E -- Nahi --> F["sorted"]
```

**Har case mein O(n log n), O(1) extra memory**, stable nahi. Vyavhaar mein aam taur par quick sort se dheema (kharaab cache use), par
iska koi bura worst case nahi. Heaps ko Phase 9 mein poori tarah samjhaaya gaya hai.

---

<a id="17-the-n-log-n-lower-bound"></a>
## 17. n log n ki nichli seema

Har comparison sort ko ek **decision tree** ki tarah banaya ja sakta hai: har node ek comparison "a[i] < a[j]?" hai, aur har leaf
input ka ek sambhav kram hai.

```mermaid
flowchart TD
    A{"a < b ?"} -- haan --> B{"b < c ?"}
    A -- nahi --> C{"a < c ?"}
    B -- haan --> L1["a b c"]
    B -- nahi --> D{"a < c ?"}
    D -- haan --> L2["a c b"]
    D -- nahi --> L3["c a b"]
    C -- haan --> L4["b a c"]
    C -- nahi --> E{"b < c ?"}
    E -- haan --> L5["b c a"]
    E -- nahi --> L6["c b a"]
```

n! sambhav kram hain, isliye tree ko kam se kam n! leaves chahiye. Height h ke binary tree mein zyada se zyada 2ʰ leaves hoti hain, isliye
2ʰ ≥ n!, jisse h ≥ log₂(n!) ≈ n log₂ n milta hai. **Koi bhi comparison sort worst case mein Ω(n log n) ko nahi hara sakta.**
Isliye merge sort aur heap sort optimal hain. Tez jaane ka ekmaatra tareeka hai **compare na karna**, uski jagah keys ki banawat use karna.

---

## 18. Non-comparison sorts

📄 Udaharan: `examples/14_counting_sort.c`, `examples/15_radix_sort.c`, `examples/16_bucket_sort.c`

### Counting sort: O(n + k)

k values ki chhoti range mein integer keys ke liye:
1. `count[v]` = value v kitni baar aati hai
2. prefix sums: `count[v]` = kitni values ≤ v hain
3. input par **right se** chalo aur har value ko `--count[v]` par rakho. Right-to-left chalna ise **stable** rakhta hai.

> 🏠 **Asli zindagi ka udaharan:** 500 exam papers ko marks (0–100) se sort karti teacher papers compare nahi karti.
> Woh 101 label wale dher banati hai aur har paper uske dher par daal deti hai, phir dheron ko kram se rakhti hai.

### Radix sort: O(d · (n + b))

Stable counting sort se **sabse kam significant digit pehle** sort karo, phir agla digit, aur aage.
Stability pichhle digits par kiya kaam bachaaye rakhti hai.

```
[170 45 75 90 802 24 2 66]
by 1s  : 170 90 802 2 24 45 75 66
by 10s : 802 2 24 45 66 170 75 90
by 100s: 2 24 45 66 75 90 170 802
```

Example base 256 use karta hai (har pass mein ek byte), isliye 32-bit integers ko 4 passes chahiye. Ye sign bit palatkar negative numbers sambhalta hai.

> 🏠 **Asli zindagi ka udaharan:** post office chitthiyan PIN code se sort karta hai: pehle aakhri digit se dibbon mein,
> phir (wahi kram rakhte hue) aakhri se pehle wale digit se, aur aage.

<a id="bucket-sort-on-expected"></a>
### Bucket sort: O(n) apekshit

Ek range par barabar faile values ke liye: har value ko uski value ke hisaab se n buckets mein se ek mein daalo, har chhoti bucket ko
insertion sort se sort karo, aur jodo. Agar values ek bucket mein jama ho jaayein to ye O(n²) tak gir jaata hai.

| Sort | Time | Space | Stable | Zaroorat |
|------|------|-------|--------|-------------|
| Counting | O(n + k) | O(n + k) | ✅ | chhoti integer range k |
| Radix (LSD) | O(d(n + b)) | O(n + b) | ✅ | fixed-length keys (ints, barabar length ki strings) |
| Bucket | O(n) apekshit | O(n) | ✅ (agar buckets stable sort hon) | ek samaan baante values |

---

## 19. Stability

📄 Udaharan: `examples/17_stability_demo.c`

**Stability kyun maayne rakhti hai:** kai keys se sort karna. Students pehle se alphabetical kram mein hain. Unhe marks se
**stable** sort se sort karo, aur barabar marks wale students alphabetical rehte hain. Result "marks se, phir naam se sorted"
muft mein milta hai.

```
input (naam se):      Amit(80) Bina(70) Chen(80) Dev(70) Esha(90)
insertion (stable):   Bina(70) Dev(70) Amit(80) Chen(80) Esha(90)    ← Amit, Chen se pehle ✔
selection (unstable): Bina(70) Dev(70) Chen(80) Amit(80) Esha(90)    ← kram toota ✘
```

**Stable sort se multi-key sorting ka niyam:** **sabse kam zaroori key pehle** sort karo, phir zyada zaroori
keys se. Spreadsheets aise hi kaam karti hain.

Comparator mein asli index ko aakhri tie-breaker ki tarah jodkar koi bhi sort stable banaya ja sakta hai.

---

<a id="20-choosing-a-sort"></a>
## 20. Sort chunna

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
    A["sort karna hai"] --> B{"chhota n (~20 se kam)<br/>ya lagbhag sorted?"}
    B -- Haan --> INS["insertion sort"]
    B -- Nahi --> C{"chhoti range mein<br/>integer keys?"}
    C -- Haan --> CNT["counting sort<br/>(ya chaudi keys ke liye radix)"]
    C -- Nahi --> D{"stability chahiye?"}
    D -- Haan --> MRG["merge sort"]
    D -- Nahi --> E{"memory bahut tight<br/>ya worst case n log n hona chahiye?"}
    E -- Haan --> HEAP["heap sort"]
    E -- Nahi --> QS["quick sort<br/>(random pivot, 3-way)<br/>ya library qsort"]
    A --> F{"linked list?"}
    F -- Haan --> MRG
```

Example mein maape gaye samay (random ints, `-O2`):

```
algorithm               n=1e3      n=1e4      n=1e5
insertion O(n^2)      0.0001s    0.0164s   (skipped)
merge O(n log n)      0.0001s    0.0008s    0.0102s
qsort (library)       0.0001s    0.0010s    0.0131s
counting O(n+k)       0.0021s    0.0011s    0.0025s
```

---

<a id="21-qsort-and-bsearch"></a>
## 21. qsort aur bsearch

📄 Udaharan: `examples/19_stdlib_qsort_bsearch.c`

```c
qsort(base, n, sizeof base[0], cmp);                  // koi bhi array
T *hit = bsearch(&key, base, n, sizeof base[0], cmp); // match ka pointer, ya NULL
```

| Jaal | Sudhaar |
|---------|-----|
| comparator `return x - y;` badi values ke liye overflow hota hai (ye sach mein INT_MAX < INT_MIN batata hai) | `return (x > y) - (x < y);` |
| maanna ki `qsort` stable hai | iski guarantee nahi; stability chahiye to tie-breaker jodo |
| duplicates ke saath `bsearch` | *koi* match return karta hai, zaroori nahi pehla; pehle ke liye lower_bound use karo |
| unsorted data par, ya sort se alag comparator ke saath `bsearch` call karna | pehle **same** comparator se sort karo |
| `char *arr[]` mein strings ke liye comparator | use `char **` milta hai; ek baar dereference karo (Phase 0, problem 26) |

---

## 22. Phase 5 checklist

- [ ] Linear search likho, sentinel variant ke saath
- [ ] Explicit invariant ke saath binary search likho, aur `(lo+hi)/2` overflow se bacho
- [ ] lower_bound / upper_bound yaad se likho, aur unse first, last aur count nikaalo
- [ ] Rotated array mein search karo, aur uska minimum dhoondho
- [ ] "Answer par binary search" problems pehchaano aur feasibility test likho
- [ ] Exponential, interpolation, jump aur ternary search samjhao
- [ ] Bubble (early exit ke saath), selection aur insertion sort implement karo, aur batao insertion sort kab chamakta hai
- [ ] Merge sort (top-down aur bottom-up) implement karo aur usse inversions gino
- [ ] Lomuto, Hoare aur 3-way partitions ke saath quick sort implement karo; uska worst case aur sudhaar samjhao
- [ ] Quickselect implement karo aur samjhao ki ye average mein O(n) kyun hai
- [ ] Sift-down ke saath heap sort implement karo
- [ ] Decision tree se Ω(n log n) nichli seema samjhao
- [ ] Counting sort (stable) aur radix sort implement karo
- [ ] Stability samjhao, aur iska use karke kai keys se sort karo
- [ ] Kisi sthiti ke liye sahi sort chuno
- [ ] Sahi qsort comparators likho, aur bsearch use karo
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 6 — Linked Lists.
