# Phase 8 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. আগে জিজ্ঞেস করো: **"আমার তাৎক্ষণিক কী খুঁজতে হবে?"** সেটাই তোমার map বা set-এর key।
2. ঠিক করো **value**-তে কী: গণনা, প্রথম index, শেষ index, বা pointer।
3. Key ছোট হলে (অক্ষর, অঙ্ক, মান 0..k), সাধারণ অ্যারে ব্যবহার করো। সেটাই hash table।
4. প্রতিটি সমাধান `rnd.h` include করে আর random input-এ একটি ধীর brute force-এর সাথে নিজেকে যাচাই করে।
   বেশিরভাগ `hmap.h` ব্যবহার করে (একটি `long long → long long` map)। Rolling-hash-গুলো `rhash.h` ব্যবহার করে (double hash)।
   শুরুর আগে দুটি header পড়ো। এগুলো ছোট।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. Frequency counting | 1 – 8 |
| B. Pair আর prefix sum | 9 – 15 |
| C. Set আর sliding window | 16 – 21 |
| D. Rolling hash | 22 – 27 |
| E. নিজের table নকশা করো | 28 – 33 |
| F. প্রয়োগ | 34 – 38 |

```mermaid
flowchart TD
    A["সমস্যা"] --> B{"জিনিস গুনছ?<br/>anagram, duplicate, top-k"}
    B -- হ্যাঁ --> B1["count map<br/>(alphabet ছোট হলে অ্যারে)"]
    A --> C{"target sum-এর<br/>জোড়া / tuple?"}
    C -- হ্যাঁ --> C1["complement lookup<br/>বা meet in the middle"]
    A --> D{"SUBARRAY sum / balance / divisibility?"}
    D -- হ্যাঁ --> D1["prefix sum + map<br/>count, বা প্রথম index"]
    A --> E{"distinct /<br/>দরকারি অক্ষরের window?"}
    E -- হ্যাঁ --> E1["sliding window + count map"]
    A --> F{"SUBSTRING তুলনা করছ?"}
    F -- হ্যাঁ --> F1["rolling hash<br/>+ দৈর্ঘ্যে binary search"]
```

---

## A. Frequency counting

<a id="p01--valid-anagram-lowercase-any-bytes-and-a-phrase-version-that-ignores-case-and-punctuation"></a>
### P01 🟢 Valid anagram: ছোট হাতের অক্ষর, যেকোনো byte, আর একটি phrase সংস্করণ যা case ও যতিচিহ্ন উপেক্ষা করে
<details><summary>ইঙ্গিত</summary>a-এর প্রতিটি অক্ষরে +1 আর b-এর প্রতিটি অক্ষরে −1 যোগ করো; প্রতিটি গণনা 0-তে শেষ হতে হবে। <code>(unsigned char)</code> দিয়ে index করো কারণ <code>char</code> signed হতে পারে।</details>

📄 `solutions/p01_valid_anagram.c`

<a id="p02--group-anagrams-groups-in-order-of-first-appearance"></a>
### P02 🟡 Anagram group করো (প্রথম উপস্থিতির ক্রমে group)
<details><summary>ইঙ্গিত</summary>Group-এর key হলো অক্ষর sorted করা শব্দ। সেই key hash করো। দুটি আলাদা key-এর hash একই হতে পারে, তাই রাখা key-ও তুলনা করো।</details>

📄 `solutions/p02_group_anagrams.c`

<a id="p03--first-unique-character-in-one-pass-over-the-string"></a>
### P03 🟢 প্রথম অনন্য অক্ষর, স্ট্রিংয়ে এক pass-এ
<details><summary>ইঙ্গিত</summary><code>first[c]</code> = c-এর index রাখো, বা c পুনরাবৃত্ত হলে −2। উত্তর ক্ষুদ্রতম ≥ 0 মান।</details>

📄 `solutions/p03_first_unique_char.c`

<a id="p04--top-k-frequent-elements-in-on-ties-broken-by-smaller-value"></a>
### P04 🟡 O(n)-এ top-k frequent element, সমতায় ছোট মান আগে
<details><summary>ইঙ্গিত</summary>Map দিয়ে গোনো, তারপর <b>count অনুযায়ী bucket করো</b> (গণনা সর্বোচ্চ n), তারপর bucket n থেকে 1 পর্যন্ত চলো।</details>

📄 `solutions/p04_top_k_frequent.c`

