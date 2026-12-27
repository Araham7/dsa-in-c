# फ़ेज़ 2 — अभ्यास प्रश्न (38)

**नियम:** पहले कोशिश करें, फिर 20 मिनट बाद संकेत, फिर तरीका, फिर समाधान।
`../solutions/` की हर समाधान फ़ाइल के `main` में `assert` टेस्ट हैं। अपने संस्करण को वही टेस्ट पास कराएँ।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. अंक और संख्या आधार | 1 – 6 |
| B. GCD, LCM, Euclid | 7 – 9 |
| C. अभाज्य, भाजक, क्रमगुणित | 10 – 17 |
| D. मॉड्यूलर अंकगणित और संयोजन | 18 – 23 |
| E. बिट मैनिपुलेशन | 24 – 38 |

---

<a id="a-digits--number-bases"></a>
## A. अंक और संख्या आधार

<a id="p01--count-digits"></a>
### P01 🟢 अंक गिनें
एक `long long` के अंक गिनें, 0 (1 अंक) और ऋणात्मक संख्याओं समेत। लूप से और `log10` से करें। `log10` कब ग़लत हो सकता है?

<details><summary>संकेत</summary>

`n /= 10` जब तक n 0 न हो। लॉग के साथ: n > 0 के लिए ⌊log₁₀ n⌋ + 1।
</details>

📄 `solutions/p01_count_digits.c`

---

<a id="p02--reverse-an-integer-with-an-overflow-check"></a>
### P02 🟡 ओवरफ़्लो जाँच के साथ पूर्णांक उलटें
32-bit `int` के अंक चिह्न रखते हुए उलटें। अगर परिणाम `int` में न समाए तो 0 लौटाएँ।
`123 → 321`, `-123 → -321`, `120 → 21`, `1534236469 → 0`.

<details><summary>संकेत</summary>

`r * 10 + d` निकालने से पहले जाँचें कि `r > INT_MAX / 10` (या उसके बराबर और d > 7)। ऋणात्मक पक्ष के लिए भी वैसी जाँच करें।
</details>
<details><summary>तरीका</summary>

C में ऋणात्मक n के लिए `n % 10` ऋणात्मक होता है, इसलिए वही लूप अपने आप ऋणात्मक परिणाम बनाता है। बस दोनों सीमा जाँचें चाहिए। अगर प्रश्न सिर्फ़ 32-bit कहे तो आप "सुरक्षित रहने के लिए" `long long` इस्तेमाल नहीं कर सकते। असली हुनर यही जाँच है।
</details>

📄 `solutions/p02_reverse_int_overflow.c`

---

<a id="p03--palindrome-number-without-strings"></a>
### P03 🟡 पैलिंड्रोम संख्या, बिना स्ट्रिंग के
`121 → true`, `-121 → false`, `10 → false`.

<details><summary>संकेत</summary>

संख्या का सिर्फ़ दूसरा आधा उलटें, और रुकें जब उलटा हिस्सा बचे हिस्से से ≥ हो।
</details>
<details><summary>तरीका</summary>

ऋणात्मक और 0 पर ख़त्म होने वाली संख्याएँ (स्वयं 0 को छोड़कर) पैलिंड्रोम नहीं हो सकतीं। जब तक `x > r`, अंक x से r में ले जाएँ। अंत में `x == r` (सम लंबाई) या `x == r / 10` (विषम लंबाई) की तुलना करें। यह कभी ओवरफ़्लो नहीं कर सकता।
</details>

📄 `solutions/p03_palindrome_number.c`

---

<a id="p04--armstrong-numbers"></a>
### P04 🟢 Armstrong संख्याएँ
सभी n < 10⁶ खोजें जो अपने अंकों के योग के बराबर हों, हर अंक अंकों की संख्या की घात पर। (153 = 1³ + 5³ + 3³।)

<details><summary>संकेत</summary>

