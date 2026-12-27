# Phase 3 — Practice Problems (39)

**Practice kaise karein:**
1. Har problem ke liye, **pehle brute force likho** (aam taur par O(n²) ya O(n³)). Yahi aapka test oracle hai.
2. Phir optimised version likho aur dono ko random inputs par compare karo. `../solutions/` ka har
   solution theek yahi karta hai, `common_rand.h` ke chhote random generator ka use karke.
3. Hint sirf 20 minute ki asli mehnat ke baad dekho.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Technique | Problems |
|---------|-----------|----------|
| A | Array basics aur in-place tricks | 1 – 5 |
| B | Prefix sums aur difference arrays | 6 – 9 |
| C | Two pointers | 10 – 15 |
| D | Sliding window | 16 – 21 |
| E | Kadane, voting, intervals, permutations | 22 – 27 |
| F | Matrices | 28 – 31 |
| G | Strings aur pattern matching | 32 – 39 |

---

<a id="a-array-basics--in-place-tricks"></a>
## A. Array basics aur in-place tricks

<a id="p01--best-time-to-buy-and-sell-a-stock"></a>
### P01 🟢 Stock khareedne aur bechne ka sabse accha samay
`prices[i]` din i ki keemat hai. Ek baar khareedo aur baad mein becho taaki maximum munaafa mile (munaafa sambhav na ho to 0).
`[7,1,5,3,6,4] → 5`

<details><summary>Hint</summary>Ab tak dekhi sabse kam keemat track karo.</details>

📄 `solutions/p01_stock_profit.c`

<a id="p02--leaders-in-an-array"></a>
### P02 🟢 Array mein leaders
Leader apne right ke sab se sakhti se bada hota hai. `[16,17,4,3,5,2] → 17 5 2`

<details><summary>Hint</summary>Right se scan karo aur chalta maximum rakho.</details>

📄 `solutions/p02_leaders.c`

<a id="p03--product-of-the-array-except-self"></a>
### P03 🟡 Khud ko chhodkar array ka product
`out[i]` = `a[i]` ko chhodkar saare elements ka product nikaalo. Bhaag allowed nahi, O(n). `[1,2,3,4] → [24,12,8,6]`

<details><summary>Hint</summary>

out[i] = (i ke left ke elements ka product) × (i ke right ke elements ka product). Left products `out` mein banao, phir chalte product ke saath right se ghoomo.
</details>

📄 `solutions/p03_product_except_self.c`

### P04 🟢 Equilibrium (pivot) index
Pehla index dhoondho jahan uske left ka jod uske right ke jod ke barabar ho. `[1,7,3,6,5,6] → 3`

<details><summary>Hint</summary>right = total − left − a[i]</details>

📄 `solutions/p04_equilibrium.c`

<a id="p05--all-duplicates-o1-extra-space"></a>
### P05 🟡 Saare duplicates, O(1) extra space
n values 1..n mein hain, aur har ek ek ya do baar aati hai. Do baar aane wali list karo. `[4,3,2,7,8,2,3,1] → 2 3`

<details><summary>Hint</summary>

Value v index v−1 ki "maalik" hai. `a[v-1]` ko negative karke mark karo. Agar woh pehle se negative hai, to v duplicate hai. Aakhir mein signs wapas karo.
</details>

📄 `solutions/p05_find_duplicates_inplace.c`

---

<a id="b-prefix-sums--difference-arrays"></a>
## B. Prefix sums aur difference arrays

### P06 🟡 2D range-sum queries
Matrix ko aise pehle process karo ki kisi bhi rectangle ka jod O(1) mein bataya ja sake.

<details><summary>Hint</summary>

Zeros ki ek extra row aur column ke saath S[i][j] use karo, phir inclusion–exclusion: S[r2+1][c2+1] − S[r1][c2+1] − S[r2+1][c1] + S[r1][c1].
</details>

📄 `solutions/p06_range_sum_2d.c`

### P07 🟡 Flight bookings / maximum overlap
Booking `{first, last, seats}` flights first..last mein seats jodti hai. Har flight ka total return karo.
`[[1,2,10],[2,3,20],[2,5,25]], n=5 → [10,55,45,25,25]`. Saath hi ek saath chalne wali meetings ki maximum sankhya dhoondho.

<details><summary>Hint</summary>Difference array use karo: <code>D[first] += seats; D[last+1] -= seats;</code>, phir prefix sum lo.</details>

