# Phase 3 — অনুশীলনী সমস্যা (39)

**কীভাবে অনুশীলন করবে:**
1. প্রতিটি সমস্যায় **আগে brute force লেখো** (সাধারণত O(n²) বা O(n³))। এটাই তোমার test oracle।
2. তারপর optimised সংস্করণ লেখো আর দুটোকে random ইনপুটে তুলনা করো। `../solutions/`-এর প্রতিটি
   সমাধান ঠিক এটাই করে, `common_rand.h`-এর ছোট random generator ব্যবহার করে।
3. ইঙ্গিত দেখো শুধু 20 মিনিটের আসল চেষ্টার পর।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | কৌশল | সমস্যা |
|---------|-----------|----------|
| A | অ্যারের মৌলিক বিষয় আর in-place কৌশল | 1 – 5 |
| B | Prefix sums আর difference arrays | 6 – 9 |
| C | Two pointers | 10 – 15 |
| D | Sliding window | 16 – 21 |
| E | Kadane, voting, interval, বিন্যাস | 22 – 27 |
| F | ম্যাট্রিক্স | 28 – 31 |
| G | স্ট্রিং আর pattern matching | 32 – 39 |

---

<a id="a-array-basics--in-place-tricks"></a>
## A. অ্যারের মৌলিক বিষয় আর in-place কৌশল

<a id="p01--best-time-to-buy-and-sell-a-stock"></a>
### P01 🟢 স্টক কেনা-বেচার সেরা সময়
`prices[i]` হলো দিন i-এর দাম। একবার কিনে পরে বেচো যাতে সর্বোচ্চ লাভ হয় (লাভ সম্ভব না হলে 0)।
`[7,1,5,3,6,4] → 5`

<details><summary>ইঙ্গিত</summary>এ পর্যন্ত দেখা সর্বনিম্ন দাম মনে রাখো।</details>

📄 `solutions/p01_stock_profit.c`

<a id="p02--leaders-in-an-array"></a>
### P02 🟢 অ্যারেতে leader
Leader তার ডানের সবকিছুর চেয়ে কঠোরভাবে বড়। `[16,17,4,3,5,2] → 17 5 2`

<details><summary>ইঙ্গিত</summary>ডান থেকে স্ক্যান করো আর চলতি সর্বোচ্চ রাখো।</details>

📄 `solutions/p02_leaders.c`

<a id="p03--product-of-the-array-except-self"></a>
### P03 🟡 নিজেকে বাদ দিয়ে অ্যারের গুণফল
`out[i]` = `a[i]` বাদে সব উপাদানের গুণফল বের করো। ভাগ চলবে না, O(n)। `[1,2,3,4] → [24,12,8,6]`

<details><summary>ইঙ্গিত</summary>

out[i] = (i-এর বাঁয়ের উপাদানের গুণফল) × (i-এর ডানের উপাদানের গুণফল)। বাঁয়ের গুণফল `out`-এ বানাও, তারপর চলতি গুণফল নিয়ে ডান থেকে ঘোরো।
</details>

📄 `solutions/p03_product_except_self.c`

<a id="p04--equilibrium-pivot-index"></a>
### P04 🟢 সাম্য (pivot) index
প্রথম index খোঁজো যেখানে বাঁয়ের যোগফল ডানের যোগফলের সমান। `[1,7,3,6,5,6] → 3`

<details><summary>ইঙ্গিত</summary>right = total − left − a[i]</details>

📄 `solutions/p04_equilibrium.c`

<a id="p05--all-duplicates-o1-extra-space"></a>
### P05 🟡 সব ডুপ্লিকেট, O(1) অতিরিক্ত জায়গা
n-টি মান 1..n-এ, প্রতিটি একবার বা দুবার আসে। দুবার আসাগুলোর তালিকা দাও। `[4,3,2,7,8,2,3,1] → 2 3`

<details><summary>ইঙ্গিত</summary>

মান v হলো index v−1-এর "মালিক"। `a[v-1]` ঋণাত্মক করে চিহ্নিত করো। আগে থেকেই ঋণাত্মক হলে v ডুপ্লিকেট। শেষে চিহ্ন ফিরিয়ে দাও।
</details>

📄 `solutions/p05_find_duplicates_inplace.c`

---

<a id="b-prefix-sums--difference-arrays"></a>
## B. Prefix sums আর difference arrays

<a id="p06--2d-range-sum-queries"></a>
### P06 🟡 2D range-sum প্রশ্ন
ম্যাট্রিক্স এমনভাবে আগে থেকে প্রস্তুত করো যাতে যেকোনো আয়তক্ষেত্রের যোগফল O(1)-এ বলা যায়।

