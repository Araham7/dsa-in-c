# Phase 5 — Searching আর Sorting

> **এই ধাপের লক্ষ্য:** binary search-এর সব রূপে দক্ষ হওয়া ("উত্তরের ওপর
> binary search" সহ), আর প্রতিটি গুরুত্বপূর্ণ sorting অ্যালগরিদম বোঝা: কীভাবে কাজ করে, তার খরচ,
> stable বা in place কিনা, আর কখন বাছবে। Sorting + binary search মিলে আসল সমস্যার
> বিশাল অংশ সমাধান করে।
>
> **আনুমানিক সময়:** 2 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 1 (complexity, Master Theorem), Phase 3 (two pointers, Dutch flag),
> Phase 4 (recursion, divide and conquer)।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-05-searching-sorting/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 19টি উদাহরণ প্রোগ্রাম + sort_check.h (পরীক্ষা সহায়ক)
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান, brute force / qsort দিয়ে যাচাই
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## সূচিপত্র

**ভাগ A — Searching**
1. [Linear search](#1-linear-search)
2. [Binary search: ভাবনা](#2-binary-search)
3. [Bug ছাড়া binary search লেখা](#3-writing-binary-search-without-bugs)
4. [Lower bound আর upper bound](#4-lower-bound-and-upper-bound)
5. [পরিবর্তিত অ্যারেতে binary search](#5-binary-search-on-modified-arrays)
6. [উত্তরের ওপর binary search](#6-binary-search-on-the-answer)
7. [অন্যান্য search](#7-other-searches)

**ভাগ B — Sorting**

8. [Sorting-এর পরিভাষা](#8-sorting-vocabulary)
9. [Bubble sort](#9-bubble-sort)
10. [Selection sort](#10-selection-sort)
11. [Insertion sort](#11-insertion-sort)
12. [Shell sort](#12-shell-sort)
13. [Merge sort](#13-merge-sort)
14. [Quick sort](#14-quick-sort)
15. [Quickselect](#15-quickselect)
16. [Heap sort](#16-heap-sort)
17. [Comparison sort কেন n log n-কে হারাতে পারে না](#17-the-n-log-n-lower-bound)
18. [Counting, radix আর bucket sort](#18-non-comparison-sorts)
19. [বাস্তবে stability](#19-stability)
20. [Sort বাছাই](#20-choosing-a-sort)
21. [C-তে qsort আর bsearch](#21-qsort-and-bsearch)
22. [Phase 5 চেকলিস্ট](#22-phase-5-checklist)

---

# ভাগ A — Searching

## 1. Linear search

📄 উদাহরণ: `examples/01_linear_search.c`

প্রতিটি উপাদান একে একে দেখো: **O(n)**। এটা **যেকোনো** ডেটায় কাজ করে (unsorted অ্যারে, linked list),
তাই ভালো কিছু না থাকলে এটাই ডিফল্ট।

> 🏠 **বাস্তব জীবনের উদাহরণ:** রেলস্টেশনের ভিড়ে বন্ধুর মুখ খোঁজা। ভিড়ে কোনো ক্রম
> নেই, তাই মানুষগুলো একে একে দেখতে হয়।

**Sentinel কৌশল:** key-কে শেষে একটি বাড়তি ঘরে রাখো। তখন লুপ থামা নিশ্চিত, তাই
`i < n` যাচাই লাগে না: প্রতি ধাপে দুটির বদলে একটি তুলনা।

---

## 2. Binary search

📄 উদাহরণ: `examples/02_binary_search_iterative.c`

**Sorted** অ্যারেতে: মাঝের উপাদান দেখো আর যে অর্ধেকে key থাকতে পারে না তা ফেলে দাও।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ছাপা অভিধানে একটি শব্দ খোঁজা। মাঝামাঝি খুলে "M" দেখো,
> আর জানো "Python" ডান অর্ধেকে। বাম অর্ধেক কখনো পড়োই না। 1,000 পৃষ্ঠার অভিধানে
> সর্বোচ্চ 10 বার এভাবে খুলতে হয়।

```mermaid
flowchart TD
    A["lo = 0, hi = n − 1"] --> B{"lo ≤ hi ?"}
    B -- না --> N["পাওয়া যায়নি"]
    B -- হ্যাঁ --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"a[mid]-কে key-এর সাথে তুলনা"}
    D -- "সমান" --> F["mid-এ পাওয়া গেছে"]
    D -- "a[mid] ছোট" --> G["lo = mid + 1<br/>(key ডানে)"] --> B
    D -- "a[mid] বড়" --> H["hi = mid − 1<br/>(key বাঁয়ে)"] --> B
```

```
a = [2 5 8 12 16 23 38 56 72 91], key = 23
lo=0 hi=9 mid=4 (16) < 23 → lo = 5
lo=5 hi=9 mid=7 (56) > 23 → hi = 6
lo=5 hi=6 mid=5 (23) পাওয়া গেছে
```

পরিসর প্রতি ধাপে অর্ধেক হয়, তাই binary search সর্বোচ্চ ⌊log₂ n⌋ + 1টি তুলনা করে: **দশ লক্ষ উপাদানে 21টি**।

---

<a id="3-writing-binary-search-without-bugs"></a>
## 3. Bug ছাড়া binary search লেখা

Binary search off-by-one bug-এর জন্য কুখ্যাত। প্রতিটি সিদ্ধান্ত ভেবেচিন্তে নাও:

**1. Invariant বলো।** এটা সেই প্রতিশ্রুতি যা প্রতিটি iteration রাখে। চিরাচরিত খোঁজে এটি:
*"key থাকলে তা a[lo..hi]-তে আছে"*। প্রতিটি আপডেটকে এই প্রতিশ্রুতি রাখতে হবে।

**2. একটি পরিসর শৈলী বাছো আর তাতেই থাকো:**

| শৈলী | পরিসর | লুপ | ছোট করা |
|-------|-------|------|-----------|
| বন্ধ | [lo, hi] | `while (lo <= hi)` | `lo = mid + 1`, `hi = mid − 1` |
| অর্ধ-খোলা | [lo, hi) | `while (lo < hi)` | `lo = mid + 1`, `hi = mid` |

**3. mid নিরাপদে বের করো:** `mid = lo + (hi − lo) / 2`। দুটোই `INT_MAX`-এর কাছে হলে `(lo + hi) / 2` overflow করে।

**4. নিশ্চিত করো পরিসর সবসময় ছোট হয়।** `lo = mid` (+1 ছাড়া) হলে `mid = lo + (hi − lo + 1) / 2` লাগে
(ওপরের দিকে গোল করো), নইলে hi = lo + 1 হলে `lo` আটকে যায়।

**5. Edge case পরীক্ষা করো:** ফাঁকা অ্যারে, একটি উপাদান, key সবচেয়ে ছোট, সবচেয়ে
বড়, প্রথম উপাদান, শেষ উপাদান, আর ডুপ্লিকেট।

---

<a id="4-lower-bound-and-upper-bound"></a>
## 4. Lower bound আর upper bound

📄 উদাহরণ: `examples/03_lower_upper_bound.c`

সবচেয়ে কাজের binary search "পাওয়া গেছে"-তে থামে না। এরা একটি **সীমানা** খোঁজে:

| ফাংশন | ফেরত দেয় | [1 2 2 2 5 7], key 2-এ |
|----------|---------|--------------------------|
| `lower_bound(key)` | a[i] **≥** key এমন প্রথম index | 1 |
| `upper_bound(key)` | a[i] **>** key এমন প্রথম index | 4 |
| প্রথম উপস্থিতি | lower_bound (যদি a[lb] == key) | 1 |
| শেষ উপস্থিতি | upper_bound − 1 (মিললে) | 3 |
| key-এর গণনা | upper_bound − lower_bound | 3 |
| insert অবস্থান (ক্রম রেখে) | lower_bound | 1 |

অ্যারেকে "a[i] ≥ key?"-এর **হ্যাঁ/না উত্তরের** একটি সারি ভাবো:

```
index:   0   1   2   3   4   5
a:       1   2   2   2   5   7
≥ 2 ?    no  YES YES YES YES YES     ← lower_bound finds the first YES
```

```c
int lower_bound(const int *a, int n, int key) {
    int lo = 0, hi = n;              // উত্তর n হতে পারে ("নেই, শেষে যাবে")
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;   // mid একটি "না": উত্তর তার পরে
        else              hi = mid;       // mid একটি "হ্যাঁ": এটাই উত্তর হতে পারে
    }
    return lo;
}
```

`upper_bound` একই, শুধু `<`-এর বদলে `<=`।

> **সার্বজনীন pattern:** যখনই কোনো প্রশ্নকে এমন ক্রমে বদলানো যায় যা
> **না না না … হ্যাঁ হ্যাঁ হ্যাঁ** চলে, binary search প্রথম "হ্যাঁ" O(log n)-এ খুঁজে নেয়। অংশ 5 আর 6 এই একটাই ভাবনা।

---

<a id="5-binary-search-on-modified-arrays"></a>
## 5. পরিবর্তিত অ্যারেতে binary search

📄 উদাহরণ: `examples/04_rotated_array.c`

**Rotated sorted অ্যারে** `[4 5 6 7 0 1 2]`: mid-এ কাটো, আর **অন্তত একটি অর্ধেক sorted**।

```mermaid
flowchart TD
    A["mid = lo..hi-এর মাঝখান"] --> B{"a[mid] == key ?"}
    B -- হ্যাঁ --> F["পাওয়া গেছে"]
    B -- না --> C{"a[lo] ≤ a[mid] ?"}
    C -- "হ্যাঁ: বাম অর্ধেক sorted" --> D{"a[lo] ≤ key আর key, a[mid]-এর চেয়ে কম ?"}
    D -- হ্যাঁ --> L["বাঁয়ে খোঁজো: hi = mid − 1"]
    D -- না --> R["ডানে খোঁজো: lo = mid + 1"]
    C -- "না: ডান অর্ধেক sorted" --> E{"a[mid] key-এর চেয়ে কম আর key ≤ a[hi] ?"}
    E -- হ্যাঁ --> R
    E -- না --> L
```

একই "কোন দিক ফেলে দিতে পারি?" যুক্তিতে গড়া অন্য রূপভেদ:

| সমস্যা | mid-এ সিদ্ধান্ত |
|---------|-----------------|
| rotated অ্যারের ন্যূনতম | a[mid] > a[hi] → ন্যূনতম ডানে; নইলে mid-এ বা বাঁয়ে |
| peak উপাদান | a[mid] < a[mid+1] → ডানে একটি peak আছে |
| জোড়ার মধ্যে একক উপাদান | mid কি সঠিক জোড়ায়? (index 2k আর 2k+1-এ সমান মান থাকা উচিত) |
| 2D sorted ম্যাট্রিক্সে খোঁজ | একে একটি flat অ্যারে ধরো: index → (i / cols, i % cols) |
| mountain অ্যারে | আগে peak খোঁজো, তারপর প্রতিটি দিকে binary search |

---

<a id="6-binary-search-on-the-answer"></a>
## 6. উত্তরের ওপর binary search

📄 উদাহরণ: `examples/05_binary_search_on_answer.c`

কখনো আমরা অ্যারের **ভেতরে** খুঁজি না। আমরা **সম্ভাব্য উত্তরের** ওপর খুঁজি, একটি হ্যাঁ/না
**feasibility test** দিয়ে যা **monotone**: একবার হ্যাঁ বললে প্রতিটি বড় মানেও হ্যাঁ বলে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** একটি কুরিয়ার কোম্পানিকে পার্সেল (ক্রমে) 5 দিনে পৌঁছাতে হবে, আর তারা চায়
> **সবচেয়ে ছোট ট্রাক** যা এটা পারে। ট্রাকের আকার পরীক্ষা সহজ: পরেরটা না ধরা পর্যন্ত পার্সেল তোলো,
> তারপর নতুন দিন শুরু করো, আর দিন গোনো। বড় ট্রাকে কখনো *বেশি* দিন লাগে না। তাই প্রতিটি
> আকার 1, 2, 3, … চেষ্টা না করে ট্রাকের আকারে binary search করো।

```
capacity :  10  11  12  13  14  15  16  17 ...
can ship?:  no  no  no  no  no  YES YES YES ...   ← binary search the first YES
```

```mermaid
flowchart TD
    A["lo = ক্ষুদ্রতম সম্ভাব্য উত্তর<br/>hi = বৃহত্তম সম্ভাব্য উত্তর"] --> B{"lo কি hi-এর চেয়ে কম ?"}
    B -- না --> Z["উত্তর = lo"]
    B -- হ্যাঁ --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"feasible(mid) ?"}
    D -- "হ্যাঁ" --> E["hi = mid<br/>(mid চলে; হয়তো ছোটটাও চলে)"] --> B
    D -- "না" --> F["lo = mid + 1<br/>(আরও লাগবে)"] --> B
```

**এই সমস্যা চেনা:** "সর্বোচ্চকে ন্যূনতম করো…", "ন্যূনতমকে সর্বোচ্চ করো…", "ক্ষুদ্রতম X যাতে…",
আর feasibility যাচাই একটি সরল greedy O(n) স্ক্যান।

| সমস্যা | খোঁজা উত্তর | Feasibility test |
|---------|-----------------|------------------|
| D দিনে ship | ক্ষমতা | greedy দিন গণনা ≤ D |
| Koko কলা খায় | খাওয়ার গতি | Σ ⌈pile/speed⌉ ≤ H |
| aggressive cows | ন্যূনতম ফাঁক | ফাঁক ≥ g রেখে k-টি গরু রাখা যায়? |
| book allocation / split array | প্রতি ছাত্রের সর্বোচ্চ পৃষ্ঠা | greedy split গণনা ≤ k |
| bouquets | দিনের সংখ্যা | পাশাপাশি ফোটা ফুল গোনো |
| sorted ম্যাট্রিক্সে k-তম ক্ষুদ্রতম | একটি মান | মানের ≤ উপাদানের গণনা ≥ k |

খরচ: O(n · log(range))।

---

<a id="7-other-searches"></a>
## 7. অন্যান্য search

📄 উদাহরণ: `examples/06_other_searches.c`

| খোঁজ | ভাবনা | সময় | কখন ব্যবহার |
|--------|------|------|----------|
| **Exponential** | 1, 2, 4, 8, … যাচাই যতক্ষণ না key পেরোয়, তারপর binary search | O(log i) | আকার অজানা বা অসীম; key সামনের কাছে |
| **Interpolation** | মান থেকে অবস্থান অনুমান: lo + (key−a[lo])·(hi−lo)/(a[hi]−a[lo]) | O(log log n) গড়, O(n) সবচেয়ে খারাপ | সমভাবে বণ্টিত মান |
| **Jump** | √n ধাপ লাফাও, তারপর পেছনে স্ক্যান | O(√n) | পেছনে যাওয়া ব্যয়বহুল (tape, linked block) |
| **Ternary** | তিন ভাগ করো, এক-তৃতীয়াংশ ফেলো | O(log n) | **unimodal** ফাংশনের max/min |

> 🏠 **Interpolation search-এর বাস্তব উদাহরণ:** অভিধানে "Zebra" খুঁজতে তুমি তা
> **শেষের** কাছে খোলো, মাঝে নয়। মান দিয়ে অবস্থান অনুমান করো।

উদাহরণে 1,000,000 সমদূরত্বের মানে মাপা: interpolation search key পেয়েছে **1 probe**-এ,
exponential search 27-এ, আর jump search 580-তে।

---

# ভাগ B — Sorting

<a id="8-sorting-vocabulary"></a>
## 8. Sorting-এর পরিভাষা

| শব্দ | অর্থ |
|------|---------|
| **In place** | O(1) (বা O(log n)) অতিরিক্ত মেমরি ব্যবহার করে |
| **Stable** | সমান key নিজেদের মূল আপেক্ষিক ক্রম রাখে |
| **Adaptive** | প্রায় sorted ইনপুটে দ্রুত চলে |
| **Comparison sort** | ডেটা সম্পর্কে শুধু দুটি উপাদান তুলনা করে জানে |
| **Online** | বস্তু আসার সাথে সাথে sort করতে পারে (insertion sort) |
| **Inversion** | একটি জোড়া i < j যেখানে a[i] > a[j]; inversion-এর সংখ্যা জানায় ডেটা কতটা unsorted |

---

## 9. Bubble sort

📄 উদাহরণ: `examples/07_elementary_sorts.c`

অ্যারেতে হাঁটো আর **পাশাপাশি** ভুল-ক্রমের জোড়া অদলবদল করো। পাস k-এর পর k-টি বৃহত্তম উপাদান
শেষে "বুদবুদের" মতো পৌঁছে যায়। কোনো পাসে অদলবদল না হলে আগেই থামো।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ছবির জন্য লাইনে দাঁড়ানো ছাত্র, যেখানে লম্বাজন
> বাঁয়ে থাকলে পাশাপাশি দুজন জায়গা বদলায়। প্রথম রাউন্ডের পর সবচেয়ে লম্বা ছাত্র ডান প্রান্তে সরে যায়।

```
pass 1: [5 1 4 2 8] → [1 5 4 2 8] → [1 4 5 2 8] → [1 4 2 5 8] → [1 4 2 5 8]   (8 জায়গায়)
pass 2: [1 4 2 5 | 8] → [1 2 4 5 | 8]                                          (5 জায়গায়)
pass 3: অদলবদল নেই → থামো
```

O(n²) খারাপ/গড়, **O(n) সেরা** (sorted ইনপুট, early exit সহ)। Stable, in place। মূলত শেখানোর কাজে।

---

## 10. Selection sort

Unsorted অংশের **ন্যূনতম** খুঁজে সামনে অদলবদল করো।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ক্রিকেট কোচ পরের জায়গার জন্য বারবার
> বাকি সেরা ব্যাটসম্যান বেছে ব্যাটিং অর্ডার বানান।

সবসময় n(n−1)/2টি তুলনা, sorted ইনপুটেও, কিন্তু **সর্বোচ্চ n − 1টি অদলবদল**। কাজের যখন মেমরিতে লেখা
খুব ব্যয়বহুল (flash memory, EEPROM)। Stable নয়: দূরের অদলবদল কোনো উপাদানকে তার সমান যমজের ওপর দিয়ে লাফাতে পারে (উদাহরণ 17)।

---

## 11. Insertion sort

পরের উপাদান নিয়ে আগে থেকে sorted অংশে তার জায়গা পর্যন্ত **বাঁয়ে সরাও**।

> 🏠 **বাস্তব জীবনের উদাহরণ:** হাতে তাসের পাতা সাজানো। একবারে একটি পাতা তুলে
> আগে থেকে ধরা পাতার মধ্যে সঠিক জায়গায় ঢোকাও।

```mermaid
flowchart TD
    A["i = 1"] --> B{"i কি n-এর চেয়ে কম ?"}
    B -- না --> Z["sorted"]
    B -- হ্যাঁ --> C["key = a[i], j = i − 1"]
    C --> D{"j ≥ 0 আর a[j] > key ?"}
    D -- হ্যাঁ --> E["a[j+1] = a[j]<br/>(ডানে সরাও), j−−"] --> D
    D -- না --> F["a[j+1] = key<br/>i++"] --> B
```

| ইনপুট | তুলনা (n = 1000, মাপা) |
|-------|------------------------------|
| আগে থেকেই sorted | 999 → **O(n)** |
| random | ~249,550 ≈ n²/4 |
| উল্টো | 499,500 = n(n−1)/2 |

এর running time O(n + inversion-এর সংখ্যা), তাই এটি **ছোট বা প্রায়-sorted অ্যারেতে চমৎকার**। এই কারণেই
আসল library প্রায় 16 বা কম উপাদানের sub-array-তে insertion sort-এ চলে যায়। Stable, in place, adaptive, online।

---

## 12. Shell sort

📄 উদাহরণ: `examples/08_shell_sort.c`

Insertion sort ধীর কারণ উপাদান **এক এক ধাপ** সরে। Shell sort আগে সেই উপাদানগুলোতে insertion sort চালায়
যেগুলো **gap** দূরে (যেমন 40, তারপর 13, তারপর 4, তারপর 1), যাতে দূরের উপাদান দ্রুত লাফায়। শেষ gap-1 পাস
প্রায়-sorted ডেটায় সাধারণ insertion sort, যা দ্রুত।

Knuth-এর gap (1, 4, 13, 40, …)-এ প্রায় O(n^1.5)। In place, stable নয়। সরল কোড, মোটামুটি গতি: embedded system-এ জনপ্রিয়।

---

## 13. Merge sort

📄 উদাহরণ: `examples/09_merge_sort.c`, `examples/10_count_inversions.c`

**Divide and conquer:** অর্ধেকে ভাঙো, প্রতিটি অর্ধেক recursively sort করো, তারপর দুই sorted অর্ধেক **merge** করো।

> 🏠 **বাস্তব জীবনের উদাহরণ:** দুই শিক্ষকের কাছে রোল নম্বর অনুযায়ী সাজানো উত্তরপত্রের এক একটি স্তূপ। সেগুলো
> মেলাতে তাঁরা বারবার দুই স্তূপের ওপরের পত্র তুলনা করে ছোটটি ফল-
> স্তূপে রাখেন। কাউকে কখনো প্রতিটি স্তূপের ওপরের পত্রের নিচে দেখতে হয় না।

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

- T(n) = 2T(n/2) + O(n) = **সব ক্ষেত্রে O(n log n)**: সেরা, গড় আর সবচেয়ে খারাপ।
- একটি **O(n) buffer** লাগে (একবার allocate করো, প্রতি call-এ নয়)।
- **Stable** যদি merge সমতায় বাম অর্ধেক থেকে নেয় (`<=`)।
- Bottom-up সংস্করণ: প্রস্থ 1, 2, 4, 8, …-এর run সাধারণ লুপে merge করো, recursion ছাড়া।
- **Linked list** (random access লাগে না; Phase 6) আর **external sorting** (RAM-এর চেয়ে বড় ডেটা)-এর সেরা বিকল্প।
- **Inversion গোনা:** merge-এর সময় যখন ডান অর্ধেকের উপাদান বাম অর্ধেকের বাকি
  উপাদানের আগে নেওয়া হয়, তা প্রতিটির সাথে inversion গড়ে (একসাথে `mid − i + 1`)।

---

## 14. Quick sort

📄 উদাহরণ: `examples/11_quick_sort.c`

একটি **pivot** বাছো, অ্যারে এমনভাবে **partition** করো যাতে ছোটগুলো বাঁয়ে আর বড়গুলো ডানে যায়, তারপর দুই
দিক recursively sort করো। Merge ধাপ লাগে না: partition-এর পর pivot আগেই চূড়ান্ত জায়গায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ক্লাসকে উচ্চতা অনুযায়ী সাজানো শিক্ষিকা একজন ছাত্র (pivot) বেছে বলেন
> "খাটোরা আমার বাঁয়ে দাঁড়াও; লম্বারা ডানে"। তারপর প্রতিটি দল নিজের
> pivot নিয়ে এটাই করে, যতক্ষণ না প্রতিটি দলে একজন থাকে।

```mermaid
flowchart TD
    A["quick_sort(lo, hi)"] --> B{"lo কি hi-এর চেয়ে কম ?"}
    B -- না --> Z["শেষ (0 বা 1টি উপাদান)"]
    B -- হ্যাঁ --> C["pivot বাছো<br/>(random / median-of-3)"]
    C --> D["partition:<br/>ছোট | pivot | বড়"]
    D --> E["quick_sort(বাম অংশ)"]
    D --> F["quick_sort(ডান অংশ)"]
```

| ক্ষেত্র | কখন | সময় |
|------|------|------|
| সেরা / গড় | pivot মোটামুটি অর্ধেক ভাগ করে | O(n log n) |
| **সবচেয়ে খারাপ** | pivot সবসময় min বা max (যেমন **sorted** ইনপুটে প্রথম-উপাদান pivot) | **O(n²)** |

উদাহরণে মাপা: 3,000টি **আগে থেকে sorted** মানে Lomuto (শেষ-উপাদান pivot) **4,498,500**টি তুলনা করেছে
(ঠিক n²/2)। Random-pivot সংস্করণ প্রায় **40,000**।

**Partition পদ্ধতি:**

| পদ্ধতি | ভাবনা | টীকা |
|--------|------|-------|
| Lomuto | pivot = শেষ; একটি পয়েন্টার ছোট উপাদান জমায় | সরল; অনেক সমান key-তে ধীর |
| Hoare | দুই প্রান্ত থেকে দুটি পয়েন্টার, ভুল-জায়গার জোড়া অদলবদল করে | ~3× কম অদলবদল; [lo, p] আর [p+1, hi]-এ recurse |
| 3-way (Dutch flag) | < pivot \| = pivot \| > pivot | সমান key এক পাসেই শেষ |

**Quick sort মজবুত করা:**
- **Random pivot** (বা median-of-three) সবচেয়ে খারাপ ক্ষেত্রকে প্রায় অসম্ভব করে।
- **3-way partition** ডুপ্লিকেট সামলায়।
- **ছোট অংশে recurse আর বড় অংশে লুপ**, যা stack depth O(log n) রাখে।
- খুব ছোট sub-array-তে **insertion sort-এ চলে যাও**।

Quick sort in place আর সাধারণত **বাস্তবে সবচেয়ে দ্রুত** (cache-friendly), কিন্তু **stable নয়**।
**Introsort** (অনেক C/C++ library-তে ব্যবহৃত) হলো quick sort যা recursion খুব গভীর হলে heap sort-এ চলে যায়,
তাই O(n log n)-এর নিশ্চয়তা দেয়।

---

## 15. Quickselect

📄 উদাহরণ: `examples/12_quickselect.c`

**k-তম ক্ষুদ্রতম** উপাদান খুঁজতে quick sort-এর মতো partition করো, কিন্তু **শুধু index k-ওয়ালা দিকে** recurse করো।

গড় কাজ: n + n/2 + n/4 + … = **O(n)** (geometric series, Phase 1 থেকে)। খারাপ pivot-এ সবচেয়ে খারাপ O(n²),
তাই random pivot ব্যবহার করো। ব্যবহার: median, top-k উপাদান, percentile। Sorting-এ খরচ হতো O(n log n)।

---

## 16. Heap sort

📄 উদাহরণ: `examples/13_heap_sort.c`

অ্যারেকে binary tree ভাবো (i-এর সন্তান 2i+1 আর 2i+2)। একে **max-heap** বানাও, যেখানে প্রতিটি parent ≥ তার সন্তান,
যাতে সর্বোচ্চ index 0-এ থাকে। তারপর বারবার:
1. a[0] (সর্বোচ্চ)-কে heap-এর শেষ উপাদানের সাথে অদলবদল করো
2. heap এক ঘর ছোট করো
3. heap ফিরিয়ে আনতে নতুন root **sift down** করো

```mermaid
flowchart LR
    A["max-heap বানাও<br/>O(n)"] --> B["root (max)-কে<br/>শেষ উপাদানের সাথে অদলবদল"]
    B --> C["heap size − 1"]
    C --> D["root sift down<br/>O(log n)"]
    D --> E{"heap size > 1 ?"}
    E -- হ্যাঁ --> B
    E -- না --> F["sorted"]
```

**সব ক্ষেত্রে O(n log n), O(1) অতিরিক্ত মেমরি**, stable নয়। বাস্তবে সাধারণত quick sort-এর চেয়ে ধীর (খারাপ cache ব্যবহার), তবে
এর কোনো খারাপ worst case নেই। Heap পুরোপুরি Phase 9-এ।

---

<a id="17-the-n-log-n-lower-bound"></a>
## 17. n log n নিম্নসীমা

প্রতিটি comparison sort একটি **decision tree** হিসেবে আঁকা যায়: প্রতিটি node একটি তুলনা "a[i] < a[j]?", আর প্রতিটি পাতা
ইনপুটের একটি সম্ভাব্য ক্রম।

```mermaid
flowchart TD
    A{"a < b ?"} -- হ্যাঁ --> B{"b < c ?"}
    A -- না --> C{"a < c ?"}
    B -- হ্যাঁ --> L1["a b c"]
    B -- না --> D{"a < c ?"}
    D -- হ্যাঁ --> L2["a c b"]
    D -- না --> L3["c a b"]
    C -- হ্যাঁ --> L4["b a c"]
    C -- না --> E{"b < c ?"}
    E -- হ্যাঁ --> L5["b c a"]
    E -- না --> L6["c b a"]
```

n!-টি সম্ভাব্য ক্রম, তাই tree-তে অন্তত n!-টি পাতা লাগে। উচ্চতা h-এর binary tree-তে সর্বোচ্চ 2ʰ পাতা, তাই
2ʰ ≥ n!, ফলে h ≥ log₂(n!) ≈ n log₂ n। **কোনো comparison sort সবচেয়ে খারাপ ক্ষেত্রে Ω(n log n)-কে হারাতে পারে না।**
তাই merge sort আর heap sort অনুকূলতম। দ্রুত যাওয়ার একমাত্র উপায় **তুলনা না করা**, বদলে key-এর গঠন ব্যবহার করা।

---

<a id="18-non-comparison-sorts"></a>
## 18. Non-comparison sort

📄 উদাহরণ: `examples/14_counting_sort.c`, `examples/15_radix_sort.c`, `examples/16_bucket_sort.c`

### Counting sort: O(n + k)

k-টি মানের ছোট পরিসরে পূর্ণসংখ্যা key-এর জন্য:
1. `count[v]` = মান v কতবার আসে
2. prefix sums: `count[v]` = কতগুলো মান ≤ v
3. ইনপুটে **ডান থেকে** চলো আর প্রতিটি মান `--count[v]`-এ রাখো। ডান-থেকে-বাঁয়ে চলা একে **stable** রাখে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** 500টি খাতা নম্বর (0–100) অনুযায়ী সাজানো শিক্ষিকা খাতা তুলনা করেন না।
> তিনি 101টি লেবেল-দেওয়া স্তূপ বানিয়ে প্রতিটি খাতা তার স্তূপে ফেলেন, তারপর স্তূপগুলো ক্রমে সাজান।

### Radix sort: O(d · (n + b))

Stable counting sort দিয়ে **সবচেয়ে কম গুরুত্বপূর্ণ অঙ্ক আগে** sort করো, তারপর পরের অঙ্ক, এভাবে।
Stability আগের অঙ্কে করা কাজ বজায় রাখে।

```
[170 45 75 90 802 24 2 66]
by 1s  : 170 90 802 2 24 45 75 66
by 10s : 802 2 24 45 66 170 75 90
by 100s: 2 24 45 66 75 90 170 802
```

উদাহরণ ভিত্তি 256 ব্যবহার করে (প্রতি পাসে একটি বাইট), তাই 32-bit পূর্ণসংখ্যায় 4টি পাস লাগে। sign বিট উল্টে ঋণাত্মক সংখ্যা সামলায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** ডাকঘর চিঠি PIN code অনুযায়ী সাজায়: আগে শেষ অঙ্ক অনুযায়ী খোপে,
> তারপর (সেই ক্রম রেখে) শেষের আগের অঙ্ক অনুযায়ী, এভাবে।

<a id="bucket-sort-on-expected"></a>
### Bucket sort: O(n) প্রত্যাশিত

পরিসরে সমভাবে ছড়ানো মানে: প্রতিটি মান মান অনুযায়ী n-টি bucket-এর একটিতে ফেলো, প্রতিটি ছোট bucket
insertion sort দিয়ে সাজাও, আর জুড়ে দাও। মান এক bucket-এ জমলে এটি O(n²)-এ নেমে যায়।

| Sort | সময় | জায়গা | Stable | শর্ত |
|------|------|-------|--------|-------------|
| Counting | O(n + k) | O(n + k) | ✅ | ছোট পূর্ণসংখ্যা পরিসর k |
| Radix (LSD) | O(d(n + b)) | O(n + b) | ✅ | নির্দিষ্ট-দৈর্ঘ্যের key (int, সমান দৈর্ঘ্যের স্ট্রিং) |
| Bucket | O(n) প্রত্যাশিত | O(n) | ✅ (bucket stable sort হলে) | সমভাবে বণ্টিত মান |

---

## 19. Stability

📄 উদাহরণ: `examples/17_stability_demo.c`

**Stability কেন গুরুত্বপূর্ণ:** একাধিক key-তে sort। ছাত্ররা আগেই বর্ণানুক্রমে। তাদের নম্বর অনুযায়ী
**stable** sort দিয়ে সাজাও, সমান নম্বরের ছাত্ররা বর্ণানুক্রমেই থাকে। ফল "নম্বর অনুযায়ী, তারপর নাম অনুযায়ী sorted"
বিনামূল্যে পাওয়া যায়।

```
input (নাম অনুযায়ী): Amit(80) Bina(70) Chen(80) Dev(70) Esha(90)
insertion (stable):   Bina(70) Dev(70) Amit(80) Chen(80) Esha(90)    ← Amit, Chen-এর আগে ✔
selection (unstable): Bina(70) Dev(70) Chen(80) Amit(80) Esha(90)    ← ক্রম ভেঙেছে ✘
```

**Stable sort-এ multi-key sorting-এর নিয়ম:** **সবচেয়ে কম গুরুত্বপূর্ণ key আগে** sort করো, তারপর বেশি গুরুত্বপূর্ণ
key দিয়ে। Spreadsheet এভাবেই কাজ করে।

Comparator-এ মূল index শেষ tie-breaker হিসেবে যোগ করলে যেকোনো sort stable করা যায়।

---

<a id="20-choosing-a-sort"></a>
## 20. Sort বাছাই

| অ্যালগরিদম | সেরা | গড় | সবচেয়ে খারাপ | অতিরিক্ত জায়গা | Stable | In place |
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
    A["sort করতে হবে"] --> B{"ছোট n (~20-এর কম)<br/>বা প্রায় sorted?"}
    B -- হ্যাঁ --> INS["insertion sort"]
    B -- না --> C{"ছোট পরিসরে<br/>পূর্ণসংখ্যা key?"}
    C -- হ্যাঁ --> CNT["counting sort<br/>(বা চওড়া key-তে radix)"]
    C -- না --> D{"stability লাগবে?"}
    D -- হ্যাঁ --> MRG["merge sort"]
    D -- না --> E{"মেমরি খুব সীমিত<br/>বা worst case n log n হতেই হবে?"}
    E -- হ্যাঁ --> HEAP["heap sort"]
    E -- না --> QS["quick sort<br/>(random pivot, 3-way)<br/>বা library qsort"]
    A --> F{"linked list?"}
    F -- হ্যাঁ --> MRG
```

উদাহরণে মাপা সময় (random int, `-O2`):

```
algorithm               n=1e3      n=1e4      n=1e5
insertion O(n^2)      0.0001s    0.0164s   (skipped)
merge O(n log n)      0.0001s    0.0008s    0.0102s
qsort (library)       0.0001s    0.0010s    0.0131s
counting O(n+k)       0.0021s    0.0011s    0.0025s
```

---

<a id="21-qsort-and-bsearch"></a>
## 21. qsort আর bsearch

📄 উদাহরণ: `examples/19_stdlib_qsort_bsearch.c`

```c
qsort(base, n, sizeof base[0], cmp);                  // যেকোনো অ্যারে
T *hit = bsearch(&key, base, n, sizeof base[0], cmp); // মিলের পয়েন্টার, বা NULL
```

| ফাঁদ | সমাধান |
|---------|-----|
| comparator `return x - y;` বড় মানে overflow করে (আসলে INT_MAX < INT_MIN জানায়) | `return (x > y) - (x < y);` |
| ধরে নেওয়া `qsort` stable | নিশ্চয়তা নেই; stability লাগলে tie-breaker যোগ করো |
| ডুপ্লিকেটসহ `bsearch` | *কোনো একটি* মিল ফেরত দেয়, প্রথমটি নয়; প্রথমটির জন্য lower_bound ব্যবহার করো |
| unsorted ডেটায়, বা sort-এর থেকে ভিন্ন comparator দিয়ে `bsearch` ডাকা | আগে **একই** comparator দিয়ে sort করো |
| `char *arr[]`-এ স্ট্রিংয়ের comparator | এটি `char **` পায়; একবার dereference করো (Phase 0, সমস্যা 26) |

---

<a id="22-phase-5-checklist"></a>
## 22. Phase 5 চেকলিস্ট

- [ ] Linear search লেখো, sentinel রূপসহ
- [ ] স্পষ্ট invariant-সহ binary search লেখো, আর `(lo+hi)/2` overflow এড়াও
- [ ] lower_bound / upper_bound মুখস্থ লেখো, আর তা থেকে first, last আর count বের করো
- [ ] Rotated অ্যারেতে খোঁজো, আর তার ন্যূনতম বের করো
- [ ] "উত্তরের ওপর binary search" সমস্যা চেনো আর feasibility test লেখো
- [ ] Exponential, interpolation, jump আর ternary search ব্যাখ্যা করো
- [ ] Bubble (early exit-সহ), selection আর insertion sort বানাও, আর বলো insertion sort কখন উজ্জ্বল
- [ ] Merge sort (top-down আর bottom-up) বানাও আর তা দিয়ে inversion গোনো
- [ ] Lomuto, Hoare আর 3-way partition-সহ quick sort বানাও; তার worst case আর সমাধান ব্যাখ্যা করো
- [ ] Quickselect বানাও আর ব্যাখ্যা করো গড়ে কেন O(n)
- [ ] Sift-down দিয়ে heap sort বানাও
- [ ] Decision tree দিয়ে Ω(n log n) নিম্নসীমা ব্যাখ্যা করো
- [ ] Counting sort (stable) আর radix sort বানাও
- [ ] Stability ব্যাখ্যা করো, আর তা দিয়ে একাধিক key-তে sort করো
- [ ] পরিস্থিতি অনুযায়ী সঠিক sort বাছো
- [ ] সঠিক qsort comparator লেখো, আর bsearch ব্যবহার করো
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 6 — Linked Lists।
