# ফেজ 2 — অনুশীলনী সমস্যা (38)

**নিয়ম:** আগে চেষ্টা করো, তারপর 20 মিনিট পর ইঙ্গিত, তারপর পদ্ধতি, তারপর সমাধান।
`../solutions/`-এর প্রতিটি সমাধান ফাইলের `main`-এ `assert` টেস্ট আছে। নিজের সংস্করণকে সেই টেস্টগুলো পাস করাও।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. অঙ্ক ও সংখ্যার ভিত্তি | 1 – 6 |
| B. GCD, LCM, Euclid | 7 – 9 |
| C. মৌলিক, ভাজক, ফ্যাক্টোরিয়াল | 10 – 17 |
| D. মডুলার পাটিগণিত ও সমাবেশ | 18 – 23 |
| E. বিট ম্যানিপুলেশন | 24 – 38 |

---

<a id="a-digits--number-bases"></a>
## A. অঙ্ক ও সংখ্যার ভিত্তি

<a id="p01--count-digits"></a>
### P01 🟢 অঙ্ক গোনো
একটি `long long`-এর অঙ্ক গোনো, 0 (1 অঙ্ক) আর ঋণাত্মক সংখ্যাসহ। লুপ দিয়ে আর `log10` দিয়ে করো। `log10` কখন ভুল হতে পারে?

<details><summary>ইঙ্গিত</summary>

`n /= 10` যতক্ষণ না n 0 হয়। লগ দিয়ে: n > 0-এ ⌊log₁₀ n⌋ + 1।
</details>

📄 `solutions/p01_count_digits.c`

---

<a id="p02--reverse-an-integer-with-an-overflow-check"></a>
### P02 🟡 ওভারফ্লো যাচাইসহ পূর্ণসংখ্যা উল্টাও
32-bit `int`-এর অঙ্ক চিহ্ন রেখে উল্টাও। ফল `int`-এ না ধরলে 0 ফেরত দাও।
`123 → 321`, `-123 → -321`, `120 → 21`, `1534236469 → 0`.

<details><summary>ইঙ্গিত</summary>

`r * 10 + d` বের করার আগে দেখো `r > INT_MAX / 10` কিনা (বা সমান আর d > 7)। ঋণাত্মক দিকেও একই যাচাই করো।
</details>
<details><summary>পদ্ধতি</summary>

C-তে ঋণাত্মক n-এ `n % 10` ঋণাত্মক, তাই একই লুপ নিজে থেকেই ঋণাত্মক ফল বানায়। শুধু দুটো সীমা-যাচাই লাগে। সমস্যা শুধু 32-bit বললে "নিরাপদে থাকতে" `long long` ব্যবহার করা যাবে না। আসল দক্ষতা এই যাচাইটাই।
</details>

📄 `solutions/p02_reverse_int_overflow.c`

---

<a id="p03--palindrome-number-without-strings"></a>
### P03 🟡 প্যালিনড্রোম সংখ্যা, স্ট্রিং ছাড়া
`121 → true`, `-121 → false`, `10 → false`.

<details><summary>ইঙ্গিত</summary>

সংখ্যার শুধু দ্বিতীয় অর্ধেক উল্টাও, আর থামো যখন উল্টানো অংশ বাকি অংশের ≥ হয়।
</details>
<details><summary>পদ্ধতি</summary>

ঋণাত্মক আর 0-তে শেষ হওয়া সংখ্যা (0 নিজে বাদে) প্যালিনড্রোম হতে পারে না। যতক্ষণ `x > r`, অঙ্ক x থেকে r-এ সরাও। শেষে তুলনা করো `x == r` (জোড় দৈর্ঘ্য) বা `x == r / 10` (বিজোড় দৈর্ঘ্য)। এটা কখনো ওভারফ্লো করে না।
</details>

📄 `solutions/p03_palindrome_number.c`

---

<a id="p04--armstrong-numbers"></a>
### P04 🟢 Armstrong সংখ্যা
সব n < 10⁶ খোঁজো যা নিজের অঙ্কগুলোর যোগফলের সমান, প্রতিটি অঙ্ক অঙ্ক-সংখ্যার ঘাতে। (153 = 1³ + 5³ + 3³।)

<details><summary>ইঙ্গিত</summary>

