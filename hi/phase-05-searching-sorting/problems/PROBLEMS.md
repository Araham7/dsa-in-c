# Phase 5 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. Binary search प्रश्नों के लिए, पहले वह **हाँ/नहीं प्रश्न** लिखें जो
   `no no no … yes yes yes` बन जाता है। फिर binary search अपने आप लिख जाता है।
2. Sorting प्रश्नों के लिए, शुरू में तय करें कि आपको **stability**, **in-place** sorting, या **O(n)** चाहिए।
3. `../solutions/` का हर समाधान random इनपुट पर brute force या `qsort` से जाँचा जाता है,
   `sort_check.h` के generator का उपयोग करके। अपने वाले के साथ भी यही करें।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. ऐरे पर binary search | 1 – 12 |
| B. उत्तर पर binary search | 13 – 18 |
| C. Sorts लागू करना और इस्तेमाल करना | 19 – 28 |
| D. Sorting के उपयोग | 29 – 38 |

```mermaid
flowchart TD
    A["searching / sorting प्रश्न"] --> B{"क्या डेटा sorted है,<br/>या मैं उसे sort कर सकता हूँ?"}
    B -- "sorted" --> C{"मान खोज रहे हैं<br/>या एक सीमा?"}
    C -- "मान" --> D["प्रसिद्ध binary search"]
    C -- "first / last / count" --> E["lower_bound / upper_bound"]
    B -- "sorted नहीं, पर उत्तर<br/>monotone हैं" --> F["उत्तर पर binary search<br/>+ greedy feasibility जाँच"]
    B -- "एक क्रम चाहिए" --> G{"विशेष बनावट?"}
    G -- "छोटी पूर्णांक keys" --> H["counting / radix sort"]
    G -- "आधों के पार जोड़ी गिनती चाहिए" --> I["merge sort + counting"]
    G -- "सिर्फ़ k-वाँ तत्व" --> J["quickselect"]
    G -- "custom क्रम" --> K["comparator के साथ qsort"]
```

---

<a id="a-binary-search-on-arrays"></a>
## A. ऐरे पर binary search

<a id="p01--first-and-last-position-of-a-key"></a>
### P01 🟢 Key का पहला और आख़िरी स्थान
`[5,7,7,8,8,10], 8 → [3,4]`

<details><summary>संकेत</summary>lower_bound पहला स्थान देता है, और upper_bound − 1 आख़िरी।</details>

📄 `solutions/p01_first_last_position.c`

<a id="p02--search-insert-position"></a>
### P02 🟢 Search insert स्थान
📄 `solutions/p02_search_insert.c`

<a id="p03--count-the-occurrences-of-a-key-and-the-elements-within-a-value-range"></a>
### P03 🟢 Key की घटनाएँ गिनें, और एक मान रेंज के अंदर के तत्व
<details><summary>संकेत</summary>count = upper_bound − lower_bound</details>

📄 `solutions/p03_count_occurrences.c`

<a id="p04--search-in-a-rotated-sorted-array-distinct-values"></a>
### P04 🟡 Rotated sorted ऐरे में खोज (अलग मान)
<details><summary>संकेत</summary>mid के आसपास एक आधा हमेशा sorted है। जाँचें key उस आधे की रेंज में है या नहीं।</details>

📄 `solutions/p04_search_rotated.c`

<a id="p05--minimum-of-a-rotated-array-with-duplicates"></a>
### P05 🔴 डुप्लिकेट के साथ rotated ऐरे का न्यूनतम
`[3,1,3,3,3] → 1`

<details><summary>संकेत</summary>

जब `a[mid] == a[hi]` हो तो आप नहीं बता सकते न्यूनतम किस ओर है, इसलिए बस `hi--` करें। सबसे बुरा मामला O(n) हो जाता है, जो यहाँ अपरिहार्य है।
</details>

📄 `solutions/p05_min_rotated_duplicates.c`

