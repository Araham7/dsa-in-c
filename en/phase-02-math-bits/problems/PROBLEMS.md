# Phase 2 — Practice Problems (38)

**Rules:** attempt first, then use the hint after 20 minutes, then the approach, then the solution.
Every solution file in `../solutions/` has `assert` tests in `main`. Make your own version pass the same tests.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Digits & number bases | 1 – 6 |
| B. GCD, LCM, Euclid | 7 – 9 |
| C. Primes, divisors, factorials | 10 – 17 |
| D. Modular arithmetic & combinatorics | 18 – 23 |
| E. Bit manipulation | 24 – 38 |

---

## A. Digits & number bases

### P01 🟢 Count digits
Count the digits of a `long long`, including 0 (1 digit) and negative numbers. Do it with a loop and with `log10`. When can `log10` go wrong?

<details><summary>Hint</summary>

`n /= 10` until n becomes 0. With logs: ⌊log₁₀ n⌋ + 1 for n > 0.
</details>

📄 `solutions/p01_count_digits.c`

---

### P02 🟡 Reverse an integer with an overflow check
Reverse the digits of a 32-bit `int` while keeping the sign. Return 0 if the result doesn't fit in `int`.
`123 → 321`, `-123 → -321`, `120 → 21`, `1534236469 → 0`.

<details><summary>Hint</summary>

Before computing `r * 10 + d`, check whether `r > INT_MAX / 10` (or equal to it with d > 7). Do the matching check for the negative side.
</details>
<details><summary>Approach</summary>

In C, `n % 10` is negative for negative n, so the same loop builds a negative result automatically. You only need both bound checks. You can't use a `long long` "just to be safe" if the problem says 32-bit only. The check is the real skill here.
</details>

📄 `solutions/p02_reverse_int_overflow.c`

---

### P03 🟡 Palindrome number, without strings
`121 → true`, `-121 → false`, `10 → false`.

<details><summary>Hint</summary>

Reverse only the second half of the number, and stop when the reversed part is ≥ the remaining part.
</details>
<details><summary>Approach</summary>

Negatives and numbers ending in 0 (except 0 itself) can't be palindromes. Move digits from x to r while `x > r`. At the end, compare `x == r` (even length) or `x == r / 10` (odd length). This can never overflow.
</details>

📄 `solutions/p03_palindrome_number.c`

---

### P04 🟢 Armstrong numbers
Find all n < 10⁶ that equal the sum of their digits, each raised to the number of digits. (153 = 1³ + 5³ + 3³.)

<details><summary>Hint</summary>

Precompute a table of dᵏ so the main loop doesn't call `pow()`.
</details>

📄 `solutions/p04_armstrong.c`

---

### P05 🟢 Digital root
Keep summing the digits until one digit remains: 38 → 11 → 2. Write it with a loop, then find an O(1) formula.

<details><summary>Hint</summary>

10 ≡ 1 (mod 9), so a number and its digit sum leave the same remainder mod 9.
</details>
<details><summary>Approach</summary>

The root is 0 for n = 0, and `1 + (n − 1) % 9` otherwise. The shift by 1 maps the remainders 0..8 onto the roots 9, 1..8.
</details>

📄 `solutions/p05_digital_root.c`

---

### P06 🟡 Base conversion (2 to 36)
Write `to_base(n, base, out)` and `from_base(str, base)` using digits `0-9A-Z`. `255 → "FF"` (base 16), `"73"` (base 36). Reject invalid digits.

<details><summary>Hint</summary>

The digits come out right-to-left from `n % base`, so reverse them. Use `do { } while` so that 0 gives `"0"`.
</details>

📄 `solutions/p06_base_conversion.c`

---

## B. GCD, LCM, Euclid

### P07 🟢 GCD and LCM of an array
Fold over the array. Detect overflow in the LCM. lcm(1..40) = 5342931457063200, and lcm(1..50) overflows.

<details><summary>Hint</summary>