<a id="p05--valid-sudoku-no-repeats-in-any-row-column-or-33-box"></a>
### P05 🟡 Valid Sudoku (কোনো সারি, কলাম বা 3×3 box-এ পুনরাবৃত্তি নেই)
<details><summary>ইঙ্গিত</summary>9-bit mask-এর তিনটি অ্যারে ব্যবহার করো। Box index <code>(r/3)*3 + c/3</code>।</details>

📄 `solutions/p05_valid_sudoku.c`

<a id="p06--ransom-note-from-magazine-letters-plus-a-whole-word-version"></a>
### P06 🟢 Magazine-এর অক্ষর দিয়ে ransom note, সাথে পুরো-শব্দের সংস্করণ
📄 `solutions/p06_ransom_note.c`

<a id="p07--isomorphic-strings-eggadd-yes-badcbaba-no"></a>
### P07 🟢 Isomorphic string (`"egg"`/`"add"` হ্যাঁ, `"badc"`/`"baba"` না)
<details><summary>ইঙ্গিত</summary><b>দুটি</b> map ব্যবহার করো, s→t আর t→s। একটি map যথেষ্ট নয়: দুটি অক্ষর একই অক্ষরে map হলে ধরতে পারে না।</details>

📄 `solutions/p07_isomorphic_strings.c`

### P08 🟢 Word pattern (`"abba"` / `"dog cat cat dog"`)
📄 `solutions/p08_word_pattern.c`

---

<a id="b-pairs-and-prefix-sums"></a>
## B. Pair আর prefix sum

<a id="p09--count-the-pairs-i--j-with-ai--aj--k-values-can-repeat"></a>
### P09 🟢 i < j জোড়া গোনো যেখানে a[i] + a[j] = k (মান পুনরাবৃত্ত হতে পারে)
<details><summary>ইঙ্গিত</summary>a[j] insert-এর আগে উত্তরে <code>count[k − a[j]]</code> যোগ করো।</details>

📄 `solutions/p09_count_pairs_sum_k.c`

<a id="p10--number-of-distinct-pairs-of-values-with-difference-k-k--0-is-a-special-case"></a>
### P10 🟡 Difference k-এর মানের distinct জোড়ার সংখ্যা (k = 0 বিশেষ ক্ষেত্র)
📄 `solutions/p10_pairs_difference_k.c`

<a id="p11--4-sum-count-across-four-arrays-abcd--0"></a>
### P11 🟡 চারটি অ্যারেতে 4-Sum count: A+B+C+D = 0
<details><summary>ইঙ্গিত</summary>Meet in the middle: সব A+B sum map-এ রাখো, তারপর −(C+D) lookup করো। এটি O(n⁴)-এর বদলে O(n²)।</details>

📄 `solutions/p11_four_sum_count.c`

<a id="p12--longest-subarray-with-sum-exactly-k-negative-numbers-allowed"></a>
### P12 🟡 ঠিক k যোগফলের দীর্ঘতম subarray (ঋণাত্মক সংখ্যা চলবে)
<details><summary>ইঙ্গিত</summary>প্রতিটি prefix মানকে তার <b>প্রথম</b> index-এ map করো। কখনো entry overwrite কোরো না, আর <code>{0 : −1}</code> দিয়ে শুরু করো।</details>

📄 `solutions/p12_longest_subarray_sum_k.c`

<a id="p13--does-a-zero-sum-subarray-exist-return-one"></a>
### P13 🟢 Zero-sum subarray কি আছে? একটি ফেরত দাও।
📄 `solutions/p13_zero_sum_subarray.c`

<a id="p14--longest-subarray-with-equal-numbers-of-0s-and-1s"></a>
### P14 🟡 সমান সংখ্যক 0 আর 1-এর দীর্ঘতম subarray
<details><summary>ইঙ্গিত</summary>প্রতিটি 0-কে −1 বানাও। তখন যোগফল 0-এর দীর্ঘতম subarray চাই, আর balance আকার 2n+1-এর অ্যারেতে আঁটে।</details>

📄 `solutions/p14_equal_zeros_ones.c`

<a id="p15--count-subarrays-whose-sum-is-divisible-by-k"></a>
### P15 🟡 যেসব subarray-এর যোগফল k দিয়ে বিভাজ্য তা গোনো
<details><summary>ইঙ্গিত</summary>Prefix sum-এর সমান ভাগশেষ গোনো। C-তে <code>-7 % 5</code> হলো −2, তাই <code>((p % k) + k) % k</code> ব্যবহার করো।</details>

📄 `solutions/p15_subarrays_divisible_by_k.c`

---

<a id="c-sets-and-sliding-windows"></a>
## C. Set আর sliding window