📄 `solutions/p07_flight_bookings.c`

<a id="p08--count-the-subarrays-with-an-even-sum"></a>
### P08 🟡 Even jod wale subarrays gino
<details><summary>Hint</summary>

sum(l..r) even ⇔ P[r+1] aur P[l] ki parity same. Even aur odd prefix sums gino (P[0] = 0 samet), phir jawab C(E,2) + C(O,2) hai.
</details>

📄 `solutions/p08_even_sum_subarrays.c`

<a id="p09--longest-subarray-with-equal-numbers-of-0s-and-1s"></a>
### P09 🔴 Barabar 0 aur 1 wala sabse lamba subarray
`[0,1,0,0,1,1,0] → 6`

<details><summary>Hint</summary>

0 ko −1 se badlo. Tab balanced subarray ka jod 0 hai, matlab do barabar prefix sums. Prefix sums [−n, n] mein hain, isliye har value ka pehla index size 2n+1 ke array mein rakh sakte ho (hash map nahi chahiye).
</details>

📄 `solutions/p09_equal_zeros_ones.c`

---

## C. Two pointers

### P10 🟡 3Sum
Jod 0 wale saare **unique** triplets dhoondho. `[-1,0,1,2,-1,-4] → [-1,-1,2] [-1,0,1]`

<details><summary>Hint</summary>

Sort karo, phir i fix karke baaki par two-pointer pair search chalao. Duplicate triplets se bachne ke liye barabar values chhodo: i ke liye bhi, aur hit ke baad l/r ke liye bhi.
</details>

📄 `solutions/p10_three_sum.c`

<a id="p11--container-with-the-most-water"></a>
### P11 🟡 Sabse zyada paani wala container
`min(h[l], h[r]) · (r − l)` maximum karne ke liye do lines chuno. `[1,8,6,2,5,4,8,3,7] → 49`

<details><summary>Hint</summary>

Dono siron se shuru karo aur hamesha **chhoti** line hilao. Use rakhne se sirf chhote areas mil sakte hain.
</details>

📄 `solutions/p11_container_water.c`

<a id="p12--trapping-rain-water"></a>
### P12 🔴 Baarish ka paani rokna
`[0,1,0,2,1,0,1,3,2,1,2,1] → 6`

<details><summary>Hint</summary>

i ke upar paani min(maxLeft, maxRight) − h[i] hai. Two-pointer version: jis taraf chalta maximum chhota hai woh bottleneck hai, isliye us taraf ko process karo.
</details>

📄 `solutions/p12_trapping_rain_water.c`

<a id="p13--merge-sorted-arrays-in-place"></a>
### P13 🟢 Sorted arrays ko in place merge karo
`a` mein m elements ke baad n khaali jagah hain, aur `b` mein n elements. b ko a mein merge karo.

<details><summary>Hint</summary><b>Peeche</b> se bharo, taaki koi bina padha element overwrite na ho.</details>

📄 `solutions/p13_merge_in_place.c`

<a id="p14--squares-of-a-sorted-array"></a>
### P14 🟢 Sorted array ke squares
Unhe O(n) mein sorted kram mein return karo. `[-4,-1,0,3,10] → [0,1,9,16,100]`

<details><summary>Hint</summary>Sabse bada square hamesha do siron mein se ek par hota hai.</details>

📄 `solutions/p14_sorted_squares.c`

<a id="p15--is-s-a-subsequence-of-t"></a>
### P15 🟢 Kya s, t ka subsequence hai?
`"ahbgdc"` mein `"abc"` → haan.

📄 `solutions/p15_is_subsequence.c`

---

## D. Sliding window

<a id="p16--first-negative-number-in-every-window-of-size-k"></a>
### P16 🟡 Size k ki har window mein pehla negative number
`[12,-1,-7,8,-15,30,16,28], k=3 → -1 -1 -7 -15 -15 0`

<details><summary>Hint</summary>Negative numbers ke indices ki queue rakho, aur bahar khisakne walon ko hatao.</details>

📄 `solutions/p16_first_negative_window.c`

<a id="p17--longest-substring-with-at-most-k-distinct-characters"></a>
### P17 🟡 Zyada se zyada k alag characters wali sabse lambi substring
`"eceba", k=2 → 3`

<details><summary>Hint</summary><code>count[256]</code> plus ek <code>distinct</code> counter use karo jo tab badalta hai jab koi count 0 aur 1 ke beech badle.</details>

