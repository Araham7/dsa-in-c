# Phase 11 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Har greedy idea ke liye, **niyam** likho ("end se sort", "sabse bada affordable lo") aur phir code karne se pehle ek chhote counter-example se use **todne** ki koshish karo.
2. **Pehle brute force** likho (saare subsets, saare kram, ya chhota DP). Phir apne greedy ko random inputs par usse compare karo.
   Yahan har solution theek yahi karta hai, aur yahi is phase ka mukhya hunar hai.
3. Divide and conquer ke liye, **teen hisse** (divide / conquer / combine) aur **recurrence** likho, phir
   master theorem se complexity nikaalo.
4. Shared helpers `heap.h`, `dsu.h` aur `rnd.h` hain.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Greedy ke classics | 1 – 10 |
| B. Sorting, heaps aur two pointers ke saath greedy | 11 – 18 |
| C. Digits, strings aur numbers par greedy | 19 – 24 |
| D. Divide and conquer | 25 – 32 |
| E. Aur D&C aur voting | 33 – 38 |

```mermaid
flowchart TD
    A["problem"] --> B{"intervals?"}
    B -- Haan --> B1["merge: start se sort<br/>keep/stab/remove: end se sort<br/>rooms: +1/-1 sweep"]
    A --> C{"baar-baar best<br/>available chunna?"}
    C -- Haan --> C1["heap greedy"]
    A --> D{"sort ke baad<br/>pairing / matching?"}
    D -- Haan --> D1["two pointers"]
    A --> E{"deletions ke baad<br/>sabse chhota result?"}
    E -- Haan --> E1["monotonic stack"]
    A --> F{"halves mein todo aur<br/>combine?"}
    F -- Haan --> F1["divide and conquer<br/>(+ master theorem)"]
    A --> G{"bahut bada exponent / recurrence?"}
    G -- Haan --> G1["fast power /<br/>matrix exponentiation"]
```

---

<a id="a-greedy-classics"></a>
## A. Greedy ke classics

### P01 🟢 Assign cookies
<details><summary>Hint</summary>Dono lists sort karo. Har bachche ko sabse chhoti cookie do jo kaafi badi ho.</details>

📄 `solutions/p01_assign_cookies.c`

### P02 🟢 Lemonade change
<details><summary>Hint</summary>20 ke liye, 5 + 5 + 5 se pehle 10 + 5 wapas do. Fives rakhna zyada keemti hai.</details>

📄 `solutions/p02_lemonade_change.c`

### P03 🟡 Gas station circuit
<details><summary>Hint</summary>Agar tank station i par negative ho jaaye, to current start aur i ke beech koi start kaam nahi kar sakta. i + 1 se dobara shuru karo.</details>

📄 `solutions/p03_gas_station.c`

### P04 🔴 Candy distribution
<details><summary>Hint</summary>Do passes karo: left padosiyon ke liye left se right, phir right padosiyon ke liye right se left (max lete hue).</details>

📄 `solutions/p04_candy.c`

<a id="p05--minimum-taps-to-water-a-garden-also-video-stitching"></a>
### P05 🔴 Garden ko paani dene ke liye minimum taps (video stitching bhi)
<details><summary>Hint</summary>Har tap ko interval mein badlo, har start point ke liye sabse door pahunch rakho, phir "jump game II" chalao.</details>

📄 `solutions/p05_jump_game_cover.c`

<a id="p06--non-overlapping-intervals-fewest-removals"></a>
### P06 🟡 Non-overlapping intervals (sabse kam removals)
📄 `solutions/p06_non_overlapping_intervals.c`

<a id="p07--minimum-arrows-to-burst-balloons"></a>
### P07 🟡 Balloons phodne ke liye minimum arrows
<details><summary>Hint</summary>End se sort karo. Comparator mein values compare karo; unhe ghatao mat, kyunki coordinates INT_MIN ya INT_MAX ke paas ho sakte hain.</details>

📄 `solutions/p07_burst_balloons_arrows.c`

<a id="p08--meeting-rooms-ii-with-the-room-assignment"></a>
### P08 🟡 Meeting rooms II, room assignment ke saath
<details><summary>Hint</summary>Busy rooms ke liye (end time, room) ka ek min-heap aur khaali room numbers ka doosra rakho.</details>

📄 `solutions/p08_meeting_rooms.c`

