# Phase 8 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Pehle poocho: **"Mujhe turant kya dhoondhna hai?"** Jo bhi woh hai, woh tumhare map ya set ki key banta hai.
2. Tay karo **value** mein kya hai: count, pehla index, aakhri index, ya pointer.
3. Agar keys chhoti hain (letters, digits, values 0..k), saada array use karo. Woh hi hash table *hai*.
4. Har solution `rnd.h` include karta hai aur random inputs par ek dheeme brute force ke khilaaf khud ko jaanchta hai.
   Zyadatar `hmap.h` use karte hain (ek `long long → long long` map). Rolling-hash wale `rhash.h` use karte hain (double hash).
   Shuru karne se pehle dono headers padho. Woh chhote hain.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Frequency counting | 1 – 8 |
| B. Pairs aur prefix sums | 9 – 15 |
| C. Sets aur sliding windows | 16 – 21 |
| D. Rolling hash | 22 – 27 |
| E. Apna table design karo | 28 – 33 |
| F. Upyog | 34 – 38 |

```mermaid
flowchart TD
    A["problem"] --> B{"cheezein gin rahe ho?<br/>anagrams, duplicates, top-k"}
    B -- Haan --> B1["count map<br/>(alphabet chhota ho to array)"]
    A --> C{"target sum wali<br/>jodi / tuple?"}
    C -- Haan --> C1["complement lookup<br/>ya meet in the middle"]
    A --> D{"SUBARRAY sum / balance / divisibility?"}
    D -- Haan --> D1["prefix sum + map<br/>count, ya pehla index"]
    A --> E{"distinct /<br/>zaroori characters wali window?"}
    E -- Haan --> E1["sliding window + count map"]
    A --> F{"SUBSTRINGS compare kar rahe ho?"}
    F -- Haan --> F1["rolling hash<br/>+ lambai par binary search"]
```

---

## A. Frequency counting

<a id="p01--valid-anagram-lowercase-any-bytes-and-a-phrase-version-that-ignores-case-and-punctuation"></a>
### P01 🟢 Valid anagram: chhote letters, koi bhi bytes, aur ek phrase version jo case aur punctuation nazarandaaz karta hai
<details><summary>Hint</summary>a ke har character ke liye +1 aur b ke har character ke liye −1 jodo; har count 0 par khatam honi chahiye. <code>(unsigned char)</code> se index karo kyunki <code>char</code> signed ho sakta hai.</details>

📄 `solutions/p01_valid_anagram.c`

<a id="p02--group-anagrams-groups-in-order-of-first-appearance"></a>
### P02 🟡 Anagrams group karo (pehli baar dikhne ke kram mein groups)
<details><summary>Hint</summary>Group ki key woh word hai jiske letters sorted hain. Us key ko hash karo. Kyunki do alag keys ka hash same ho sakta hai, rakhi gayi key bhi compare karo.</details>

📄 `solutions/p02_group_anagrams.c`

<a id="p03--first-unique-character-in-one-pass-over-the-string"></a>
### P03 🟢 Pehla unique character, string par ek pass mein
<details><summary>Hint</summary><code>first[c]</code> = c ka index rakho, ya c dohraaye to −2. Jawab sabse chhoti ≥ 0 value hai.</details>

📄 `solutions/p03_first_unique_char.c`

<a id="p04--top-k-frequent-elements-in-on-ties-broken-by-smaller-value"></a>
### P04 🟡 O(n) mein top-k frequent elements, barabari chhoti value se tooti
<details><summary>Hint</summary>Map se gino, phir <b>count se bucket karo</b> (count zyada se zyada n hai), phir buckets ko n se 1 tak chalo.</details>

📄 `solutions/p04_top_k_frequent.c`

<a id="p05--valid-sudoku-no-repeats-in-any-row-column-or-33-box"></a>
### P05 🟡 Valid Sudoku (kisi row, column ya 3×3 box mein dohraav nahi)
<details><summary>Hint</summary>9-bit masks ke teen arrays use karo. Box index <code>(r/3)*3 + c/3</code> hai.</details>

