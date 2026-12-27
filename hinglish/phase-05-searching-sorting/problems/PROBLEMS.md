# Phase 5 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Binary search problems ke liye, pehle woh **haan/nahi sawaal** likho jo
   `no no no … yes yes yes` ban jaata hai. Phir binary search apne aap likh jaata hai.
2. Sorting problems ke liye, shuru mein tay karo ki aapko **stability**, **in-place** sorting, ya **O(n)** chahiye.
3. `../solutions/` ka har solution random inputs par brute force ya `qsort` se check hota hai,
   `sort_check.h` ke generator ka use karke. Apne wale ke saath bhi yahi karo.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Arrays par binary search | 1 – 12 |
| B. Answer par binary search | 13 – 18 |
| C. Sorts implement aur use karna | 19 – 28 |
| D. Sorting ke upyog | 29 – 38 |

```mermaid
flowchart TD
    A["searching / sorting problem"] --> B{"kya data sorted hai,<br/>ya main use sort kar sakta hoon?"}
    B -- "sorted" --> C{"value dhoondh rahe ho<br/>ya ek seema?"}
    C -- "value" --> D["classic binary search"]
    C -- "first / last / count" --> E["lower_bound / upper_bound"]
    B -- "sorted nahi, par jawab<br/>monotone hain" --> F["answer par binary search<br/>+ greedy feasibility check"]
    B -- "ek kram chahiye" --> G{"khaas banawat?"}
    G -- "chhoti integer keys" --> H["counting / radix sort"]
    G -- "aadhon ke paar jodi ginti chahiye" --> I["merge sort + counting"]
    G -- "sirf k-th element" --> J["quickselect"]
    G -- "custom kram" --> K["comparator ke saath qsort"]
```

---

<a id="a-binary-search-on-arrays"></a>
## A. Arrays par binary search

<a id="p01--first-and-last-position-of-a-key"></a>
### P01 🟢 Key ki pehli aur aakhri position
`[5,7,7,8,8,10], 8 → [3,4]`

<details><summary>Hint</summary>lower_bound pehli position deta hai, aur upper_bound − 1 aakhri.</details>

📄 `solutions/p01_first_last_position.c`

### P02 🟢 Search insert position
📄 `solutions/p02_search_insert.c`

<a id="p03--count-the-occurrences-of-a-key-and-the-elements-within-a-value-range"></a>
### P03 🟢 Key ki ghatnaayein gino, aur ek value range ke andar ke elements
<details><summary>Hint</summary>count = upper_bound − lower_bound</details>

📄 `solutions/p03_count_occurrences.c`

<a id="p04--search-in-a-rotated-sorted-array-distinct-values"></a>
### P04 🟡 Rotated sorted array mein search (alag values)
<details><summary>Hint</summary>mid ke aas-paas ek aadha hamesha sorted hai. Check karo key us aadhe ki range mein hai ya nahi.</details>

📄 `solutions/p04_search_rotated.c`

<a id="p05--minimum-of-a-rotated-array-with-duplicates"></a>
### P05 🔴 Duplicates ke saath rotated array ka minimum
`[3,1,3,3,3] → 1`

<details><summary>Hint</summary>

Jab `a[mid] == a[hi]` ho to aap nahi bata sakte minimum kis side hai, isliye bas `hi--` karo. Worst case O(n) ho jaata hai, jo yahan avashyambhavi hai.
</details>

📄 `solutions/p05_min_rotated_duplicates.c`

<a id="p06--find-a-peak-element"></a>
### P06 🟡 Peak element dhoondho
<details><summary>Hint</summary>Agar <code>a[mid] &lt; a[mid+1]</code> to aap chadhaai par chal rahe ho, isliye right mein ek peak hai.</details>

📄 `solutions/p06_peak_element.c`

<a id="p07--search-a-fully-sorted-2d-matrix"></a>
### P07 🟢 Poori tarah sorted 2D matrix mein search
<details><summary>Hint</summary>Ise ek flat array maano: index k cell <code>(k / C, k % C)</code> hai.</details>

📄 `solutions/p07_search_2d_matrix.c`

<a id="p08--single-element-in-a-sorted-array-where-every-other-value-appears-twice-in-olog-n"></a>
### P08 🟡 Sorted array mein akela element jahan baaki har value do baar aati hai, O(log n) mein
<details><summary>Hint</summary>

Akele element se pehle, har jodi even index par shuru hoti hai. mid ko even banao aur check karo `a[mid] == a[mid+1]` hai ya nahi.
</details>

📄 `solutions/p08_single_in_sorted_pairs.c`

<a id="p09--k-th-missing-positive-number"></a>
### P09 🟡 k-th gayab positive number
`[2,3,4,7,11], k=5 → 9`