📄 `solutions/p17_at_most_k_distinct.c`

### P18 🔴 Minimum window substring
s ki sabse chhoti substring dhoondho jismein t ke saare characters hon, ginti samet. `"ADOBECODEBANC", "ABC" → "BANC"`

<details><summary>Hint</summary>

`need[c]` aur `missing` rakho. r badhao. Jab tak missing == 0, window darj karo aur l se ghatao.
</details>

📄 `solutions/p18_min_window_substring.c`

<a id="p19--maximum-consecutive-ones-with-at-most-k-flips"></a>
### P19 🟡 Zyada se zyada k flips ke saath maximum lagaatar ones
`[1,1,1,0,0,0,1,1,1,1,0], k=2 → 6`

<details><summary>Hint</summary>Ye zyada se zyada k zeros wali sabse lambi window hai.</details>

📄 `solutions/p19_max_ones_k_flips.c`

<a id="p20--find-all-anagrams-of-p-in-s"></a>
### P20 🟡 s mein p ke saare anagrams dhoondho
`"cbaebabacd", "abc" → [0, 6]`

<details><summary>Hint</summary>

Size |p| ki fixed window use karo. Ek counter rakho ki 26 letters mein se kitne abhi match karte hain, aur har slide par badalne wale 2 letters ke liye use update karo.
</details>

📄 `solutions/p20_find_anagrams.c`

### P21 🔴 Longest repeating character replacement
Aap zyada se zyada k characters badal sakte ho. Ek hi dohraaye letter ki sabse lambi substring dhoondho jo mil sake. `"AABABBA", k=1 → 4`

<details><summary>Hint</summary>

Window valid hai agar length − (uske sabse frequent letter ki ginti) ≤ k. Chalti maximum frequency ko kabhi ghatane ki zaroorat nahi.
</details>

📄 `solutions/p21_char_replacement.c`

---

## E. Kadane, voting, intervals, permutations

### P22 🟡 Next permutation
In place agle lexicographic kram mein badlo, aakhri ke baad wapas shuru par. `[1,3,5,4,2] → [1,4,2,3,5]`

<details><summary>Hint</summary>

1. a[i] < a[i+1] wala sabse daaya i dhoondho.
2. a[i] ko usse bade sabse daaye element se swap karo.
3. i ke baad ki poonchh ulto.
</details>

📄 `solutions/p22_next_permutation.c`

### P23 🟡 Maximum product subarray
`[2,3,-2,4] → 6`, `[-2,3,-4] → 24`

<details><summary>Hint</summary>i par khatam max aur min product dono track karo, aur a[i] < 0 hone par unhe swap karo.</details>

📄 `solutions/p23_max_product_subarray.c`

### P24 🟡 Maximum circular subarray sum
`[5,-3,5] → 10`

<details><summary>Hint</summary>

Jawab max(Kadane, total − minimum subarray) hai, sivaay jab har number negative ho.
</details>

📄 `solutions/p24_max_circular_subarray.c`

<a id="p25--elements-appearing-more-than-n3-times"></a>
### P25 🔴 n/3 se zyada baar aane wale elements
<details><summary>Hint</summary>Do candidates aur do counters ke saath Boyer–Moore, phir dono verify karo.</details>

📄 `solutions/p25_majority_n3.c`

<a id="p26--insert-an-interval"></a>
### P26 🟡 Interval insert karo
Na overlap karne wale intervals ki sorted list mein insert karo aur zaroorat ke hisaab se merge karo. `[[1,3],[6,9]] + [2,5] → [[1,5],[6,9]]`

<details><summary>Hint</summary>Usse pehle ke intervals copy karo, overlap karne wale sab merge karo, phir baaki copy karo. O(n).</details>

📄 `solutions/p26_insert_interval.c`

<a id="p27--minimum-meeting-rooms"></a>
### P27 🟡 Kam se kam meeting rooms
Meetings `[start, end)` hain. `[[0,30],[5,10],[15,20]] → 2`

<details><summary>Hint</summary>

Start times aur end times alag-alag sort karo, phir two pointers se ghoomo: agle end se pehle ek start matlab ek aur room.
</details>

📄 `solutions/p27_meeting_rooms.c`

---

## F. Matrices

<a id="p28--rotate-a-matrix-90-by-layers-4-way-swaps"></a>
### P28 🟡 Matrix ko layers se 90° ghumao (4-way swaps)
<details><summary>Hint</summary>