dᵏ-এর টেবিল আগে বানাও যাতে মূল লুপ `pow()` না ডাকে।
</details>

📄 `solutions/p04_armstrong.c`

---

<a id="p05--digital-root"></a>
### P05 🟢 অঙ্কমূল
একটি অঙ্ক না থাকা পর্যন্ত অঙ্ক যোগ করো: 38 → 11 → 2। লুপ দিয়ে লেখো, তারপর O(1) সূত্র খোঁজো।

<details><summary>ইঙ্গিত</summary>

10 ≡ 1 (mod 9), তাই সংখ্যা আর তার অঙ্কের যোগফল mod 9-এ একই ভাগশেষ দেয়।
</details>
<details><summary>পদ্ধতি</summary>

n = 0-এ মূল 0, নইলে `1 + (n − 1) % 9`। 1-এর সরণ ভাগশেষ 0..8-কে মূল 9, 1..8-এ নিয়ে যায়।
</details>

📄 `solutions/p05_digital_root.c`

---

<a id="p06--base-conversion-2-to-36"></a>
### P06 🟡 ভিত্তি রূপান্তর (2 থেকে 36)
অঙ্ক `0-9A-Z` দিয়ে `to_base(n, base, out)` আর `from_base(str, base)` লেখো। `255 → "FF"` (ভিত্তি 16), `"73"` (ভিত্তি 36)। অবৈধ অঙ্ক বাতিল করো।

<details><summary>ইঙ্গিত</summary>

অঙ্কগুলো `n % base` থেকে ডান-থেকে-বাঁয়ে আসে, তাই উল্টাও। `do { } while` ব্যবহার করো যাতে 0 দিলে `"0"` আসে।
</details>

📄 `solutions/p06_base_conversion.c`

---

## B. GCD, LCM, Euclid

<a id="p07--gcd-and-lcm-of-an-array"></a>
### P07 🟢 অ্যারের GCD ও LCM
অ্যারের ওপর fold করো। LCM-এ ওভারফ্লো ধরো। lcm(1..40) = 5342931457063200, আর lcm(1..50) ওভারফ্লো করে।

<details><summary>ইঙ্গিত</summary>

gcd(0, x) = x, তাই fold 0 থেকে শুরু করো। lcm-এ `l / gcd(l, a) * a` বের করো আর গুণে ওভারফ্লো যাচাই করো।
</details>

📄 `solutions/p07_gcd_lcm_array.c`

---

<a id="p08--fraction-arithmetic"></a>
### P08 🟡 ভগ্নাংশের পাটিগণিত
ভগ্নাংশ যোগ আর গুণ করো, সবসময় লঘিষ্ঠ রূপে আর চিহ্ন লবে। যাচাই: 1 + 1/2 + … + 1/10 = 7381/2520।

<details><summary>ইঙ্গিত</summary>

যোগে হরগুলোর lcm ব্যবহার করো। গুণে ওভারফ্লো এড়াতে গুণের **আগে** gcd দিয়ে আড়াআড়ি কাটো।
</details>

📄 `solutions/p08_fractions.c`

---

<a id="p09--solve-ax--by--c"></a>
### P09 🔴 a·x + b·y = c সমাধান করো
পূর্ণসংখ্যা x, y খোঁজো, বা জানাও কোনোটা নেই। তারপর প্রথমটি থেকে অন্য সমাধান বানাও।

<details><summary>ইঙ্গিত</summary>

এটা তখনই সমাধানযোগ্য যখন g = gcd(a, b) c-কে ভাগ করে। Extended Euclid দেয় a·x₀ + b·y₀ = g। c/g দিয়ে গুণ করো।
</details>
<details><summary>পদ্ধতি</summary>

সব সমাধান x = x₀·(c/g) + k·(b/g) আর y = y₀·(c/g) − k·(a/g), যেকোনো পূর্ণসংখ্যা k-এ। যাচাই: x-এ k·b/g যোগে a·k·b/g যোগ হয়, আর y থেকে k·a/g বিয়োগে b·k·a/g বিয়োগ হয়, তাই দুটো পরিবর্তন কাটাকাটি।
</details>

📄 `solutions/p09_linear_diophantine.c`

---

<a id="c-primes-divisors-factorials"></a>
## C. মৌলিক, ভাজক, ফ্যাক্টোরিয়াল