<a id="p16--duplicate-within-distance-k-a-last-index-map-b-sliding-window-set"></a>
### P16 🟢 দূরত্ব k-এর মধ্যে duplicate: (a) last-index map, (b) sliding-window set
📄 `solutions/p16_duplicate_within_k.c`

<a id="p17--intersection-of-two-arrays-with-multiplicity"></a>
### P17 🟢 Multiplicity-সহ দুটি অ্যারের intersection
📄 `solutions/p17_intersection_counts.c`

<a id="p18--longest-substring-without-repeating-characters"></a>
### P18 🟡 পুনরাবৃত্তিহীন অক্ষরের দীর্ঘতম substring
<details><summary>ইঙ্গিত</summary><code>left = max(left, last[c] + 1)</code> ব্যবহার করো। <b>max</b> গুরুত্বপূর্ণ: "abba" চেষ্টা করো।</details>

📄 `solutions/p18_longest_no_repeat.c`

### P19 🔴 Minimum window substring
<details><summary>ইঙ্গিত</summary><code>need[c]</code> আর একটি <code>missing</code> counter track করো। Window ডানে বাড়াও, আর <code>missing == 0</code> থাকলে বাঁ থেকে ছোট করো।</details>

📄 `solutions/p19_minimum_window.c`

<a id="p20--count-the-distinct-values-in-every-window-of-size-k"></a>
### P20 🟡 আকার k-এর প্রতিটি window-তে distinct মান গোনো
📄 `solutions/p20_distinct_in_windows.c`

<a id="p21--find-all-anagrams-of-p-in-s"></a>
### P21 🟡 s-এ p-এর সব anagram খোঁজো
<details><summary>ইঙ্গিত</summary>একটি স্থির window আর counter <code>diff</code> রাখো যে কতগুলো অক্ষরের গণনা p থেকে আলাদা। মিল মানে <code>diff == 0</code>, আর প্রতিটি ধাপ O(1)।</details>

📄 `solutions/p21_find_all_anagrams.c`

---

## D. Rolling hash

<a id="p22--repeated-10-letter-dna-sequences"></a>
### P22 🟡 পুনরাবৃত্ত 10-অক্ষরের DNA sequence
<details><summary>ইঙ্গিত</summary>A, C, G আর T-এর মাত্র 2 bit লাগে, তাই window একটি নির্ভুল 20-bit সংখ্যা: collision-হীন rolling hash।</details>

📄 `solutions/p22_repeated_dna.c`

<a id="p23--longest-duplicated-substring"></a>
### P23 🔴 দীর্ঘতম duplicated substring
<details><summary>ইঙ্গিত</summary>দৈর্ঘ্য L-এর repeat থাকলে L−1-এরও আছে। এতে L-এ binary search করা যায়। প্রতিটি L-এ প্রতিটি window-র hash একটি set-এ রাখো।</details>

📄 `solutions/p23_longest_duplicate_substring.c`

<a id="p24--count-the-distinct-substrings-n-up-to-about-2000"></a>
### P24 🟡 Distinct substring গোনো (n প্রায় 2000 পর্যন্ত)
📄 `solutions/p24_count_distinct_substrings.c`

<a id="p25--longest-common-substring-of-two-strings"></a>
### P25 🔴 দুটি স্ট্রিংয়ের দীর্ঘতম common substring
<details><summary>ইঙ্গিত</summary>দৈর্ঘ্যে binary search। a-এর window একটি set-এ রাখো, তারপর b-এর window scan করো। দুটি স্ট্রিংয়ে <b>একই</b> hash parameter ব্যবহার করো।</details>

📄 `solutions/p25_longest_common_substring.c`

<a id="p26--smallest-period-of-a-string-abcabcabc--3"></a>
### P26 🟡 স্ট্রিংয়ের ক্ষুদ্রতম period (`"abcabcabc"` → 3)
<details><summary>ইঙ্গিত</summary>p-কে n ভাগ করতে হবে, আর s-এর period p ঠিক তখন যখন দৈর্ঘ্য n−p-এর prefix দৈর্ঘ্য n−p-এর suffix-এর সমান।</details>

📄 `solutions/p26_string_period.c`

<a id="p27--palindrome-queries-in-o1-and-the-longest-palindrome"></a>
### P27 🔴 O(1)-এ palindrome query, আর দীর্ঘতম palindrome
<details><summary>ইঙ্গিত</summary>s-এর hash আর reverse(s)-এর hash বানাও। s[l..r] rev[n−1−r .. n−1−l]-এর সাথে মেলে।</details>

