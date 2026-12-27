# Phase 5 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. Binary search সমস্যায় আগে সেই **হ্যাঁ/না প্রশ্ন** লেখো যা
   `no no no … yes yes yes` হয়ে যায়। তারপর binary search আপনিই লেখা হয়ে যায়।
2. Sorting সমস্যায় শুরুতেই ঠিক করো **stability**, **in-place** sorting, নাকি **O(n)** লাগবে।
3. `../solutions/`-এর প্রতিটি সমাধান random ইনপুটে brute force বা `qsort` দিয়ে যাচাই হয়,
   `sort_check.h`-এর generator ব্যবহার করে। তোমারটার সাথেও তাই করো।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. অ্যারেতে binary search | 1 – 12 |
| B. উত্তরের ওপর binary search | 13 – 18 |
| C. Sort বানানো ও ব্যবহার | 19 – 28 |
| D. Sorting-এর প্রয়োগ | 29 – 38 |

```mermaid
flowchart TD
    A["searching / sorting সমস্যা"] --> B{"ডেটা কি sorted,<br/>নাকি sort করা যায়?"}
    B -- "sorted" --> C{"মান খুঁজছ<br/>নাকি সীমানা?"}
    C -- "মান" --> D["চিরাচরিত binary search"]
    C -- "first / last / count" --> E["lower_bound / upper_bound"]
    B -- "sorted নয়, তবে উত্তর<br/>monotone" --> F["উত্তরের ওপর binary search<br/>+ greedy feasibility যাচাই"]
    B -- "একটি ক্রম চাই" --> G{"বিশেষ গঠন?"}
    G -- "ছোট পূর্ণসংখ্যা key" --> H["counting / radix sort"]
    G -- "অর্ধেকের মধ্যে জোড়া গণনা চাই" --> I["merge sort + counting"]
    G -- "শুধু k-তম উপাদান" --> J["quickselect"]
    G -- "নিজস্ব ক্রম" --> K["comparator-সহ qsort"]
```

---

<a id="a-binary-search-on-arrays"></a>
## A. অ্যারেতে binary search

<a id="p01--first-and-last-position-of-a-key"></a>
### P01 🟢 Key-এর প্রথম আর শেষ অবস্থান
`[5,7,7,8,8,10], 8 → [3,4]`

<details><summary>ইঙ্গিত</summary>lower_bound প্রথম অবস্থান দেয়, আর upper_bound − 1 শেষটা।</details>

📄 `solutions/p01_first_last_position.c`

<a id="p02--search-insert-position"></a>
### P02 🟢 Search insert অবস্থান
📄 `solutions/p02_search_insert.c`

<a id="p03--count-the-occurrences-of-a-key-and-the-elements-within-a-value-range"></a>
### P03 🟢 Key-এর উপস্থিতি গোনো, আর একটি মান-পরিসরের ভেতরের উপাদান
<details><summary>ইঙ্গিত</summary>count = upper_bound − lower_bound</details>

📄 `solutions/p03_count_occurrences.c`

<a id="p04--search-in-a-rotated-sorted-array-distinct-values"></a>
### P04 🟡 Rotated sorted অ্যারেতে খোঁজ (ভিন্ন মান)
<details><summary>ইঙ্গিত</summary>mid-এর চারপাশে একটি অর্ধেক সবসময় sorted। দেখো key সেই অর্ধেকের পরিসরে কিনা।</details>

📄 `solutions/p04_search_rotated.c`

<a id="p05--minimum-of-a-rotated-array-with-duplicates"></a>
### P05 🔴 ডুপ্লিকেটসহ rotated অ্যারের ন্যূনতম
`[3,1,3,3,3] → 1`

<details><summary>ইঙ্গিত</summary>

যখন `a[mid] == a[hi]`, ন্যূনতম কোন দিকে বলা যায় না, তাই শুধু `hi--` করো। worst case O(n) হয়, যা এখানে অনিবার্য।
</details>

📄 `solutions/p05_min_rotated_duplicates.c`

<a id="p06--find-a-peak-element"></a>
### P06 🟡 Peak উপাদান খোঁজো
<details><summary>ইঙ্গিত</summary><code>a[mid] &lt; a[mid+1]</code> হলে তুমি চড়াই বেয়ে উঠছ, তাই ডানে একটি peak আছে।</details>