<a id="p06--find-a-peak-element"></a>
### P06 🟡 Peak तत्व खोजें
<details><summary>संकेत</summary>अगर <code>a[mid] &lt; a[mid+1]</code> तो आप चढ़ाई पर चल रहे हैं, इसलिए दाईं ओर एक peak है।</details>

📄 `solutions/p06_peak_element.c`

<a id="p07--search-a-fully-sorted-2d-matrix"></a>
### P07 🟢 पूरी तरह sorted 2D मैट्रिक्स में खोज
<details><summary>संकेत</summary>इसे एक flat ऐरे मानें: index k cell <code>(k / C, k % C)</code> है।</details>

📄 `solutions/p07_search_2d_matrix.c`

<a id="p08--single-element-in-a-sorted-array-where-every-other-value-appears-twice-in-olog-n"></a>
### P08 🟡 Sorted ऐरे में अकेला तत्व जहाँ बाकी हर मान दो बार आता है, O(log n) में
<details><summary>संकेत</summary>

अकेले तत्व से पहले, हर जोड़ी सम index पर शुरू होती है। mid को सम बनाएँ और जाँचें `a[mid] == a[mid+1]` है या नहीं।
</details>

📄 `solutions/p08_single_in_sorted_pairs.c`

<a id="p09--k-th-missing-positive-number"></a>
### P09 🟡 k-वीं अनुपस्थित धनात्मक संख्या
`[2,3,4,7,11], k=5 → 9`

<details><summary>संकेत</summary>Index i से पहले अनुपस्थित मानों की संख्या <code>a[i] − (i+1)</code> है, और यह कभी घटती नहीं।</details>

📄 `solutions/p09_kth_missing_positive.c`

<a id="p10--median-of-two-sorted-arrays-in-olog-minn-m"></a>
### P10 🔴 O(log min(n, m)) में दो sorted ऐरे का median
<details><summary>संकेत</summary>

i पर binary search करें, यानी बाएँ आधे के लिए छोटे ऐरे से लिए गए तत्वों की संख्या, j = half − i के साथ। Split मान्य है जब A[i−1] ≤ B[j] और B[j−1] ≤ A[i]।
</details>

📄 `solutions/p10_median_two_sorted.c`

<a id="p11--find-a-value-in-a-mountain-array-smallest-index"></a>
### P11 🟡 Mountain ऐरे में मान खोजें (सबसे छोटा index)
<details><summary>संकेत</summary>पहले peak खोजें, फिर चढ़ती ओर binary search, फिर उतरती ओर तुलनाएँ पलटकर।</details>

📄 `solutions/p11_mountain_array.c`

<a id="p12--integer-k-th-root-of-x--10¹⁸"></a>
### P12 🟡 x ≤ 10¹⁸ का पूर्णांक k-वाँ मूल
<details><summary>संकेत</summary>r पर binary search इस्तेमाल करें। rᵏ चरण दर चरण निकालें, जैसे ही गुणनफल x से बड़ा हो रुक जाएँ, ताकि कभी overflow न हो।</details>

📄 `solutions/p12_nth_root.c`

---

<a id="b-binary-search-on-the-answer"></a>
## B. उत्तर पर binary search

<a id="p13--koko-eating-bananas"></a>
### P13 🟡 Koko केले खाती है
सबसे कम खाने की गति खोजें जो h घंटे में सभी ढेर ख़त्म कर दे।

<details><summary>संकेत</summary>hours(speed) = Σ ⌈pile / speed⌉, जो गति बढ़ने पर छोटा होता है।</details>

📄 `solutions/p13_koko_bananas.c`

<a id="p14--ship-packages-within-d-days"></a>
### P14 🟡 D दिन में packages ship करें
📄 `solutions/p14_ship_within_days.c`

### P15 🔴 Aggressive cows
k गायों को stalls में ऐसे रखें कि किसी भी दो के बीच की न्यूनतम दूरी जितनी हो सके बड़ी हो।

<details><summary>संकेत</summary>

यह "न्यूनतम को अधिकतम करें" है। अंतर g को greedily जाँचें: stalls sort करें, पहली गाय पहले stall पर, और हर अगली गाय पहले stall ≥ last + g पर। काम करने वाला **आख़िरी** g खोजें।
</details>