<details><summary>ইঙ্গিত</summary>

শূন্যের একটি অতিরিক্ত সারি ও কলামসহ S[i][j] ব্যবহার করো, তারপর inclusion–exclusion: S[r2+1][c2+1] − S[r1][c2+1] − S[r2+1][c1] + S[r1][c1]।
</details>

📄 `solutions/p06_range_sum_2d.c`

<a id="p07--flight-bookings--maximum-overlap"></a>
### P07 🟡 Flight bookings / সর্বোচ্চ overlap
Booking `{first, last, seats}` flight first..last-এ আসন যোগ করে। প্রতিটি flight-এর মোট ফেরত দাও।
`[[1,2,10],[2,3,20],[2,5,25]], n=5 → [10,55,45,25,25]`। সাথে একসাথে চলা মিটিংয়ের সর্বোচ্চ সংখ্যা খোঁজো।

<details><summary>ইঙ্গিত</summary>Difference array ব্যবহার করো: <code>D[first] += seats; D[last+1] -= seats;</code>, তারপর prefix sum নাও।</details>

📄 `solutions/p07_flight_bookings.c`

<a id="p08--count-the-subarrays-with-an-even-sum"></a>
### P08 🟡 জোড় যোগফলের subarray গোনো
<details><summary>ইঙ্গিত</summary>

sum(l..r) জোড় ⇔ P[r+1] আর P[l]-এর সমতা একই। জোড় আর বিজোড় prefix sum গোনো (P[0] = 0 সহ), তারপর উত্তর C(E,2) + C(O,2)।
</details>

📄 `solutions/p08_even_sum_subarrays.c`

<a id="p09--longest-subarray-with-equal-numbers-of-0s-and-1s"></a>
### P09 🔴 সমান 0 আর 1-ওয়ালা দীর্ঘতম subarray
`[0,1,0,0,1,1,0] → 6`

<details><summary>ইঙ্গিত</summary>

0-কে −1 দিয়ে বদলাও। তখন সুষম subarray-এর যোগফল 0, মানে দুটি সমান prefix sum। Prefix sum [−n, n]-এ থাকে, তাই প্রতিটি মানের প্রথম index আকার 2n+1-এর অ্যারেতে রাখা যায় (hash map লাগে না)।
</details>

📄 `solutions/p09_equal_zeros_ones.c`

---

## C. Two pointers

### P10 🟡 3Sum
যোগফল 0-এর সব **অনন্য** ত্রয়ী খোঁজো। `[-1,0,1,2,-1,-4] → [-1,-1,2] [-1,0,1]`

<details><summary>ইঙ্গিত</summary>

Sort করো, তারপর i স্থির করে বাকিতে two-pointer pair খোঁজ চালাও। ডুপ্লিকেট ত্রয়ী এড়াতে সমান মান বাদ দাও: i-এর জন্যও, hit-এর পর l/r-এর জন্যও।
</details>

📄 `solutions/p10_three_sum.c`

<a id="p11--container-with-the-most-water"></a>
### P11 🟡 সবচেয়ে বেশি জল ধরা container
`min(h[l], h[r]) · (r − l)` সর্বোচ্চ করতে দুটি রেখা বাছো। `[1,8,6,2,5,4,8,3,7] → 49`

<details><summary>ইঙ্গিত</summary>

দুই প্রান্ত থেকে শুরু করে সবসময় **ছোট** রেখা সরাও। সেটা রাখলে শুধু ছোট ক্ষেত্রফল মেলে।
</details>

📄 `solutions/p11_container_water.c`

<a id="p12--trapping-rain-water"></a>
### P12 🔴 বৃষ্টির জল আটকানো
`[0,1,0,2,1,0,1,3,2,1,2,1] → 6`

<details><summary>ইঙ্গিত</summary>

i-এর ওপর জল min(maxLeft, maxRight) − h[i]। Two-pointer সংস্করণ: যে দিকে চলতি সর্বোচ্চ ছোট সেটাই bottleneck, তাই সেই দিক process করো।
</details>

📄 `solutions/p12_trapping_rain_water.c`

<a id="p13--merge-sorted-arrays-in-place"></a>
### P13 🟢 Sorted অ্যারে in place merge করো
`a`-তে m-টি উপাদানের পর n-টি ফাঁকা জায়গা, আর `b`-তে n-টি উপাদান। b-কে a-তে merge করো।