<a id="p09--merge-intervals-and-insert-an-interval-in-on"></a>
### P09 🟢 Merge intervals, aur O(n) mein interval insert karo
📄 `solutions/p09_insert_merge_intervals.c`

### P10 🟡 Partition labels
<details><summary>Hint</summary>Har letter ka aakhri index record karo. Current part ka end har dekhe letter ke aakhri index tak badhao; jab us end par pahuncho tab kaato.</details>

📄 `solutions/p10_partition_labels.c`

---

<a id="b-greedy-with-sorting-heaps-and-two-pointers"></a>
## B. Sorting, heaps aur two pointers ke saath greedy

<a id="p11--task-scheduler-with-cooldown"></a>
### P11 🟡 Cooldown ke saath task scheduler
<details><summary>Hint</summary>Jawab max(kul tasks, (maxf − 1)(n + 1) + k) hai, jahan maxf sabse zyada frequency hai aur k kitne tasks mein woh hai.</details>

📄 `solutions/p11_task_scheduler.c`

<a id="p12--reorganise-a-string-so-no-two-neighbours-are-equal"></a>
### P12 🟡 String ko aise sajao ki koi do padosi barabar na hon
<details><summary>Hint</summary>Asambhav hai agar koi letter ⌈n/2⌉ se zyada baar aaye. Warna pehle even positions bharo, sabse zyada aane wale letter se shuru karke.</details>

📄 `solutions/p12_reorganize_string.c`

<a id="p13--ipo-maximise-capital-after-k-projects"></a>
### P13 🔴 IPO: k projects ke baad capital maximise karo
<details><summary>Hint</summary>Zaroori capital se sort karo. Har woh project jo ab afford ho profits ke max-heap mein push karo, phir best pop karo.</details>

📄 `solutions/p13_ipo.c`

<a id="p14--course-schedule-iii-durations-and-deadlines"></a>
### P14 🔴 Course schedule III (durations aur deadlines)
<details><summary>Hint</summary>Courses ko deadline kram mein dekho. Agar late ho jao, ab tak liya <b>sabse lamba</b> course chhodo (max-heap use karo).</details>

📄 `solutions/p14_course_schedule_deadlines.c`

### P15 🟢 Minimum railway platforms
📄 `solutions/p15_min_platforms.c`

<a id="p16--boats-to-save-people"></a>
### P16 🟡 Logon ko bachaane ke liye boats
<details><summary>Hint</summary>Sabse bhaari insaan ko kisi boat mein jaana hi hai. Agar dono saath fit hon to use sabse halke ke saath jodo.</details>

📄 `solutions/p16_boats_two_pointers.c`

<a id="p17--queue-reconstruction-by-height"></a>
### P17 🟡 Height se queue reconstruction
<details><summary>Hint</summary>Sabse lambe pehle sort karo (barabari: k ascending), phir har insaan ko index k par insert karo.</details>

📄 `solutions/p17_queue_reconstruction.c`

### P18 🟡 Two-city scheduling
<details><summary>Hint</summary>a[i] − b[i] se sort karo. Pehla aadha city A jaata hai.</details>

📄 `solutions/p18_two_city_scheduling.c`

---

<a id="c-greedy-on-digits-strings-and-numbers"></a>
## C. Digits, strings aur numbers par greedy

<a id="p19--largest-number-formed-from-an-array"></a>
### P19 🟡 Array se bana sabse bada number
<details><summary>Hint</summary>a ko b se pehle rakho jab strings ki tarah a + b > b + a ho. Sab-zeros wale case par dhyan do.</details>

📄 `solutions/p19_largest_number.c`

<a id="p20--remove-duplicate-letters-lexicographically-smallest-result"></a>
### P20 🔴 Duplicate letters hatao (lexicographically sabse chhota result)
<details><summary>Hint</summary>Monotonic stack use karo. Bada top sirf tab pop karo jab woh letter baad mein phir aaye.</details>

📄 `solutions/p20_remove_duplicate_letters.c`

### P21 🟡 Monotone increasing digits
📄 `solutions/p21_monotone_digits.c`

### P22 🔴 Minimum refuelling stops
<details><summary>Hint</summary>Peeche mud kar socho: paar kiya har station max-heap mein yaad rakho, aur sirf khatam hone wale ho tab sabse bade se refuel karo.</details>

📄 `solutions/p22_min_refuel_stops.c`

<a id="p23--minimum-deletions-to-make-character-frequencies-unique"></a>
### P23 🟡 Character frequencies unique banaane ke liye minimum deletions
📄 `solutions/p23_unique_frequencies.c`