📄 `solutions/p15_aggressive_cows.c`

### P16 🔴 Book allocation / split array largest sum
<details><summary>संकेत</summary>

सीमा L को greedily जाँचें: गिनें कितने हिस्से चाहिए जब हर हिस्से का योग ≤ L रहे। सबसे छोटा L खोजें जिसे ≤ m हिस्से चाहिए।
</details>

📄 `solutions/p16_book_allocation.c`

<a id="p17--minimum-days-to-make-m-bouquets"></a>
### P17 🟡 m bouquets बनाने के न्यूनतम दिन
📄 `solutions/p17_bouquets.c`

<a id="p18--k-th-smallest-element-in-a-row--and-column-sorted-matrix"></a>
### P18 🔴 Row- और column-sorted मैट्रिक्स में k-वाँ सबसे छोटा तत्व
<details><summary>संकेत</summary>

**मान** v पर binary search करें। ≤ v तत्व गिनना नीचे-बाएँ कोने से staircase walk से O(n) लेता है।
</details>

📄 `solutions/p18_kth_smallest_matrix.c`

---

<a id="c-implementing-and-using-sorts"></a>
## C. Sorts लागू करना और इस्तेमाल करना

<a id="p19--bubble-sort-count-the-passes-and-swaps"></a>
### P19 🟢 Bubble sort: पास और स्वैप गिनें
दिखाएँ कि स्वैप की संख्या inversions की संख्या के बराबर है।

📄 `solutions/p19_bubble_passes.c`

<a id="p20--sort-a-k-sorted-array"></a>
### P20 🟡 k-sorted ऐरे sort करें
हर तत्व अपने sorted स्थान से अधिकतम k स्थान दूर है।

<details><summary>संकेत</summary>

Insertion sort हर तत्व को अधिकतम k कदम हिलाता है, इसलिए यह O(nk) में चलता है। Phase 9 heap के साथ O(n log k) समाधान दिखाता है।
</details>

📄 `solutions/p20_k_sorted_insertion.c`

<a id="p21--a-generic-stable-merge-sort-plus-multi-key-sorting"></a>
### P21 🟡 एक generic stable merge sort, और multi-key sorting
<details><summary>संकेत</summary>

इसे qsort जैसी signature के साथ लिखें। दाएँ आधे से सिर्फ़ तब लें जब वह **सख़्ती से** छोटा हो। पहले minor key से sort करें, फिर major key से।
</details>

📄 `solutions/p21_stable_merge_sort_structs.c`

<a id="p22--count-inversions-in-on-log-n"></a>
### P22 🟡 O(n log n) में inversions गिनें
📄 `solutions/p22_count_inversions.c`

<a id="p23--merge-k-sorted-arrays"></a>
### P23 🟡 k sorted ऐरे merge करें
<details><summary>संकेत</summary>ऐरे को जोड़ियों में merge करें, divide-and-conquer शैली में। यह O(N log k) है।</details>

📄 `solutions/p23_merge_k_sorted.c`

<a id="p24--quick-sort-without-recursion"></a>
### P24 🔴 बिना recursion के quick sort
स्पष्ट stack, median-of-three pivot, और छोटी रेंज के लिए insertion sort इस्तेमाल करें।

<details><summary>संकेत</summary>बड़े हिस्से को stack पर push करें और छोटे पर लूप। तब stack depth O(log n) रहती है।</details>

📄 `solutions/p24_iterative_quicksort.c`

<a id="p25--k-th-largest-element-quickselect-and-the-top-k"></a>
### P25 🟡 k-वाँ सबसे बड़ा तत्व (quickselect), और top k
📄 `solutions/p25_kth_largest_quickselect.c`

<a id="p26--sort-by-frequency"></a>
### P26 🟡 आवृत्ति से sort
ज़्यादा आवृत्ति पहले, और बराबरी पर छोटा मान पहले।

📄 `solutions/p26_sort_by_frequency.c`