<details><summary>ইঙ্গিত</summary><b>পেছন</b> থেকে ভরো, যাতে না-পড়া কিছু overwrite না হয়।</details>

📄 `solutions/p13_merge_in_place.c`

<a id="p14--squares-of-a-sorted-array"></a>
### P14 🟢 Sorted অ্যারের বর্গ
সেগুলো O(n)-এ sorted ক্রমে ফেরত দাও। `[-4,-1,0,3,10] → [0,1,9,16,100]`

<details><summary>ইঙ্গিত</summary>সবচেয়ে বড় বর্গ সবসময় দুই প্রান্তের একটিতে।</details>

📄 `solutions/p14_sorted_squares.c`

<a id="p15--is-s-a-subsequence-of-t"></a>
### P15 🟢 s কি t-এর subsequence?
`"ahbgdc"`-এ `"abc"` → হ্যাঁ।

📄 `solutions/p15_is_subsequence.c`

---

## D. Sliding window

<a id="p16--first-negative-number-in-every-window-of-size-k"></a>
### P16 🟡 আকার k-এর প্রতিটি window-এ প্রথম ঋণাত্মক সংখ্যা
`[12,-1,-7,8,-15,30,16,28], k=3 → -1 -1 -7 -15 -15 0`

<details><summary>ইঙ্গিত</summary>ঋণাত্মক সংখ্যার index-এর queue রাখো, আর বাইরে সরে যাওয়াগুলো বাদ দাও।</details>

📄 `solutions/p16_first_negative_window.c`

<a id="p17--longest-substring-with-at-most-k-distinct-characters"></a>
### P17 🟡 সর্বোচ্চ k-টি ভিন্ন অক্ষরের দীর্ঘতম substring
`"eceba", k=2 → 3`

<details><summary>ইঙ্গিত</summary><code>count[256]</code> আর একটি <code>distinct</code> কাউন্টার ব্যবহার করো যা কোনো count 0 আর 1-এর মধ্যে বদলালে বদলায়।</details>

📄 `solutions/p17_at_most_k_distinct.c`

<a id="p18--minimum-window-substring"></a>
### P18 🔴 ন্যূনতম window substring
s-এর ক্ষুদ্রতম substring খোঁজো যাতে t-এর সব অক্ষর আছে, সংখ্যাসহ। `"ADOBECODEBANC", "ABC" → "BANC"`

<details><summary>ইঙ্গিত</summary>

`need[c]` আর `missing` রাখো। r বাড়াও। যতক্ষণ missing == 0, window লিখে রাখো আর l থেকে ছোট করো।
</details>

📄 `solutions/p18_min_window_substring.c`

<a id="p19--maximum-consecutive-ones-with-at-most-k-flips"></a>
### P19 🟡 সর্বোচ্চ k-টি flip-এ সর্বোচ্চ পরপর 1
`[1,1,1,0,0,0,1,1,1,1,0], k=2 → 6`

<details><summary>ইঙ্গিত</summary>এটা সর্বোচ্চ k শূন্যওয়ালা দীর্ঘতম window।</details>

📄 `solutions/p19_max_ones_k_flips.c`

<a id="p20--find-all-anagrams-of-p-in-s"></a>
### P20 🟡 s-এ p-এর সব anagram খোঁজো
`"cbaebabacd", "abc" → [0, 6]`

<details><summary>ইঙ্গিত</summary>

আকার |p|-এর নির্দিষ্ট window ব্যবহার করো। একটি কাউন্টার রাখো 26টি অক্ষরের কতগুলো এখন মেলে, আর প্রতি slide-এ বদলানো 2টি অক্ষরের জন্য তা আপডেট করো।
</details>

📄 `solutions/p20_find_anagrams.c`

<a id="p21--longest-repeating-character-replacement"></a>
### P21 🔴 দীর্ঘতম পুনরাবৃত্ত অক্ষর প্রতিস্থাপন
তুমি সর্বোচ্চ k-টি অক্ষর বদলাতে পারো। একই অক্ষরের দীর্ঘতম substring খোঁজো যা পাওয়া যায়। `"AABABBA", k=1 → 4`

<details><summary>ইঙ্গিত</summary>

Window বৈধ যদি দৈর্ঘ্য − (সবচেয়ে ঘন অক্ষরের গণনা) ≤ k। চলতি সর্বোচ্চ ফ্রিকোয়েন্সি কখনো কমাতে হয় না।
</details>

📄 `solutions/p21_char_replacement.c`

---

<a id="e-kadane-voting-intervals-permutations"></a>
## E. Kadane, voting, interval, বিন্যাস

