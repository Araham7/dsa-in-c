# Phase 2 — Practice Problems (38)

**Niyam:** pehle koshish karo, phir 20 minute baad hint, phir approach, phir solution.
`../solutions/` ki har solution file ke `main` mein `assert` tests hain. Apne version ko wahi tests pass karwao.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Digits & number bases | 1 – 6 |
| B. GCD, LCM, Euclid | 7 – 9 |
| C. Primes, divisors, factorials | 10 – 17 |
| D. Modular arithmetic & combinatorics | 18 – 23 |
| E. Bit manipulation | 24 – 38 |

---

## A. Digits & number bases

<a id="p01--count-digits"></a>
### P01 🟢 Digits gino
Ek `long long` ke digits gino, 0 (1 digit) aur negative numbers samet. Loop se aur `log10` se karo. `log10` kab galat ho sakta hai?

<details><summary>Hint</summary>

`n /= 10` jab tak n 0 na ho. Logs ke saath: n > 0 ke liye ⌊log₁₀ n⌋ + 1.
</details>

📄 `solutions/p01_count_digits.c`

---

<a id="p02--reverse-an-integer-with-an-overflow-check"></a>
### P02 🟡 Overflow check ke saath integer ulto
32-bit `int` ke digits sign rakhte hue ulto. Agar result `int` mein na aaye to 0 return karo.
`123 → 321`, `-123 → -321`, `120 → 21`, `1534236469 → 0`.

<details><summary>Hint</summary>

`r * 10 + d` nikaalne se pehle check karo ki `r > INT_MAX / 10` (ya uske barabar aur d > 7). Negative side ke liye bhi waisa check karo.
</details>
<details><summary>Approach</summary>

C mein negative n ke liye `n % 10` negative hota hai, isliye wahi loop apne aap negative result banata hai. Bas dono bound checks chahiye. Agar problem sirf 32-bit kahe to aap "safe rehne ke liye" `long long` use nahi kar sakte. Asli hunar yahi check hai.
</details>

📄 `solutions/p02_reverse_int_overflow.c`

---

<a id="p03--palindrome-number-without-strings"></a>
### P03 🟡 Palindrome number, bina strings ke
`121 → true`, `-121 → false`, `10 → false`.

<details><summary>Hint</summary>

Number ka sirf doosra aadha ulto, aur ruko jab ulta hissa bache hisse se ≥ ho.
</details>
<details><summary>Approach</summary>

Negatives aur 0 par khatam hone wale numbers (khud 0 ko chhodkar) palindrome nahi ho sakte. Jab tak `x > r`, digits x se r mein le jao. Aakhir mein `x == r` (even length) ya `x == r / 10` (odd length) compare karo. Ye kabhi overflow nahi kar sakta.
</details>

📄 `solutions/p03_palindrome_number.c`

---

### P04 🟢 Armstrong numbers
Saare n < 10⁶ dhoondho jo apne digits ke jod ke barabar hon, har digit digits ki sankhya ki power par. (153 = 1³ + 5³ + 3³.)

<details><summary>Hint</summary>

dᵏ ki table pehle se banao taaki main loop `pow()` na bulaye.
</details>

📄 `solutions/p04_armstrong.c`

---

### P05 🟢 Digital root
Ek digit bachne tak digits jodte raho: 38 → 11 → 2. Loop se likho, phir O(1) formula dhoondho.

<details><summary>Hint</summary>

10 ≡ 1 (mod 9), isliye number aur uske digits ka jod mod 9 mein same remainder chhodte hain.
</details>
<details><summary>Approach</summary>

n = 0 ke liye root 0 hai, warna `1 + (n − 1) % 9`. 1 ka shift remainders 0..8 ko roots 9, 1..8 par map karta hai.
</details>

📄 `solutions/p05_digital_root.c`

---

