# Phase 11 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. हर greedy विचार के लिए, **नियम** लिखें ("end से sort", "सबसे बड़ा affordable लें") और फिर code करने से पहले एक छोटे counter-example से उसे **तोड़ने** की कोशिश करें।
2. **पहले brute force** लिखें (सभी subsets, सभी क्रम, या छोटा DP)। फिर अपने greedy को random inputs पर उससे compare करें।
   यहाँ हर समाधान ठीक यही करता है, और यही इस phase का मुख्य हुनर है।
3. Divide and conquer के लिए, **तीन हिस्से** (divide / conquer / combine) और **recurrence** लिखें, फिर
   master theorem से complexity निकालें।
4. साझा helpers `heap.h`, `dsu.h` और `rnd.h` हैं।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. Greedy के प्रसिद्ध प्रश्न | 1 – 10 |
| B. Sorting, heaps और two pointers के साथ greedy | 11 – 18 |
| C. अंकों, स्ट्रिंग और संख्याओं पर greedy | 19 – 24 |
| D. Divide and conquer | 25 – 32 |
| E. और D&C और voting | 33 – 38 |

```mermaid
flowchart TD
    A["प्रश्न"] --> B{"intervals?"}
    B -- हाँ --> B1["merge: start से sort<br/>keep/stab/remove: end से sort<br/>rooms: +1/-1 sweep"]
    A --> C{"बार-बार best<br/>available चुनना?"}
    C -- हाँ --> C1["heap greedy"]
    A --> D{"sort के बाद<br/>pairing / matching?"}
    D -- हाँ --> D1["two pointers"]
    A --> E{"deletions के बाद<br/>सबसे छोटा परिणाम?"}
    E -- हाँ --> E1["monotonic stack"]
    A --> F{"halves में तोड़ें और<br/>combine?"}
    F -- हाँ --> F1["divide and conquer<br/>(+ master theorem)"]
    A --> G{"बहुत बड़ा exponent / recurrence?"}
    G -- हाँ --> G1["fast power /<br/>matrix exponentiation"]
```

---

<a id="a-greedy-classics"></a>
## A. Greedy के प्रसिद्ध प्रश्न

### P01 🟢 Assign cookies
<details><summary>संकेत</summary>दोनों lists sort करें। हर बच्चे को सबसे छोटी cookie दें जो पर्याप्त बड़ी हो।</details>

📄 `solutions/p01_assign_cookies.c`

### P02 🟢 Lemonade change
<details><summary>संकेत</summary>20 के लिए, 5 + 5 + 5 से पहले 10 + 5 वापस दें। Fives रखना ज़्यादा क़ीमती है।</details>

📄 `solutions/p02_lemonade_change.c`

### P03 🟡 Gas station circuit
<details><summary>संकेत</summary>अगर tank station i पर ऋणात्मक हो जाए, तो current start और i के बीच कोई start काम नहीं कर सकता। i + 1 से दोबारा शुरू करें।</details>

📄 `solutions/p03_gas_station.c`

### P04 🔴 Candy distribution
<details><summary>संकेत</summary>दो passes करें: बाएँ पड़ोसियों के लिए बाएँ से दाएँ, फिर दाएँ पड़ोसियों के लिए दाएँ से बाएँ (max लेते हुए)।</details>

📄 `solutions/p04_candy.c`

<a id="p05--minimum-taps-to-water-a-garden-also-video-stitching"></a>
### P05 🔴 Garden को पानी देने के लिए न्यूनतम taps (video stitching भी)
<details><summary>संकेत</summary>हर tap को interval में बदलें, हर start point के लिए सबसे दूर पहुँच रखें, फिर "jump game II" चलाएँ।</details>

📄 `solutions/p05_jump_game_cover.c`

<a id="p06--non-overlapping-intervals-fewest-removals"></a>
### P06 🟡 Non-overlapping intervals (सबसे कम removals)
📄 `solutions/p06_non_overlapping_intervals.c`

<a id="p07--minimum-arrows-to-burst-balloons"></a>
### P07 🟡 Balloons फोड़ने के लिए न्यूनतम arrows
<details><summary>संकेत</summary>End से sort करें। Comparator में मान compare करें; उन्हें घटाएँ नहीं, क्योंकि coordinates INT_MIN या INT_MAX के पास हो सकते हैं।</details>

📄 `solutions/p07_burst_balloons_arrows.c`

<a id="p08--meeting-rooms-ii-with-the-room-assignment"></a>
### P08 🟡 Meeting rooms II, room assignment के साथ
<details><summary>संकेत</summary>Busy rooms के लिए (end time, room) का एक min-heap और ख़ाली room numbers का दूसरा रखें।</details>

📄 `solutions/p08_meeting_rooms.c`

<a id="p09--merge-intervals-and-insert-an-interval-in-on"></a>
### P09 🟢 Merge intervals, और O(n) में interval insert करें
📄 `solutions/p09_insert_merge_intervals.c`