<a id="p24--broken-calculator-2-and-1"></a>
### P24 🟡 Toota calculator (×2 aur −1)
<details><summary>Hint</summary>Y se <b>ulta</b> kaam karo: even ho to aadha karo, odd ho to 1 jodo.</details>

📄 `solutions/p24_broken_calculator.c`

---

## D. Divide and conquer

<a id="p25--powx-n-for-any-int-n-including-int_min"></a>
### P25 🟢 Kisi bhi int n ke liye pow(x, n), INT_MIN samet
📄 `solutions/p25_pow_double.c`

<a id="p26--count-of-range-sums"></a>
### P26 🔴 Range sums ki ginti
<details><summary>Hint</summary>Prefix sums par merge sort use karo. Merge karte waqt, har left element ke liye valid right elements ek window banate hain jo sirf right khisakti hai.</details>

📄 `solutions/p26_count_range_sums.c`

<a id="p27--different-ways-to-add-parentheses"></a>
### P27 🟡 Parentheses jodne ke alag tareeke
📄 `solutions/p27_ways_to_parenthesize.c`

### P28 🟡 Beautiful array
<details><summary>Hint</summary>Odds left par aur evens right par rakho. Dono halves chhote beautiful arrays ki scaled copies hain.</details>

📄 `solutions/p28_beautiful_array.c`

<a id="p29--median-of-two-sorted-arrays-in-ologminm-n"></a>
### P29 🔴 O(log(min(m, n))) mein do sorted arrays ka median
<details><summary>Hint</summary>Chhote array mein aisa cut binary search karo ki left side mein saare elements ka aadha ho aur har left element ≤ har right element.</details>

📄 `solutions/p29_median_two_sorted.c`

<a id="p30--search-a-row--and-column-sorted-matrix-staircase-vs-dc"></a>
### P30 🟡 Row- aur column-sorted matrix mein search (staircase vs D&C)
📄 `solutions/p30_search_sorted_matrix.c`

<a id="p31--super-pow-ab-mod-1337-with-b-given-as-an-array-of-digits"></a>
### P31 🟡 Super pow: a^b mod 1337 jahan b digits ke array ki tarah diya hai
📄 `solutions/p31_super_pow.c`

<a id="p32--matrix-exponentiation-tribonacci10¹⁸-and-counting-walks-of-length-k"></a>
### P32 🔴 Matrix exponentiation: tribonacci(10¹⁸) aur lambai k ke walks ginna
📄 `solutions/p32_matrix_exp_recurrence.c`

---

<a id="e-more-dc-and-voting"></a>
## E. Aur D&C aur voting

<a id="p33--multiply-strings"></a>
### P33 🟡 Strings ka guna
📄 `solutions/p33_multiply_strings.c`

<a id="p34--majority-element-ii-more-than-n3-times"></a>
### P34 🟡 Majority element II (n/3 se zyada baar)
<details><summary>Hint</summary>Do candidates ke saath Boyer-Moore use karo. Unhe hamesha doosre counting pass se verify karo.</details>

📄 `solutions/p34_majority_n3.c`

<a id="p35--skyline-with-a-sweep-line-and-heap-checked-against-the-dc-version"></a>
### P35 🔴 Sweep line aur heap ke saath skyline, D&C version se jaancha gaya
📄 `solutions/p35_skyline_heap.c`

<a id="p36--sort-a-linked-list-top-down-and-bottom-up-with-o1-memory"></a>
### P36 🟡 Linked list sort karo (top-down, aur O(1) memory ke saath bottom-up)
📄 `solutions/p36_sort_linked_list.c`

<a id="p37--construct-a-quad-tree-from-an-image"></a>
### P37 🟡 Image se quad tree banao
<details><summary>Hint</summary>2-D prefix sum use karo. Square uniform hai agar uski black count 0 ya s² ho.</details>

📄 `solutions/p37_quad_tree.c`

<a id="p38--nuts-and-bolts-matching"></a>
### P38 🟡 Nuts aur bolts matching
<details><summary>Hint</summary>Quicksort-style partitioning use karo: ek nut bolts ko partition karta hai, phir matching bolt nuts ko partition karta hai.</details>

📄 `solutions/p38_nuts_and_bolts.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30 ya zyada hal karo, P04, P14, P22, P26 aur P29 samet, phir **Phase 12 — Dynamic programming** par jao.