dᵏ की तालिका पहले से बनाएँ ताकि मुख्य लूप `pow()` न बुलाए।
</details>

📄 `solutions/p04_armstrong.c`

---

<a id="p05--digital-root"></a>
### P05 🟢 अंकीय मूल
एक अंक बचने तक अंक जोड़ते रहें: 38 → 11 → 2। लूप से लिखें, फिर O(1) सूत्र खोजें।

<details><summary>संकेत</summary>

10 ≡ 1 (mod 9), इसलिए संख्या और उसके अंकों का योग mod 9 में एक ही शेषफल छोड़ते हैं।
</details>
<details><summary>तरीका</summary>

n = 0 के लिए मूल 0 है, वरना `1 + (n − 1) % 9`। 1 का खिसकाव शेषफल 0..8 को मूल 9, 1..8 पर ले जाता है।
</details>

📄 `solutions/p05_digital_root.c`

---

<a id="p06--base-conversion-2-to-36"></a>
### P06 🟡 आधार परिवर्तन (2 से 36)
अंक `0-9A-Z` से `to_base(n, base, out)` और `from_base(str, base)` लिखें। `255 → "FF"` (आधार 16), `"73"` (आधार 36)। अमान्य अंक अस्वीकार करें।

<details><summary>संकेत</summary>

अंक `n % base` से दाएँ-से-बाएँ आते हैं, इसलिए उन्हें उलटें। `do { } while` इस्तेमाल करें ताकि 0 से `"0"` मिले।
</details>

📄 `solutions/p06_base_conversion.c`

---

## B. GCD, LCM, Euclid

<a id="p07--gcd-and-lcm-of-an-array"></a>
### P07 🟢 ऐरे का GCD और LCM
ऐरे पर fold करें। LCM में ओवरफ़्लो पकड़ें। lcm(1..40) = 5342931457063200, और lcm(1..50) ओवरफ़्लो करता है।

<details><summary>संकेत</summary>

gcd(0, x) = x, इसलिए fold 0 से शुरू करें। lcm के लिए `l / gcd(l, a) * a` निकालें और गुणा में ओवरफ़्लो जाँचें।
</details>

📄 `solutions/p07_gcd_lcm_array.c`

---

<a id="p08--fraction-arithmetic"></a>
### P08 🟡 भिन्न अंकगणित
भिन्न जोड़ें और गुणा करें, हमेशा न्यूनतम रूप में और चिह्न अंश में। जाँच: 1 + 1/2 + … + 1/10 = 7381/2520।

<details><summary>संकेत</summary>

जोड़ के लिए हरों का lcm इस्तेमाल करें। गुणा के लिए ओवरफ़्लो से बचने को गुणा से **पहले** gcd से तिरछा काटें।
</details>

📄 `solutions/p08_fractions.c`

---

<a id="p09--solve-ax--by--c"></a>
### P09 🔴 a·x + b·y = c हल करें
पूर्णांक x, y खोजें, या बताएँ कि कोई नहीं है। फिर पहले वाले से दूसरे हल बनाएँ।

<details><summary>संकेत</summary>

यह तभी हल होता है जब g = gcd(a, b) c को विभाजित करे। Extended Euclid a·x₀ + b·y₀ = g देता है। c/g से गुणा करें।
</details>
<details><summary>तरीका</summary>

सभी हल x = x₀·(c/g) + k·(b/g) और y = y₀·(c/g) − k·(a/g) हैं किसी भी पूर्णांक k के लिए। जाँच: x में k·b/g जोड़ने से a·k·b/g जुड़ता है, और y से k·a/g घटाने से b·k·a/g घटता है, इसलिए दोनों बदलाव रद्द हो जाते हैं।
</details>

📄 `solutions/p09_linear_diophantine.c`

---

<a id="c-primes-divisors-factorials"></a>
## C. अभाज्य, भाजक, क्रमगुणित