gcd(0, x) = x, so start the fold from 0. For lcm, compute `l / gcd(l, a) * a` and check the multiplication for overflow.
</details>

📄 `solutions/p07_gcd_lcm_array.c`

---

### P08 🟡 Fraction arithmetic
Add and multiply fractions, always returning them in lowest terms with the sign in the numerator. Check: 1 + 1/2 + … + 1/10 = 7381/2520.

<details><summary>Hint</summary>

Use the lcm of the denominators for addition. For multiplication, cross-cancel with gcds **before** multiplying to avoid overflow.
</details>

📄 `solutions/p08_fractions.c`

---

### P09 🔴 Solve a·x + b·y = c
Find integers x, y, or report that none exist. Then generate other solutions from the first one.

<details><summary>Hint</summary>

It's solvable iff g = gcd(a, b) divides c. Extended Euclid gives a·x₀ + b·y₀ = g. Scale by c/g.
</details>
<details><summary>Approach</summary>

All solutions are x = x₀·(c/g) + k·(b/g) and y = y₀·(c/g) − k·(a/g) for any integer k. Check: adding k·b/g to x adds a·k·b/g, and subtracting k·a/g from y subtracts b·k·a/g, so the two changes cancel.
</details>

📄 `solutions/p09_linear_diophantine.c`

---

## C. Primes, divisors, factorials

### P10 🟢 Sieve: list of primes ≤ n
Return a malloc'ed array of primes and its length. π(100) = 25, π(10⁶) = 78498.

📄 `solutions/p10_sieve.c`

---

### P11 🟢 Prime factorisation
Return (prime, exponent) pairs. `360 → (2,3)(3,2)(5,1)`. Handle 1, primes and large powers of 2.

<details><summary>Hint</summary>

Use trial division up to √n. Anything left over > 1 is a prime.
</details>

📄 `solutions/p11_factorization.c`

---

### P12 🟡 Count and sum of divisors, three ways
Brute force O(n), pairs O(√n), and the formula ∏(eᵢ + 1) and ∏(1 + p + … + pᵉ). Check that all three agree for n ≤ 3000.

📄 `solutions/p12_count_sum_divisors.c`

---

### P13 🟡 Perfect numbers ≤ 10⁵
Find all n equal to the sum of their proper divisors (6, 28, 496, 8128). Do it for **all** n at once.

<details><summary>Hint</summary>

Use a divisor-sum sieve: for each d, add d to `sum[2d], sum[3d], …`. That's a harmonic loop, O(N log N).
</details>

📄 `solutions/p13_perfect_numbers.c`

---

### P14 🟡 Euler's totient
Compute φ(n) for one n in O(√n), and for all n ≤ N with a sieve. Check against brute force (counting k with gcd(k, n) = 1).

<details><summary>Hint</summary>

Start with result = n. For each distinct prime p dividing n, do `result -= result / p`.
</details>

📄 `solutions/p14_euler_phi.c`

---

### P15 🟡 Goldbach pairs
For every even n from 4 to 10⁶, find primes p ≤ q with p + q = n and p as small as possible.

<details><summary>Hint</summary>

Sieve once. For each n, try p = 2, 3, 5, … until n − p is also prime.
</details>

📄 `solutions/p15_goldbach.c`

---

### P16 🔴 Fast factorisation queries
For every x ≤ 10⁶, report the number of distinct prime factors and the number of divisors. Sum d(x) over all x as a check (the answer is 13,970,034).

<details><summary>Hint</summary>

Build the SPF sieve once, then factor each x by repeatedly dividing by `spf[x]`.
</details>

📄 `solutions/p16_spf_queries.c`

---

### P17 🟡 Trailing zeros of n!
100! ends in 24 zeros. Do it in O(log n), for n up to 10⁹ and beyond.

<details><summary>Hint</summary>

Each zero needs a 2·5, and 5s are the scarce factor. How many multiples of 5 are there? Of 25? Of 125?
</details>