### P10 🟡 Partition labels
<details><summary>संकेत</summary>हर अक्षर का आख़िरी index record करें। Current part का end हर देखे अक्षर के आख़िरी index तक बढ़ाएँ; जब उस end पर पहुँचें तब काटें।</details>

📄 `solutions/p10_partition_labels.c`

---

<a id="b-greedy-with-sorting-heaps-and-two-pointers"></a>
## B. Sorting, heaps और two pointers के साथ greedy

<a id="p11--task-scheduler-with-cooldown"></a>
### P11 🟡 Cooldown के साथ task scheduler
<details><summary>संकेत</summary>उत्तर max(कुल tasks, (maxf − 1)(n + 1) + k) है, जहाँ maxf सबसे ज़्यादा frequency है और k कितने tasks में वह है।</details>

📄 `solutions/p11_task_scheduler.c`

<a id="p12--reorganise-a-string-so-no-two-neighbours-are-equal"></a>
### P12 🟡 स्ट्रिंग को ऐसे सजाएँ कि कोई दो पड़ोसी बराबर न हों
<details><summary>संकेत</summary>असंभव है अगर कोई अक्षर ⌈n/2⌉ से ज़्यादा बार आए। वरना पहले सम positions भरें, सबसे ज़्यादा आने वाले अक्षर से शुरू करके।</details>

📄 `solutions/p12_reorganize_string.c`

<a id="p13--ipo-maximise-capital-after-k-projects"></a>
### P13 🔴 IPO: k projects के बाद capital maximise करें
<details><summary>संकेत</summary>ज़रूरी capital से sort करें। हर वह project जो अब afford हो profits के max-heap में push करें, फिर best pop करें।</details>

📄 `solutions/p13_ipo.c`

<a id="p14--course-schedule-iii-durations-and-deadlines"></a>
### P14 🔴 Course schedule III (durations और deadlines)
<details><summary>संकेत</summary>Courses को deadline क्रम में देखें। अगर late हो जाएँ, अब तक लिया <b>सबसे लंबा</b> course छोड़ें (max-heap इस्तेमाल करें)।</details>

📄 `solutions/p14_course_schedule_deadlines.c`

<a id="p15--minimum-railway-platforms"></a>
### P15 🟢 न्यूनतम railway platforms
📄 `solutions/p15_min_platforms.c`

<a id="p16--boats-to-save-people"></a>
### P16 🟡 लोगों को बचाने के लिए boats
<details><summary>संकेत</summary>सबसे भारी इंसान को किसी boat में जाना ही है। अगर दोनों साथ fit हों तो उसे सबसे हल्के के साथ जोड़ें।</details>

📄 `solutions/p16_boats_two_pointers.c`

<a id="p17--queue-reconstruction-by-height"></a>
### P17 🟡 Height से queue reconstruction
<details><summary>संकेत</summary>सबसे लंबे पहले sort करें (बराबरी: k ascending), फिर हर इंसान को index k पर insert करें।</details>

📄 `solutions/p17_queue_reconstruction.c`

### P18 🟡 Two-city scheduling
<details><summary>संकेत</summary>a[i] − b[i] से sort करें। पहला आधा city A जाता है।</details>

📄 `solutions/p18_two_city_scheduling.c`

---

<a id="c-greedy-on-digits-strings-and-numbers"></a>
## C. अंकों, स्ट्रिंग और संख्याओं पर greedy

<a id="p19--largest-number-formed-from-an-array"></a>
### P19 🟡 ऐरे से बनी सबसे बड़ी संख्या
<details><summary>संकेत</summary>a को b से पहले रखें जब स्ट्रिंग की तरह a + b > b + a हो। सब-शून्य वाले मामले पर ध्यान दें।</details>

📄 `solutions/p19_largest_number.c`

<a id="p20--remove-duplicate-letters-lexicographically-smallest-result"></a>
### P20 🔴 Duplicate letters हटाएँ (lexicographically सबसे छोटा परिणाम)
<details><summary>संकेत</summary>Monotonic stack इस्तेमाल करें। बड़ा top सिर्फ़ तब pop करें जब वह अक्षर बाद में फिर आए।</details>

📄 `solutions/p20_remove_duplicate_letters.c`

### P21 🟡 Monotone increasing digits
📄 `solutions/p21_monotone_digits.c`

<a id="p22--minimum-refuelling-stops"></a>
### P22 🔴 न्यूनतम refuelling stops
<details><summary>संकेत</summary>पीछे मुड़कर सोचें: पार किया हर station max-heap में याद रखें, और सिर्फ़ ख़त्म होने वाले हों तब सबसे बड़े से refuel करें।</details>

📄 `solutions/p22_min_refuel_stops.c`