<a id="p27--counting-sort-for-characters-and-a-stable-sort-of-records-by-grade"></a>
### P27 🟢 अक्षरों के लिए counting sort, और grade से records का stable sort
📄 `solutions/p27_counting_sort_string.c`

<a id="p28--radix-sort-for-fixed-length-strings"></a>
### P28 🟡 निश्चित-लंबाई स्ट्रिंग के लिए radix sort
📄 `solutions/p28_radix_strings.c`

---

<a id="d-sorting-applications"></a>
## D. Sorting के उपयोग

<a id="p29--largest-number-from-an-array"></a>
### P29 🟡 ऐरे से सबसे बड़ी संख्या
`[3,30,34,5,9] → "9534330"`

<details><summary>संकेत</summary>x को y से पहले रखें अगर स्ट्रिंग <code>xy</code> > <code>yx</code>। सभी शून्य वाले उत्तर से सावधान।</details>

📄 `solutions/p29_largest_number.c`

<a id="p30--minimum-number-of-railway-platforms"></a>
### P30 🟡 रेलवे प्लेटफ़ॉर्म की न्यूनतम संख्या
<details><summary>संकेत</summary>

आगमन और प्रस्थान समय अलग-अलग sort करें, फिर two pointers से घूमें। प्रस्थान वाले मिनट पर ही आगमन को भी प्लेटफ़ॉर्म चाहिए।
</details>

📄 `solutions/p30_min_platforms.c`

<a id="p31--relative-sort-array"></a>
### P31 🟢 Relative sort ऐरे
तत्वों को दूसरे ऐरे में दिए क्रम में रखें, और बाकी को अंत में बढ़ते क्रम में।

📄 `solutions/p31_relative_sort.c`

<a id="p32--h-index-sorting-version-and-on-counting-version"></a>
### P32 🟡 H-index (sorting संस्करण और O(n) counting संस्करण)
📄 `solutions/p32_h_index.c`

<a id="p33--maximum-gap-in-on"></a>
### P33 🔴 O(n) में अधिकतम अंतर
<details><summary>संकेत</summary>

Pigeonhole: आकार ⌈(max−min)/(n−1)⌉ की buckets इस्तेमाल करें। सबसे बड़ा अंतर हमेशा buckets के बीच होता है, इसलिए हर bucket का सिर्फ़ min और max रखें।
</details>

📄 `solutions/p33_maximum_gap.c`

<a id="p34--count-the-unique-pairs-with-difference-k"></a>
### P34 🟡 अंतर k वाली अद्वितीय जोड़ियाँ गिनें
📄 `solutions/p34_pairs_with_difference.c`

<a id="p35--smallest-difference-between-two-arrays"></a>
### P35 🟢 दो ऐरे के बीच सबसे छोटा अंतर
📄 `solutions/p35_smallest_difference.c`

<a id="p36--reverse-pairs-i--j-and-ai--2aj"></a>
### P36 🔴 Reverse pairs (i < j और a[i] > 2·a[j])
<details><summary>संकेत</summary>

फिर से merge sort। दो sorted आधे merge करने से पहले, two-pointer पास से जोड़ियाँ गिनें। 2·a[j] को `long long` में निकालें।
</details>

📄 `solutions/p36_reverse_pairs.c`

### P37 🟡 Pancake sorting
सिर्फ़ एक ऑपरेशन अनुमत है: prefix उलटना। अधिकतम 2n flips इस्तेमाल करें।

📄 `solutions/p37_pancake_sort.c`

<a id="p38--minimum-swaps-to-sort"></a>
### P38 🔴 Sort करने के लिए न्यूनतम स्वैप
<details><summary>संकेत</summary>

हर तत्व को उसके sorted स्थान से map करें। इससे cycles वाला एक क्रमचय बनता है, और लंबाई L की cycle को L − 1 स्वैप चाहिए।
</details>

📄 `solutions/p38_min_swaps_to_sort.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30+ हल करें, फिर **Phase 6 — Linked Lists** पर जाएँ।
