# Phase 11 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. প্রতিটি greedy ভাবনার জন্য **নিয়ম** লেখো ("end অনুযায়ী sort", "সবচেয়ে বড় সাধ্যমতটা নাও") তারপর code-এর আগে ছোট counter-example দিয়ে **ভাঙার** চেষ্টা করো।
2. **আগে brute force** লেখো (সব subset, সব ক্রম, বা ছোট DP)। তারপর তোমার greedy random input-এ তার সাথে তুলনা করো।
   এখানে প্রতিটি সমাধান ঠিক এটাই করে, আর এটাই এই phase-এর মূল দক্ষতা।
3. Divide and conquer-এ **তিনটি অংশ** (divide / conquer / combine) আর **recurrence** লেখো, তারপর
   master theorem দিয়ে complexity বের করো।
4. ভাগ করা helper হলো `heap.h`, `dsu.h` আর `rnd.h`।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. Greedy-র চিরাচরিত সমস্যা | 1 – 10 |
| B. Sorting, heap আর two pointer-সহ greedy | 11 – 18 |
| C. অঙ্ক, স্ট্রিং আর সংখ্যায় greedy | 19 – 24 |
| D. Divide and conquer | 25 – 32 |
| E. আরও D&C আর voting | 33 – 38 |

```mermaid
flowchart TD
    A["সমস্যা"] --> B{"interval?"}
    B -- হ্যাঁ --> B1["merge: start দিয়ে sort<br/>keep/stab/remove: end দিয়ে sort<br/>rooms: +1/-1 sweep"]
    A --> C{"বারবার সেরা<br/>উপলব্ধটি বাছা?"}
    C -- হ্যাঁ --> C1["heap greedy"]
    A --> D{"sort-এর পর<br/>pairing / matching?"}
    D -- হ্যাঁ --> D1["two pointers"]
    A --> E{"delete-এর পর<br/>ক্ষুদ্রতম ফল?"}
    E -- হ্যাঁ --> E1["monotonic stack"]
    A --> F{"অর্ধেকে ভেঙে<br/>combine?"}
    F -- হ্যাঁ --> F1["divide and conquer<br/>(+ master theorem)"]
    A --> G{"বিশাল exponent / recurrence?"}
    G -- হ্যাঁ --> G1["fast power /<br/>matrix exponentiation"]
```

---

<a id="a-greedy-classics"></a>
## A. Greedy-র চিরাচরিত সমস্যা

### P01 🟢 Assign cookies
<details><summary>ইঙ্গিত</summary>দুটি list sort করো। প্রতিটি শিশুকে যথেষ্ট বড় ক্ষুদ্রতম cookie দাও।</details>

📄 `solutions/p01_assign_cookies.c`

### P02 🟢 Lemonade change
<details><summary>ইঙ্গিত</summary>20-এর জন্য 5 + 5 + 5-এর আগে 10 + 5 ফেরত দাও। পাঁচ রাখা বেশি মূল্যবান।</details>

📄 `solutions/p02_lemonade_change.c`

### P03 🟡 Gas station circuit
<details><summary>ইঙ্গিত</summary>Station i-তে tank ঋণাত্মক হলে বর্তমান start আর i-এর মধ্যে কোনো start কাজ করে না। i + 1 থেকে আবার শুরু করো।</details>

📄 `solutions/p03_gas_station.c`

### P04 🔴 Candy distribution
<details><summary>ইঙ্গিত</summary>দুটি pass করো: বাম প্রতিবেশীর জন্য বাঁ থেকে ডানে, তারপর ডান প্রতিবেশীর জন্য ডান থেকে বাঁয়ে (max নিয়ে)।</details>

📄 `solutions/p04_candy.c`

<a id="p05--minimum-taps-to-water-a-garden-also-video-stitching"></a>
### P05 🔴 বাগানে জল দিতে ন্যূনতম tap (video stitching-ও)
<details><summary>ইঙ্গিত</summary>প্রতিটি tap-কে interval-এ বদলাও, প্রতিটি start বিন্দুর জন্য সবচেয়ে দূরের পৌঁছানো রাখো, তারপর "jump game II" চালাও।</details>

