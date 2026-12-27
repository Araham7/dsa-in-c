# Phase 5 — Searching और Sorting

> **इस फ़ेज़ का लक्ष्य:** binary search के सभी रूपों में माहिर होना ("उत्तर पर
> binary search" समेत), और हर ज़रूरी sorting एल्गोरिदम समझना: वह कैसे काम करता है, उसकी लागत, वह
> stable या in place है या नहीं, और उसे कब चुनें। Sorting + binary search मिलकर असली समस्याओं का
> बहुत बड़ा हिस्सा हल करते हैं।
>
> **अनुमानित समय:** 2 सप्ताह
>
> **पूर्व-आवश्यकताएँ:** Phase 1 (complexity, Master Theorem), Phase 3 (two pointers, Dutch flag),
> Phase 4 (recursion, divide and conquer)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-05-searching-sorting/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 19 उदाहरण प्रोग्राम + sort_check.h (परीक्षण सहायक)
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान, brute force / qsort से जाँचे
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — Searching**
1. [Linear search](#1-linear-search)
2. [Binary search: विचार](#2-binary-search)
3. [बिना bugs के binary search लिखना](#3-writing-binary-search-without-bugs)
4. [Lower bound और upper bound](#4-lower-bound-and-upper-bound)
5. [बदले हुए ऐरे पर binary search](#5-binary-search-on-modified-arrays)
6. [उत्तर पर binary search](#6-binary-search-on-the-answer)
7. [दूसरी searches](#7-other-searches)

**भाग B — Sorting**

8. [Sorting की शब्दावली](#8-sorting-vocabulary)
9. [Bubble sort](#9-bubble-sort)
10. [Selection sort](#10-selection-sort)
11. [Insertion sort](#11-insertion-sort)
12. [Shell sort](#12-shell-sort)
13. [Merge sort](#13-merge-sort)
14. [Quick sort](#14-quick-sort)
15. [Quickselect](#15-quickselect)
16. [Heap sort](#16-heap-sort)
17. [Comparison sorts n log n को क्यों नहीं हरा सकते](#17-the-n-log-n-lower-bound)
18. [Counting, radix और bucket sort](#18-non-comparison-sorts)
19. [व्यवहार में stability](#19-stability)
20. [Sort चुनना](#20-choosing-a-sort)
21. [C में qsort और bsearch](#21-qsort-and-bsearch)
22. [Phase 5 जाँच-सूची](#22-phase-5-checklist)

---

# भाग A — Searching

## 1. Linear search

📄 उदाहरण: `examples/01_linear_search.c`

हर तत्व एक-एक करके जाँचें: **O(n)**। यह **किसी भी** डेटा पर काम करता है (unsorted ऐरे, linked lists),
इसीलिए जब कुछ बेहतर न हो तो यही default है।

> 🏠 **असल ज़िंदगी का उदाहरण:** रेलवे स्टेशन की भीड़ में अपने दोस्त का चेहरा खोजना। भीड़ में कोई क्रम
> नहीं, इसलिए आपको लोगों को एक-एक करके देखना पड़ता है।

**Sentinel तरकीब:** key को अंत में एक अतिरिक्त जगह में रखें। तब लूप का रुकना पक्का है, इसलिए उसे
`i < n` जाँच की ज़रूरत नहीं: हर चरण पर दो की बजाय एक तुलना।

---

## 2. Binary search

📄 उदाहरण: `examples/02_binary_search_iterative.c`

**Sorted** ऐरे के लिए: बीच का तत्व देखें और वह आधा फेंक दें जिसमें key नहीं हो सकती।

> 🏠 **असल ज़िंदगी का उदाहरण:** छपे शब्दकोश में एक शब्द खोजना। आप उसे बीच के पास खोलते हैं, "M" देखते हैं,
> और जानते हैं "Python" दाएँ आधे में होगा। आप बायाँ आधा कभी पढ़ते ही नहीं। 1,000-पेज के शब्दकोश
> को अधिकतम 10 बार ऐसे खोलना पड़ता है।

```mermaid
flowchart TD
    A["lo = 0, hi = n − 1"] --> B{"lo ≤ hi ?"}
    B -- नहीं --> N["नहीं मिला"]
    B -- हाँ --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"a[mid] की key से तुलना करें"}
    D -- "बराबर" --> F["mid पर मिला"]
    D -- "a[mid] छोटा" --> G["lo = mid + 1<br/>(key दाईं ओर है)"] --> B
    D -- "a[mid] बड़ा" --> H["hi = mid − 1<br/>(key बाईं ओर है)"] --> B
```

```
a = [2 5 8 12 16 23 38 56 72 91], key = 23
lo=0 hi=9 mid=4 (16) < 23 → lo = 5
lo=5 hi=9 mid=7 (56) > 23 → hi = 6
lo=5 hi=6 mid=5 (23) मिल गया
```

रेंज हर चरण आधी होती है, इसलिए binary search अधिकतम ⌊log₂ n⌋ + 1 तुलनाएँ करता है: **दस लाख तत्वों के लिए 21**।

---

<a id="3-writing-binary-search-without-bugs"></a>
## 3. बिना bugs के binary search लिखना

Binary search off-by-one bugs के लिए प्रसिद्ध है। हर निर्णय सोच-समझकर लें:

**1. Invariant बताएँ।** यह वह वादा है जो हर iteration निभाती है। प्रसिद्ध खोज के लिए यह है:
*"अगर key मौजूद है, तो वह a[lo..hi] में है"*। हर अपडेट को यह वादा निभाना चाहिए।

**2. एक रेंज शैली चुनें और उसी पर टिके रहें:**

| शैली | रेंज | लूप | घटाना |
|-------|-------|------|-----------|
| बंद | [lo, hi] | `while (lo <= hi)` | `lo = mid + 1`, `hi = mid − 1` |
| अर्ध-खुला | [lo, hi) | `while (lo < hi)` | `lo = mid + 1`, `hi = mid` |

**3. mid सुरक्षित तरीके से निकालें:** `mid = lo + (hi − lo) / 2`। `(lo + hi) / 2` overflow होता है जब दोनों `INT_MAX` के पास हों।

**4. पक्का करें कि रेंज हमेशा घटे।** `lo = mid` (बिना +1) के साथ, आपको `mid = lo + (hi − lo + 1) / 2` चाहिए
(ऊपर की ओर गोल करें), वरना hi = lo + 1 होने पर `lo` अटक जाता है।

**5. Edge cases जाँचें:** ख़ाली ऐरे, एक तत्व, key सबसे छोटी, सबसे
बड़ी, पहला तत्व, आख़िरी तत्व, और डुप्लिकेट।

---

<a id="4-lower-bound-and-upper-bound"></a>
## 4. Lower bound और upper bound

📄 उदाहरण: `examples/03_lower_upper_bound.c`

सबसे काम की binary searches "मिल गया" पर नहीं रुकतीं। वे एक **सीमा** खोजती हैं:

| फ़ंक्शन | लौटाता है | [1 2 2 2 5 7], key 2 के लिए |
|----------|---------|--------------------------|
| `lower_bound(key)` | a[i] **≥** key वाला पहला index | 1 |
| `upper_bound(key)` | a[i] **>** key वाला पहला index | 4 |
| पहली घटना | lower_bound (अगर a[lb] == key) | 1 |
| आख़िरी घटना | upper_bound − 1 (अगर मेल खाए) | 3 |
| key की गिनती | upper_bound − lower_bound | 3 |
| insert स्थान (क्रम रखते हुए) | lower_bound | 1 |

ऐरे को "क्या a[i] ≥ key?" के **हाँ/नहीं उत्तरों** की एक पंक्ति समझें:

```
index:   0   1   2   3   4   5
a:       1   2   2   2   5   7
≥ 2 ?    no  YES YES YES YES YES     ← lower_bound finds the first YES
```

```c
int lower_bound(const int *a, int n, int key) {
    int lo = 0, hi = n;              // उत्तर n हो सकता है ("मौजूद नहीं, अंत में जाएगा")
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;   // mid एक "नहीं" है: उत्तर उसके बाद है
        else              hi = mid;       // mid एक "हाँ" है: वह उत्तर हो सकता है
    }
    return lo;
}
```

`upper_bound` वही है बस `<` की जगह `<=`।

> **सार्वभौमिक pattern:** जब भी आप किसी प्रश्न को ऐसे क्रम में बदल सकें जो
> **नहीं नहीं नहीं … हाँ हाँ हाँ** चले, binary search पहला "हाँ" O(log n) में खोज लेता है। खंड 5 और 6 यही एक विचार हैं।

---

<a id="5-binary-search-on-modified-arrays"></a>
## 5. बदले हुए ऐरे पर binary search

📄 उदाहरण: `examples/04_rotated_array.c`

**Rotated sorted ऐरे** `[4 5 6 7 0 1 2]`: इसे mid पर काटें, और **कम से कम एक आधा sorted है**।

```mermaid
flowchart TD
    A["mid = lo..hi का मध्य"] --> B{"a[mid] == key ?"}
    B -- हाँ --> F["मिल गया"]
    B -- नहीं --> C{"a[lo] ≤ a[mid] ?"}
    C -- "हाँ: बायाँ आधा sorted" --> D{"a[lo] ≤ key और key, a[mid] से कम ?"}
    D -- हाँ --> L["बाएँ खोजें: hi = mid − 1"]
    D -- नहीं --> R["दाएँ खोजें: lo = mid + 1"]
    C -- "नहीं: दायाँ आधा sorted" --> E{"a[mid], key से कम और key ≤ a[hi] ?"}
    E -- हाँ --> R
    E -- नहीं --> L
```

उसी "कौन-सा पक्ष फेंक सकता हूँ?" तर्क पर बने दूसरे रूप:

| प्रश्न | mid पर निर्णय |
|---------|-----------------|
| rotated ऐरे का न्यूनतम | a[mid] > a[hi] → न्यूनतम दाईं ओर है; वरना mid पर या बाईं ओर |
| peak तत्व | a[mid] < a[mid+1] → दाईं ओर एक peak है |
| जोड़ियों में अकेला तत्व | क्या mid सही जोड़ी में है? (indices 2k और 2k+1 में बराबर मान होने चाहिए) |
| 2D sorted मैट्रिक्स में खोज | उसे एक flat ऐरे मानें: index → (i / cols, i % cols) |
| mountain ऐरे | पहले peak खोजें, फिर हर ओर binary search |

---

<a id="6-binary-search-on-the-answer"></a>
## 6. उत्तर पर binary search

📄 उदाहरण: `examples/05_binary_search_on_answer.c`

कभी-कभी हम ऐरे के **अंदर** नहीं खोजते। हम **संभव उत्तरों** पर खोजते हैं, एक हाँ/नहीं
**feasibility test** इस्तेमाल करके जो **monotone** हो: एक बार हाँ कहे, तो हर बड़े मान के लिए हाँ कहता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** एक कूरियर कंपनी को पार्सल (क्रम में) 5 दिन में पहुँचाने हैं और उसे
> **सबसे छोटा ट्रक** चाहिए जो यह कर सके। ट्रक आकार जाँचना आसान है: पार्सल लोड करें जब तक अगला न समाए,
> फिर नया दिन शुरू करें, और दिन गिनें। बड़े ट्रक को कभी *ज़्यादा* दिन नहीं लगते। इसलिए हर
> आकार 1, 2, 3, … आज़माने की बजाय, ट्रक आकार पर binary search करें।

```
capacity :  10  11  12  13  14  15  16  17 ...
can ship?:  no  no  no  no  no  YES YES YES ...   ← binary search the first YES
```

```mermaid
flowchart TD
    A["lo = सबसे छोटा संभव उत्तर<br/>hi = सबसे बड़ा संभव उत्तर"] --> B{"lo, hi से कम ?"}
    B -- नहीं --> Z["उत्तर = lo"]
    B -- हाँ --> C["mid = lo + (hi − lo) / 2"]
    C --> D{"feasible(mid) ?"}
    D -- "हाँ" --> E["hi = mid<br/>(mid चलता है; शायद छोटा भी चले)"] --> B
    D -- "नहीं" --> F["lo = mid + 1<br/>(ज़्यादा चाहिए)"] --> B
```

**इन प्रश्नों को पहचानना:** "अधिकतम को न्यूनतम करें…", "न्यूनतम को अधिकतम करें…", "सबसे छोटा X जिसमें…",
और feasibility जाँच एक सरल greedy O(n) स्कैन होती है।

| प्रश्न | खोजा गया उत्तर | Feasibility test |
|---------|-----------------|------------------|
| D दिन में ship | क्षमता | greedy दिन गिनती ≤ D |
| Koko केले खाती है | खाने की गति | Σ ⌈pile/speed⌉ ≤ H |
| aggressive cows | न्यूनतम अंतर | क्या हम अंतर ≥ g के साथ k गायें रख सकते हैं? |
| book allocation / split array | हर छात्र के अधिकतम पेज | greedy split गिनती ≤ k |
| bouquets | दिनों की संख्या | पास-पास खिले फूल गिनें |
| sorted मैट्रिक्स में k-वाँ सबसे छोटा | एक मान | मान से ≤ तत्वों की गिनती ≥ k |

लागत: O(n · log(range))।

---

<a id="7-other-searches"></a>
## 7. दूसरी searches

📄 उदाहरण: `examples/06_other_searches.c`

| खोज | विचार | समय | कब इस्तेमाल करें |
|--------|------|------|----------|
| **Exponential** | 1, 2, 4, 8, … जाँचें जब तक key पार न हो, फिर binary search | O(log i) | आकार अज्ञात या अनंत; key आगे के पास |
| **Interpolation** | मान से स्थान का अनुमान: lo + (key−a[lo])·(hi−lo)/(a[hi]−a[lo]) | O(log log n) औसत, O(n) सबसे बुरा | समान रूप से वितरित मान |
| **Jump** | √n कदम कूदें, फिर पीछे स्कैन | O(√n) | पीछे जाना महँगा है (tapes, linked blocks) |
| **Ternary** | तीन में बाँटें, एक तिहाई फेंकें | O(log n) | **unimodal** फ़ंक्शन का max/min |

> 🏠 **Interpolation search का असल ज़िंदगी का उदाहरण:** शब्दकोश में "Zebra" खोजने के लिए आप उसे
> **अंत** के पास खोलते हैं, बीच में नहीं। आप मान से स्थान का अनुमान लगाते हैं।

उदाहरण में 1,000,000 बराबर दूरी वाले मानों पर मापा: interpolation search ने key **1 probe** में खोजी,
exponential search ने 27 में, और jump search ने 580 में।

---

# भाग B — Sorting

<a id="8-sorting-vocabulary"></a>
## 8. Sorting की शब्दावली

| शब्द | अर्थ |
|------|---------|
| **In place** | O(1) (या O(log n)) अतिरिक्त मेमोरी इस्तेमाल करता है |
| **Stable** | बराबर keys अपना मूल आपसी क्रम रखती हैं |
| **Adaptive** | लगभग sorted इनपुट पर तेज़ चलता है |
| **Comparison sort** | डेटा के बारे में सिर्फ़ दो तत्वों की तुलना करके जानता है |
| **Online** | वस्तुएँ आते ही sort कर सकता है (insertion sort) |
| **Inversion** | एक जोड़ी i < j जिसमें a[i] > a[j]; inversions की संख्या बताती है डेटा कितना unsorted है |

---

## 9. Bubble sort

📄 उदाहरण: `examples/07_elementary_sorts.c`

ऐरे में चलें और **पास-पास** के ग़लत क्रम वाले जोड़ों को स्वैप करें। पास k के बाद, k सबसे बड़े तत्व
अंत तक "बुलबुले" की तरह पहुँच जाते हैं। अगर किसी पास में कोई स्वैप न हो तो जल्दी रुकें।

> 🏠 **असल ज़िंदगी का उदाहरण:** फ़ोटो के लिए कतार में खड़े छात्र, जहाँ पड़ोसी जगह बदलते हैं अगर लंबा वाला
> बाईं ओर हो। पहले राउंड के बाद सबसे लंबा छात्र दाएँ सिरे तक खिसक जाता है।

```
pass 1: [5 1 4 2 8] → [1 5 4 2 8] → [1 4 5 2 8] → [1 4 2 5 8] → [1 4 2 5 8]   (8 अपनी जगह)
pass 2: [1 4 2 5 | 8] → [1 2 4 5 | 8]                                          (5 अपनी जगह)
pass 3: कोई स्वैप नहीं → रुकें
```

O(n²) सबसे बुरा/औसत, **O(n) सबसे अच्छा** (sorted इनपुट, early exit के साथ)। Stable, in place। ज़्यादातर पढ़ाने के काम का।

---

## 10. Selection sort

Unsorted हिस्से का **न्यूनतम** खोजें और उसे आगे स्वैप करें।

> 🏠 **असल ज़िंदगी का उदाहरण:** क्रिकेट कोच टीम का batting order बार-बार अगली जगह के लिए
> बचे हुए सबसे अच्छे बल्लेबाज़ को चुनकर बनाता है।

हमेशा n(n−1)/2 तुलनाएँ, sorted इनपुट पर भी, पर **अधिकतम n − 1 स्वैप**। काम का जब मेमोरी में लिखना
बहुत महँगा हो (flash memory, EEPROM)। Stable नहीं: लंबी दूरी का स्वैप किसी तत्व को उसके बराबर जुड़वाँ के ऊपर कुदा सकता है (उदाहरण 17)।

---

## 11. Insertion sort

अगला तत्व लें और उसे पहले से sorted हिस्से में उसकी जगह तक **बाएँ खिसकाएँ**।

> 🏠 **असल ज़िंदगी का उदाहरण:** हाथ में ताश के पत्ते sort करना। आप एक बार में एक पत्ता उठाते हैं और उसे
> पहले से पकड़े पत्तों में सही जगह डालते हैं।

```mermaid
flowchart TD
    A["i = 1"] --> B{"i, n से कम ?"}
    B -- नहीं --> Z["sorted"]
    B -- हाँ --> C["key = a[i], j = i − 1"]
    C --> D{"j ≥ 0 और a[j] > key ?"}
    D -- हाँ --> E["a[j+1] = a[j]<br/>(दाएँ खिसकाएँ), j−−"] --> D
    D -- नहीं --> F["a[j+1] = key<br/>i++"] --> B
```

| इनपुट | तुलनाएँ (n = 1000, मापी गईं) |
|-------|------------------------------|
| पहले से sorted | 999 → **O(n)** |
| random | ~249,550 ≈ n²/4 |
| उल्टा | 499,500 = n(n−1)/2 |

इसका running time O(n + inversions की संख्या) है, इसलिए यह **छोटे या लगभग-sorted ऐरे के लिए बेहतरीन** है। इसीलिए
असली libraries लगभग 16 या कम तत्वों के sub-arrays के लिए insertion sort पर switch करती हैं। Stable, in place, adaptive, online।

---

## 12. Shell sort

📄 उदाहरण: `examples/08_shell_sort.c`

Insertion sort धीमा है क्योंकि तत्व **एक-एक कदम** हिलते हैं। Shell sort पहले उन तत्वों पर insertion sort चलाता है
जो **gap** दूर हैं (जैसे 40, फिर 13, फिर 4, फिर 1), ताकि दूर के तत्व जल्दी कूद सकें। आख़िरी gap-1 पास
लगभग-sorted डेटा पर साधारण insertion sort है, जो तेज़ है।

Knuth के gaps (1, 4, 13, 40, …) के साथ लगभग O(n^1.5)। In place, stable नहीं। सरल कोड, ठीक गति: embedded systems में लोकप्रिय।

---

## 13. Merge sort

📄 उदाहरण: `examples/09_merge_sort.c`, `examples/10_count_inversions.c`

**Divide and conquer:** आधों में तोड़ें, हर आधा recursively sort करें, फिर दोनों sorted आधों को **merge** करें।

> 🏠 **असल ज़िंदगी का उदाहरण:** दो शिक्षकों के पास roll number से sorted उत्तर पुस्तिकाओं का एक-एक ढेर है। उन्हें
> मिलाने के लिए, वे बार-बार दोनों ढेरों की ऊपर वाली शीट की तुलना करते हैं और छोटी वाली परिणाम
> ढेर पर रखते हैं। किसी को कभी हर ढेर की ऊपर वाली शीट से गहरा देखने की ज़रूरत नहीं पड़ती।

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

- T(n) = 2T(n/2) + O(n) = **हर मामले में O(n log n)**: सबसे अच्छा, औसत और सबसे बुरा।
- एक **O(n) buffer** चाहिए (इसे एक बार allocate करें, हर call में नहीं)।
- **Stable** अगर merge बराबरी पर बाएँ आधे से ले (`<=`)।
- Bottom-up संस्करण: चौड़ाई 1, 2, 4, 8, … के runs साधारण लूप से merge करें, बिना recursion।
- **Linked lists** (random access नहीं चाहिए; Phase 6) और **external sorting** (RAM से बड़ा डेटा) के लिए सबसे अच्छा विकल्प।
- **Inversions गिनना:** merge करते समय, जब दाएँ आधे का तत्व बाएँ आधे के बचे
  तत्वों से पहले लिया जाता है, वह उनमें से हर एक के साथ inversion बनाता है (एक साथ `mid − i + 1`)।

---

## 14. Quick sort

📄 उदाहरण: `examples/11_quick_sort.c`

एक **pivot** चुनें, ऐरे को ऐसे **partition** करें कि छोटे तत्व बाएँ और बड़े दाएँ जाएँ, फिर दोनों
ओर recursively sort करें। Merge चरण की ज़रूरत नहीं: partition के बाद, pivot पहले से अपनी अंतिम जगह पर है।

> 🏠 **असल ज़िंदगी का उदाहरण:** कक्षा को ऊँचाई से sort करती शिक्षिका एक छात्र (pivot) चुनती है और कहती है
> "सब छोटे, मेरी बाईं ओर खड़े हों; सब लंबे, मेरी दाईं ओर"। फिर हर समूह अपने
> pivot के साथ यही दोहराता है, जब तक हर समूह में एक छात्र न रहे।

```mermaid
flowchart TD
    A["quick_sort(lo, hi)"] --> B{"lo, hi से कम ?"}
    B -- नहीं --> Z["हो गया (0 या 1 तत्व)"]
    B -- हाँ --> C["pivot चुनें<br/>(random / median-of-3)"]
    C --> D["partition:<br/>छोटे | pivot | बड़े"]
    D --> E["quick_sort(बायाँ हिस्सा)"]
    D --> F["quick_sort(दायाँ हिस्सा)"]
```

| मामला | कब | समय |
|------|------|------|
| सबसे अच्छा / औसत | pivot लगभग आधा बाँटता है | O(n log n) |
| **सबसे बुरा** | pivot हमेशा min या max (जैसे **sorted** इनपुट पर पहले-तत्व pivot) | **O(n²)** |

उदाहरण में मापा: 3,000 **पहले से sorted** मानों पर Lomuto (आख़िरी-तत्व pivot) ने **4,498,500** तुलनाएँ कीं
(ठीक n²/2)। Random-pivot संस्करण ने लगभग **40,000** कीं।

**Partition योजनाएँ:**

| योजना | विचार | टिप्पणी |
|--------|------|-------|
| Lomuto | pivot = आख़िरी; एक पॉइंटर छोटे तत्व इकट्ठा करता है | सरल; बहुत बराबर keys के साथ धीमा |
| Hoare | दोनों सिरों से दो पॉइंटर, ग़लत जगह के जोड़ों को स्वैप करते हुए | ~3× कम स्वैप; [lo, p] और [p+1, hi] पर recurse |
| 3-way (Dutch flag) | < pivot \| = pivot \| > pivot | बराबर keys एक पास में ख़त्म |

**Quick sort को मज़बूत बनाना:**
- **Random pivot** (या median-of-three) सबसे बुरे मामले को बेहद असंभव बना देता है।
- **3-way partition** डुप्लिकेट सँभालता है।
- **छोटे हिस्से पर recurse और बड़े पर लूप**, जो stack depth O(log n) रखता है।
- बहुत छोटे sub-arrays के लिए **insertion sort पर switch** करें।

Quick sort in place है और आमतौर पर **व्यवहार में सबसे तेज़** (cache-friendly), पर **stable नहीं**।
**Introsort** (कई C/C++ libraries में इस्तेमाल) quick sort है जो recursion बहुत गहरा होने पर heap sort पर switch करता है,
इसलिए यह O(n log n) की गारंटी देता है।

---

## 15. Quickselect

📄 उदाहरण: `examples/12_quickselect.c`

**k-वाँ सबसे छोटा** तत्व खोजने के लिए, quick sort की तरह partition करें पर **सिर्फ़ index k वाली ओर** recurse करें।

औसत काम: n + n/2 + n/4 + … = **O(n)** (geometric series, Phase 1 से)। बुरे pivots के साथ सबसे बुरा मामला O(n²) है,
इसलिए random pivots इस्तेमाल करें। उपयोग: median, top-k तत्व, percentiles। Sorting की लागत O(n log n) होती।

---

## 16. Heap sort

📄 उदाहरण: `examples/13_heap_sort.c`

ऐरे को binary tree मानें (i के बच्चे 2i+1 और 2i+2)। इसे **max-heap** बनाएँ, जहाँ हर parent ≥ उसके बच्चे,
ताकि अधिकतम index 0 पर बैठे। फिर बार-बार:
1. a[0] (अधिकतम) को heap के आख़िरी तत्व से स्वैप करें
2. heap को एक से छोटा करें
3. heap वापस बनाने के लिए नए root को **sift down** करें

```mermaid
flowchart LR
    A["max-heap बनाएँ<br/>O(n)"] --> B["root (max) को<br/>आख़िरी तत्व से स्वैप"]
    B --> C["heap size − 1"]
    C --> D["root को sift down<br/>O(log n)"]
    D --> E{"heap size > 1 ?"}
    E -- हाँ --> B
    E -- नहीं --> F["sorted"]
```

**हर मामले में O(n log n), O(1) अतिरिक्त मेमोरी**, stable नहीं। व्यवहार में आमतौर पर quick sort से धीमा (ख़राब cache उपयोग), पर
इसका कोई बुरा सबसे बुरा मामला नहीं। Heaps को Phase 9 में पूरी तरह समझाया गया है।

---

<a id="17-the-n-log-n-lower-bound"></a>
## 17. n log n की निचली सीमा

हर comparison sort को एक **decision tree** की तरह बनाया जा सकता है: हर node एक तुलना "a[i] < a[j]?" है, और हर पत्ती
इनपुट का एक संभव क्रम है।

```mermaid
flowchart TD
    A{"a < b ?"} -- हाँ --> B{"b < c ?"}
    A -- नहीं --> C{"a < c ?"}
    B -- हाँ --> L1["a b c"]
    B -- नहीं --> D{"a < c ?"}
    D -- हाँ --> L2["a c b"]
    D -- नहीं --> L3["c a b"]
    C -- हाँ --> L4["b a c"]
    C -- नहीं --> E{"b < c ?"}
    E -- हाँ --> L5["b c a"]
    E -- नहीं --> L6["c b a"]
```

n! संभव क्रम हैं, इसलिए tree को कम से कम n! पत्तियाँ चाहिए। ऊँचाई h के binary tree में अधिकतम 2ʰ पत्तियाँ होती हैं, इसलिए
2ʰ ≥ n!, जिससे h ≥ log₂(n!) ≈ n log₂ n मिलता है। **कोई भी comparison sort सबसे बुरे मामले में Ω(n log n) को नहीं हरा सकता।**
इसलिए merge sort और heap sort optimal हैं। तेज़ जाने का एकमात्र तरीका है **तुलना न करना**, उसकी बजाय keys की बनावट इस्तेमाल करना।

---

## 18. Non-comparison sorts

📄 उदाहरण: `examples/14_counting_sort.c`, `examples/15_radix_sort.c`, `examples/16_bucket_sort.c`

### Counting sort: O(n + k)

k मानों की छोटी रेंज में पूर्णांक keys के लिए:
1. `count[v]` = मान v कितनी बार आता है
2. prefix sums: `count[v]` = कितने मान ≤ v हैं
3. इनपुट पर **दाएँ से** चलें और हर मान को `--count[v]` पर रखें। दाएँ-से-बाएँ चलना इसे **stable** रखता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** 500 परीक्षा पत्रों को अंकों (0–100) से sort करती शिक्षिका पत्रों की तुलना नहीं करती।
> वह 101 लेबल वाले ढेर बनाती है और हर पत्र उसके ढेर पर डाल देती है, फिर ढेरों को क्रम से रखती है।

### Radix sort: O(d · (n + b))

Stable counting sort से **सबसे कम महत्वपूर्ण अंक पहले** sort करें, फिर अगला अंक, और आगे।
Stability पिछले अंकों पर किया काम बचाए रखती है।

```
[170 45 75 90 802 24 2 66]
by 1s  : 170 90 802 2 24 45 75 66
by 10s : 802 2 24 45 66 170 75 90
by 100s: 2 24 45 66 75 90 170 802
```

उदाहरण आधार 256 इस्तेमाल करता है (हर पास में एक बाइट), इसलिए 32-bit पूर्णांकों को 4 पास चाहिए। यह sign बिट पलटकर ऋणात्मक संख्याएँ सँभालता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** डाकघर चिट्ठियाँ PIN code से sort करता है: पहले आख़िरी अंक से डिब्बों में,
> फिर (वही क्रम रखते हुए) आख़िरी से पहले वाले अंक से, और आगे।

<a id="bucket-sort-on-expected"></a>
### Bucket sort: O(n) अपेक्षित

एक रेंज पर बराबर फैले मानों के लिए: हर मान को उसके मान के अनुसार n buckets में से एक में डालें, हर छोटी bucket को
insertion sort से sort करें, और जोड़ें। अगर मान एक bucket में जमा हो जाएँ तो यह O(n²) तक गिर जाता है।

| Sort | समय | स्थान | Stable | आवश्यकता |
|------|------|-------|--------|-------------|
| Counting | O(n + k) | O(n + k) | ✅ | छोटी पूर्णांक रेंज k |
| Radix (LSD) | O(d(n + b)) | O(n + b) | ✅ | निश्चित-लंबाई keys (ints, बराबर लंबाई की स्ट्रिंग) |
| Bucket | O(n) अपेक्षित | O(n) | ✅ (अगर buckets stable sort हों) | समान रूप से वितरित मान |

---

## 19. Stability

📄 उदाहरण: `examples/17_stability_demo.c`

**Stability क्यों मायने रखती है:** कई keys से sort करना। छात्र पहले से वर्णानुक्रम में हैं। उन्हें अंकों से
**stable** sort से sort करें, और बराबर अंक वाले छात्र वर्णानुक्रम में रहते हैं। परिणाम "अंकों से, फिर नाम से sorted"
मुफ़्त में मिलता है।

```
input (नाम से):      Amit(80) Bina(70) Chen(80) Dev(70) Esha(90)
insertion (stable):   Bina(70) Dev(70) Amit(80) Chen(80) Esha(90)    ← Amit, Chen से पहले ✔
selection (unstable): Bina(70) Dev(70) Chen(80) Amit(80) Esha(90)    ← क्रम टूटा ✘
```

**Stable sort से multi-key sorting का नियम:** **सबसे कम ज़रूरी key पहले** sort करें, फिर ज़्यादा ज़रूरी
keys से। Spreadsheets ऐसे ही काम करती हैं।

Comparator में मूल index को आख़िरी tie-breaker की तरह जोड़कर कोई भी sort stable बनाया जा सकता है।

---

<a id="20-choosing-a-sort"></a>
## 20. Sort चुनना

| एल्गोरिदम | सबसे अच्छा | औसत | सबसे बुरा | अतिरिक्त स्थान | Stable | In place |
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
    A["sort करना है"] --> B{"छोटा n (~20 से कम)<br/>या लगभग sorted?"}
    B -- हाँ --> INS["insertion sort"]
    B -- नहीं --> C{"छोटी रेंज में<br/>पूर्णांक keys?"}
    C -- हाँ --> CNT["counting sort<br/>(या चौड़ी keys के लिए radix)"]
    C -- नहीं --> D{"stability चाहिए?"}
    D -- हाँ --> MRG["merge sort"]
    D -- नहीं --> E{"मेमोरी बहुत तंग<br/>या सबसे बुरा मामला n log n होना चाहिए?"}
    E -- हाँ --> HEAP["heap sort"]
    E -- नहीं --> QS["quick sort<br/>(random pivot, 3-way)<br/>या library qsort"]
    A --> F{"linked list?"}
    F -- हाँ --> MRG
```

उदाहरण में मापे गए समय (random ints, `-O2`):

```
algorithm               n=1e3      n=1e4      n=1e5
insertion O(n^2)      0.0001s    0.0164s   (skipped)
merge O(n log n)      0.0001s    0.0008s    0.0102s
qsort (library)       0.0001s    0.0010s    0.0131s
counting O(n+k)       0.0021s    0.0011s    0.0025s
```

---

<a id="21-qsort-and-bsearch"></a>
## 21. qsort और bsearch

📄 उदाहरण: `examples/19_stdlib_qsort_bsearch.c`

```c
qsort(base, n, sizeof base[0], cmp);                  // कोई भी ऐरे
T *hit = bsearch(&key, base, n, sizeof base[0], cmp); // मेल का पॉइंटर, या NULL
```

| जाल | सुधार |
|---------|-----|
| comparator `return x - y;` बड़े मानों के लिए overflow होता है (यह सच में INT_MAX < INT_MIN बताता है) | `return (x > y) - (x < y);` |
| मानना कि `qsort` stable है | इसकी गारंटी नहीं; stability चाहिए तो tie-breaker जोड़ें |
| डुप्लिकेट के साथ `bsearch` | *कोई* मेल लौटाता है, ज़रूरी नहीं पहला; पहले के लिए lower_bound इस्तेमाल करें |
| unsorted डेटा पर, या sort से अलग comparator के साथ `bsearch` बुलाना | पहले **समान** comparator से sort करें |
| `char *arr[]` में स्ट्रिंग के लिए comparator | उसे `char **` मिलता है; एक बार dereference करें (Phase 0, प्रश्न 26) |

---

<a id="22-phase-5-checklist"></a>
## 22. Phase 5 जाँच-सूची

- [ ] Linear search लिखें, sentinel रूप के साथ
- [ ] स्पष्ट invariant के साथ binary search लिखें, और `(lo+hi)/2` overflow से बचें
- [ ] lower_bound / upper_bound याद से लिखें, और उनसे first, last और count निकालें
- [ ] Rotated ऐरे में खोजें, और उसका न्यूनतम खोजें
- [ ] "उत्तर पर binary search" प्रश्न पहचानें और feasibility test लिखें
- [ ] Exponential, interpolation, jump और ternary search समझाएँ
- [ ] Bubble (early exit के साथ), selection और insertion sort लागू करें, और बताएँ insertion sort कब चमकता है
- [ ] Merge sort (top-down और bottom-up) लागू करें और उससे inversions गिनें
- [ ] Lomuto, Hoare और 3-way partitions के साथ quick sort लागू करें; उसका सबसे बुरा मामला और सुधार समझाएँ
- [ ] Quickselect लागू करें और समझाएँ कि यह औसत में O(n) क्यों है
- [ ] Sift-down के साथ heap sort लागू करें
- [ ] Decision tree से Ω(n log n) निचली सीमा समझाएँ
- [ ] Counting sort (stable) और radix sort लागू करें
- [ ] Stability समझाएँ, और इसका उपयोग करके कई keys से sort करें
- [ ] किसी स्थिति के लिए सही sort चुनें
- [ ] सही qsort comparators लिखें, और bsearch इस्तेमाल करें
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 6 — Linked Lists।