<a id="p10--sieve-list-of-primes--n"></a>
### P10 🟢 Sieve: n तक अभाज्यों की सूची
अभाज्यों का malloc किया ऐरे और उसकी लंबाई लौटाएँ। π(100) = 25, π(10⁶) = 78498।

📄 `solutions/p10_sieve.c`

---

<a id="p11--prime-factorisation"></a>
### P11 🟢 अभाज्य गुणनखंड
(अभाज्य, घातांक) जोड़ियाँ लौटाएँ। `360 → (2,3)(3,2)(5,1)`। 1, अभाज्य और 2 की बड़ी घातें सँभालें।

<details><summary>संकेत</summary>

√n तक trial division इस्तेमाल करें। जो भी > 1 बचे वह अभाज्य है।
</details>

📄 `solutions/p11_factorization.c`

---

<a id="p12--count-and-sum-of-divisors-three-ways"></a>
### P12 🟡 भाजकों की गिनती और योग, तीन तरीकों से
Brute force O(n), जोड़ियाँ O(√n), और सूत्र ∏(eᵢ + 1) और ∏(1 + p + … + pᵉ)। जाँचें कि n ≤ 3000 के लिए तीनों एक जैसे हैं।

📄 `solutions/p12_count_sum_divisors.c`

---

<a id="p13--perfect-numbers--10⁵"></a>
### P13 🟡 10⁵ तक पूर्ण संख्याएँ
सभी n खोजें जो अपने उचित भाजकों के योग के बराबर हों (6, 28, 496, 8128)। **सभी** n के लिए एक साथ करें।

<details><summary>संकेत</summary>

भाजक-योग sieve इस्तेमाल करें: हर d के लिए `sum[2d], sum[3d], …` में d जोड़ें। यह हार्मोनिक लूप है, O(N log N)।
</details>

📄 `solutions/p13_perfect_numbers.c`

---

<a id="p14--eulers-totient"></a>
### P14 🟡 Euler का totient
एक n के लिए O(√n) में φ(n) निकालें, और sieve से सभी n ≤ N के लिए। Brute force से जाँचें (gcd(k, n) = 1 वाले k गिनकर)।

<details><summary>संकेत</summary>

result = n से शुरू करें। n को विभाजित करने वाले हर अलग अभाज्य p के लिए `result -= result / p` करें।
</details>

📄 `solutions/p14_euler_phi.c`

---

<a id="p15--goldbach-pairs"></a>
### P15 🟡 Goldbach जोड़ियाँ
4 से 10⁶ तक हर सम n के लिए, अभाज्य p ≤ q खोजें जहाँ p + q = n और p जितना हो सके छोटा हो।

<details><summary>संकेत</summary>

एक बार sieve करें। हर n के लिए p = 2, 3, 5, … आज़माएँ जब तक n − p भी अभाज्य न हो।
</details>

📄 `solutions/p15_goldbach.c`

---

<a id="p16--fast-factorisation-queries"></a>
### P16 🔴 तेज़ गुणनखंड प्रश्न
हर x ≤ 10⁶ के लिए, अलग अभाज्य गुणनखंडों की संख्या और भाजकों की संख्या बताएँ। जाँच के लिए सभी x पर d(x) जोड़ें (उत्तर 13,970,034 है)।

<details><summary>संकेत</summary>

SPF sieve एक बार बनाएँ, फिर हर x को बार-बार `spf[x]` से भाग देकर गुणनखंड करें।
</details>

📄 `solutions/p16_spf_queries.c`

---

<a id="p17--trailing-zeros-of-n"></a>
### P17 🟡 n! के पीछे के शून्य
100! 24 शून्यों पर ख़त्म होता है। इसे O(log n) में करें, n 10⁹ और उससे आगे तक।

<details><summary>संकेत</summary>

हर शून्य को एक 2·5 चाहिए, और 5 कम मिलने वाला गुणनखंड है। 5 के कितने गुणज हैं? 25 के? 125 के?
</details>