📄 `solutions/p05_jump_game_cover.c`

<a id="p06--non-overlapping-intervals-fewest-removals"></a>
### P06 🟡 Non-overlapping interval (সবচেয়ে কম সরানো)
📄 `solutions/p06_non_overlapping_intervals.c`

<a id="p07--minimum-arrows-to-burst-balloons"></a>
### P07 🟡 বেলুন ফাটাতে ন্যূনতম তীর
<details><summary>ইঙ্গিত</summary>End অনুযায়ী sort করো। Comparator-এ মান তুলনা করো; বিয়োগ কোরো না, কারণ coordinate INT_MIN বা INT_MAX-এর কাছে হতে পারে।</details>

📄 `solutions/p07_burst_balloons_arrows.c`

<a id="p08--meeting-rooms-ii-with-the-room-assignment"></a>
### P08 🟡 Meeting rooms II, room বরাদ্দ-সহ
<details><summary>ইঙ্গিত</summary>ব্যস্ত ঘরের জন্য (end time, room)-এর একটি min-heap আর ফাঁকা ঘর নম্বরের আরেকটি রাখো।</details>

📄 `solutions/p08_meeting_rooms.c`

<a id="p09--merge-intervals-and-insert-an-interval-in-on"></a>
### P09 🟢 Merge interval, আর O(n)-এ interval insert করো
📄 `solutions/p09_insert_merge_intervals.c`

### P10 🟡 Partition labels
<details><summary>ইঙ্গিত</summary>প্রতিটি অক্ষরের শেষ index record করো। বর্তমান অংশের end দেখা প্রতিটি অক্ষরের শেষ index পর্যন্ত বাড়াও; সেই end-এ পৌঁছালে কাটো।</details>

📄 `solutions/p10_partition_labels.c`

---

<a id="b-greedy-with-sorting-heaps-and-two-pointers"></a>
## B. Sorting, heap আর two pointer-সহ greedy

<a id="p11--task-scheduler-with-cooldown"></a>
### P11 🟡 Cooldown-সহ task scheduler
<details><summary>ইঙ্গিত</summary>উত্তর max(মোট task, (maxf − 1)(n + 1) + k), যেখানে maxf সর্বোচ্চ frequency আর k কতগুলো task-এর তা আছে।</details>

📄 `solutions/p11_task_scheduler.c`

<a id="p12--reorganise-a-string-so-no-two-neighbours-are-equal"></a>
### P12 🟡 স্ট্রিং এমনভাবে সাজাও যাতে দুই প্রতিবেশী সমান না হয়
<details><summary>ইঙ্গিত</summary>কোনো অক্ষর ⌈n/2⌉-এর বেশি বার এলে অসম্ভব। নইলে আগে জোড় অবস্থান ভরো, সবচেয়ে বেশি আসা অক্ষর দিয়ে শুরু করে।</details>

📄 `solutions/p12_reorganize_string.c`

<a id="p13--ipo-maximise-capital-after-k-projects"></a>
### P13 🔴 IPO: k-টি project-এর পর capital maximise করো
<details><summary>ইঙ্গিত</summary>প্রয়োজনীয় capital অনুযায়ী sort করো। এখন সাধ্যের প্রতিটি project profit-এর max-heap-এ push করো, তারপর সেরাটি pop করো।</details>

📄 `solutions/p13_ipo.c`

<a id="p14--course-schedule-iii-durations-and-deadlines"></a>
### P14 🔴 Course schedule III (সময়কাল আর deadline)
<details><summary>ইঙ্গিত</summary>Course deadline ক্রমে দেখো। দেরি হলে এ পর্যন্ত নেওয়া <b>দীর্ঘতম</b> course বাদ দাও (max-heap ব্যবহার করো)।</details>

📄 `solutions/p14_course_schedule_deadlines.c`