<a id="p10--sieve-list-of-primes--n"></a>
### P10 🟢 Sieve: n পর্যন্ত মৌলিকের তালিকা
মৌলিকের malloc করা অ্যারে আর তার দৈর্ঘ্য ফেরত দাও। π(100) = 25, π(10⁶) = 78498।

📄 `solutions/p10_sieve.c`

---

<a id="p11--prime-factorisation"></a>
### P11 🟢 মৌলিক উৎপাদকে বিশ্লেষণ
(মৌলিক, সূচক) জোড়া ফেরত দাও। `360 → (2,3)(3,2)(5,1)`। 1, মৌলিক আর 2-এর বড় ঘাত সামলাও।

<details><summary>ইঙ্গিত</summary>

√n পর্যন্ত trial division ব্যবহার করো। বাকি যা > 1 তা মৌলিক।
</details>

📄 `solutions/p11_factorization.c`

---

<a id="p12--count-and-sum-of-divisors-three-ways"></a>
### P12 🟡 ভাজকের গণনা ও যোগফল, তিনভাবে
Brute force O(n), জোড়া O(√n), আর সূত্র ∏(eᵢ + 1) ও ∏(1 + p + … + pᵉ)। যাচাই করো n ≤ 3000-এ তিনটিই মেলে।

📄 `solutions/p12_count_sum_divisors.c`

---

<a id="p13--perfect-numbers--10⁵"></a>
### P13 🟡 10⁵ পর্যন্ত পূর্ণ সংখ্যা
সব n খোঁজো যা নিজের প্রকৃত ভাজকের যোগফলের সমান (6, 28, 496, 8128)। **সব** n একসাথে করো।

<details><summary>ইঙ্গিত</summary>

ভাজক-যোগফল sieve ব্যবহার করো: প্রতিটি d-এ `sum[2d], sum[3d], …`-তে d যোগ করো। এটা হারমোনিক লুপ, O(N log N)।
</details>

📄 `solutions/p13_perfect_numbers.c`

---

<a id="p14--eulers-totient"></a>
### P14 🟡 Euler-এর totient
একটি n-এ O(√n)-এ φ(n) বের করো, আর sieve দিয়ে সব n ≤ N-এ। Brute force দিয়ে যাচাই করো (gcd(k, n) = 1 এমন k গুনে)।

<details><summary>ইঙ্গিত</summary>

result = n দিয়ে শুরু করো। n-কে ভাগ করা প্রতিটি ভিন্ন মৌলিক p-তে `result -= result / p` করো।
</details>

📄 `solutions/p14_euler_phi.c`

---

<a id="p15--goldbach-pairs"></a>
### P15 🟡 Goldbach জোড়া
4 থেকে 10⁶ পর্যন্ত প্রতিটি জোড় n-এ মৌলিক p ≤ q খোঁজো যেখানে p + q = n আর p যত ছোট সম্ভব।

<details><summary>ইঙ্গিত</summary>

একবার sieve করো। প্রতিটি n-এ p = 2, 3, 5, … চেষ্টা করো যতক্ষণ না n − p-ও মৌলিক হয়।
</details>

📄 `solutions/p15_goldbach.c`

---

<a id="p16--fast-factorisation-queries"></a>
### P16 🔴 দ্রুত উৎপাদক-প্রশ্ন
প্রতিটি x ≤ 10⁶-এ ভিন্ন মৌলিক উৎপাদকের সংখ্যা আর ভাজকের সংখ্যা জানাও। যাচাইয়ে সব x-এ d(x) যোগ করো (উত্তর 13,970,034)।

<details><summary>ইঙ্গিত</summary>

SPF sieve একবার বানাও, তারপর প্রতিটি x-কে বারবার `spf[x]` দিয়ে ভাগ করে উৎপাদকে ভাঙো।
</details>

📄 `solutions/p16_spf_queries.c`

---

<a id="p17--trailing-zeros-of-n"></a>
### P17 🟡 n!-এর শেষের শূন্য
100! শেষ হয় 24টি শূন্যে। O(log n)-এ করো, n 10⁹ আর তার বেশি পর্যন্ত।

<details><summary>ইঙ্গিত</summary>

