# Phase 8 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. पहले पूछें: **"मुझे तुरंत क्या खोजना है?"** जो भी वह है, वह आपके map या set की key बनता है।
2. तय करें **value** में क्या है: गिनती, पहला index, आख़िरी index, या pointer।
3. अगर keys छोटी हैं (अक्षर, अंक, मान 0..k), सादा ऐरे इस्तेमाल करें। वही hash table *है*।
4. हर समाधान `rnd.h` include करता है और random inputs पर एक धीमे brute force के विरुद्ध ख़ुद को जाँचता है।
   ज़्यादातर `hmap.h` इस्तेमाल करते हैं (एक `long long → long long` map)। Rolling-hash वाले `rhash.h` इस्तेमाल करते हैं (double hash)।
   शुरू करने से पहले दोनों headers पढ़ें। वे छोटे हैं।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. Frequency counting | 1 – 8 |
| B. Pairs और prefix sums | 9 – 15 |
| C. Sets और sliding windows | 16 – 21 |
| D. Rolling hash | 22 – 27 |
| E. अपना table डिज़ाइन करें | 28 – 33 |
| F. उपयोग | 34 – 38 |

```mermaid
flowchart TD
    A["प्रश्न"] --> B{"चीज़ें गिन रहे हैं?<br/>anagrams, duplicates, top-k"}
    B -- हाँ --> B1["count map<br/>(alphabet छोटा हो तो ऐरे)"]
    A --> C{"target sum वाली<br/>जोड़ी / tuple?"}
    C -- हाँ --> C1["complement lookup<br/>या meet in the middle"]
    A --> D{"SUBARRAY sum / balance / divisibility?"}
    D -- हाँ --> D1["prefix sum + map<br/>count, या पहला index"]
    A --> E{"distinct /<br/>ज़रूरी अक्षरों वाली window?"}
    E -- हाँ --> E1["sliding window + count map"]
    A --> F{"SUBSTRINGS compare कर रहे हैं?"}
    F -- हाँ --> F1["rolling hash<br/>+ लंबाई पर binary search"]
```

---

## A. Frequency counting

<a id="p01--valid-anagram-lowercase-any-bytes-and-a-phrase-version-that-ignores-case-and-punctuation"></a>
### P01 🟢 Valid anagram: छोटे अक्षर, कोई भी bytes, और एक phrase संस्करण जो case और विराम चिह्न अनदेखा करता है
<details><summary>संकेत</summary>a के हर अक्षर के लिए +1 और b के हर अक्षर के लिए −1 जोड़ें; हर गिनती 0 पर ख़त्म होनी चाहिए। <code>(unsigned char)</code> से index करें क्योंकि <code>char</code> signed हो सकता है।</details>

📄 `solutions/p01_valid_anagram.c`

<a id="p02--group-anagrams-groups-in-order-of-first-appearance"></a>
### P02 🟡 Anagrams group करें (पहली बार दिखने के क्रम में groups)
<details><summary>संकेत</summary>Group की key वह शब्द है जिसके अक्षर sorted हैं। उस key को hash करें। क्योंकि दो अलग keys का hash समान हो सकता है, रखी गई key भी compare करें।</details>

📄 `solutions/p02_group_anagrams.c`

<a id="p03--first-unique-character-in-one-pass-over-the-string"></a>
### P03 🟢 पहला unique अक्षर, स्ट्रिंग पर एक pass में
<details><summary>संकेत</summary><code>first[c]</code> = c का index रखें, या c दोहराए तो −2। उत्तर सबसे छोटा ≥ 0 मान है।</details>

📄 `solutions/p03_first_unique_char.c`

<a id="p04--top-k-frequent-elements-in-on-ties-broken-by-smaller-value"></a>
### P04 🟡 O(n) में top-k frequent elements, बराबरी छोटे मान से टूटी
<details><summary>संकेत</summary>Map से गिनें, फिर <b>count से bucket करें</b> (गिनती अधिकतम n है), फिर buckets को n से 1 तक चलें।</details>

📄 `solutions/p04_top_k_frequent.c`