<a id="p23--minimum-deletions-to-make-character-frequencies-unique"></a>
### P23 🟡 Character frequencies unique बनाने के लिए न्यूनतम deletions
📄 `solutions/p23_unique_frequencies.c`

<a id="p24--broken-calculator-2-and-1"></a>
### P24 🟡 टूटा calculator (×2 और −1)
<details><summary>संकेत</summary>Y से <b>उल्टा</b> काम करें: सम हो तो आधा करें, विषम हो तो 1 जोड़ें।</details>

📄 `solutions/p24_broken_calculator.c`

---

## D. Divide and conquer

<a id="p25--powx-n-for-any-int-n-including-int_min"></a>
### P25 🟢 किसी भी int n के लिए pow(x, n), INT_MIN समेत
📄 `solutions/p25_pow_double.c`

<a id="p26--count-of-range-sums"></a>
### P26 🔴 Range sums की गिनती
<details><summary>संकेत</summary>Prefix sums पर merge sort इस्तेमाल करें। Merge करते समय, हर left तत्व के लिए valid right तत्व एक window बनाते हैं जो सिर्फ़ दाएँ खिसकती है।</details>

📄 `solutions/p26_count_range_sums.c`

<a id="p27--different-ways-to-add-parentheses"></a>
### P27 🟡 कोष्ठक जोड़ने के अलग तरीके
📄 `solutions/p27_ways_to_parenthesize.c`

### P28 🟡 Beautiful array
<details><summary>संकेत</summary>Odds बाएँ और evens दाएँ रखें। दोनों halves छोटे beautiful arrays की scaled copies हैं।</details>

📄 `solutions/p28_beautiful_array.c`

<a id="p29--median-of-two-sorted-arrays-in-ologminm-n"></a>
### P29 🔴 O(log(min(m, n))) में दो sorted ऐरे का median
<details><summary>संकेत</summary>छोटे ऐरे में ऐसा cut binary search करें कि left side में सभी तत्वों का आधा हो और हर left तत्व ≤ हर right तत्व।</details>

📄 `solutions/p29_median_two_sorted.c`

<a id="p30--search-a-row--and-column-sorted-matrix-staircase-vs-dc"></a>
### P30 🟡 Row- और column-sorted matrix में search (staircase बनाम D&C)
📄 `solutions/p30_search_sorted_matrix.c`

<a id="p31--super-pow-ab-mod-1337-with-b-given-as-an-array-of-digits"></a>
### P31 🟡 Super pow: a^b mod 1337 जहाँ b अंकों के ऐरे की तरह दिया है
📄 `solutions/p31_super_pow.c`

<a id="p32--matrix-exponentiation-tribonacci10¹⁸-and-counting-walks-of-length-k"></a>
### P32 🔴 Matrix exponentiation: tribonacci(10¹⁸) और लंबाई k के walks गिनना
📄 `solutions/p32_matrix_exp_recurrence.c`

---

<a id="e-more-dc-and-voting"></a>
## E. और D&C और voting

<a id="p33--multiply-strings"></a>
### P33 🟡 स्ट्रिंग का गुणा
📄 `solutions/p33_multiply_strings.c`

<a id="p34--majority-element-ii-more-than-n3-times"></a>
### P34 🟡 Majority element II (n/3 से ज़्यादा बार)
<details><summary>संकेत</summary>दो candidates के साथ Boyer-Moore इस्तेमाल करें। उन्हें हमेशा दूसरे counting pass से verify करें।</details>

📄 `solutions/p34_majority_n3.c`

<a id="p35--skyline-with-a-sweep-line-and-heap-checked-against-the-dc-version"></a>
### P35 🔴 Sweep line और heap के साथ skyline, D&C संस्करण से जाँचा गया
📄 `solutions/p35_skyline_heap.c`

<a id="p36--sort-a-linked-list-top-down-and-bottom-up-with-o1-memory"></a>
### P36 🟡 Linked list sort करें (top-down, और O(1) मेमोरी के साथ bottom-up)
📄 `solutions/p36_sort_linked_list.c`

<a id="p37--construct-a-quad-tree-from-an-image"></a>
### P37 🟡 Image से quad tree बनाएँ
<details><summary>संकेत</summary>2-D prefix sum इस्तेमाल करें। Square uniform है अगर उसकी black गिनती 0 या s² हो।</details>

📄 `solutions/p37_quad_tree.c`

<a id="p38--nuts-and-bolts-matching"></a>
### P38 🟡 Nuts और bolts matching
<details><summary>संकेत</summary>Quicksort-style partitioning इस्तेमाल करें: एक nut bolts को partition करता है, फिर matching bolt nuts को partition करता है।</details>

📄 `solutions/p38_nuts_and_bolts.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30 या ज़्यादा हल करें, P04, P14, P22, P26 और P29 समेत, फिर **Phase 12 — Dynamic programming** पर जाएँ।