<a id="p22--next-permutation"></a>
### P22 🟡 পরের বিন্যাস (Next permutation)
In place পরের lexicographic ক্রমে সাজাও, শেষটার পর আবার শুরুতে। `[1,3,5,4,2] → [1,4,2,3,5]`

<details><summary>ইঙ্গিত</summary>

1. a[i] < a[i+1] এমন সবচেয়ে ডানের i খোঁজো।
2. a[i]-কে তার চেয়ে বড় সবচেয়ে ডানের উপাদানের সাথে অদলবদল করো।
3. i-এর পরের লেজ উল্টাও।
</details>

📄 `solutions/p22_next_permutation.c`

<a id="p23--maximum-product-subarray"></a>
### P23 🟡 সর্বোচ্চ গুণফল subarray
`[2,3,-2,4] → 6`, `[-2,3,-4] → 24`

<details><summary>ইঙ্গিত</summary>i-তে শেষ max আর min গুণফল দুটোই রাখো, আর a[i] < 0 হলে তাদের অদলবদল করো।</details>

📄 `solutions/p23_max_product_subarray.c`

<a id="p24--maximum-circular-subarray-sum"></a>
### P24 🟡 সর্বোচ্চ circular subarray যোগফল
`[5,-3,5] → 10`

<details><summary>ইঙ্গিত</summary>

উত্তর max(Kadane, total − ন্যূনতম subarray), শুধু সব সংখ্যা ঋণাত্মক হলে নয়।
</details>

📄 `solutions/p24_max_circular_subarray.c`

<a id="p25--elements-appearing-more-than-n3-times"></a>
### P25 🔴 n/3-এর বেশি বার আসা উপাদান
<details><summary>ইঙ্গিত</summary>দুটি প্রার্থী আর দুটি কাউন্টারসহ Boyer–Moore, তারপর দুটোই যাচাই করো।</details>

📄 `solutions/p25_majority_n3.c`

<a id="p26--insert-an-interval"></a>
### P26 🟡 Interval insert করো
non-overlapping interval-এর sorted তালিকায় insert করো আর প্রয়োজনমতো merge করো। `[[1,3],[6,9]] + [2,5] → [[1,5],[6,9]]`

<details><summary>ইঙ্গিত</summary>তার আগের interval কপি করো, overlap করা সব merge করো, তারপর বাকিটা কপি করো। O(n)।</details>

📄 `solutions/p26_insert_interval.c`

<a id="p27--minimum-meeting-rooms"></a>
### P27 🟡 ন্যূনতম মিটিং রুম
মিটিং `[start, end)`। `[[0,30],[5,10],[15,20]] → 2`

<details><summary>ইঙ্গিত</summary>

Start সময় আর end সময় আলাদা করে sort করো, তারপর two pointers দিয়ে চলো: পরের end-এর আগে একটি start মানে আরেকটি রুম।
</details>

📄 `solutions/p27_meeting_rooms.c`

---

<a id="f-matrices"></a>
## F. ম্যাট্রিক্স

<a id="p28--rotate-a-matrix-90-by-layers-4-way-swaps"></a>
### P28 🟡 ম্যাট্রিক্স স্তরে স্তরে 90° ঘোরাও (4-way অদলবদল)
<details><summary>ইঙ্গিত</summary>

প্রতিটি স্তর আর offset-এ চারটি ঘর ঘোরে: left → top → right → bottom → left। একটি temporary রাখো।
</details>

📄 `solutions/p28_rotate_matrix_layers.c`

<a id="p29--generate-a-spiral-matrix"></a>
### P29 🟡 Spiral ম্যাট্রিক্স বানাও
n×n ম্যাট্রিক্স spiral ক্রমে 1..n² দিয়ে ভরো।

<details><summary>ইঙ্গিত</summary>দিক-ভেক্টর (right, down, left, up) ব্যবহার করো আর পরের ঘর আটকানো বা ভরা থাকলে ডানে ঘোরো।</details>

📄 `solutions/p29_spiral_generate.c`

<a id="p30--search-a-row--and-column-sorted-matrix"></a>
### P30 🟡 Row- আর column-sorted ম্যাট্রিক্সে খোঁজ
<details><summary>ইঙ্গিত</summary>

ওপর-ডান থেকে শুরু করো। মান target-এর বড় হলে বাঁয়ে যাও, ছোট হলে নিচে যাও। এটা O(R + C)।
</details>

📄 `solutions/p30_staircase_search.c`