📄 `solutions/p17_trailing_zeros_factorial.c`

---

<a id="d-modular-arithmetic--combinatorics"></a>
## D. मॉड्यूलर अंकगणित और संयोजन

<a id="p18--modular-exponentiation"></a>
### P18 🟢 मॉड्यूलर घातांक
10¹⁸ तक के e के लिए aᵉ mod m निकालें, iteratively और recursively दोनों। ऋणात्मक a, e = 0 और m = 1 सँभालें।

📄 `solutions/p18_mod_pow.c`

---

<a id="p19--modular-inverses"></a>
### P19 🟡 मॉड्यूलर व्युत्क्रम
(a) Fermat, (b) extended Euclid, (c) कुल O(n) में 1..n के सभी व्युत्क्रम mod p। फिर इनसे 7/2 mod p निकालें।

<details><summary>(c) के लिए संकेत</summary>

p = ⌊p/i⌋·i + (p mod i)। इसे mod p लें और पुनर्व्यवस्थित करें: inv[i] = −⌊p/i⌋ · inv[p mod i] (mod p)।
</details>

📄 `solutions/p19_mod_inverse.c`

---

<a id="p20--ncr-mod-p-for-many-queries"></a>
### P20 🟡 बहुत प्रश्नों के लिए nCr mod p
n ≤ 10⁶। O(N) में पहले से निकालें, हर प्रश्न का O(1) में उत्तर दें। n ≤ 500 के लिए पास्कल त्रिभुज से जाँचें। बोनस: ग्रिड में lattice पथ गिनें।

📄 `solutions/p20_ncr_mod.c`

---

<a id="p21--ab-mod-m-with-m--10¹⁸"></a>
### P21 🔴 m ≈ 10¹⁸ के साथ (a·b) mod m
यहाँ a·b ≈ 10³⁶ हो सकता है। बिना ओवरफ़्लो के करें: (a) binary ("Russian peasant") गुणा, (b) `__int128`।

<details><summary>संकेत</summary>

तेज़ power जैसा ही विचार, पर जोड़ के साथ: हर चरण a दोगुना करें, और जब b का वर्तमान बिट 1 हो तो उसे परिणाम में जोड़ें। जोड़ `a + b` भी 64 बिट ओवरफ़्लो कर सकता है, इसलिए पहले `m − b` से तुलना करें।
</details>

📄 `solutions/p21_mulmod_64bit.c`

---

<a id="p22--fibonacci-in-olog-n-with-matrices"></a>
### P22 🔴 मैट्रिक्स से O(log n) में Fibonacci
n = 10¹⁸ के लिए F(n) mod 10⁹+7।

<details><summary>संकेत</summary>

[[1,1],[1,0]]ⁿ = [[F(n+1), F(n)], [F(n), F(n−1)]]। Binary exponentiation से मैट्रिक्स को n-वीं घात तक ले जाएँ।
</details>

📄 `solutions/p22_fibonacci_matrix.c`

---

<a id="p23--series-mod-p-for-huge-n"></a>
### P23 🟡 बहुत बड़े n के लिए श्रेणी mod p
n = 10¹⁸ के लिए 1 + … + n, 1² + … + n², और 1 + 2 + 4 + … + 2ⁿ, सब mod p, निकालें।

<details><summary>संकेत</summary>

बंद रूप इस्तेमाल करें। "÷2" और "÷6" को 2 और 6 के मॉड्यूलर व्युत्क्रम से गुणा में बदलें। पहले n mod p करें।
</details>

📄 `solutions/p23_series_mod.c`

---

<a id="e-bit-manipulation"></a>
## E. बिट मैनिपुलेशन

<a id="p24--count-set-bits-three-ways"></a>
### P24 🟢 सेट बिट तीन तरीकों से गिनें
एक सीधा लूप, Kernighan की तरकीब, और 256-प्रविष्टि lookup तालिका। रैंडम संख्याओं पर `__builtin_popcount` से जाँचें।