<a id="p15--minimum-railway-platforms"></a>
### P15 🟢 ন্যূনতম railway platform
📄 `solutions/p15_min_platforms.c`

<a id="p16--boats-to-save-people"></a>
### P16 🟡 মানুষ বাঁচাতে নৌকা
<details><summary>ইঙ্গিত</summary>সবচেয়ে ভারী ব্যক্তিকে কোনো নৌকায় যেতেই হবে। দুজন একসাথে আঁটলে তাকে সবচেয়ে হালকার সাথে জোড়ো।</details>

📄 `solutions/p16_boats_two_pointers.c`

<a id="p17--queue-reconstruction-by-height"></a>
### P17 🟡 Height অনুযায়ী queue reconstruction
<details><summary>ইঙ্গিত</summary>সবচেয়ে লম্বা আগে sort করো (সমতায়: k ascending), তারপর প্রত্যেককে index k-তে insert করো।</details>

📄 `solutions/p17_queue_reconstruction.c`

### P18 🟡 Two-city scheduling
<details><summary>ইঙ্গিত</summary>a[i] − b[i] অনুযায়ী sort করো। প্রথম অর্ধেক city A-তে যায়।</details>

📄 `solutions/p18_two_city_scheduling.c`

---

<a id="c-greedy-on-digits-strings-and-numbers"></a>
## C. অঙ্ক, স্ট্রিং আর সংখ্যায় greedy

<a id="p19--largest-number-formed-from-an-array"></a>
### P19 🟡 অ্যারে থেকে তৈরি বৃহত্তম সংখ্যা
<details><summary>ইঙ্গিত</summary>স্ট্রিং হিসেবে a + b > b + a হলে a-কে b-এর আগে রাখো। সব-শূন্যের ক্ষেত্রে সাবধান।</details>

📄 `solutions/p19_largest_number.c`

<a id="p20--remove-duplicate-letters-lexicographically-smallest-result"></a>
### P20 🔴 Duplicate অক্ষর সরাও (lexicographically ক্ষুদ্রতম ফল)
<details><summary>ইঙ্গিত</summary>Monotonic stack ব্যবহার করো। বড় top pop করো শুধু সেই অক্ষর পরে আবার এলে।</details>

📄 `solutions/p20_remove_duplicate_letters.c`

### P21 🟡 Monotone increasing digits
📄 `solutions/p21_monotone_digits.c`

<a id="p22--minimum-refuelling-stops"></a>
### P22 🔴 ন্যূনতম refuelling stop
<details><summary>ইঙ্গিত</summary>পেছন ফিরে ভাবো: পেরোনো প্রতিটি station max-heap-এ মনে রাখো, আর ফুরিয়ে যাওয়ার মুখে তবেই সবচেয়ে বড়টি থেকে refuel করো।</details>

📄 `solutions/p22_min_refuel_stops.c`

<a id="p23--minimum-deletions-to-make-character-frequencies-unique"></a>
### P23 🟡 অক্ষরের frequency অনন্য করতে ন্যূনতম delete
📄 `solutions/p23_unique_frequencies.c`

<a id="p24--broken-calculator-2-and-1"></a>
### P24 🟡 ভাঙা calculator (×2 আর −1)
<details><summary>ইঙ্গিত</summary>Y থেকে <b>উল্টো</b> কাজ করো: জোড় হলে অর্ধেক, বিজোড় হলে 1 যোগ।</details>

📄 `solutions/p24_broken_calculator.c`

---

## D. Divide and conquer

<a id="p25--powx-n-for-any-int-n-including-int_min"></a>
### P25 🟢 যেকোনো int n-এর জন্য pow(x, n), INT_MIN সহ
📄 `solutions/p25_pow_double.c`

<a id="p26--count-of-range-sums"></a>
### P26 🔴 Range sum-এর গণনা
<details><summary>ইঙ্গিত</summary>Prefix sum-এ merge sort ব্যবহার করো। Merge-এর সময় প্রতিটি left উপাদানের বৈধ right উপাদান একটি window বানায় যা শুধু ডানে সরে।</details>