<a id="p05--valid-sudoku-no-repeats-in-any-row-column-or-33-box"></a>
### P05 🟡 Valid Sudoku (किसी पंक्ति, स्तंभ या 3×3 box में दोहराव नहीं)
<details><summary>संकेत</summary>9-bit masks के तीन ऐरे इस्तेमाल करें। Box index <code>(r/3)*3 + c/3</code> है।</details>

📄 `solutions/p05_valid_sudoku.c`

<a id="p06--ransom-note-from-magazine-letters-plus-a-whole-word-version"></a>
### P06 🟢 Magazine के अक्षरों से ransom note, साथ में पूरे-शब्द वाला संस्करण
📄 `solutions/p06_ransom_note.c`

<a id="p07--isomorphic-strings-eggadd-yes-badcbaba-no"></a>
### P07 🟢 Isomorphic strings (`"egg"`/`"add"` हाँ, `"badc"`/`"baba"` नहीं)
<details><summary>संकेत</summary><b>दो</b> maps इस्तेमाल करें, s→t और t→s। एक map पर्याप्त नहीं: वह दो अक्षरों के एक ही अक्षर पर map होने को चूक जाता है।</details>

📄 `solutions/p07_isomorphic_strings.c`

### P08 🟢 Word pattern (`"abba"` / `"dog cat cat dog"`)
📄 `solutions/p08_word_pattern.c`

---

<a id="b-pairs-and-prefix-sums"></a>
## B. Pairs और prefix sums

<a id="p09--count-the-pairs-i--j-with-ai--aj--k-values-can-repeat"></a>
### P09 🟢 i < j वाली जोड़ियाँ गिनें जहाँ a[i] + a[j] = k (मान दोहरा सकते हैं)
<details><summary>संकेत</summary>a[j] insert करने से पहले, उत्तर में <code>count[k − a[j]]</code> जोड़ें।</details>

📄 `solutions/p09_count_pairs_sum_k.c`

<a id="p10--number-of-distinct-pairs-of-values-with-difference-k-k--0-is-a-special-case"></a>
### P10 🟡 Difference k वाले मानों की distinct जोड़ियों की संख्या (k = 0 विशेष मामला है)
📄 `solutions/p10_pairs_difference_k.c`

<a id="p11--4-sum-count-across-four-arrays-abcd--0"></a>
### P11 🟡 चार ऐरे में 4-Sum count: A+B+C+D = 0
<details><summary>संकेत</summary>Meet in the middle: सभी A+B sums map में डालें, फिर −(C+D) lookup करें। यह O(n⁴) की बजाय O(n²) है।</details>

📄 `solutions/p11_four_sum_count.c`

<a id="p12--longest-subarray-with-sum-exactly-k-negative-numbers-allowed"></a>
### P12 🟡 ठीक k योग वाला सबसे लंबा subarray (ऋणात्मक संख्याएँ अनुमत)
<details><summary>संकेत</summary>हर prefix मान को उसके <b>पहले</b> index से map करें। कभी entry overwrite न करें, और <code>{0 : −1}</code> से शुरू करें।</details>

📄 `solutions/p12_longest_subarray_sum_k.c`

<a id="p13--does-a-zero-sum-subarray-exist-return-one"></a>
### P13 🟢 क्या zero-sum subarray मौजूद है? एक लौटाएँ।
📄 `solutions/p13_zero_sum_subarray.c`

<a id="p14--longest-subarray-with-equal-numbers-of-0s-and-1s"></a>
### P14 🟡 0s और 1s की बराबर संख्या वाला सबसे लंबा subarray
<details><summary>संकेत</summary>हर 0 को −1 बना दें। तब आपको योग 0 वाला सबसे लंबा subarray चाहिए, और balance आकार 2n+1 के ऐरे में fit होता है।</details>

📄 `solutions/p14_equal_zeros_ones.c`

<a id="p15--count-subarrays-whose-sum-is-divisible-by-k"></a>
### P15 🟡 ऐसे subarrays गिनें जिनका योग k से विभाज्य हो
<details><summary>संकेत</summary>Prefix sums के बराबर शेषफल गिनें। C में <code>-7 % 5</code> −2 है, इसलिए <code>((p % k) + k) % k</code> इस्तेमाल करें।</details>

📄 `solutions/p15_subarrays_divisible_by_k.c`

---

