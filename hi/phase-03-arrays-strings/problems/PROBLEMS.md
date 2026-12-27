# Phase 3 — अभ्यास प्रश्न (39)

**अभ्यास कैसे करें:**
1. हर प्रश्न के लिए, **पहले brute force लिखें** (आमतौर पर O(n²) या O(n³))। यही आपका test oracle है।
2. फिर optimised संस्करण लिखें और दोनों की random इनपुट पर तुलना करें। `../solutions/` का हर
   समाधान ठीक यही करता है, `common_rand.h` के छोटे random generator का उपयोग करके।
3. संकेत सिर्फ़ 20 मिनट की असली मेहनत के बाद देखें।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| खंड | तकनीक | प्रश्न |
|---------|-----------|----------|
| A | ऐरे की मूल बातें और in-place तरकीबें | 1 – 5 |
| B | Prefix sums और difference arrays | 6 – 9 |
| C | Two pointers | 10 – 15 |
| D | Sliding window | 16 – 21 |
| E | Kadane, voting, intervals, क्रमचय | 22 – 27 |
| F | मैट्रिक्स | 28 – 31 |
| G | स्ट्रिंग और pattern matching | 32 – 39 |

---

<a id="a-array-basics--in-place-tricks"></a>
## A. ऐरे की मूल बातें और in-place तरकीबें

<a id="p01--best-time-to-buy-and-sell-a-stock"></a>
### P01 🟢 स्टॉक ख़रीदने और बेचने का सबसे अच्छा समय
`prices[i]` दिन i की कीमत है। एक बार ख़रीदें और बाद में बेचें ताकि अधिकतम मुनाफ़ा मिले (मुनाफ़ा संभव न हो तो 0)।
`[7,1,5,3,6,4] → 5`

<details><summary>संकेत</summary>अब तक देखी सबसे कम कीमत ट्रैक करें।</details>

📄 `solutions/p01_stock_profit.c`

<a id="p02--leaders-in-an-array"></a>
### P02 🟢 ऐरे में leaders
Leader अपने दाएँ के सबसे सख़्ती से बड़ा होता है। `[16,17,4,3,5,2] → 17 5 2`

<details><summary>संकेत</summary>दाएँ से स्कैन करें और चलता अधिकतम रखें।</details>

📄 `solutions/p02_leaders.c`

<a id="p03--product-of-the-array-except-self"></a>
### P03 🟡 ख़ुद को छोड़कर ऐरे का गुणनफल
`out[i]` = `a[i]` को छोड़कर सभी तत्वों का गुणनफल निकालें। भाग की अनुमति नहीं, O(n)। `[1,2,3,4] → [24,12,8,6]`

<details><summary>संकेत</summary>

out[i] = (i के बाएँ के तत्वों का गुणनफल) × (i के दाएँ के तत्वों का गुणनफल)। बाएँ के गुणनफल `out` में बनाएँ, फिर चलते गुणनफल के साथ दाएँ से घूमें।
</details>

📄 `solutions/p03_product_except_self.c`

<a id="p04--equilibrium-pivot-index"></a>
### P04 🟢 संतुलन (pivot) index
पहला index खोजें जहाँ उसके बाएँ का योग उसके दाएँ के योग के बराबर हो। `[1,7,3,6,5,6] → 3`

<details><summary>संकेत</summary>right = total − left − a[i]</details>

📄 `solutions/p04_equilibrium.c`

<a id="p05--all-duplicates-o1-extra-space"></a>
### P05 🟡 सभी डुप्लिकेट, O(1) अतिरिक्त स्थान
n मान 1..n में हैं, और हर एक एक या दो बार आता है। दो बार आने वाले सूचीबद्ध करें। `[4,3,2,7,8,2,3,1] → 2 3`

<details><summary>संकेत</summary>

मान v index v−1 का "मालिक" है। `a[v-1]` को ऋणात्मक करके चिह्नित करें। अगर वह पहले से ऋणात्मक है, तो v डुप्लिकेट है। अंत में चिह्न वापस करें।
</details>

📄 `solutions/p05_find_duplicates_inplace.c`

---

<a id="b-prefix-sums--difference-arrays"></a>
## B. Prefix sums और difference arrays