<details><summary>Hint</summary>Index i se pehle gayab values ki sankhya <code>a[i] − (i+1)</code> hai, aur ye kabhi ghatti nahi.</details>

📄 `solutions/p09_kth_missing_positive.c`

<a id="p10--median-of-two-sorted-arrays-in-olog-minn-m"></a>
### P10 🔴 O(log min(n, m)) mein do sorted arrays ka median
<details><summary>Hint</summary>

i par binary search karo, yaani left aadhe ke liye chhote array se liye gaye elements ki sankhya, j = half − i ke saath. Split valid hai jab A[i−1] ≤ B[j] aur B[j−1] ≤ A[i].
</details>

📄 `solutions/p10_median_two_sorted.c`

<a id="p11--find-a-value-in-a-mountain-array-smallest-index"></a>
### P11 🟡 Mountain array mein value dhoondho (sabse chhota index)
<details><summary>Hint</summary>Pehle peak dhoondho, phir chadhti side par binary search, phir utarti side par comparisons palatkar.</details>

📄 `solutions/p11_mountain_array.c`

<a id="p12--integer-k-th-root-of-x--10¹⁸"></a>
### P12 🟡 x ≤ 10¹⁸ ka integer k-th root
<details><summary>Hint</summary>r par binary search use karo. rᵏ step dar step nikaalo, jaise hi product x se bada ho ruk jao, taaki kabhi overflow na ho.</details>

📄 `solutions/p12_nth_root.c`

---

<a id="b-binary-search-on-the-answer"></a>
## B. Answer par binary search

<a id="p13--koko-eating-bananas"></a>
### P13 🟡 Koko kele khaati hai
Sabse kam khaane ki speed dhoondho jo h ghante mein saare dher khatam kar de.

<details><summary>Hint</summary>hours(speed) = Σ ⌈pile / speed⌉, jo speed badhne par chhota hota hai.</details>

📄 `solutions/p13_koko_bananas.c`

<a id="p14--ship-packages-within-d-days"></a>
### P14 🟡 D din mein packages ship karo
📄 `solutions/p14_ship_within_days.c`

### P15 🔴 Aggressive cows
k gaayon ko stalls mein aise rakho ki kisi bhi do ke beech ki minimum doori jitni ho sake badi ho.

<details><summary>Hint</summary>

Ye "minimum ko maximise karo" hai. Gap g ko greedily test karo: stalls sort karo, pehli gaay pehle stall par, aur har agli gaay pehle stall ≥ last + g par. Kaam karne wala **aakhri** g dhoondho.
</details>

📄 `solutions/p15_aggressive_cows.c`

### P16 🔴 Book allocation / split array largest sum
<details><summary>Hint</summary>

Seema L ko greedily test karo: gino kitne hisse chahiye jab har hisse ka jod ≤ L rahe. Sabse chhota L dhoondho jise ≤ m hisse chahiye.
</details>

📄 `solutions/p16_book_allocation.c`

<a id="p17--minimum-days-to-make-m-bouquets"></a>
### P17 🟡 m bouquets banane ke kam se kam din
📄 `solutions/p17_bouquets.c`

<a id="p18--k-th-smallest-element-in-a-row--and-column-sorted-matrix"></a>
### P18 🔴 Row- aur column-sorted matrix mein k-th sabse chhota element
<details><summary>Hint</summary>

**Value** v par binary search karo. ≤ v elements ginna neeche-baaye kone se staircase walk se O(n) leta hai.
</details>

📄 `solutions/p18_kth_smallest_matrix.c`

---

<a id="c-implementing-and-using-sorts"></a>
## C. Sorts implement aur use karna

<a id="p19--bubble-sort-count-the-passes-and-swaps"></a>
### P19 🟢 Bubble sort: passes aur swaps gino
Dikhao ki swaps ki sankhya inversions ki sankhya ke barabar hai.

📄 `solutions/p19_bubble_passes.c`

<a id="p20--sort-a-k-sorted-array"></a>
### P20 🟡 k-sorted array sort karo
Har element apni sorted position se zyada se zyada k positions door hai.

<details><summary>Hint</summary>

Insertion sort har element ko zyada se zyada k steps hilata hai, isliye ye O(nk) mein chalta hai. Phase 9 heap ke saath O(n log k) solution dikhata hai.
</details>

📄 `solutions/p20_k_sorted_insertion.c`

<a id="p21--a-generic-stable-merge-sort-plus-multi-key-sorting"></a>
### P21 🟡 Ek generic stable merge sort, plus multi-key sorting
<details><summary>Hint</summary>

Ise qsort jaisi signature ke saath likho. Right aadhe se sirf tab lo jab woh **sakhti se** chhota ho. Pehle minor key se sort karo, phir major key se.
</details>

📄 `solutions/p21_stable_merge_sort_structs.c`