প্রতিটি শূন্যে একটি 2·5 লাগে, আর 5 হলো দুর্লভ উৎপাদক। 5-এর কতগুলো গুণিতক? 25-এর? 125-এর?
</details>

📄 `solutions/p17_trailing_zeros_factorial.c`

---

<a id="d-modular-arithmetic--combinatorics"></a>
## D. মডুলার পাটিগণিত ও সমাবেশ

<a id="p18--modular-exponentiation"></a>
### P18 🟢 মডুলার সূচক-গণনা
10¹⁸ পর্যন্ত e-তে aᵉ mod m বের করো, iterative আর recursive দুভাবেই। ঋণাত্মক a, e = 0 আর m = 1 সামলাও।

📄 `solutions/p18_mod_pow.c`

---

<a id="p19--modular-inverses"></a>
### P19 🟡 মডুলার বিপরীত
(a) Fermat, (b) extended Euclid, (c) মোট O(n)-এ 1..n-এর সব বিপরীত mod p। তারপর এগুলো দিয়ে 7/2 mod p বের করো।

<details><summary>(c)-এর ইঙ্গিত</summary>

p = ⌊p/i⌋·i + (p mod i)। এটা mod p নিয়ে সাজাও: inv[i] = −⌊p/i⌋ · inv[p mod i] (mod p)।
</details>

📄 `solutions/p19_mod_inverse.c`

---

<a id="p20--ncr-mod-p-for-many-queries"></a>
### P20 🟡 অনেক প্রশ্নে nCr mod p
n ≤ 10⁶। O(N)-এ আগে থেকে বের করো, প্রতিটি প্রশ্নের উত্তর O(1)-এ দাও। n ≤ 500-এ প্যাসকেলের ত্রিভুজ দিয়ে যাচাই করো। বোনাস: গ্রিডে lattice পথ গোনো।

📄 `solutions/p20_ncr_mod.c`

---

<a id="p21--ab-mod-m-with-m--10¹⁸"></a>
### P21 🔴 m ≈ 10¹⁸-এ (a·b) mod m
এখানে a·b ≈ 10³⁶ হতে পারে। ওভারফ্লো ছাড়া করো: (a) binary ("Russian peasant") গুণ, (b) `__int128`।

<details><summary>ইঙ্গিত</summary>

দ্রুত power-এর মতোই ধারণা, তবে যোগ দিয়ে: প্রতি ধাপে a দ্বিগুণ করো, আর b-এর বর্তমান বিট 1 হলে ফলে যোগ করো। যোগ `a + b`-ও 64 বিট ওভারফ্লো করতে পারে, তাই আগে `m − b`-এর সাথে তুলনা করো।
</details>

📄 `solutions/p21_mulmod_64bit.c`

---

<a id="p22--fibonacci-in-olog-n-with-matrices"></a>
### P22 🔴 ম্যাট্রিক্স দিয়ে O(log n)-এ Fibonacci
n = 10¹⁸-এ F(n) mod 10⁹+7।

<details><summary>ইঙ্গিত</summary>

[[1,1],[1,0]]ⁿ = [[F(n+1), F(n)], [F(n), F(n−1)]]। Binary exponentiation দিয়ে ম্যাট্রিক্সকে n-তম ঘাতে তোলো।
</details>

📄 `solutions/p22_fibonacci_matrix.c`

---

<a id="p23--series-mod-p-for-huge-n"></a>
### P23 🟡 বিশাল n-এ ধারা mod p
n = 10¹⁸-এ 1 + … + n, 1² + … + n², আর 1 + 2 + 4 + … + 2ⁿ, সব mod p, বের করো।

<details><summary>ইঙ্গিত</summary>

বদ্ধ রূপ ব্যবহার করো। "÷2" আর "÷6"-কে 2 আর 6-এর মডুলার বিপরীত দিয়ে গুণে বদলাও। আগে n mod p করো।
</details>

📄 `solutions/p23_series_mod.c`

---

<a id="e-bit-manipulation"></a>
## E. বিট ম্যানিপুলেশন

<a id="p24--count-set-bits-three-ways"></a>
### P24 🟢 সেট বিট তিনভাবে গোনো
একটি সাধারণ লুপ, Kernighan-এর কৌশল, আর 256-ঘরের lookup টেবিল। এলোমেলো সংখ্যায় `__builtin_popcount`-এর সাথে পরীক্ষা করো।