<a id="p06--2d-range-sum-queries"></a>
### P06 🟡 2D range-sum प्रश्न
मैट्रिक्स को ऐसे पहले से process करें कि किसी भी आयत का योग O(1) में बताया जा सके।

<details><summary>संकेत</summary>

शून्य की एक अतिरिक्त पंक्ति और स्तंभ के साथ S[i][j] इस्तेमाल करें, फिर inclusion–exclusion: S[r2+1][c2+1] − S[r1][c2+1] − S[r2+1][c1] + S[r1][c1]।
</details>

📄 `solutions/p06_range_sum_2d.c`

<a id="p07--flight-bookings--maximum-overlap"></a>
### P07 🟡 Flight bookings / अधिकतम overlap
Booking `{first, last, seats}` flights first..last में सीटें जोड़ती है। हर flight का कुल लौटाएँ।
`[[1,2,10],[2,3,20],[2,5,25]], n=5 → [10,55,45,25,25]`। साथ ही एक साथ चलने वाली मीटिंग्स की अधिकतम संख्या खोजें।

<details><summary>संकेत</summary>Difference array इस्तेमाल करें: <code>D[first] += seats; D[last+1] -= seats;</code>, फिर prefix sum लें।</details>

📄 `solutions/p07_flight_bookings.c`

<a id="p08--count-the-subarrays-with-an-even-sum"></a>
### P08 🟡 सम योग वाले subarray गिनें
<details><summary>संकेत</summary>

sum(l..r) सम ⇔ P[r+1] और P[l] की समता समान। सम और विषम prefix sums गिनें (P[0] = 0 समेत), फिर उत्तर C(E,2) + C(O,2) है।
</details>

📄 `solutions/p08_even_sum_subarrays.c`

<a id="p09--longest-subarray-with-equal-numbers-of-0s-and-1s"></a>
### P09 🔴 बराबर 0 और 1 वाला सबसे लंबा subarray
`[0,1,0,0,1,1,0] → 6`

<details><summary>संकेत</summary>

0 को −1 से बदलें। तब संतुलित subarray का योग 0 है, यानी दो बराबर prefix sums। Prefix sums [−n, n] में हैं, इसलिए हर मान का पहला index आकार 2n+1 के ऐरे में रख सकते हैं (hash map नहीं चाहिए)।
</details>

📄 `solutions/p09_equal_zeros_ones.c`

---

## C. Two pointers

### P10 🟡 3Sum
योग 0 वाले सभी **अद्वितीय** त्रिक खोजें। `[-1,0,1,2,-1,-4] → [-1,-1,2] [-1,0,1]`

<details><summary>संकेत</summary>

Sort करें, फिर i तय करके बाकी पर two-pointer pair खोज चलाएँ। डुप्लिकेट त्रिक से बचने के लिए बराबर मान छोड़ें: i के लिए भी, और hit के बाद l/r के लिए भी।
</details>

📄 `solutions/p10_three_sum.c`

<a id="p11--container-with-the-most-water"></a>
### P11 🟡 सबसे ज़्यादा पानी वाला container
`min(h[l], h[r]) · (r − l)` अधिकतम करने के लिए दो रेखाएँ चुनें। `[1,8,6,2,5,4,8,3,7] → 49`

<details><summary>संकेत</summary>

दोनों सिरों से शुरू करें और हमेशा **छोटी** रेखा हिलाएँ। उसे रखने से सिर्फ़ छोटे क्षेत्रफल मिल सकते हैं।
</details>

📄 `solutions/p11_container_water.c`

<a id="p12--trapping-rain-water"></a>
### P12 🔴 बारिश का पानी रोकना
`[0,1,0,2,1,0,1,3,2,1,2,1] → 6`

<details><summary>संकेत</summary>

i के ऊपर पानी min(maxLeft, maxRight) − h[i] है। Two-pointer संस्करण: जिस ओर चलता अधिकतम छोटा है वह bottleneck है, इसलिए उस ओर को process करें।
</details>

📄 `solutions/p12_trapping_rain_water.c`

<a id="p13--merge-sorted-arrays-in-place"></a>
### P13 🟢 Sorted ऐरे को in place merge करें
`a` में m तत्वों के बाद n ख़ाली जगहें हैं, और `b` में n तत्व। b को a में merge करें।