📄 `solutions/p05_valid_sudoku.c`

<a id="p06--ransom-note-from-magazine-letters-plus-a-whole-word-version"></a>
### P06 🟢 Magazine ke letters se ransom note, plus poore-word wala version
📄 `solutions/p06_ransom_note.c`

<a id="p07--isomorphic-strings-eggadd-yes-badcbaba-no"></a>
### P07 🟢 Isomorphic strings (`"egg"`/`"add"` haan, `"badc"`/`"baba"` nahi)
<details><summary>Hint</summary><b>Do</b> maps use karo, s→t aur t→s. Ek map kaafi nahi: woh do letters ke ek hi letter par map hone ko chook jaata hai.</details>

📄 `solutions/p07_isomorphic_strings.c`

### P08 🟢 Word pattern (`"abba"` / `"dog cat cat dog"`)
📄 `solutions/p08_word_pattern.c`

---

<a id="b-pairs-and-prefix-sums"></a>
## B. Pairs aur prefix sums

<a id="p09--count-the-pairs-i--j-with-ai--aj--k-values-can-repeat"></a>
### P09 🟢 i < j wali jodiyan gino jahan a[i] + a[j] = k (values dohra sakti hain)
<details><summary>Hint</summary>a[j] insert karne se pehle, jawab mein <code>count[k − a[j]]</code> jodo.</details>

📄 `solutions/p09_count_pairs_sum_k.c`

<a id="p10--number-of-distinct-pairs-of-values-with-difference-k-k--0-is-a-special-case"></a>
### P10 🟡 Difference k wali values ki distinct jodiyon ki sankhya (k = 0 khaas case hai)
📄 `solutions/p10_pairs_difference_k.c`

<a id="p11--4-sum-count-across-four-arrays-abcd--0"></a>
### P11 🟡 Chaar arrays mein 4-Sum count: A+B+C+D = 0
<details><summary>Hint</summary>Meet in the middle: saare A+B sums map mein daalo, phir −(C+D) lookup karo. Yeh O(n⁴) ki jagah O(n²) hai.</details>

📄 `solutions/p11_four_sum_count.c`

<a id="p12--longest-subarray-with-sum-exactly-k-negative-numbers-allowed"></a>
### P12 🟡 Theek k sum wala sabse lamba subarray (negative numbers allowed)
<details><summary>Hint</summary>Har prefix value ko uske <b>pehle</b> index se map karo. Kabhi entry overwrite mat karo, aur <code>{0 : −1}</code> se shuru karo.</details>

📄 `solutions/p12_longest_subarray_sum_k.c`

<a id="p13--does-a-zero-sum-subarray-exist-return-one"></a>
### P13 🟢 Kya zero-sum subarray maujood hai? Ek return karo.
📄 `solutions/p13_zero_sum_subarray.c`

<a id="p14--longest-subarray-with-equal-numbers-of-0s-and-1s"></a>
### P14 🟡 0s aur 1s ki barabar sankhya wala sabse lamba subarray
<details><summary>Hint</summary>Har 0 ko −1 bana do. Tab tumhe sum 0 wala sabse lamba subarray chahiye, aur balance size 2n+1 ke array mein fit hota hai.</details>

📄 `solutions/p14_equal_zeros_ones.c`

<a id="p15--count-subarrays-whose-sum-is-divisible-by-k"></a>
### P15 🟡 Aise subarrays gino jinka sum k se divisible ho
<details><summary>Hint</summary>Prefix sums ke barabar remainders gino. C mein <code>-7 % 5</code> −2 hai, isliye <code>((p % k) + k) % k</code> use karo.</details>

📄 `solutions/p15_subarrays_divisible_by_k.c`

---

<a id="c-sets-and-sliding-windows"></a>
## C. Sets aur sliding windows