<a id="c-sets-and-sliding-windows"></a>
## C. Sets और sliding windows

<a id="p16--duplicate-within-distance-k-a-last-index-map-b-sliding-window-set"></a>
### P16 🟢 दूरी k के अंदर duplicate: (a) last-index map, (b) sliding-window set
📄 `solutions/p16_duplicate_within_k.c`

<a id="p17--intersection-of-two-arrays-with-multiplicity"></a>
### P17 🟢 Multiplicity के साथ दो ऐरे का intersection
📄 `solutions/p17_intersection_counts.c`

<a id="p18--longest-substring-without-repeating-characters"></a>
### P18 🟡 बिना दोहराए अक्षरों वाला सबसे लंबा substring
<details><summary>संकेत</summary><code>left = max(left, last[c] + 1)</code> इस्तेमाल करें। <b>max</b> मायने रखता है: "abba" आज़माएँ।</details>

📄 `solutions/p18_longest_no_repeat.c`

### P19 🔴 Minimum window substring
<details><summary>संकेत</summary><code>need[c]</code> और एक अकेला <code>missing</code> counter track करें। Window को दाईं ओर बढ़ाएँ, और जब तक <code>missing == 0</code> बाईं ओर से सिकोड़ें।</details>

📄 `solutions/p19_minimum_window.c`

<a id="p20--count-the-distinct-values-in-every-window-of-size-k"></a>
### P20 🟡 आकार k की हर window में distinct मान गिनें
📄 `solutions/p20_distinct_in_windows.c`

<a id="p21--find-all-anagrams-of-p-in-s"></a>
### P21 🟡 s में p के सभी anagrams खोजें
<details><summary>संकेत</summary>एक fixed window और counter <code>diff</code> रखें कि कितने अक्षरों की गिनती p से अलग है। मेल <code>diff == 0</code> है, और हर कदम O(1) है।</details>

📄 `solutions/p21_find_all_anagrams.c`

---

## D. Rolling hash

<a id="p22--repeated-10-letter-dna-sequences"></a>
### P22 🟡 दोहराए गए 10-अक्षर DNA sequences
<details><summary>संकेत</summary>A, C, G और T को सिर्फ़ 2 bits चाहिए, इसलिए window एक सटीक 20-bit संख्या है: बिना collisions का rolling hash।</details>

📄 `solutions/p22_repeated_dna.c`

<a id="p23--longest-duplicated-substring"></a>
### P23 🔴 सबसे लंबा duplicated substring
<details><summary>संकेत</summary>अगर लंबाई L का repeat है, तो L−1 का भी है। इससे आप L पर binary search कर सकते हैं। हर L के लिए, हर window का hash एक set में डालें।</details>

📄 `solutions/p23_longest_duplicate_substring.c`

<a id="p24--count-the-distinct-substrings-n-up-to-about-2000"></a>
### P24 🟡 Distinct substrings गिनें (n लगभग 2000 तक)
📄 `solutions/p24_count_distinct_substrings.c`

<a id="p25--longest-common-substring-of-two-strings"></a>
### P25 🔴 दो स्ट्रिंग का सबसे लंबा common substring
<details><summary>संकेत</summary>लंबाई पर binary search। a की windows एक set में डालें, फिर b की windows scan करें। दोनों स्ट्रिंग के लिए <b>समान</b> hash parameters इस्तेमाल करें।</details>

📄 `solutions/p25_longest_common_substring.c`

<a id="p26--smallest-period-of-a-string-abcabcabc--3"></a>
### P26 🟡 स्ट्रिंग का सबसे छोटा period (`"abcabcabc"` → 3)
<details><summary>संकेत</summary>p को n को भाग देना चाहिए, और s का period p ठीक तब है जब लंबाई n−p का prefix लंबाई n−p के suffix के बराबर हो।</details>

📄 `solutions/p26_string_period.c`

<a id="p27--palindrome-queries-in-o1-and-the-longest-palindrome"></a>
### P27 🔴 O(1) में palindrome queries, और सबसे लंबा palindrome
<details><summary>संकेत</summary>s का hash और reverse(s) का hash बनाएँ। s[l..r] rev[n−1−r .. n−1−l] से मेल खाता है।</details>

📄 `solutions/p27_palindrome_queries.c`