<details><summary>संकेत</summary><b>पीछे</b> से भरें, ताकि कोई बिना पढ़ा तत्व overwrite न हो।</details>

📄 `solutions/p13_merge_in_place.c`

<a id="p14--squares-of-a-sorted-array"></a>
### P14 🟢 Sorted ऐरे के वर्ग
उन्हें O(n) में sorted क्रम में लौटाएँ। `[-4,-1,0,3,10] → [0,1,9,16,100]`

<details><summary>संकेत</summary>सबसे बड़ा वर्ग हमेशा दो सिरों में से एक पर होता है।</details>

📄 `solutions/p14_sorted_squares.c`

<a id="p15--is-s-a-subsequence-of-t"></a>
### P15 🟢 क्या s, t का subsequence है?
`"ahbgdc"` में `"abc"` → हाँ।

📄 `solutions/p15_is_subsequence.c`

---

## D. Sliding window

<a id="p16--first-negative-number-in-every-window-of-size-k"></a>
### P16 🟡 आकार k की हर window में पहली ऋणात्मक संख्या
`[12,-1,-7,8,-15,30,16,28], k=3 → -1 -1 -7 -15 -15 0`

<details><summary>संकेत</summary>ऋणात्मक संख्याओं के indices की queue रखें, और बाहर खिसकने वालों को हटाएँ।</details>

📄 `solutions/p16_first_negative_window.c`

<a id="p17--longest-substring-with-at-most-k-distinct-characters"></a>
### P17 🟡 अधिकतम k अलग अक्षरों वाली सबसे लंबी substring
`"eceba", k=2 → 3`

<details><summary>संकेत</summary><code>count[256]</code> और एक <code>distinct</code> काउंटर इस्तेमाल करें जो तब बदलता है जब कोई count 0 और 1 के बीच बदले।</details>

📄 `solutions/p17_at_most_k_distinct.c`

<a id="p18--minimum-window-substring"></a>
### P18 🔴 न्यूनतम window substring
s की सबसे छोटी substring खोजें जिसमें t के सभी अक्षर हों, गिनती समेत। `"ADOBECODEBANC", "ABC" → "BANC"`

<details><summary>संकेत</summary>

`need[c]` और `missing` रखें। r बढ़ाएँ। जब तक missing == 0, window दर्ज करें और l से घटाएँ।
</details>

📄 `solutions/p18_min_window_substring.c`

<a id="p19--maximum-consecutive-ones-with-at-most-k-flips"></a>
### P19 🟡 अधिकतम k flips के साथ अधिकतम लगातार 1
`[1,1,1,0,0,0,1,1,1,1,0], k=2 → 6`

<details><summary>संकेत</summary>यह अधिकतम k शून्य वाली सबसे लंबी window है।</details>

📄 `solutions/p19_max_ones_k_flips.c`

<a id="p20--find-all-anagrams-of-p-in-s"></a>
### P20 🟡 s में p के सभी anagram खोजें
`"cbaebabacd", "abc" → [0, 6]`

<details><summary>संकेत</summary>

आकार |p| की निश्चित window इस्तेमाल करें। एक काउंटर रखें कि 26 अक्षरों में से कितने अभी मेल खाते हैं, और हर slide पर बदलने वाले 2 अक्षरों के लिए उसे अपडेट करें।
</details>

📄 `solutions/p20_find_anagrams.c`

<a id="p21--longest-repeating-character-replacement"></a>
### P21 🔴 सबसे लंबा दोहराए अक्षर का प्रतिस्थापन
आप अधिकतम k अक्षर बदल सकते हैं। एक ही दोहराए अक्षर की सबसे लंबी substring खोजें जो मिल सके। `"AABABBA", k=1 → 4`

<details><summary>संकेत</summary>

Window मान्य है अगर लंबाई − (उसके सबसे बार-बार आने वाले अक्षर की गिनती) ≤ k। चलती अधिकतम आवृत्ति को कभी घटाने की ज़रूरत नहीं।
</details>

📄 `solutions/p21_char_replacement.c`

---

<a id="e-kadane-voting-intervals-permutations"></a>
## E. Kadane, voting, intervals, क्रमचय