<a id="p31--set-matrix-zeroes-with-o1-space"></a>
### P31 🔴 O(1) জায়গায় ম্যাট্রিক্স শূন্য সেট করো
<details><summary>ইঙ্গিত</summary>

সারি 0 আর কলাম 0 চিহ্ন হিসেবে ব্যবহার করো, আর কলাম 0-এর জন্য একটি বাড়তি flag। চিহ্ন নিচ থেকে ওপরে প্রয়োগ করো।
</details>

📄 `solutions/p31_set_matrix_zeroes.c`

---

<a id="g-strings--pattern-matching"></a>
## G. স্ট্রিং আর pattern matching

<a id="p32--longest-common-prefix"></a>
### P32 🟢 দীর্ঘতম সাধারণ prefix
`["flower","flow","flight"] → "fl"`

📄 `solutions/p32_longest_common_prefix.c`

<a id="p33--string-compression-in-place"></a>
### P33 🟡 In place স্ট্রিং সংকোচন
`"aabcccccaaa" → "a2bc5a3"`, `"aaaaaaaaaaaa" → "a12"`

<details><summary>ইঙ্গিত</summary>

Read/write pointers ব্যবহার করো। আউটপুট কখনো ইনপুটের চেয়ে লম্বা নয়, তাই in place লেখা নিরাপদ। বহু-অঙ্কের গণনা অঙ্ক ধরে ধরে লেখো।
</details>

📄 `solutions/p33_string_compression.c`

<a id="p34--is-one-string-a-rotation-of-another"></a>
### P34 🟢 একটি স্ট্রিং কি অন্যটির rotation?
`"waterbottle", "erbottlewat" → হ্যাঁ`

<details><summary>ইঙ্গিত</summary>a-এর প্রতিটি rotation a + a-এর ভেতরে থাকে।</details>

📄 `solutions/p34_string_rotation.c`

<a id="p35--repeated-substring-pattern--smallest-period"></a>
### P35 🔴 পুনরাবৃত্ত substring pattern / ক্ষুদ্রতম পর্যায়
`"abab" → হ্যাঁ ("ab"×2)`, `"aba" → না`

<details><summary>ইঙ্গিত</summary>

সম্ভাব্য পর্যায় p = n − π[n−1]। স্ট্রিংটি পূর্ণ পুনরাবৃত্তি যদি ও কেবল যদি n % p == 0 আর p < n।
</details>

📄 `solutions/p35_repeated_pattern_period.c`

<a id="p36--repeated-dna-sequences"></a>
### P36 🟡 পুনরাবৃত্ত DNA অনুক্রম
ACGT-র স্ট্রিংয়ে একাধিকবার আসা সব দৈর্ঘ্য-10 substring খোঁজো।

<details><summary>ইঙ্গিত</summary>

প্রতিটি অক্ষর 2 বিটে encode করো। তখন window একটি 20-bit সংখ্যা, কোনো collision-হীন rolling hash। কোডগুলো আকার 2²⁰-এর অ্যারেতে গোনো।
</details>

📄 `solutions/p36_repeated_dna.c`

<a id="p37--z-algorithm-applications"></a>
### P37 🟡 Z-algorithm-এর প্রয়োগ
Pattern-এর উপস্থিতি গোনো, Z-কে brute force দিয়ে যাচাই করো, আর দীর্ঘতম prefix খোঁজো যা স্ট্রিংয়ে অন্যত্র আবার আসে।

📄 `solutions/p37_z_applications.c`

<a id="p38--reverse-words-cleaning-up-spaces"></a>
### P38 🟡 শব্দ উল্টাও, স্পেস পরিষ্কার করে
`"  the sky   is  blue  " → "blue is sky the"`, in place।

<details><summary>ইঙ্গিত</summary>Read/write pointers দিয়ে স্পেস সংকুচিত করো, পুরো স্ট্রিং উল্টাও, তারপর প্রতিটি শব্দ উল্টাও।</details>

📄 `solutions/p38_reverse_words_robust.c`

<a id="p39--palindrome-after-deleting-at-most-one-character"></a>
### P39 🟡 সর্বোচ্চ একটি অক্ষর মুছে প্যালিনড্রোম
`"abca" → হ্যাঁ`

<details><summary>ইঙ্গিত</summary>

প্রথম mismatch-এ বাম বা ডান অক্ষর বাদ দিয়ে চেষ্টা করো, আর দেখো বাকিটা প্যালিনড্রোম কিনা।
</details>

📄 `solutions/p39_palindrome_one_deletion.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30+ সমাধান করো, তারপর **Phase 4 — Recursion আর Backtracking**-এ যাও।