<a id="p06--base-conversion-2-to-36"></a>
### P06 🟡 Base conversion (2 se 36)
Digits `0-9A-Z` se `to_base(n, base, out)` aur `from_base(str, base)` likho. `255 → "FF"` (base 16), `"73"` (base 36). Galat digits reject karo.

<details><summary>Hint</summary>

Digits `n % base` se right-to-left aate hain, isliye unhe ulto. `do { } while` use karo taaki 0 se `"0"` mile.
</details>

📄 `solutions/p06_base_conversion.c`

---

## B. GCD, LCM, Euclid

<a id="p07--gcd-and-lcm-of-an-array"></a>
### P07 🟢 Array ka GCD aur LCM
Array par fold karo. LCM mein overflow pakdo. lcm(1..40) = 5342931457063200, aur lcm(1..50) overflow karta hai.

<details><summary>Hint</summary>

gcd(0, x) = x, isliye fold 0 se shuru karo. lcm ke liye `l / gcd(l, a) * a` nikaalo aur guna mein overflow check karo.
</details>

📄 `solutions/p07_gcd_lcm_array.c`

---

### P08 🟡 Fraction arithmetic
Fractions jodo aur guna karo, hamesha sabse chhote roop mein aur sign numerator mein. Check: 1 + 1/2 + … + 1/10 = 7381/2520.

<details><summary>Hint</summary>

Jod ke liye denominators ka lcm use karo. Guna ke liye overflow se bachne ke liye guna karne se **pehle** gcds se cross-cancel karo.
</details>

📄 `solutions/p08_fractions.c`

---

<a id="p09--solve-ax--by--c"></a>
### P09 🔴 a·x + b·y = c hal karo
Integers x, y dhoondho, ya batao ki koi nahi hai. Phir pehle wale se doosre hal banao.

<details><summary>Hint</summary>

Ye tabhi hal hota hai jab g = gcd(a, b) c ko kaate. Extended Euclid a·x₀ + b·y₀ = g deta hai. c/g se scale karo.
</details>
<details><summary>Approach</summary>

Saare hal x = x₀·(c/g) + k·(b/g) aur y = y₀·(c/g) − k·(a/g) hain kisi bhi integer k ke liye. Check: x mein k·b/g jodne se a·k·b/g judta hai, aur y se k·a/g ghatane se b·k·a/g ghatta hai, isliye dono badlav cancel ho jaate hain.
</details>

📄 `solutions/p09_linear_diophantine.c`

---

## C. Primes, divisors, factorials

<a id="p10--sieve-list-of-primes--n"></a>
### P10 🟢 Sieve: n tak primes ki list
Primes ka malloc kiya array aur uski length return karo. π(100) = 25, π(10⁶) = 78498.

📄 `solutions/p10_sieve.c`

---

### P11 🟢 Prime factorisation
(prime, exponent) jodiyan return karo. `360 → (2,3)(3,2)(5,1)`. 1, primes aur 2 ki badi powers sambhalo.

<details><summary>Hint</summary>

√n tak trial division use karo. Jo bhi > 1 bache wo prime hai.
</details>

📄 `solutions/p11_factorization.c`

---

<a id="p12--count-and-sum-of-divisors-three-ways"></a>
### P12 🟡 Divisors ki ginti aur jod, teen tareekon se
Brute force O(n), jodiyan O(√n), aur formula ∏(eᵢ + 1) aur ∏(1 + p + … + pᵉ). Check karo ki n ≤ 3000 ke liye teeno ek jaise hain.

📄 `solutions/p12_count_sum_divisors.c`

---

<a id="p13--perfect-numbers--10⁵"></a>
### P13 🟡 10⁵ tak perfect numbers
Saare n dhoondho jo apne proper divisors ke jod ke barabar hon (6, 28, 496, 8128). **Saare** n ke liye ek saath karo.

<details><summary>Hint</summary>

Divisor-sum sieve use karo: har d ke liye `sum[2d], sum[3d], …` mein d jodo. Ye harmonic loop hai, O(N log N).
</details>