📄 `solutions/p27_palindrome_queries.c`

---

<a id="e-design-your-own-table"></a>
## E. নিজের table নকশা করো

<a id="p28--design-a-hashmap-putgetremove-with-chaining-and-a-node-free-list"></a>
### P28 🟡 Chaining আর node free-list-সহ HashMap (put/get/remove) নকশা করো
📄 `solutions/p28_design_hashmap.c`

<a id="p29--design-a-hashset-with-double-hashing-tombstones-and-growth"></a>
### P29 🟡 Double hashing, tombstone আর growth-সহ HashSet নকশা করো
<details><summary>ইঙ্গিত</summary>Power-of-two ক্ষমতা আর <b>বিজোড়</b> step ব্যবহার করো। তখন gcd(step, cap) = 1, তাই probe প্রতিটি slot-এ যায়।</details>

📄 `solutions/p29_design_hashset_double.c`

<a id="p30--a-set-with-insert-remove-and-get_random-all-in-o1"></a>
### P30 🟡 insert, remove আর get_random-সহ set, সব O(1)-এ
<details><summary>ইঙ্গিত</summary>মান একটি অ্যারেতে রাখো আর মান থেকে index-এর map। সরাতে <b>শেষ</b> উপাদানকে ফাঁকা জায়গায় নাও।</details>

📄 `solutions/p30_randomized_set.c`

### P31 🟡 Time-based key-value store
<details><summary>ইঙ্গিত</summary>প্রতিটি key-কে (time, value) জোড়ার অ্যারেতে map করো। সময় ঊর্ধ্বক্রমে আসে, তাই অ্যারে sorted আর get() একটি binary search।</details>

📄 `solutions/p31_time_based_kv.c`

<a id="p32--string-interning-give-each-distinct-string-a-small-integer-id"></a>
### P32 🟡 String interning: প্রতিটি distinct স্ট্রিংকে একটি ছোট integer id দাও
📄 `solutions/p32_string_interning.c`

### P33 🔴 Cuckoo hashing: O(1) worst-case lookup
<details><summary>ইঙ্গিত</summary>প্রতিটি key-এর ঠিক দুটি সম্ভাব্য ঘর। Insert-এ বর্তমান বাসিন্দাকে তার অন্য ঘরে ঠেলে দাও। ঠেলাঠেলি বেশি চললে নতুন hash function দিয়ে আবার বানাও।</details>

📄 `solutions/p33_cuckoo_hashing.c`

---

<a id="f-applications"></a>
## F. প্রয়োগ

<a id="p34--max-points-on-a-line"></a>
### P34 🔴 একটি রেখায় সর্বোচ্চ বিন্দু
<details><summary>ইঙ্গিত</summary>প্রতিটি anchor বিন্দুর জন্য বাকি বিন্দু দিক অনুযায়ী group করো। দিক রাখো স্থির চিহ্নসহ reduced fraction (dy/g, dx/g) হিসেবে, float হিসেবে <b>কখনো নয়</b>। Duplicate বিন্দু anchor দিয়ে যাওয়া প্রতিটি রেখায় গণ্য।</details>

📄 `solutions/p34_max_points_on_line.c`

<a id="p35--copy-a-list-with-random-pointers"></a>
### P35 🟡 Random pointer-সহ list copy করো
<details><summary>ইঙ্গিত</summary>প্রতিটি পুরোনো node-এর address তার নতুন node-এর address-এ map করো। Pointer শুধু সংখ্যা, তাই key হিসেবে চলে।</details>

📄 `solutions/p35_copy_random_list.c`

<a id="p36--brick-wall-draw-the-line-that-crosses-the-fewest-bricks"></a>
### P36 🟡 Brick wall: সেই রেখা টানো যা সবচেয়ে কম ইট কাটে
📄 `solutions/p36_brick_wall.c`

<a id="p37--top-k-frequent-words-ties-broken-alphabetically"></a>
### P37 🟡 Top-k frequent word (সমতায় বর্ণানুক্রম)
📄 `solutions/p37_top_k_words.c`

<a id="p38--count-subarrays-with-exactly-k-distinct-values"></a>
### P38 🔴 ঠিক k-টি distinct মানের subarray গোনো
<details><summary>ইঙ্গিত</summary>exactly(k) = atMost(k) − atMost(k−1)। atMost হলো count map-সহ একটি সাধারণ sliding window।</details>

📄 `solutions/p38_subarrays_k_distinct.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30 বা বেশি সমাধান করো, P12, P19, P23 আর P38 সহ, তারপর **Phase 9 — Trees**-এ যাও।