📄 `solutions/p17_trailing_zeros_factorial.c`

---

## D. Modular arithmetic & combinatorics

### P18 🟢 Modular exponentiation
Compute aᵉ mod m for e up to 10¹⁸, both iteratively and recursively. Handle negative a, e = 0 and m = 1.

📄 `solutions/p18_mod_pow.c`

---

### P19 🟡 Modular inverses
(a) Fermat, (b) extended Euclid, (c) all inverses of 1..n mod p in O(n) total. Then use them to compute 7/2 mod p.

<details><summary>Hint for (c)</summary>

p = ⌊p/i⌋·i + (p mod i). Take this mod p and rearrange: inv[i] = −⌊p/i⌋ · inv[p mod i] (mod p).
</details>

📄 `solutions/p19_mod_inverse.c`

---

### P20 🟡 nCr mod p for many queries
n ≤ 10⁶. Precompute in O(N), answer each query in O(1). Verify against Pascal's triangle for n ≤ 500. Bonus: count lattice paths in a grid.

📄 `solutions/p20_ncr_mod.c`

---

### P21 🔴 (a·b) mod m with m ≈ 10¹⁸
Here a·b can be ≈ 10³⁶. Do it without overflow: (a) binary ("Russian peasant") multiplication, (b) `__int128`.

<details><summary>Hint</summary>

Same idea as fast power, but with additions: double a each step, and add it to the result when the current bit of b is 1. Even the addition `a + b` can overflow 64 bits, so compare against `m − b` first.
</details>

📄 `solutions/p21_mulmod_64bit.c`

---

### P22 🔴 Fibonacci in O(log n) with matrices
F(n) mod 10⁹+7 for n = 10¹⁸.

<details><summary>Hint</summary>

[[1,1],[1,0]]ⁿ = [[F(n+1), F(n)], [F(n), F(n−1)]]. Raise the matrix to the n-th power with binary exponentiation.
</details>

📄 `solutions/p22_fibonacci_matrix.c`

---

### P23 🟡 Series mod p for huge n
Compute 1 + … + n, 1² + … + n², and 1 + 2 + 4 + … + 2ⁿ, all mod p, for n = 10¹⁸.

<details><summary>Hint</summary>

Use the closed forms. Replace "÷2" and "÷6" with multiplication by the modular inverses of 2 and 6. Reduce n mod p first.
</details>

📄 `solutions/p23_series_mod.c`

---

## E. Bit manipulation

### P24 🟢 Count set bits, three ways
A naive loop, Kernighan's trick, and a 256-entry lookup table. Test on random numbers against `__builtin_popcount`.

📄 `solutions/p24_count_set_bits.c`

---

### P25 🟢 Power of 2 / 4 / 3
Test each without loops for 2 and 4. What about 3?

<details><summary>Hint</summary>

Power of 4: it's a power of 2 and its bit is at an even position (`& 0x5555…`). Power of 3: 3¹⁹ is the largest in 32 bits, and since 3 is prime, n is a power of 3 iff it divides 3¹⁹.
</details>

📄 `solutions/p25_power_of_two_four.c`

---

### P26 🟢 Single number
Every element appears twice except one. Use O(n) time and O(1) space.

📄 `solutions/p26_single_number.c`

---

### P27 🔴 Single number when the others appear three times
`[2,2,3,2] → 3`, including negative numbers.

<details><summary>Hint</summary>

For each of the 32 bit positions, count how many numbers have that bit set and take the count mod 3.
</details>
<details><summary>Approach (one pass)</summary>

Keep two masks: `ones` holds the bits seen 1 time (mod 3) and `twos` the bits seen 2 times:
`ones = (ones ^ x) & ~twos; twos = (twos ^ x) & ~ones;`. At the end, `ones` is the answer.
</details>

📄 `solutions/p27_single_number_thrice.c`

---