📄 `solutions/p06_peak_element.c`

<a id="p07--search-a-fully-sorted-2d-matrix"></a>
### P07 🟢 পুরোপুরি sorted 2D ম্যাট্রিক্সে খোঁজ
<details><summary>ইঙ্গিত</summary>একে একটি flat অ্যারে ধরো: index k হলো ঘর <code>(k / C, k % C)</code>।</details>

📄 `solutions/p07_search_2d_matrix.c`

<a id="p08--single-element-in-a-sorted-array-where-every-other-value-appears-twice-in-olog-n"></a>
### P08 🟡 Sorted অ্যারেতে একক উপাদান যেখানে বাকি প্রতিটি মান দুবার আসে, O(log n)-এ
<details><summary>ইঙ্গিত</summary>

একক উপাদানের আগে প্রতিটি জোড়া জোড় index-এ শুরু হয়। mid জোড় করো আর দেখো `a[mid] == a[mid+1]` কিনা।
</details>

📄 `solutions/p08_single_in_sorted_pairs.c`

<a id="p09--k-th-missing-positive-number"></a>
### P09 🟡 k-তম অনুপস্থিত ধনাত্মক সংখ্যা
`[2,3,4,7,11], k=5 → 9`

<details><summary>ইঙ্গিত</summary>Index i-এর আগে অনুপস্থিত মানের সংখ্যা <code>a[i] − (i+1)</code>, আর এটি কখনো কমে না।</details>

📄 `solutions/p09_kth_missing_positive.c`

<a id="p10--median-of-two-sorted-arrays-in-olog-minn-m"></a>
### P10 🔴 O(log min(n, m))-এ দুটি sorted অ্যারের median
<details><summary>ইঙ্গিত</summary>

i-এর ওপর binary search করো, মানে বাম অর্ধেকের জন্য ছোট অ্যারে থেকে নেওয়া উপাদানের সংখ্যা, j = half − i সহ। Split বৈধ যখন A[i−1] ≤ B[j] আর B[j−1] ≤ A[i]।
</details>

📄 `solutions/p10_median_two_sorted.c`

<a id="p11--find-a-value-in-a-mountain-array-smallest-index"></a>
### P11 🟡 Mountain অ্যারেতে মান খোঁজো (ক্ষুদ্রতম index)
<details><summary>ইঙ্গিত</summary>আগে peak খোঁজো, তারপর ঊর্ধ্বমুখী দিকে binary search, তারপর নিম্নমুখী দিকে তুলনা উল্টে।</details>

📄 `solutions/p11_mountain_array.c`

<a id="p12--integer-k-th-root-of-x--10¹⁸"></a>
### P12 🟡 x ≤ 10¹⁸-এর পূর্ণসংখ্যা k-তম মূল
<details><summary>ইঙ্গিত</summary>r-এর ওপর binary search করো। rᵏ ধাপে ধাপে বের করো, গুণফল x ছাড়ালেই থামো, যাতে কখনো overflow না হয়।</details>

📄 `solutions/p12_nth_root.c`

---

<a id="b-binary-search-on-the-answer"></a>
## B. উত্তরের ওপর binary search

<a id="p13--koko-eating-bananas"></a>
### P13 🟡 Koko কলা খায়
ন্যূনতম খাওয়ার গতি খোঁজো যা h ঘণ্টায় সব স্তূপ শেষ করে।

<details><summary>ইঙ্গিত</summary>hours(speed) = Σ ⌈pile / speed⌉, যা গতি বাড়লে কমে।</details>

📄 `solutions/p13_koko_bananas.c`

<a id="p14--ship-packages-within-d-days"></a>
### P14 🟡 D দিনে package ship করো
📄 `solutions/p14_ship_within_days.c`

### P15 🔴 Aggressive cows
k-টি গরু stall-এ এমনভাবে রাখো যাতে যেকোনো দুটির ন্যূনতম দূরত্ব যত সম্ভব বড় হয়।

<details><summary>ইঙ্গিত</summary>

এটি "ন্যূনতমকে সর্বোচ্চ করো"। ফাঁক g greedily পরীক্ষা করো: stall sort করো, প্রথম গরু প্রথম stall-এ, পরের প্রতিটি গরু প্রথম stall ≥ last + g-তে। কাজ করা **শেষ** g খোঁজো।
</details>