📄 `solutions/p24_count_set_bits.c`

---

<a id="p25--power-of-2--4--3"></a>
### P25 🟢 2 / 4 / 3-এর ঘাত
2 আর 4-এর জন্য লুপ ছাড়া পরীক্ষা করো। 3-এর কী হবে?

<details><summary>ইঙ্গিত</summary>

4-এর ঘাত: এটা 2-এর ঘাত আর বিটটা জোড় অবস্থানে (`& 0x5555…`)। 3-এর ঘাত: 32 বিটে 3¹⁹ সবচেয়ে বড়, আর 3 মৌলিক বলে n 3-এর ঘাত হবে কেবল যদি সেটা 3¹⁹-কে ভাগ করে।
</details>

📄 `solutions/p25_power_of_two_four.c`

---

### P26 🟢 Single number
প্রতিটি এলিমেন্ট দুবার আসে একটি বাদে। O(n) সময় আর O(1) জায়গা ব্যবহার করো।

📄 `solutions/p26_single_number.c`

---

<a id="p27--single-number-when-the-others-appear-three-times"></a>
### P27 🔴 Single number যখন বাকিগুলো তিনবার আসে
`[2,2,3,2] → 3`, ঋণাত্মক সংখ্যাসহ।

<details><summary>ইঙ্গিত</summary>

32টি বিট অবস্থানের প্রতিটিতে গোনো কতগুলো সংখ্যায় বিটটা সেট, আর গণনার mod 3 নাও।
</details>
<details><summary>পদ্ধতি (এক পাস)</summary>

দুটি মাস্ক রাখো: `ones`-এ সেই বিট যা 1 বার দেখা গেছে (mod 3) আর `twos`-এ যা 2 বার:
`ones = (ones ^ x) & ~twos; twos = (twos ^ x) & ~ones;`। শেষে `ones`-ই উত্তর।
</details>

📄 `solutions/p27_single_number_thrice.c`

---

<a id="p28--two-unique-numbers"></a>
### P28 🔴 দুটি অনন্য সংখ্যা
সব সংখ্যা দুবার আসে দুটি বাদে। `[1,2,1,3,2,5] → 3, 5`।

<details><summary>ইঙ্গিত</summary>

সবার XOR a ^ b ≠ 0। যে বিটে তারা আলাদা সেটা বাছো আর সেই বিট দিয়ে অ্যারে ভাগ করো।
</details>

📄 `solutions/p28_two_unique_numbers.c`

---

<a id="p29--missing-number-plus-a-bonus"></a>
### P29 🟢 অনুপস্থিত সংখ্যা (বোনাসসহ)
0..n থেকে n-টি ভিন্ন সংখ্যা, একটি নেই। যোগফল আর XOR পদ্ধতি ব্যবহার করো। বোনাস: 1..n-এ একটি সংখ্যা দুবার আর একটি নেই। দুটোই খোঁজো।

<details><summary>বোনাসের ইঙ্গিত</summary>

Σa − Σi = dup − miss, আর Σa² − Σi² = dup² − miss² = (dup − miss)(dup + miss)। দুটি সমীকরণ, দুটি অজানা।
</details>

📄 `solutions/p29_missing_number.c`

---

<a id="p30--reverse-the-bits-of-a-32-bit-number"></a>
### P30 🟡 32-bit সংখ্যার বিট উল্টাও
একটি লুপ সংস্করণ আর একটি 5-ধাপ মাস্ক সংস্করণ লেখো। দুটোই এলোমেলো ইনপুটে একই উত্তর দেবে।

<details><summary>ইঙ্গিত (মাস্ক সংস্করণ)</summary>

16-bit অর্ধেক অদলবদল করো, তারপর প্রতিটি অর্ধেকের ভেতরে বাইট, তারপর nibble, তারপর জোড়া, তারপর একক বিট।
</details>

📄 `solutions/p30_reverse_bits.c`

---

<a id="p31--hamming-distance-and-its-sum-over-all-pairs"></a>
### P31 🟡 Hamming দূরত্ব, আর সব জোড়ায় তার যোগফল
(a) d(a, b) = popcount(a ^ b)। (b) অ্যারের সব জোড়ায় এটা O(32·n)-এ যোগ করো, O(n²)-এ নয়।