<a id="p16--duplicate-within-distance-k-a-last-index-map-b-sliding-window-set"></a>
### P16 🟢 Doori k ke andar duplicate: (a) last-index map, (b) sliding-window set
📄 `solutions/p16_duplicate_within_k.c`

<a id="p17--intersection-of-two-arrays-with-multiplicity"></a>
### P17 🟢 Multiplicity ke saath do arrays ka intersection
📄 `solutions/p17_intersection_counts.c`

<a id="p18--longest-substring-without-repeating-characters"></a>
### P18 🟡 Bina dohraaye characters wala sabse lamba substring
<details><summary>Hint</summary><code>left = max(left, last[c] + 1)</code> use karo. <b>max</b> maayne rakhta hai: "abba" try karo.</details>

📄 `solutions/p18_longest_no_repeat.c`

### P19 🔴 Minimum window substring
<details><summary>Hint</summary><code>need[c]</code> aur ek akela <code>missing</code> counter track karo. Window ko right par badhao, aur jab tak <code>missing == 0</code> left se sikodo.</details>

📄 `solutions/p19_minimum_window.c`

<a id="p20--count-the-distinct-values-in-every-window-of-size-k"></a>
### P20 🟡 Size k ki har window mein distinct values gino
📄 `solutions/p20_distinct_in_windows.c`

<a id="p21--find-all-anagrams-of-p-in-s"></a>
### P21 🟡 s mein p ke saare anagrams dhoondho
<details><summary>Hint</summary>Ek fixed window aur counter <code>diff</code> rakho ki kitne letters ki count p se alag hai. Match <code>diff == 0</code> hai, aur har kadam O(1) hai.</details>

📄 `solutions/p21_find_all_anagrams.c`

---

## D. Rolling hash

<a id="p22--repeated-10-letter-dna-sequences"></a>
### P22 🟡 Dohraaye gaye 10-letter DNA sequences
<details><summary>Hint</summary>A, C, G aur T ko sirf 2 bits chahiye, isliye window ek exact 20-bit number hai: bina collisions ka rolling hash.</details>

📄 `solutions/p22_repeated_dna.c`

<a id="p23--longest-duplicated-substring"></a>
### P23 🔴 Sabse lamba duplicated substring
<details><summary>Hint</summary>Agar lambai L ka repeat hai, to L−1 ka bhi hai. Isse tum L par binary search kar sakte ho. Har L ke liye, har window ka hash ek set mein daalo.</details>

📄 `solutions/p23_longest_duplicate_substring.c`

<a id="p24--count-the-distinct-substrings-n-up-to-about-2000"></a>
### P24 🟡 Distinct substrings gino (n lagbhag 2000 tak)
📄 `solutions/p24_count_distinct_substrings.c`

<a id="p25--longest-common-substring-of-two-strings"></a>
### P25 🔴 Do strings ka sabse lamba common substring
<details><summary>Hint</summary>Lambai par binary search. a ki windows ek set mein daalo, phir b ki windows scan karo. Dono strings ke liye <b>same</b> hash parameters use karo.</details>

📄 `solutions/p25_longest_common_substring.c`

<a id="p26--smallest-period-of-a-string-abcabcabc--3"></a>
### P26 🟡 String ka sabse chhota period (`"abcabcabc"` → 3)
<details><summary>Hint</summary>p ko n ko bhaag dena chahiye, aur s ka period p theek tab hai jab lambai n−p ka prefix lambai n−p ke suffix ke barabar ho.</details>

📄 `solutions/p26_string_period.c`

<a id="p27--palindrome-queries-in-o1-and-the-longest-palindrome"></a>
### P27 🔴 O(1) mein palindrome queries, aur sabse lamba palindrome
<details><summary>Hint</summary>s ka hash aur reverse(s) ka hash banao. s[l..r] rev[n−1−r .. n−1−l] se mel khata hai.</details>