<a id="p22--next-permutation"></a>
### P22 🟡 अगला क्रमचय (Next permutation)
In place अगले lexicographic क्रम में बदलें, आख़िरी के बाद वापस शुरुआत पर। `[1,3,5,4,2] → [1,4,2,3,5]`

<details><summary>संकेत</summary>

1. a[i] < a[i+1] वाला सबसे दायाँ i खोजें।
2. a[i] को उससे बड़े सबसे दाएँ तत्व से स्वैप करें।
3. i के बाद की पूँछ उलटें।
</details>

📄 `solutions/p22_next_permutation.c`

<a id="p23--maximum-product-subarray"></a>
### P23 🟡 अधिकतम गुणनफल subarray
`[2,3,-2,4] → 6`, `[-2,3,-4] → 24`

<details><summary>संकेत</summary>i पर ख़त्म max और min गुणनफल दोनों ट्रैक करें, और a[i] < 0 होने पर उन्हें स्वैप करें।</details>

📄 `solutions/p23_max_product_subarray.c`

<a id="p24--maximum-circular-subarray-sum"></a>
### P24 🟡 अधिकतम circular subarray योग
`[5,-3,5] → 10`

<details><summary>संकेत</summary>

उत्तर max(Kadane, total − न्यूनतम subarray) है, सिवाय जब हर संख्या ऋणात्मक हो।
</details>

📄 `solutions/p24_max_circular_subarray.c`

<a id="p25--elements-appearing-more-than-n3-times"></a>
### P25 🔴 n/3 से ज़्यादा बार आने वाले तत्व
<details><summary>संकेत</summary>दो उम्मीदवार और दो काउंटर के साथ Boyer–Moore, फिर दोनों की जाँच करें।</details>

📄 `solutions/p25_majority_n3.c`

<a id="p26--insert-an-interval"></a>
### P26 🟡 Interval insert करें
overlap न करने वाले intervals की sorted सूची में insert करें और ज़रूरत के अनुसार merge करें। `[[1,3],[6,9]] + [2,5] → [[1,5],[6,9]]`

<details><summary>संकेत</summary>उससे पहले के intervals कॉपी करें, overlap करने वाले सब merge करें, फिर बाकी कॉपी करें। O(n)।</details>

📄 `solutions/p26_insert_interval.c`

<a id="p27--minimum-meeting-rooms"></a>
### P27 🟡 न्यूनतम मीटिंग रूम
मीटिंग्स `[start, end)` हैं। `[[0,30],[5,10],[15,20]] → 2`

<details><summary>संकेत</summary>

Start समय और end समय अलग-अलग sort करें, फिर two pointers से घूमें: अगले end से पहले एक start यानी एक और कमरा।
</details>

📄 `solutions/p27_meeting_rooms.c`

---

<a id="f-matrices"></a>
## F. मैट्रिक्स

<a id="p28--rotate-a-matrix-90-by-layers-4-way-swaps"></a>
### P28 🟡 मैट्रिक्स को परतों से 90° घुमाएँ (4-way स्वैप)
<details><summary>संकेत</summary>

हर परत और offset के लिए, चार cells घूमते हैं: left → top → right → bottom → left। एक temporary रखें।
</details>

📄 `solutions/p28_rotate_matrix_layers.c`

<a id="p29--generate-a-spiral-matrix"></a>
### P29 🟡 Spiral मैट्रिक्स बनाएँ
n×n मैट्रिक्स को spiral क्रम में 1..n² से भरें।

<details><summary>संकेत</summary>दिशा vectors (right, down, left, up) इस्तेमाल करें और जब अगला cell रुका हो या पहले से भरा हो तो दाएँ मुड़ें।</details>

📄 `solutions/p29_spiral_generate.c`

<a id="p30--search-a-row--and-column-sorted-matrix"></a>
### P30 🟡 Row- और column-sorted मैट्रिक्स में खोज
<details><summary>संकेत</summary>

ऊपर-दाएँ से शुरू करें। मान target से बड़ा हो तो बाएँ जाएँ, छोटा हो तो नीचे जाएँ। यह O(R + C) है।
</details>

📄 `solutions/p30_staircase_search.c`