Har layer aur offset ke liye, chaar cells ghoomte hain: left → top → right → bottom → left. Ek temporary rakho.
</details>

📄 `solutions/p28_rotate_matrix_layers.c`

<a id="p29--generate-a-spiral-matrix"></a>
### P29 🟡 Spiral matrix banao
n×n matrix ko spiral kram mein 1..n² se bharo.

<details><summary>Hint</summary>Direction vectors (right, down, left, up) use karo aur jab agla cell ruka ho ya pehle se bhara ho to right mudo.</details>

📄 `solutions/p29_spiral_generate.c`

<a id="p30--search-a-row--and-column-sorted-matrix"></a>
### P30 🟡 Row- aur column-sorted matrix mein search
<details><summary>Hint</summary>

Upar-daayein se shuru karo. Value target se badi ho to left jao, chhoti ho to neeche jao. Ye O(R + C) hai.
</details>

📄 `solutions/p30_staircase_search.c`

<a id="p31--set-matrix-zeroes-with-o1-space"></a>
### P31 🔴 O(1) space ke saath matrix zeroes set karo
<details><summary>Hint</summary>

Row 0 aur column 0 ko markers ki tarah use karo, plus column 0 ke liye ek extra flag. Markers neeche se upar lagao.
</details>

📄 `solutions/p31_set_matrix_zeroes.c`

---

<a id="g-strings--pattern-matching"></a>
## G. Strings aur pattern matching

<a id="p32--longest-common-prefix"></a>
### P32 🟢 Sabse lamba common prefix
`["flower","flow","flight"] → "fl"`

📄 `solutions/p32_longest_common_prefix.c`

<a id="p33--string-compression-in-place"></a>
### P33 🟡 In place string compression
`"aabcccccaaa" → "a2bc5a3"`, `"aaaaaaaaaaaa" → "a12"`

<details><summary>Hint</summary>

Read/write pointers use karo. Output kabhi input se lamba nahi hota, isliye in place likhna safe hai. Kai-digit counts ko digit-dar-digit likho.
</details>

📄 `solutions/p33_string_compression.c`

<a id="p34--is-one-string-a-rotation-of-another"></a>
### P34 🟢 Kya ek string doosri ka rotation hai?
`"waterbottle", "erbottlewat" → haan`

<details><summary>Hint</summary>a ka har rotation a + a ke andar aata hai.</details>

📄 `solutions/p34_string_rotation.c`

<a id="p35--repeated-substring-pattern--smallest-period"></a>
### P35 🔴 Repeated substring pattern / sabse chhota period
`"abab" → haan ("ab"×2)`, `"aba" → nahi`

<details><summary>Hint</summary>

Ummeedwar period p = n − π[n−1] hai. String poora dohraav hai agar aur sirf agar n % p == 0 aur p < n.
</details>

📄 `solutions/p35_repeated_pattern_period.c`

### P36 🟡 Repeated DNA sequences
ACGT wali string mein ek se zyada baar aane wali saari length-10 substrings dhoondho.

<details><summary>Hint</summary>

Har letter ko 2 bits mein encode karo. Tab window ek 20-bit number hai, bina kisi collision ka rolling hash. Codes ko size 2²⁰ ke array mein gino.
</details>

📄 `solutions/p36_repeated_dna.c`

<a id="p37--z-algorithm-applications"></a>
### P37 🟡 Z-algorithm ke upyog
Pattern ki ghatnaayein gino, Z ko brute force se verify karo, aur sabse lamba prefix dhoondho jo string mein kahin aur dobara aata hai.

📄 `solutions/p37_z_applications.c`

<a id="p38--reverse-words-cleaning-up-spaces"></a>
### P38 🟡 Words ulto, spaces saaf karte hue
`"  the sky   is  blue  " → "blue is sky the"`, in place.

<details><summary>Hint</summary>Read/write pointers se spaces sikodo, poori string ulto, phir har word ulto.</details>

📄 `solutions/p38_reverse_words_robust.c`

<a id="p39--palindrome-after-deleting-at-most-one-character"></a>
### P39 🟡 Zyada se zyada ek character delete karne ke baad palindrome
`"abca" → haan`

<details><summary>Hint</summary>

Pehle mismatch par, ya to left ya right character chhodkar try karo, aur dekho baaki palindrome hai ya nahi.
</details>

📄 `solutions/p39_palindrome_one_deletion.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30+ hal karo, phir **Phase 4 — Recursion aur Backtracking** par jao.