📄 `solutions/p15_aggressive_cows.c`

### P16 🔴 Book allocation / split array largest sum
<details><summary>ইঙ্গিত</summary>

সীমা L greedily পরীক্ষা করো: প্রতি অংশের যোগফল ≤ L রাখলে কতগুলো অংশ লাগে গোনো। ক্ষুদ্রতম L খোঁজো যাতে ≤ m অংশ লাগে।
</details>

📄 `solutions/p16_book_allocation.c`

<a id="p17--minimum-days-to-make-m-bouquets"></a>
### P17 🟡 m-টি bouquet বানানোর ন্যূনতম দিন
📄 `solutions/p17_bouquets.c`

<a id="p18--k-th-smallest-element-in-a-row--and-column-sorted-matrix"></a>
### P18 🔴 Row- আর column-sorted ম্যাট্রিক্সে k-তম ক্ষুদ্রতম উপাদান
<details><summary>ইঙ্গিত</summary>

**মান** v-এর ওপর binary search করো। ≤ v উপাদান গোনা নিচ-বাম কোণ থেকে staircase walk-এ O(n) নেয়।
</details>

📄 `solutions/p18_kth_smallest_matrix.c`

---

<a id="c-implementing-and-using-sorts"></a>
## C. Sort বানানো ও ব্যবহার

<a id="p19--bubble-sort-count-the-passes-and-swaps"></a>
### P19 🟢 Bubble sort: পাস আর অদলবদল গোনো
দেখাও অদলবদলের সংখ্যা inversion-এর সংখ্যার সমান।

📄 `solutions/p19_bubble_passes.c`

<a id="p20--sort-a-k-sorted-array"></a>
### P20 🟡 k-sorted অ্যারে sort করো
প্রতিটি উপাদান তার sorted অবস্থান থেকে সর্বোচ্চ k ঘর দূরে।

<details><summary>ইঙ্গিত</summary>

Insertion sort প্রতিটি উপাদান সর্বোচ্চ k ধাপ সরায়, তাই O(nk)-এ চলে। Phase 9 heap দিয়ে O(n log k) সমাধান দেখায়।
</details>

📄 `solutions/p20_k_sorted_insertion.c`

<a id="p21--a-generic-stable-merge-sort-plus-multi-key-sorting"></a>
### P21 🟡 একটি generic stable merge sort, আর multi-key sorting
<details><summary>ইঙ্গিত</summary>

qsort-এর মতো signature দিয়ে লেখো। ডান অর্ধেক থেকে নাও শুধু **কঠোরভাবে** ছোট হলে। আগে minor key, তারপর major key দিয়ে sort করো।
</details>

📄 `solutions/p21_stable_merge_sort_structs.c`

<a id="p22--count-inversions-in-on-log-n"></a>
### P22 🟡 O(n log n)-এ inversion গোনো
📄 `solutions/p22_count_inversions.c`

<a id="p23--merge-k-sorted-arrays"></a>
### P23 🟡 k-টি sorted অ্যারে merge করো
<details><summary>ইঙ্গিত</summary>অ্যারেগুলো জোড়ায় জোড়ায় merge করো, divide-and-conquer ধাঁচে। এটি O(N log k)।</details>

📄 `solutions/p23_merge_k_sorted.c`

<a id="p24--quick-sort-without-recursion"></a>
### P24 🔴 Recursion ছাড়া quick sort
আলাদা stack, median-of-three pivot, আর ছোট পরিসরে insertion sort ব্যবহার করো।

<details><summary>ইঙ্গিত</summary>বড় অংশ stack-এ push করো আর ছোট অংশে লুপ। তাহলে stack depth O(log n) থাকে।</details>

📄 `solutions/p24_iterative_quicksort.c`

<a id="p25--k-th-largest-element-quickselect-and-the-top-k"></a>
### P25 🟡 k-তম বৃহত্তম উপাদান (quickselect), আর top k
📄 `solutions/p25_kth_largest_quickselect.c`

<a id="p26--sort-by-frequency"></a>
### P26 🟡 ফ্রিকোয়েন্সি অনুযায়ী sort
বেশি ফ্রিকোয়েন্সি আগে, সমান হলে ছোট মান আগে।

📄 `solutions/p26_sort_by_frequency.c`