<a id="p31--set-matrix-zeroes-with-o1-space"></a>
### P31 🔴 O(1) स्थान के साथ मैट्रिक्स शून्य सेट करें
<details><summary>संकेत</summary>

पंक्ति 0 और स्तंभ 0 को चिह्न की तरह इस्तेमाल करें, और स्तंभ 0 के लिए एक अतिरिक्त flag। चिह्न नीचे से ऊपर लगाएँ।
</details>

📄 `solutions/p31_set_matrix_zeroes.c`

---

<a id="g-strings--pattern-matching"></a>
## G. स्ट्रिंग और pattern matching

<a id="p32--longest-common-prefix"></a>
### P32 🟢 सबसे लंबा साझा prefix
`["flower","flow","flight"] → "fl"`

📄 `solutions/p32_longest_common_prefix.c`

<a id="p33--string-compression-in-place"></a>
### P33 🟡 In place स्ट्रिंग संपीड़न
`"aabcccccaaa" → "a2bc5a3"`, `"aaaaaaaaaaaa" → "a12"`

<details><summary>संकेत</summary>

Read/write pointers इस्तेमाल करें। आउटपुट कभी इनपुट से लंबा नहीं होता, इसलिए in place लिखना सुरक्षित है। कई-अंकों की गिनती को अंक-दर-अंक लिखें।
</details>

📄 `solutions/p33_string_compression.c`

<a id="p34--is-one-string-a-rotation-of-another"></a>
### P34 🟢 क्या एक स्ट्रिंग दूसरी का rotation है?
`"waterbottle", "erbottlewat" → हाँ`

<details><summary>संकेत</summary>a का हर rotation a + a के अंदर आता है।</details>

📄 `solutions/p34_string_rotation.c`

<a id="p35--repeated-substring-pattern--smallest-period"></a>
### P35 🔴 दोहराया substring pattern / सबसे छोटा आवर्त
`"abab" → हाँ ("ab"×2)`, `"aba" → नहीं`

<details><summary>संकेत</summary>

उम्मीदवार आवर्त p = n − π[n−1] है। स्ट्रिंग पूरा दोहराव है यदि और केवल यदि n % p == 0 और p < n।
</details>

📄 `solutions/p35_repeated_pattern_period.c`

<a id="p36--repeated-dna-sequences"></a>
### P36 🟡 दोहराए DNA अनुक्रम
ACGT वाली स्ट्रिंग में एक से ज़्यादा बार आने वाली सभी लंबाई-10 substrings खोजें।

<details><summary>संकेत</summary>

हर अक्षर को 2 बिट में encode करें। तब window एक 20-bit संख्या है, बिना किसी collision का rolling hash। कोड को आकार 2²⁰ के ऐरे में गिनें।
</details>

📄 `solutions/p36_repeated_dna.c`

<a id="p37--z-algorithm-applications"></a>
### P37 🟡 Z-algorithm के उपयोग
Pattern की घटनाएँ गिनें, Z को brute force से जाँचें, और सबसे लंबा prefix खोजें जो स्ट्रिंग में कहीं और दोबारा आता है।

📄 `solutions/p37_z_applications.c`

<a id="p38--reverse-words-cleaning-up-spaces"></a>
### P38 🟡 शब्द उलटें, spaces साफ़ करते हुए
`"  the sky   is  blue  " → "blue is sky the"`, in place।

<details><summary>संकेत</summary>Read/write pointers से spaces सिकोड़ें, पूरी स्ट्रिंग उलटें, फिर हर शब्द उलटें।</details>

📄 `solutions/p38_reverse_words_robust.c`

<a id="p39--palindrome-after-deleting-at-most-one-character"></a>
### P39 🟡 अधिकतम एक अक्षर delete करने के बाद पैलिंड्रोम
`"abca" → हाँ`

<details><summary>संकेत</summary>

पहले mismatch पर, या तो बायाँ या दायाँ अक्षर छोड़कर आज़माएँ, और देखें बाकी पैलिंड्रोम है या नहीं।
</details>

📄 `solutions/p39_palindrome_one_deletion.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30+ हल करें, फिर **Phase 4 — Recursion और Backtracking** पर जाएँ।