📄 `solutions/p13_perfect_numbers.c`

---

<a id="p14--eulers-totient"></a>
### P14 🟡 Euler ka totient
Ek n ke liye O(√n) mein φ(n) nikaalo, aur sieve se saare n ≤ N ke liye. Brute force se check karo (gcd(k, n) = 1 wale k ginkar).

<details><summary>Hint</summary>

result = n se shuru karo. n ko kaatne wale har alag prime p ke liye `result -= result / p` karo.
</details>

📄 `solutions/p14_euler_phi.c`

---

<a id="p15--goldbach-pairs"></a>
### P15 🟡 Goldbach jodiyan
4 se 10⁶ tak har even n ke liye, primes p ≤ q dhoondho jahan p + q = n aur p jitna ho sake chhota ho.

<details><summary>Hint</summary>

Ek baar sieve karo. Har n ke liye p = 2, 3, 5, … try karo jab tak n − p bhi prime na ho.
</details>

📄 `solutions/p15_goldbach.c`

---

<a id="p16--fast-factorisation-queries"></a>
### P16 🔴 Tez factorisation queries
Har x ≤ 10⁶ ke liye, alag prime factors ki sankhya aur divisors ki sankhya batao. Check ke liye saare x par d(x) jodo (jawab 13,970,034 hai).

<details><summary>Hint</summary>

SPF sieve ek baar banao, phir har x ko baar baar `spf[x]` se bhaag dekar factor karo.
</details>

📄 `solutions/p16_spf_queries.c`

---

<a id="p17--trailing-zeros-of-n"></a>
### P17 🟡 n! ke peeche ke zeros
100! 24 zeros par khatam hota hai. Ise O(log n) mein karo, n 10⁹ aur usse aage tak.

<details><summary>Hint</summary>

Har zero ko ek 2·5 chahiye, aur 5 kam milne wala factor hai. 5 ke kitne multiples hain? 25 ke? 125 ke?
</details>

📄 `solutions/p17_trailing_zeros_factorial.c`

---

## D. Modular arithmetic & combinatorics

### P18 🟢 Modular exponentiation
10¹⁸ tak ke e ke liye aᵉ mod m nikaalo, iteratively aur recursively dono. Negative a, e = 0 aur m = 1 sambhalo.

📄 `solutions/p18_mod_pow.c`

---

### P19 🟡 Modular inverses
(a) Fermat, (b) extended Euclid, (c) kul O(n) mein 1..n ke saare inverses mod p. Phir inse 7/2 mod p nikaalo.

<details><summary>(c) ke liye hint</summary>

p = ⌊p/i⌋·i + (p mod i). Ise mod p lo aur dobara jamao: inv[i] = −⌊p/i⌋ · inv[p mod i] (mod p).
</details>

📄 `solutions/p19_mod_inverse.c`

---

<a id="p20--ncr-mod-p-for-many-queries"></a>
### P20 🟡 Bahut queries ke liye nCr mod p
n ≤ 10⁶. O(N) mein pehle se nikaalo, har query O(1) mein jawab do. n ≤ 500 ke liye Pascal's triangle se verify karo. Bonus: grid mein lattice paths gino.

📄 `solutions/p20_ncr_mod.c`

---

<a id="p21--ab-mod-m-with-m--10¹⁸"></a>
### P21 🔴 m ≈ 10¹⁸ ke saath (a·b) mod m
Yahan a·b ≈ 10³⁶ ho sakta hai. Bina overflow ke karo: (a) binary ("Russian peasant") multiplication, (b) `__int128`.

<details><summary>Hint</summary>

Fast power jaisa hi idea, par jod ke saath: har step a double karo, aur jab b ka current bit 1 ho to use result mein jodo. Jod `a + b` bhi 64 bits overflow kar sakta hai, isliye pehle `m − b` se compare karo.
</details>

📄 `solutions/p21_mulmod_64bit.c`

---