<details><summary>ইঙ্গিত (b)</summary>

একটি বিট অবস্থানে: k-টি সংখ্যায় সেট আর n − k-তে না হলে সেটা k·(n − k) ভিন্ন জোড়া দেয়।
</details>

📄 `solutions/p31_hamming_distance.c`

---

<a id="p32--count-bits-for-every-number-0n"></a>
### P32 🟢 0..n-এর প্রতিটি সংখ্যার বিট গোনো
মোট O(n), n বার popcount না ডেকে।

<details><summary>ইঙ্গিত</summary>

bits[i] = bits[i >> 1] + (i & 1).
</details>

📄 `solutions/p32_count_bits_dp.c`

---

<a id="p33--all-subsets-with-bitmasks"></a>
### P33 🟡 বিটমাস্ক দিয়ে সব উপসেট
[1, 2, 3]-এর প্রতিটি উপসেট প্রিন্ট করো। তারপর {1..15}-এর যে উপসেটের যোগফল 5 দিয়ে বিভাজ্য তা গোনো (উত্তর: 6560)।

📄 `solutions/p33_subsets_bitmask.c`

---

### P34 🟡 Gray code
n-bit Gray code (পরপর মান এক বিটে আলাদা) আর তার বিপরীত বানাও। n = 16-এ যাচাই করো।

<details><summary>ইঙ্গিত</summary>

g = i ^ (i >> 1)। উল্টাতে g-এর প্রতিটি right shift-এর XOR নাও।
</details>

📄 `solutions/p34_gray_code.c`

---

<a id="p35--add-without--or-"></a>
### P35 🔴 + বা − ছাড়া যোগ করো
ঋণাত্মক সংখ্যাতেও চালাও। তারপর এটা দিয়ে বিয়োগ বানাও।

<details><summary>ইঙ্গিত</summary>

a ^ b হলো হাতে-রাখা ছাড়া যোগফল, আর (a & b) << 1 হলো হাতে-রাখা। হাতে-রাখা না থাকা পর্যন্ত আবার করো। unsigned টাইপ ব্যবহার করো।
</details>

📄 `solutions/p35_add_without_plus.c`

---

<a id="p36--swap-adjacent-bits"></a>
### P36 🟢 পাশের বিট অদলবদল
বিট 0-কে বিট 1-এর সাথে, বিট 2-কে বিট 3-এর সাথে, এভাবে অদলবদল করো। `23 → 43`। আরও: যেকোনো দুটি বিট অবস্থান i আর j অদলবদল করো।

<details><summary>ইঙ্গিত</summary>

মাস্ক: 0xAAAAAAAA (বিজোড় অবস্থান) আর 0x55555555 (জোড় অবস্থান)। ভিন্ন দুটি বিট অদলবদল = দুটোই উল্টানো।
</details>

📄 `solutions/p36_swap_odd_even_bits.c`

---

<a id="p37--integer-square-root"></a>
### P37 🟡 পূর্ণসংখ্যা বর্গমূল
n ≤ 10¹⁸-এ ফ্লোটিং পয়েন্ট ছাড়া ⌊√n⌋। Binary search আর Newton-এর পদ্ধতি ব্যবহার করো। `is_square`-ও লেখো।

<details><summary>ইঙ্গিত</summary>

`mid * mid <= n`-এর বদলে `mid <= n / mid` পরীক্ষা করো, যাতে ওভারফ্লো না হয়।
</details>

📄 `solutions/p37_integer_sqrt.c`

---

<a id="p38--divide-without---or-"></a>
### P38 🔴 *, / বা % ছাড়া ভাগ
শূন্যের দিকে কাটো, আর INT_MIN / −1-এ INT_MAX ফেরত দাও।

<details><summary>ইঙ্গিত</summary>

Binary long division করো: বিট 31 থেকে 0, যদি `divisor << k` ভাজ্যের বাকি অংশে ধরে, তবে বিয়োগ করে ভাগফলের বিট k সেট করো। পরম মান নিয়ে `long long`-এ কাজ করো।
</details>

📄 `solutions/p38_divide_without_div.c`

---

<a id="-done"></a>
### ✅ শেষ?
30+ নিজে সমাধান করো, তারপর **ফেজ 3 — অ্যারে ও স্ট্রিং**-এ যাও।