### P28 🔴 Two unique numbers
All numbers appear twice except two. `[1,2,1,3,2,5] → 3, 5`.

<details><summary>Hint</summary>

The XOR of everything is a ^ b ≠ 0. Pick a bit where they differ and split the array by that bit.
</details>

📄 `solutions/p28_two_unique_numbers.c`

---

### P29 🟢 Missing number (plus a bonus)
n distinct numbers from 0..n, one missing. Use the sum and XOR methods. Bonus: in 1..n, one number is duplicated and one is missing. Find both.

<details><summary>Hint for bonus</summary>

Σa − Σi = dup − miss, and Σa² − Σi² = dup² − miss² = (dup − miss)(dup + miss). Two equations, two unknowns.
</details>

📄 `solutions/p29_missing_number.c`

---

### P30 🟡 Reverse the bits of a 32-bit number
Write a loop version and a 5-step mask version. Both must agree on random inputs.

<details><summary>Hint (mask version)</summary>

Swap the 16-bit halves, then the bytes within each half, then the nibbles, then the pairs, then the single bits.
</details>

📄 `solutions/p30_reverse_bits.c`

---

### P31 🟡 Hamming distance, and its sum over all pairs
(a) d(a, b) = popcount(a ^ b). (b) Sum it over all pairs of an array in O(32·n), not O(n²).

<details><summary>Hint (b)</summary>

For one bit position: if k numbers have it set and n − k don't, it contributes k·(n − k) differing pairs.
</details>

📄 `solutions/p31_hamming_distance.c`

---

### P32 🟢 Count bits for every number 0..n
O(n) total, without calling popcount n times.

<details><summary>Hint</summary>

bits[i] = bits[i >> 1] + (i & 1).
</details>

📄 `solutions/p32_count_bits_dp.c`

---

### P33 🟡 All subsets with bitmasks
Print every subset of [1, 2, 3]. Then count the subsets of {1..15} whose sum is divisible by 5 (answer: 6560).

📄 `solutions/p33_subsets_bitmask.c`

---

### P34 🟡 Gray code
Generate the n-bit Gray code (consecutive values differ by one bit) and its inverse. Verify for n = 16.

<details><summary>Hint</summary>

g = i ^ (i >> 1). To invert, XOR together every right shift of g.
</details>

📄 `solutions/p34_gray_code.c`

---

### P35 🔴 Add without + or −
Make it work for negative numbers too. Then build subtraction from it.

<details><summary>Hint</summary>

a ^ b is the sum without carries, and (a & b) << 1 is the carries. Repeat until there are no carries. Use unsigned types.
</details>

📄 `solutions/p35_add_without_plus.c`

---

### P36 🟢 Swap adjacent bits
Swap bit 0 with bit 1, bit 2 with bit 3, and so on. `23 → 43`. Also: swap two arbitrary bit positions i and j.

<details><summary>Hint</summary>

Masks: 0xAAAAAAAA (odd positions) and 0x55555555 (even positions). Swapping two bits that differ = flipping both.
</details>

📄 `solutions/p36_swap_odd_even_bits.c`

---

### P37 🟡 Integer square root
⌊√n⌋ for n ≤ 10¹⁸ with no floating point. Use binary search and Newton's method. Also write `is_square`.

<details><summary>Hint</summary>

Test `mid <= n / mid` instead of `mid * mid <= n`, so the test can't overflow.
</details>

📄 `solutions/p37_integer_sqrt.c`

---

### P38 🔴 Divide without *, / or %
Truncate toward zero, and return INT_MAX for INT_MIN / −1.

<details><summary>Hint</summary>

Do binary long division: from bit 31 down to 0, if `divisor << k` fits into what's left of the dividend, subtract it and set bit k of the quotient. Work in `long long` with absolute values.
</details>

📄 `solutions/p38_divide_without_div.c`

---

### ✅ Done?
Solve 30+ on your own, then move on to **Phase 3 — Arrays & Strings**.