<a id="p22--fibonacci-in-olog-n-with-matrices"></a>
### P22 🔴 Matrices se O(log n) mein Fibonacci
n = 10¹⁸ ke liye F(n) mod 10⁹+7.

<details><summary>Hint</summary>

[[1,1],[1,0]]ⁿ = [[F(n+1), F(n)], [F(n), F(n−1)]]. Binary exponentiation se matrix ko n-th power tak le jao.
</details>

📄 `solutions/p22_fibonacci_matrix.c`

---

<a id="p23--series-mod-p-for-huge-n"></a>
### P23 🟡 Bahut bade n ke liye series mod p
n = 10¹⁸ ke liye 1 + … + n, 1² + … + n², aur 1 + 2 + 4 + … + 2ⁿ, sab mod p, nikaalo.

<details><summary>Hint</summary>

Closed forms use karo. "÷2" aur "÷6" ko 2 aur 6 ke modular inverses se guna mein badlo. Pehle n mod p karo.
</details>

📄 `solutions/p23_series_mod.c`

---

## E. Bit manipulation

<a id="p24--count-set-bits-three-ways"></a>
### P24 🟢 Set bits teen tareekon se gino
Ek naive loop, Kernighan ki trick, aur 256-entry lookup table. Random numbers par `__builtin_popcount` se test karo.

📄 `solutions/p24_count_set_bits.c`

---

<a id="p25--power-of-2--4--3"></a>
### P25 🟢 2 / 4 / 3 ki power
2 aur 4 ke liye har ek ko bina loops ke test karo. 3 ka kya?

<details><summary>Hint</summary>

4 ki power: ye 2 ki power hai aur uska bit even position par hai (`& 0x5555…`). 3 ki power: 32 bits mein 3¹⁹ sabse badi hai, aur 3 prime hai isliye n 3 ki power tabhi hai jab wo 3¹⁹ ko kaate.
</details>

📄 `solutions/p25_power_of_two_four.c`

---

### P26 🟢 Single number
Har element do baar aata hai ek ko chhodkar. O(n) time aur O(1) space use karo.

📄 `solutions/p26_single_number.c`

---

<a id="p27--single-number-when-the-others-appear-three-times"></a>
### P27 🔴 Single number jab baaki teen baar aate hain
`[2,2,3,2] → 3`, negative numbers samet.

<details><summary>Hint</summary>

32 bit positions mein se har ek ke liye gino kitne numbers mein wo bit set hai aur ginti mod 3 lo.
</details>
<details><summary>Approach (ek pass)</summary>

Do masks rakho: `ones` mein wo bits jo 1 baar dikhe (mod 3) aur `twos` mein wo jo 2 baar dikhe:
`ones = (ones ^ x) & ~twos; twos = (twos ^ x) & ~ones;`. Aakhir mein `ones` jawab hai.
</details>

📄 `solutions/p27_single_number_thrice.c`

---

<a id="p28--two-unique-numbers"></a>
### P28 🔴 Do unique numbers
Saare numbers do baar aate hain do ko chhodkar. `[1,2,1,3,2,5] → 3, 5`.

<details><summary>Hint</summary>

Sabka XOR a ^ b ≠ 0 hai. Ek bit chuno jahan wo alag hain aur us bit se array ko baanto.
</details>

📄 `solutions/p28_two_unique_numbers.c`

---

<a id="p29--missing-number-plus-a-bonus"></a>
### P29 🟢 Gayab number (bonus ke saath)
0..n mein se n alag numbers, ek gayab. Sum aur XOR tareeke use karo. Bonus: 1..n mein ek number duplicate hai aur ek gayab. Dono dhoondho.

<details><summary>Bonus ke liye hint</summary>

Σa − Σi = dup − miss, aur Σa² − Σi² = dup² − miss² = (dup − miss)(dup + miss). Do equations, do unknowns.
</details>

📄 `solutions/p29_missing_number.c`

---