---

<a id="e-design-your-own-table"></a>
## E. अपना table डिज़ाइन करें

<a id="p28--design-a-hashmap-putgetremove-with-chaining-and-a-node-free-list"></a>
### P28 🟡 Chaining और node free-list के साथ HashMap (put/get/remove) डिज़ाइन करें
📄 `solutions/p28_design_hashmap.c`

<a id="p29--design-a-hashset-with-double-hashing-tombstones-and-growth"></a>
### P29 🟡 Double hashing, tombstones और growth के साथ HashSet डिज़ाइन करें
<details><summary>संकेत</summary>Power-of-two क्षमता और <b>odd</b> step इस्तेमाल करें। तब gcd(step, cap) = 1, इसलिए probes हर slot पर जाते हैं।</details>

📄 `solutions/p29_design_hashset_double.c`

<a id="p30--a-set-with-insert-remove-and-get_random-all-in-o1"></a>
### P30 🟡 insert, remove और get_random वाला set, सब O(1) में
<details><summary>संकेत</summary>मान एक ऐरे में रखें और मान से index का map। हटाने के लिए, <b>आख़िरी</b> तत्व को ख़ाली जगह में ले जाएँ।</details>

📄 `solutions/p30_randomized_set.c`

### P31 🟡 Time-based key-value store
<details><summary>संकेत</summary>हर key को (time, value) जोड़ियों के ऐरे से map करें। Times बढ़ते क्रम में आते हैं, इसलिए ऐरे sorted है और get() एक binary search है।</details>

📄 `solutions/p31_time_based_kv.c`

<a id="p32--string-interning-give-each-distinct-string-a-small-integer-id"></a>
### P32 🟡 String interning: हर distinct स्ट्रिंग को एक छोटा integer id दें
📄 `solutions/p32_string_interning.c`

### P33 🔴 Cuckoo hashing: O(1) worst-case lookup
<details><summary>संकेत</summary>हर key के ठीक दो संभव घर हैं। Insert के लिए, मौजूदा निवासी को उसके दूसरे घर में धकेलें। अगर धकेलना बहुत लंबा चले, नए hash functions से दोबारा बनाएँ।</details>

📄 `solutions/p33_cuckoo_hashing.c`

---

<a id="f-applications"></a>
## F. उपयोग

<a id="p34--max-points-on-a-line"></a>
### P34 🔴 एक रेखा पर अधिकतम बिंदु
<details><summary>संकेत</summary>हर anchor बिंदु के लिए, बाकी बिंदुओं को दिशा से group करें। दिशा को fixed चिह्न के साथ reduced fraction (dy/g, dx/g) की तरह रखें, float की तरह <b>कभी नहीं</b>। Duplicate बिंदु anchor से गुज़रने वाली हर रेखा के लिए गिने जाते हैं।</details>

📄 `solutions/p34_max_points_on_line.c`

<a id="p35--copy-a-list-with-random-pointers"></a>
### P35 🟡 Random pointers वाली list copy करें
<details><summary>संकेत</summary>हर पुराने node का address उसके नए node के address से map करें। Pointers बस संख्याएँ हैं, इसलिए keys की तरह चलते हैं।</details>

📄 `solutions/p35_copy_random_list.c`

<a id="p36--brick-wall-draw-the-line-that-crosses-the-fewest-bricks"></a>
### P36 🟡 Brick wall: वह रेखा खींचें जो सबसे कम ईंटों को काटे
📄 `solutions/p36_brick_wall.c`

<a id="p37--top-k-frequent-words-ties-broken-alphabetically"></a>
### P37 🟡 Top-k frequent words (बराबरी वर्णानुक्रम से)
📄 `solutions/p37_top_k_words.c`

<a id="p38--count-subarrays-with-exactly-k-distinct-values"></a>
### P38 🔴 ठीक k distinct मानों वाले subarrays गिनें
<details><summary>संकेत</summary>exactly(k) = atMost(k) − atMost(k−1)। atMost एक साधारण sliding window है count map के साथ।</details>

📄 `solutions/p38_subarrays_k_distinct.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30 या ज़्यादा हल करें, P12, P19, P23 और P38 समेत, फिर **Phase 9 — Trees** पर जाएँ।