📄 `solutions/p24_count_set_bits.c`

---

<a id="p25--power-of-2--4--3"></a>
### P25 🟢 2 / 4 / 3 की घात
2 और 4 के लिए हर एक को बिना लूप के जाँचें। 3 का क्या?

<details><summary>संकेत</summary>

4 की घात: यह 2 की घात है और उसका बिट सम स्थान पर है (`& 0x5555…`)। 3 की घात: 32 बिट में 3¹⁹ सबसे बड़ी है, और 3 अभाज्य है इसलिए n 3 की घात तभी है जब वह 3¹⁹ को विभाजित करे।
</details>

📄 `solutions/p25_power_of_two_four.c`

---

### P26 🟢 Single number
हर एलिमेंट दो बार आता है एक को छोड़कर। O(n) समय और O(1) जगह इस्तेमाल करें।

📄 `solutions/p26_single_number.c`

---

<a id="p27--single-number-when-the-others-appear-three-times"></a>
### P27 🔴 Single number जब बाक़ी तीन बार आते हैं
`[2,2,3,2] → 3`, ऋणात्मक संख्याओं समेत।

<details><summary>संकेत</summary>

32 बिट स्थानों में से हर एक के लिए गिनें कितनी संख्याओं में वह बिट सेट है और गिनती mod 3 लें।
</details>
<details><summary>तरीका (एक पास)</summary>

दो मास्क रखें: `ones` में वे बिट जो 1 बार दिखे (mod 3) और `twos` में वे जो 2 बार दिखे:
`ones = (ones ^ x) & ~twos; twos = (twos ^ x) & ~ones;`। अंत में `ones` उत्तर है।
</details>

📄 `solutions/p27_single_number_thrice.c`

---

<a id="p28--two-unique-numbers"></a>
### P28 🔴 दो अद्वितीय संख्याएँ
सभी संख्याएँ दो बार आती हैं दो को छोड़कर। `[1,2,1,3,2,5] → 3, 5`।

<details><summary>संकेत</summary>

सबका XOR a ^ b ≠ 0 है। एक बिट चुनें जहाँ वे अलग हैं और उस बिट से ऐरे को बाँटें।
</details>

📄 `solutions/p28_two_unique_numbers.c`

---

<a id="p29--missing-number-plus-a-bonus"></a>
### P29 🟢 अनुपस्थित संख्या (बोनस के साथ)
0..n में से n अलग संख्याएँ, एक अनुपस्थित। योग और XOR तरीके इस्तेमाल करें। बोनस: 1..n में एक संख्या डुप्लिकेट है और एक अनुपस्थित। दोनों खोजें।

<details><summary>बोनस के लिए संकेत</summary>

Σa − Σi = dup − miss, और Σa² − Σi² = dup² − miss² = (dup − miss)(dup + miss)। दो समीकरण, दो अज्ञात।
</details>

📄 `solutions/p29_missing_number.c`

---

<a id="p30--reverse-the-bits-of-a-32-bit-number"></a>
### P30 🟡 32-bit संख्या के बिट उलटें
एक लूप संस्करण और एक 5-चरण मास्क संस्करण लिखें। दोनों रैंडम इनपुट पर एक जैसा उत्तर दें।

<details><summary>संकेत (मास्क संस्करण)</summary>

16-bit आधे स्वैप करें, फिर हर आधे के अंदर बाइट, फिर nibble, फिर जोड़े, फिर अकेले बिट।
</details>

📄 `solutions/p30_reverse_bits.c`

---

<a id="p31--hamming-distance-and-its-sum-over-all-pairs"></a>
### P31 🟡 Hamming दूरी, और सभी जोड़ों पर उसका योग
(a) d(a, b) = popcount(a ^ b)। (b) ऐरे के सभी जोड़ों पर इसे O(32·n) में जोड़ें, O(n²) में नहीं।