<a id="p30--reverse-the-bits-of-a-32-bit-number"></a>
### P30 🟡 32-bit number ke bits ulto
Ek loop version aur ek 5-step mask version likho. Dono random inputs par ek jaisa jawab dein.

<details><summary>Hint (mask version)</summary>

16-bit halves swap karo, phir har half ke andar bytes, phir nibbles, phir pairs, phir akele bits.
</details>

📄 `solutions/p30_reverse_bits.c`

---

<a id="p31--hamming-distance-and-its-sum-over-all-pairs"></a>
### P31 🟡 Hamming distance, aur saare pairs par uska jod
(a) d(a, b) = popcount(a ^ b). (b) Array ke saare pairs par ise O(32·n) mein jodo, O(n²) mein nahi.

<details><summary>Hint (b)</summary>

Ek bit position ke liye: agar k numbers mein wo set hai aur n − k mein nahi, to wo k·(n − k) alag pairs deta hai.
</details>

📄 `solutions/p31_hamming_distance.c`

---

<a id="p32--count-bits-for-every-number-0n"></a>
### P32 🟢 0..n ke har number ke bits gino
Kul O(n), n baar popcount bulaye bina.

<details><summary>Hint</summary>

bits[i] = bits[i >> 1] + (i & 1).
</details>

📄 `solutions/p32_count_bits_dp.c`

---

<a id="p33--all-subsets-with-bitmasks"></a>
### P33 🟡 Bitmasks se saare subsets
[1, 2, 3] ka har subset print karo. Phir {1..15} ke wo subsets gino jinka jod 5 se kat-ta hai (jawab: 6560).

📄 `solutions/p33_subsets_bitmask.c`

---

### P34 🟡 Gray code
n-bit Gray code (lagatar values ek bit se alag) aur uska inverse banao. n = 16 ke liye verify karo.

<details><summary>Hint</summary>

g = i ^ (i >> 1). Ulta karne ke liye g ke har right shift ka XOR karo.
</details>

📄 `solutions/p34_gray_code.c`

---

<a id="p35--add-without--or-"></a>
### P35 🔴 + ya − ke bina jodo
Ise negative numbers ke liye bhi chalao. Phir isse ghatana banao.

<details><summary>Hint</summary>

a ^ b bina carry ka jod hai, aur (a & b) << 1 carries hain. Jab tak carry na bache dohrao. Unsigned types use karo.
</details>

📄 `solutions/p35_add_without_plus.c`

---

<a id="p36--swap-adjacent-bits"></a>
### P36 🟢 Paas ke bits swap karo
Bit 0 ko bit 1 se, bit 2 ko bit 3 se, aur aage swap karo. `23 → 43`. Aur: koi bhi do bit positions i aur j swap karo.

<details><summary>Hint</summary>

Masks: 0xAAAAAAAA (odd positions) aur 0x55555555 (even positions). Alag do bits swap karna = dono palatna.
</details>

📄 `solutions/p36_swap_odd_even_bits.c`

---

### P37 🟡 Integer square root
n ≤ 10¹⁸ ke liye bina floating point ke ⌊√n⌋. Binary search aur Newton ka tareeka use karo. `is_square` bhi likho.

<details><summary>Hint</summary>

`mid * mid <= n` ki jagah `mid <= n / mid` test karo, taaki test overflow na ho sake.
</details>

📄 `solutions/p37_integer_sqrt.c`

---

<a id="p38--divide-without---or-"></a>
### P38 🔴 *, / ya % ke bina bhaag
Zero ki taraf truncate karo, aur INT_MIN / −1 ke liye INT_MAX return karo.

<details><summary>Hint</summary>

Binary long division karo: bit 31 se 0 tak, agar `divisor << k` dividend ke bache hisse mein aata hai, to use ghatao aur quotient ka bit k set karo. Absolute values ke saath `long long` mein kaam karo.
</details>

📄 `solutions/p38_divide_without_div.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
30+ khud hal karo, phir **Phase 3 — Arrays & Strings** par jao.