<a id="p27--counting-sort-for-characters-and-a-stable-sort-of-records-by-grade"></a>
### P27 🟢 অক্ষরের জন্য counting sort, আর grade অনুযায়ী record-এর stable sort
📄 `solutions/p27_counting_sort_string.c`

<a id="p28--radix-sort-for-fixed-length-strings"></a>
### P28 🟡 নির্দিষ্ট-দৈর্ঘ্যের স্ট্রিংয়ের জন্য radix sort
📄 `solutions/p28_radix_strings.c`

---

<a id="d-sorting-applications"></a>
## D. Sorting-এর প্রয়োগ

<a id="p29--largest-number-from-an-array"></a>
### P29 🟡 অ্যারে থেকে বৃহত্তম সংখ্যা
`[3,30,34,5,9] → "9534330"`

<details><summary>ইঙ্গিত</summary>স্ট্রিং <code>xy</code> > <code>yx</code> হলে x-কে y-এর আগে রাখো। সব-শূন্য উত্তরে সাবধান।</details>

📄 `solutions/p29_largest_number.c`

<a id="p30--minimum-number-of-railway-platforms"></a>
### P30 🟡 রেল প্ল্যাটফর্মের ন্যূনতম সংখ্যা
<details><summary>ইঙ্গিত</summary>

আগমন আর প্রস্থানের সময় আলাদা করে sort করো, তারপর two pointers দিয়ে চলো। প্রস্থানের একই মিনিটে আগমনেরও প্ল্যাটফর্ম লাগে।
</details>

📄 `solutions/p30_min_platforms.c`

<a id="p31--relative-sort-array"></a>
### P31 🟢 Relative sort অ্যারে
উপাদানগুলো দ্বিতীয় অ্যারের ক্রমে সাজাও, বাকিগুলো শেষে ঊর্ধ্বক্রমে।

📄 `solutions/p31_relative_sort.c`

<a id="p32--h-index-sorting-version-and-on-counting-version"></a>
### P32 🟡 H-index (sorting সংস্করণ আর O(n) counting সংস্করণ)
📄 `solutions/p32_h_index.c`

<a id="p33--maximum-gap-in-on"></a>
### P33 🔴 O(n)-এ সর্বোচ্চ ফাঁক
<details><summary>ইঙ্গিত</summary>

Pigeonhole: আকার ⌈(max−min)/(n−1)⌉-এর bucket ব্যবহার করো। বৃহত্তম ফাঁক সবসময় bucket-এর মাঝে, তাই প্রতিটি bucket-এর শুধু min আর max রাখো।
</details>

📄 `solutions/p33_maximum_gap.c`

<a id="p34--count-the-unique-pairs-with-difference-k"></a>
### P34 🟡 পার্থক্য k-এর অনন্য জোড়া গোনো
📄 `solutions/p34_pairs_with_difference.c`

<a id="p35--smallest-difference-between-two-arrays"></a>
### P35 🟢 দুটি অ্যারের মধ্যে ক্ষুদ্রতম পার্থক্য
📄 `solutions/p35_smallest_difference.c`

<a id="p36--reverse-pairs-i--j-and-ai--2aj"></a>
### P36 🔴 Reverse pairs (i < j আর a[i] > 2·a[j])
<details><summary>ইঙ্গিত</summary>

আবার merge sort। দুটি sorted অর্ধেক merge-এর আগে two-pointer পাসে জোড়া গোনো। 2·a[j] `long long`-এ বের করো।
</details>

📄 `solutions/p36_reverse_pairs.c`

### P37 🟡 Pancake sorting
শুধু একটি অপারেশন চলে: prefix উল্টানো। সর্বোচ্চ 2n-টি flip ব্যবহার করো।

📄 `solutions/p37_pancake_sort.c`

<a id="p38--minimum-swaps-to-sort"></a>
### P38 🔴 Sort করতে ন্যূনতম অদলবদল
<details><summary>ইঙ্গিত</summary>

প্রতিটি উপাদানকে তার sorted অবস্থানে map করো। এতে cycle-এর একটি বিন্যাস তৈরি হয়, আর দৈর্ঘ্য L-এর cycle-এ L − 1টি অদলবদল লাগে।
</details>

📄 `solutions/p38_min_swaps_to_sort.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30+ সমাধান করো, তারপর **Phase 6 — Linked Lists**-এ যাও।