<details><summary>संकेत (b)</summary>

एक बिट स्थान के लिए: अगर k संख्याओं में वह सेट है और n − k में नहीं, तो वह k·(n − k) अलग जोड़े देता है।
</details>

📄 `solutions/p31_hamming_distance.c`

---

<a id="p32--count-bits-for-every-number-0n"></a>
### P32 🟢 0..n की हर संख्या के बिट गिनें
कुल O(n), n बार popcount बुलाए बिना।

<details><summary>संकेत</summary>

bits[i] = bits[i >> 1] + (i & 1).
</details>

📄 `solutions/p32_count_bits_dp.c`

---

<a id="p33--all-subsets-with-bitmasks"></a>
### P33 🟡 बिटमास्क से सभी उपसमुच्चय
[1, 2, 3] का हर उपसमुच्चय प्रिंट करें। फिर {1..15} के वे उपसमुच्चय गिनें जिनका योग 5 से विभाज्य है (उत्तर: 6560)।

📄 `solutions/p33_subsets_bitmask.c`

---

### P34 🟡 Gray code
n-bit Gray code (लगातार मान एक बिट से अलग) और उसका व्युत्क्रम बनाएँ। n = 16 के लिए जाँचें।

<details><summary>संकेत</summary>

g = i ^ (i >> 1)। उलटने के लिए g के हर right shift का XOR करें।
</details>

📄 `solutions/p34_gray_code.c`

---

<a id="p35--add-without--or-"></a>
### P35 🔴 + या − के बिना जोड़ें
इसे ऋणात्मक संख्याओं के लिए भी चलाएँ। फिर इससे घटाव बनाएँ।

<details><summary>संकेत</summary>

a ^ b बिना हासिल का योग है, और (a & b) << 1 हासिल हैं। जब तक हासिल न बचे दोहराएँ। unsigned टाइप इस्तेमाल करें।
</details>

📄 `solutions/p35_add_without_plus.c`

---

<a id="p36--swap-adjacent-bits"></a>
### P36 🟢 पास के बिट स्वैप करें
बिट 0 को बिट 1 से, बिट 2 को बिट 3 से, और आगे स्वैप करें। `23 → 43`। और: कोई भी दो बिट स्थान i और j स्वैप करें।

<details><summary>संकेत</summary>

मास्क: 0xAAAAAAAA (विषम स्थान) और 0x55555555 (सम स्थान)। अलग दो बिट स्वैप करना = दोनों पलटना।
</details>

📄 `solutions/p36_swap_odd_even_bits.c`

---

<a id="p37--integer-square-root"></a>
### P37 🟡 पूर्णांक वर्गमूल
n ≤ 10¹⁸ के लिए बिना फ़्लोटिंग पॉइंट के ⌊√n⌋। Binary search और Newton का तरीका इस्तेमाल करें। `is_square` भी लिखें।

<details><summary>संकेत</summary>

`mid * mid <= n` की जगह `mid <= n / mid` जाँचें, ताकि जाँच ओवरफ़्लो न हो सके।
</details>

📄 `solutions/p37_integer_sqrt.c`

---

<a id="p38--divide-without---or-"></a>
### P38 🔴 *, / या % के बिना भाग
शून्य की ओर काटें, और INT_MIN / −1 के लिए INT_MAX लौटाएँ।

<details><summary>संकेत</summary>

Binary long division करें: बिट 31 से 0 तक, अगर `divisor << k` भाज्य के बचे हिस्से में समाता है, तो उसे घटाएँ और भागफल का बिट k सेट करें। निरपेक्ष मानों के साथ `long long` में काम करें।
</details>

📄 `solutions/p38_divide_without_div.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
30+ ख़ुद हल करें, फिर **फ़ेज़ 3 — ऐरे और स्ट्रिंग** पर जाएँ।