📄 `solutions/p26_count_range_sums.c`

<a id="p27--different-ways-to-add-parentheses"></a>
### P27 🟡 বন্ধনী যোগের ভিন্ন উপায়
📄 `solutions/p27_ways_to_parenthesize.c`

### P28 🟡 Beautiful array
<details><summary>ইঙ্গিত</summary>বিজোড় বাঁয়ে আর জোড় ডানে রাখো। দুই অর্ধেক ছোট beautiful array-এর scaled copy।</details>

📄 `solutions/p28_beautiful_array.c`

<a id="p29--median-of-two-sorted-arrays-in-ologminm-n"></a>
### P29 🔴 O(log(min(m, n)))-এ দুটি sorted অ্যারের median
<details><summary>ইঙ্গিত</summary>ছোট অ্যারেতে এমন cut binary search করো যাতে left দিকে সব উপাদানের অর্ধেক থাকে আর প্রতিটি left ≤ প্রতিটি right।</details>

📄 `solutions/p29_median_two_sorted.c`

<a id="p30--search-a-row--and-column-sorted-matrix-staircase-vs-dc"></a>
### P30 🟡 Row- আর column-sorted matrix-এ search (staircase বনাম D&C)
📄 `solutions/p30_search_sorted_matrix.c`

<a id="p31--super-pow-ab-mod-1337-with-b-given-as-an-array-of-digits"></a>
### P31 🟡 Super pow: a^b mod 1337 যেখানে b অঙ্কের অ্যারে হিসেবে দেওয়া
📄 `solutions/p31_super_pow.c`

<a id="p32--matrix-exponentiation-tribonacci10¹⁸-and-counting-walks-of-length-k"></a>
### P32 🔴 Matrix exponentiation: tribonacci(10¹⁸) আর দৈর্ঘ্য k-এর walk গোনা
📄 `solutions/p32_matrix_exp_recurrence.c`

---

<a id="e-more-dc-and-voting"></a>
## E. আরও D&C আর voting

<a id="p33--multiply-strings"></a>
### P33 🟡 স্ট্রিং গুণ
📄 `solutions/p33_multiply_strings.c`

<a id="p34--majority-element-ii-more-than-n3-times"></a>
### P34 🟡 Majority element II (n/3-এর বেশি বার)
<details><summary>ইঙ্গিত</summary>দুটি candidate-সহ Boyer-Moore ব্যবহার করো। সবসময় দ্বিতীয় counting pass দিয়ে যাচাই করো।</details>

📄 `solutions/p34_majority_n3.c`

<a id="p35--skyline-with-a-sweep-line-and-heap-checked-against-the-dc-version"></a>
### P35 🔴 Sweep line আর heap-সহ skyline, D&C সংস্করণ দিয়ে যাচাই
📄 `solutions/p35_skyline_heap.c`

<a id="p36--sort-a-linked-list-top-down-and-bottom-up-with-o1-memory"></a>
### P36 🟡 Linked list sort করো (top-down, আর O(1) মেমরিতে bottom-up)
📄 `solutions/p36_sort_linked_list.c`

<a id="p37--construct-a-quad-tree-from-an-image"></a>
### P37 🟡 Image থেকে quad tree বানাও
<details><summary>ইঙ্গিত</summary>2-D prefix sum ব্যবহার করো। Square uniform যদি তার কালো গণনা 0 বা s²।</details>

📄 `solutions/p37_quad_tree.c`

<a id="p38--nuts-and-bolts-matching"></a>
### P38 🟡 Nut আর bolt matching
<details><summary>ইঙ্গিত</summary>Quicksort-style partitioning ব্যবহার করো: একটি nut bolt-গুলোকে partition করে, তারপর মিলে-যাওয়া bolt nut-গুলোকে partition করে।</details>

📄 `solutions/p38_nuts_and_bolts.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30 বা বেশি সমাধান করো, P04, P14, P22, P26 আর P29 সহ, তারপর **Phase 12 — Dynamic programming**-এ যাও।