<a id="p22--count-inversions-in-on-log-n"></a>
### P22 🟡 O(n log n) mein inversions gino
📄 `solutions/p22_count_inversions.c`

<a id="p23--merge-k-sorted-arrays"></a>
### P23 🟡 k sorted arrays merge karo
<details><summary>Hint</summary>Arrays ko jodiyon mein merge karo, divide-and-conquer style. Ye O(N log k) hai.</details>

📄 `solutions/p23_merge_k_sorted.c`

<a id="p24--quick-sort-without-recursion"></a>
### P24 🔴 Bina recursion ke quick sort
Explicit stack, median-of-three pivot, aur chhoti ranges ke liye insertion sort use karo.

<details><summary>Hint</summary>Bade hisse ko stack par push karo aur chhote par loop. Tab stack depth O(log n) rehti hai.</details>

📄 `solutions/p24_iterative_quicksort.c`

<a id="p25--k-th-largest-element-quickselect-and-the-top-k"></a>
### P25 🟡 k-th sabse bada element (quickselect), aur top k
📄 `solutions/p25_kth_largest_quickselect.c`

<a id="p26--sort-by-frequency"></a>
### P26 🟡 Frequency se sort
Zyada frequency pehle, aur barabari par chhoti value pehle.

📄 `solutions/p26_sort_by_frequency.c`

<a id="p27--counting-sort-for-characters-and-a-stable-sort-of-records-by-grade"></a>
### P27 🟢 Characters ke liye counting sort, aur grade se records ka stable sort
📄 `solutions/p27_counting_sort_string.c`

<a id="p28--radix-sort-for-fixed-length-strings"></a>
### P28 🟡 Fixed-length strings ke liye radix sort
📄 `solutions/p28_radix_strings.c`

---

<a id="d-sorting-applications"></a>
## D. Sorting ke upyog

<a id="p29--largest-number-from-an-array"></a>
### P29 🟡 Array se sabse bada number
`[3,30,34,5,9] → "9534330"`

<details><summary>Hint</summary>x ko y se pehle rakho agar string <code>xy</code> > <code>yx</code>. Saare zeros wale jawab se saavdhaan.</details>

📄 `solutions/p29_largest_number.c`

<a id="p30--minimum-number-of-railway-platforms"></a>
### P30 🟡 Railway platforms ki kam se kam sankhya
<details><summary>Hint</summary>

Aagman aur prasthaan samay alag-alag sort karo, phir two pointers se ghoomo. Prasthaan wale minute par hi aagman ko bhi platform chahiye.
</details>

📄 `solutions/p30_min_platforms.c`

### P31 🟢 Relative sort array
Elements ko doosre array mein diye kram mein rakho, aur baaki ko aakhir mein badhte kram mein.

📄 `solutions/p31_relative_sort.c`

<a id="p32--h-index-sorting-version-and-on-counting-version"></a>
### P32 🟡 H-index (sorting version aur O(n) counting version)
📄 `solutions/p32_h_index.c`

<a id="p33--maximum-gap-in-on"></a>
### P33 🔴 O(n) mein maximum gap
<details><summary>Hint</summary>

Pigeonhole: size ⌈(max−min)/(n−1)⌉ ki buckets use karo. Sabse bada gap hamesha buckets ke beech hota hai, isliye har bucket ka sirf min aur max rakho.
</details>

📄 `solutions/p33_maximum_gap.c`

<a id="p34--count-the-unique-pairs-with-difference-k"></a>
### P34 🟡 Antar k wali unique jodiyan gino
📄 `solutions/p34_pairs_with_difference.c`

<a id="p35--smallest-difference-between-two-arrays"></a>
### P35 🟢 Do arrays ke beech sabse chhota antar
📄 `solutions/p35_smallest_difference.c`

<a id="p36--reverse-pairs-i--j-and-ai--2aj"></a>
### P36 🔴 Reverse pairs (i < j aur a[i] > 2·a[j])
<details><summary>Hint</summary>

Phir se merge sort. Do sorted aadhe merge karne se pehle, two-pointer pass se jodiyan gino. 2·a[j] ko `long long` mein nikaalo.
</details>

📄 `solutions/p36_reverse_pairs.c`

### P37 🟡 Pancake sorting
Sirf ek operation allowed hai: prefix ulatna. Zyada se zyada 2n flips use karo.

📄 `solutions/p37_pancake_sort.c`

<a id="p38--minimum-swaps-to-sort"></a>
### P38 🔴 Sort karne ke liye kam se kam swaps
<details><summary>Hint</summary>

Har element ko uski sorted position se map karo. Isse cycles wala ek permutation banta hai, aur length L ki cycle ko L − 1 swaps chahiye.
</details>

📄 `solutions/p38_min_swaps_to_sort.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30+ hal karo, phir **Phase 6 — Linked Lists** par jao.