📄 `solutions/p27_palindrome_queries.c`

---

<a id="e-design-your-own-table"></a>
## E. Apna table design karo

<a id="p28--design-a-hashmap-putgetremove-with-chaining-and-a-node-free-list"></a>
### P28 🟡 Chaining aur node free-list ke saath HashMap (put/get/remove) design karo
📄 `solutions/p28_design_hashmap.c`

<a id="p29--design-a-hashset-with-double-hashing-tombstones-and-growth"></a>
### P29 🟡 Double hashing, tombstones aur growth ke saath HashSet design karo
<details><summary>Hint</summary>Power-of-two capacity aur <b>odd</b> step use karo. Tab gcd(step, cap) = 1, isliye probes har slot par jaate hain.</details>

📄 `solutions/p29_design_hashset_double.c`

<a id="p30--a-set-with-insert-remove-and-get_random-all-in-o1"></a>
### P30 🟡 insert, remove aur get_random wala set, sab O(1) mein
<details><summary>Hint</summary>Values ek array mein rakho aur value se index ka map. Hatane ke liye, <b>aakhri</b> element ko khaali jagah mein le jao.</details>

📄 `solutions/p30_randomized_set.c`

### P31 🟡 Time-based key-value store
<details><summary>Hint</summary>Har key ko (time, value) jodiyon ke array se map karo. Times badhte kram mein aate hain, isliye array sorted hai aur get() ek binary search hai.</details>

📄 `solutions/p31_time_based_kv.c`

<a id="p32--string-interning-give-each-distinct-string-a-small-integer-id"></a>
### P32 🟡 String interning: har distinct string ko ek chhota integer id do
📄 `solutions/p32_string_interning.c`

### P33 🔴 Cuckoo hashing: O(1) worst-case lookup
<details><summary>Hint</summary>Har key ke theek do sambhav ghar hain. Insert ke liye, maujooda nivaasi ko uske doosre ghar mein dhakelo. Agar dhakelna bahut lamba chale, naye hash functions se dobara banao.</details>

📄 `solutions/p33_cuckoo_hashing.c`

---

<a id="f-applications"></a>
## F. Upyog

<a id="p34--max-points-on-a-line"></a>
### P34 🔴 Ek line par max points
<details><summary>Hint</summary>Har anchor point ke liye, baaki points ko disha se group karo. Disha ko fixed sign ke saath reduced fraction (dy/g, dx/g) ki tarah rakho, float ki tarah <b>kabhi nahi</b>. Duplicate points anchor se guzarne wali har line ke liye gine jaate hain.</details>

📄 `solutions/p34_max_points_on_line.c`

<a id="p35--copy-a-list-with-random-pointers"></a>
### P35 🟡 Random pointers wali list copy karo
<details><summary>Hint</summary>Har purane node ka address uske naye node ke address se map karo. Pointers bas numbers hain, isliye keys ki tarah chalte hain.</details>

📄 `solutions/p35_copy_random_list.c`

<a id="p36--brick-wall-draw-the-line-that-crosses-the-fewest-bricks"></a>
### P36 🟡 Brick wall: woh line kheencho jo sabse kam eenton ko kaate
📄 `solutions/p36_brick_wall.c`

<a id="p37--top-k-frequent-words-ties-broken-alphabetically"></a>
### P37 🟡 Top-k frequent words (barabari alphabetical kram se)
📄 `solutions/p37_top_k_words.c`

<a id="p38--count-subarrays-with-exactly-k-distinct-values"></a>
### P38 🔴 Theek k distinct values wale subarrays gino
<details><summary>Hint</summary>exactly(k) = atMost(k) − atMost(k−1). atMost ek saadharan sliding window hai count map ke saath.</details>

📄 `solutions/p38_subarrays_k_distinct.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30 ya zyada hal karo, P12, P19, P23 aur P38 samet, phir **Phase 9 — Trees** par jao.
