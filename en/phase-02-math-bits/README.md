# Phase 2 — Math & Bit Manipulation
<!-- visual-update-v1 -->

> **Goal of this phase:** master the number tools that DSA problems use constantly: digits, GCD,
> primes, divisors, modular arithmetic, combinatorics, and operating directly on the **bits** of an
> integer. These show up inside hashing (Phase 8), DP (Phase 12), graphs, and almost every coding
> interview.
>
> **Estimated time:** 1–1.5 weeks
>
> **Prerequisites:** Phase 0 (C, overflow, unsigned types) and Phase 1 (complexity).

---

## How to use this folder

```
phase-02-math-bits/
├── README.md            <- theory (this file)
├── examples/            <- 16 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 commented, self-testing solutions
└── Makefile             <- make / make test / make clean
```

---

## Table of Contents

**Part A — Number theory**
1. [Number systems and two's complement](#1-number-systems)
2. [Integer overflow](#2-integer-overflow)
3. [Digit manipulation](#3-digit-manipulation)
4. [GCD and LCM (Euclid's algorithm)](#4-gcd-and-lcm)
5. [Extended Euclid and Bézout](#5-extended-euclid)
6. [Prime numbers and primality testing](#6-prime-numbers)
7. [Sieve of Eratosthenes](#7-sieve-of-eratosthenes)
8. [Prime factorisation and the SPF sieve](#8-prime-factorisation)
9. [Divisors: listing, counting, summing](#9-divisors)
10. [Euler's totient φ(n)](#10-eulers-totient)
11. [Modular arithmetic](#11-modular-arithmetic)
12. [Fast exponentiation](#12-fast-exponentiation)
13. [Modular inverse and division](#13-modular-inverse)
14. [Combinatorics: n!, nPr, nCr](#14-combinatorics)
15. [Small but essential integer tools](#15-integer-tools)

**Part B — Bit manipulation**

16. [Bitwise operators](#16-bitwise-operators)
17. [Single-bit operations](#17-single-bit-operations)
18. [The classic bit tricks](#18-classic-bit-tricks)
19. [Counting set bits](#19-counting-set-bits)
20. [XOR and its magic](#20-xor)
21. [Bitmasks as subsets](#21-bitmasks-as-subsets)
22. [Bitsets](#22-bitsets)
23. [GCC builtins](#23-gcc-builtins)
24. [Cheat sheet](#24-cheat-sheet)
25. [Phase 2 checklist](#25-phase-2-checklist)

---

# Part A — Number theory

## 1. Number systems

📄 Example: `examples/01_number_systems.c`

> 🏠 **Real-life example:** a car's odometer counts in base 10: when a wheel passes 9 it rolls back to 0 and
> pushes the next wheel by 1. A binary odometer would have wheels with only 0 and 1, so it rolls over after 1.
> Two's complement is like an odometer running **backwards** from 0000: one step back shows 9999, which we
> agree to read as −1.

**Converting a decimal number to binary:**

```mermaid
flowchart TD
    A["n = 13, digits = empty"] --> B{"n > 0 ?"}
    B -- Yes --> C["digit = n % 2<br/>put it in front of the digits<br/>n = n / 2"]
    C --> B
    B -- No --> D["read the digits<br/>13 gives 1101"]
```

A number can be written in any base. In base b, each position is worth a power of b.

```
Decimal 13:   1·10¹ + 3·10⁰
Binary 1101:  1·2³ + 1·2² + 0·2¹ + 1·2⁰ = 8 + 4 + 0 + 1 = 13
Hex D:        13
Octal 15:     1·8¹ + 5·8⁰ = 13
```

| Base | Digits | C literal | printf |
|------|--------|-----------|--------|
| 2 (binary) | 0–1 | (C23: `0b1101`) | no specifier, print bits yourself |
| 8 (octal) | 0–7 | `015` — **a leading 0 means octal!** | `%o` |
| 10 | 0–9 | `13` | `%d` |
| 16 (hex) | 0–9, A–F | `0xD` | `%x` / `%X` |

One hex digit = exactly 4 bits, which is why hex is used for bit patterns: `0xF0` = `1111 0000`.

### Converting

- **To decimal:** process the digits left to right with `value = value * base + digit` (same as atoi).
- **From decimal:** repeatedly take `n % base` (the next digit from the right) and set `n /= base`. Reverse at the end.

```
13 → base 2:  13%2=1, 6%2=0, 3%2=1, 1%2=1  → read backwards: 1101
```

### Two's complement — how negative integers are stored

With k bits, an unsigned number ranges over 0 … 2ᵏ−1. For signed numbers the top bit has
**negative** weight −2ᵏ⁻¹:

```
8-bit:   bit weights  -128  64  32  16  8  4  2  1
  5   =               0     0   0   0  0  1  0  1
 -5   =               1     1   1   1  1  0  1  1   = -128+64+32+16+8+2+1 = -5
```

**To negate: flip all bits and add 1** (`-x == ~x + 1`).

| Bits | Signed range | Unsigned range |
|------|--------------|----------------|
| 8 | −128 … 127 | 0 … 255 |
| 16 | −32,768 … 32,767 | 0 … 65,535 |
| 32 | −2,147,483,648 … 2,147,483,647 | 0 … 4,294,967,295 |
| 64 | ≈ ±9.22 × 10¹⁸ | 0 … ≈ 1.84 × 10¹⁹ |

Why CPUs use this system: addition and subtraction work the same for signed and unsigned values, and there is only one zero.
A side effect: the range is asymmetric. `-INT_MIN` doesn't fit in an `int`.

> For bit work always use the fixed-width types from `<stdint.h>`: `uint8_t`, `uint32_t`, `uint64_t`, `int64_t`.

---

## 2. Integer overflow

📄 Example: `examples/02_overflow.c`

> 🏠 **Real-life example:** an old 4-digit petrol pump meter. After 9999 litres it shows 0000. That's
> **unsigned** wrap-around: predictable and well defined. **Signed** overflow in C is worse: it's as if the
> meter could show *anything at all*, and the compiler is allowed to assume it never happens.

| Type | What happens on overflow |
|------|--------------------------|
| **signed** (`int`, `long long`) | **Undefined behaviour.** The result is unpredictable, and the compiler may optimise assuming it never happens. |
| **unsigned** | Defined: wraps around modulo 2ᵏ. `UINT_MAX + 1 == 0`, `0u - 1 == UINT_MAX`. |

### Safety rules

1. If values may exceed about 2 × 10⁹, use `long long`.
2. Convert **before** the operation: `(long long)a * b`, not `(long long)(a * b)`.
3. Check before adding: `a > INT_MAX - b` means `a + b` would overflow.
4. Use `__builtin_add_overflow(a, b, &res)` / `__builtin_mul_overflow` (gcc and clang). They return true on overflow.
5. Compute the midpoint as `lo + (hi - lo) / 2`, never `(lo + hi) / 2`.
6. Be careful mixing signed and unsigned: in `-1 < 1u`, the -1 becomes `UINT_MAX`, so the comparison is **false**.
7. `abs(INT_MIN)` overflows too.

---

## 3. Digit manipulation

📄 Example: `examples/03_digits.c`

Two operations give you every digit:

```
n % 10   → last digit         1234 % 10 = 4
n / 10   → drop last digit    1234 / 10 = 123
```

```c
while (n > 0) {
    int d = n % 10;   // process digit d (right to left)
    n /= 10;
}
```

This loop runs once per digit, i.e. ⌊log₁₀ n⌋ + 1 times → **O(log n)**.

| Task | Idea |
|------|------|
| Count digits | count the loop iterations (special case: n = 0 has 1 digit) |
| Sum of digits | add each `d` |
| Reverse number | `r = r * 10 + d` |
| Palindrome number | `reverse(n) == n` (negatives are never palindromes) |
| Armstrong number | Σ dᵏ == n, where k = number of digits (153 = 1³ + 5³ + 3³) |
| Digital root | keep summing digits until one digit remains; shortcut: `1 + (n-1) % 9` for n > 0 |

**Dry run** of reverse(123): r = 0·10+3 = 3 → 3·10+2 = 32 → 32·10+1 = 321.

Watch out: reversing can overflow (the reverse of 1,999,999,999 doesn't fit in `int`). See Problem 2.

---

## 4. GCD and LCM

📄 Example: `examples/04_gcd_lcm.c`

> 🏠 **Real-life example:** you want to tile a 48 × 18 floor with **equal square tiles**, using the biggest
> tile possible and with no cutting. The answer is the GCD, a 6 × 6 tile. Euclid's algorithm is literally
> "cut off the biggest square you can, then repeat on the leftover rectangle":
> 48 × 18 → cut two 18 × 18 squares → 12 × 18 left → cut one 12 × 12 → 12 × 6 left → cut two 6 × 6 → nothing left.
>
> **LCM example:** one bus comes every 4 minutes and another every 6 minutes. Both arrive together every
> lcm(4, 6) = **12 minutes**.

```mermaid
flowchart TD
    A["gcd(a, b)"] --> B{"b == 0 ?"}
    B -- Yes --> C["answer is a"]
    B -- No --> D["t = a % b<br/>a = b<br/>b = t"]
    D --> B
```

**gcd(a, b)** is the largest number that divides both a and b. **lcm(a, b)** is the smallest positive number that both divide.

### Euclid's algorithm

> **gcd(a, b) = gcd(b, a mod b)**, and **gcd(a, 0) = a**

```
gcd(48, 18) → gcd(18, 48%18 = 12) → gcd(12, 18%12 = 6) → gcd(6, 12%6 = 0) → 6
```

**Why is it correct?** If d divides both a and b, then d divides a − q·b = a mod b. Conversely, if d divides b and
a mod b, then d divides a. So (a, b) and (b, a mod b) have exactly the same common divisors.

**Why is it fast?** After two steps the larger number is at least halved, so it takes **O(log min(a, b))** steps.
The worst case is consecutive Fibonacci numbers: gcd(F₄₅, F₄₄) takes only about 44 steps.

```c
long long gcd(long long a, long long b) {
    while (b != 0) { long long t = a % b; a = b; b = t; }
    return a;
}
```

### LCM

> **lcm(a, b) = a / gcd(a, b) × b**

Divide **first**. `a * b / gcd` can overflow even when the final lcm fits.

Useful facts:
- gcd(a, b) × lcm(a, b) = a × b
- gcd(a, b, c) = gcd(gcd(a, b), c). The same works for lcm, so fold over an array.
- gcd(a, 0) = a, and gcd(0, 0) is usually defined as 0.
- If gcd(a, b) = 1, then a and b are **coprime**.

---

## 5. Extended Euclid

📄 Example: `examples/04_gcd_lcm.c`

> 🏠 **Real-life example:** you have only ₹240 coins and ₹46 coins, and you may also *give back* change.
> Bézout says the smallest positive amount you can settle is gcd(240, 46) = ₹2, and extended Euclid tells you
> exactly how many of each coin to give and take.

**Bézout's identity:** for any a and b there are integers x and y with
> **a·x + b·y = gcd(a, b)**

The extended algorithm finds x and y while running Euclid's recursion. If we already have
b·x₁ + (a mod b)·y₁ = g, then substituting a mod b = a − ⌊a/b⌋·b gives

```
a·y₁ + b·(x₁ − ⌊a/b⌋·y₁) = g    →   x = y₁,  y = x₁ − ⌊a/b⌋·y₁
```

Base case: b = 0 gives x = 1, y = 0 (because a·1 + 0·0 = a).

Uses:
- **Modular inverse** for any modulus (section 13).
- **Linear Diophantine equations** a·x + b·y = c: solvable **iff** gcd(a, b) divides c. Scale the Bézout solution by c/g. (Problem 9.)

---

## 6. Prime numbers

📄 Example: `examples/05_primes_sieve.c`

A **prime** has exactly two divisors: 1 and itself. 2 is the only even prime, and 1 is **not** prime.

### Trial division in O(√n)

If n = a·b with a ≤ b, then a ≤ √n. So if nothing in 2..√n divides n, n is prime.

```c
int is_prime(long long n) {
    if (n < 2) return 0;
    for (long long i = 2; i * i <= n; i++)   // i*i <= n: no floating sqrt needed
        if (n % i == 0) return 0;
    return 1;
}
```

**6k ± 1 optimisation:** every prime above 3 has the form 6k − 1 or 6k + 1. After checking 2 and 3,
test only i and i + 2 for i = 5, 11, 17, … That makes the loop about 3× faster.

For n ≈ 10¹² this needs about 10⁶ steps, which is fine. For n ≈ 10¹⁸ you'd need Miller–Rabin
(a probabilistic test, beyond this phase).

---

## 7. Sieve of Eratosthenes

📄 Example: `examples/05_primes_sieve.c`

> 🏠 **Real-life example:** imagine 100 students standing in a line with numbered shirts. Student 2 tells every
> 2nd student after them to sit down. The next student still standing (3) tells every 3rd student to sit
> down, and so on. Whoever is still standing at the end has a **prime** number.

```mermaid
flowchart TD
    A["mark every number 2..N as prime"] --> B["p = 2"]
    B --> C{"p × p ≤ N ?"}
    C -- No --> F["the numbers still marked are the primes"]
    C -- Yes --> D{"is p still marked prime?"}
    D -- No --> E["p = p + 1"] --> C
    D -- Yes --> G["cross out p×p, p×p+p, p×p+2p, ... up to N"]
    G --> E
```

To find **all** primes up to N, cross out multiples:

```
2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17 18 19 20
p=2: cross 4 6 8 10 12 14 16 18 20
p=3: cross 9 15         (start at 3² = 9; 6, 12, 18 are already crossed)
p=5: 25 > 20 → stop
Survivors: 2 3 5 7 11 13 17 19
```

```c
for (p = 2; p * p <= N; p++)
    if (is_prime[p])
        for (m = p * p; m <= N; m += p)
            is_prime[m] = 0;
```

**Why start at p²?** Any smaller multiple k·p with k < p has a prime factor smaller than p, so it was already crossed.
**Why stop at √N?** Any composite number ≤ N has a prime factor ≤ √N.

**Complexity:** N/2 + N/3 + N/5 + … (summing over primes) = **O(N log log N)**, which is practically linear.
Memory is O(N) bytes. A bitset cuts it to N/8 bytes (section 22).

There are 664,579 primes below 10⁷. The sieve finds them in well under a second.

---

## 8. Prime factorisation

📄 Example: `examples/06_prime_factorization.c`

```mermaid
flowchart TD
    A["d = 2"] --> B{"d × d ≤ n ?"}
    B -- Yes --> C{"n % d == 0 ?"}
    C -- Yes --> D["record d<br/>n = n / d"] --> C
    C -- No --> E["d = d + 1"] --> B
    B -- No --> F{"n > 1 ?"}
    F -- Yes --> G["record n<br/>(the leftover is prime)"]
    F -- No --> H["done"]
    G --> H
```

Every integer > 1 is a **unique** product of primes: 360 = 2³ · 3² · 5.

### Trial division, O(√n)

```c
for (d = 2; d * d <= n; d++)
    while (n % d == 0) { record(d); n /= d; }
if (n > 1) record(n);      // what's left is a prime > √(original n)
```

Composite values of d never divide at that point, because their prime factors were already removed.

### Smallest-prime-factor (SPF) sieve: many queries

Precompute `spf[x]` = smallest prime dividing x, for all x ≤ N, with a modified sieve. Then factor any x by repeatedly
dividing by `spf[x]`. Each step at least halves x, so a query takes **O(log x)**.

```
spf:  x=12 → 2, 12/2=6 → 2, 6/2=3 → 3, 3/3=1   so 12 = 2·2·3
```

Use trial division for a few big numbers, and the SPF sieve for many numbers ≤ 10⁶–10⁷.

---

## 9. Divisors

📄 Example: `examples/07_divisors.c`

> 🏠 **Real-life example:** arranging 36 chairs into a rectangle gives pairs (rows, columns): 1 × 36, 2 × 18,
> 3 × 12, 4 × 9, 6 × 6. Once the rows pass 6 (= √36) you just get the same rectangles turned sideways.
> That's why checking up to √n is enough.

### Listing all divisors in O(√n)

Divisors come in pairs (d, n/d), and one of each pair is ≤ √n:

```
36: (1,36) (2,18) (3,12) (4,9) (6,6)     ← 6 is listed once
```

```c
for (d = 1; d * d <= n; d++)
    if (n % d == 0) { add(d); if (d != n / d) add(n / d); }
```

### Formulas from the factorisation n = p₁^e₁ · p₂^e₂ · …

| Quantity | Formula | 360 = 2³·3²·5 |
|----------|---------|---------------|
| Number of divisors d(n) | (e₁+1)(e₂+1)… | 4·3·2 = 24 |
| Sum of divisors σ(n) | ∏ (p^(e+1) − 1)/(p − 1) | 15·13·6 = 1170 |

**Why (e+1)?** A divisor picks each prime's exponent independently, from 0 to e. That's e+1 choices per prime.

**Perfect number:** σ(n) − n = n (e.g. 6 = 1 + 2 + 3, and 28).

**Divisor counts for all numbers up to N:** for each d, add 1 to every multiple of d. That's the harmonic loop from Phase 1,
**O(N log N)**.

---

## 10. Euler's totient

φ(n) = how many numbers in 1..n are **coprime** to n. φ(9) = 6 (1, 2, 4, 5, 7, 8).

> **φ(n) = n · ∏ (1 − 1/p)** over the distinct primes p dividing n

Compute it with integers: start with result = n, and for each prime p dividing n do `result -= result / p`.
For example, φ(36) = 36 · (1/2) · (2/3) = 12.

Facts:
- φ(p) = p − 1 for a prime p.
- **Euler's theorem:** if gcd(a, n) = 1 then a^φ(n) ≡ 1 (mod n). Fermat's little theorem is the special case n = p.
- A sieve computes φ for all numbers ≤ N in O(N log log N) (Problem 14).

---

## 11. Modular arithmetic

📄 Example: `examples/08_modular_arithmetic.c`

**Safely computing (a op b) mod m in C:**

```mermaid
flowchart TD
    A["need (a op b) mod m"] --> B["reduce both first:<br/>a = a % m, b = b % m"]
    B --> C{"op?"}
    C -- "+" --> D["(a + b) % m"]
    C -- "−" --> E["(a − b + m) % m<br/>(+m stops negatives)"]
    C -- "×" --> F{"m under about 3·10^9 ?"}
    F -- Yes --> G["(a * b) % m<br/>in long long"]
    F -- No --> H["__int128 or<br/>binary multiplication"]
    C -- "÷" --> I["a × inverse(b) mod m<br/>(section 13)"]
```

"a mod m" is the remainder after dividing by m. Think of a clock: 10 o'clock + 5 hours = 3 o'clock (mod 12).
Write **a ≡ b (mod m)** when a and b leave the same remainder.

Why it's everywhere: answers such as "number of paths" grow astronomically, so problems ask for the answer
**mod 10⁹+7** (a prime that fits in an `int`). The rules below let you reduce **at every step**, keeping numbers small.

| Operation | Rule |
|-----------|------|
| Addition | (a + b) mod m = ((a mod m) + (b mod m)) mod m |
| Subtraction | (a − b) mod m = ((a mod m) − (b mod m) **+ m**) mod m |
| Multiplication | (a · b) mod m = ((a mod m) · (b mod m)) mod m |
| Division | ❌ **not** (a mod m)/(b mod m). Multiply by the modular inverse instead (section 13). |

### Two C-specific traps

1. **`%` can be negative in C:** `-7 % 3 == -1`, because the result takes the sign of the dividend.
   Normalise with `((a % m) + m) % m`.
2. **Products can overflow:** with m ≈ 10⁹, `a * b` can reach 10¹⁸. That fits in `long long` (max ≈ 9.2 × 10¹⁸) as long as
   **both factors are already reduced**. For m ≈ 10¹⁸, use `__int128` or binary multiplication (Problem 21).

### Dividing by 2 inside a formula

To compute n(n+1)/2 mod m for huge n, divide the even one of n and n+1 by 2 **before** reducing, or multiply by inverse(2).

---

## 12. Fast exponentiation

📄 Example: `examples/09_mod_pow_inverse.c` (and Phase 1, example 11)

> 🏠 **Real-life example:** folding a sheet of paper. Each fold *doubles* the thickness, so 10 folds give 2¹⁰ = 1024
> layers using only 10 operations, not 1024. Fast power "folds" the exponent in half at every step.

```mermaid
flowchart TD
    A["result = 1<br/>base = base % m"] --> B{"e > 0 ?"}
    B -- No --> F["return result"]
    B -- Yes --> C{"lowest bit of e is 1?<br/>(e & 1)"}
    C -- Yes --> D["result = result × base % m"]
    C -- No --> E
    D --> E["base = base × base % m<br/>e = e >> 1"]
    E --> B
```

Computing aᵉ mod m with a loop takes e multiplications, which is hopeless for e = 10¹⁸.
**Binary exponentiation** takes O(log e):

```
3¹³ :  13 = 1101₂  →  3¹³ = 3⁸ · 3⁴ · 3¹

bit:      1      0      1      1     (reading from the right)
base:     3      3²     3⁴     3⁸    (square each step)
multiply: yes    no     yes    yes   → result = 3 · 3⁴ · 3⁸
```

```c
long long power_mod(long long b, long long e, long long m) {
    long long r = 1;
    b %= m;
    while (e > 0) {
        if (e & 1) r = r * b % m;   // this bit is set
        b = b * b % m;              // b^(2^k)
        e >>= 1;
    }
    return r;
}
```

The same idea works for anything you can multiply associatively. With **matrices** it gives the n-th Fibonacci
number in O(log n) (Problem 22).

---

## 13. Modular inverse

📄 Example: `examples/09_mod_pow_inverse.c`

```mermaid
flowchart TD
    A["need the inverse of a mod m"] --> B{"gcd(a, m) == 1 ?"}
    B -- No --> C["no inverse exists"]
    B -- Yes --> D{"is m prime?"}
    D -- Yes --> E["Fermat:<br/>a^(m−2) mod m"]
    D -- No --> F["Extended Euclid:<br/>solve a·x + m·y = 1,<br/>answer = x mod m"]
    A2["need the inverses of 1..n<br/>or of factorials"] --> G["build inv_fact once<br/>then walk down"]
```

The **inverse** of a mod m is the x with **a·x ≡ 1 (mod m)**. It exists **iff gcd(a, m) = 1**.
Example: inverse of 3 mod 11 is 4, because 3·4 = 12 ≡ 1.

| Method | When | Cost |
|--------|------|------|
| **Fermat:** a⁻¹ ≡ a^(p−2) (mod p) | m = p is **prime** and p ∤ a | O(log p) |
| **Extended Euclid:** solve a·x + m·y = 1, then x is the inverse | any m with gcd(a, m) = 1 | O(log m) |

Fermat works because a^(p−1) ≡ 1 (mod p), so a · a^(p−2) ≡ 1.

**Division mod p:** (a / b) mod p = a · b⁻¹ mod p.

**Inverses of many numbers at once:** inv_fact[n] = (n!)⁻¹ once, then walk down with
inv_fact[i−1] = inv_fact[i] · i (section 14).

---

## 14. Combinatorics

📄 Example: `examples/10_combinatorics.c`

> 🏠 **Real-life example:**
> - **Permutation (nPr):** choosing a captain, vice-captain and wicket-keeper from 11 players. The
>   **order/role matters**: 11 × 10 × 9 = 990 ways.
> - **Combination (nCr):** choosing any 3 players to carry the drinks. Order doesn't matter, so 990 / 3! = 165 ways.

```mermaid
flowchart TD
    A["need C(n, r)"] --> B{"n small (up to about 60)<br/>and exact value needed?"}
    B -- Yes --> C["Pascal's triangle<br/>or multiplicative formula"]
    B -- No --> D{"answer required mod a prime p?"}
    D -- Yes --> E["fact[] and inv_fact[] tables<br/>O(1) per query"]
    D -- No --> F["the number is too big<br/>for 64 bits: rethink the problem"]
```

| Quantity | Meaning | Formula |
|----------|---------|---------|
| n! | ways to arrange n distinct items | 1·2·…·n |
| nPr | ordered selections of r from n | n!/(n−r)! |
| nCr = C(n, r) | unordered selections of r from n | n!/(r!(n−r)!) |
| 2ⁿ | number of subsets of n items | Σ C(n, r) |
| Catalan Cₙ | balanced bracket strings with n pairs, BST shapes with n nodes, … | C(2n, n)/(n+1) |

Factorials explode: 13! already overflows a 32-bit `int`, 21! overflows 64 bits, and 100! has 158 digits.

### Three ways to compute nCr

1. **Pascal's triangle:** C(n, r) = C(n−1, r−1) + C(n−1, r), with C(n, 0) = C(n, n) = 1.
   Only additions and no division, O(n²) table. Exact up to n ≈ 66 in 64 bits.
   ```
   1
   1 1
   1 2 1
   1 3 3 1
   1 4 6 4 1
   ```
   Why it works: when choosing r items from n, either item n is chosen (then choose r−1 from n−1) or it isn't (choose r from n−1).

2. **Multiplicative:** C(n, r) = ∏ (i = 1..r) (n − r + i)/i. Multiply first, then divide. After step i the value is C(n−r+i, i),
   which is always an integer, so the division is exact. Use r = min(r, n−r).

3. **Mod a prime p (large n):** precompute fact[i] and inv_fact[i] up to N in O(N). Then each query is O(1):
   C(n, r) = fact[n] · inv_fact[r] · inv_fact[n−r] mod p.

Identities worth knowing: C(n, r) = C(n, n−r), Σᵣ C(n, r) = 2ⁿ, and r·C(n, r) = n·C(n−1, r−1).

**Trailing zeros of n!** = ⌊n/5⌋ + ⌊n/25⌋ + ⌊n/125⌋ + … (each zero needs a factor 2·5, and factors of 5 are the scarce ones). Problem 17.

---

## 15. Integer tools

📄 Example: `examples/16_integer_math_misc.c`

| Tool | Code | Note |
|------|------|------|
| ceil(a/b), a ≥ 0, b > 0 | `(a + b - 1) / b` | no floating point |
| exact ⌊√n⌋ | binary search, test `mid <= n / mid` | `sqrt()` on doubles can be off by 1 for n > 2⁵³ |
| compare doubles | `fabs(a - b) < 1e-9` | `0.1 + 0.2 != 0.3` in floating point |
| truncation | `-7 / 2 == -3` in C | rounds toward zero, not down |
| even/odd | `n & 1` | also works for negatives in two's complement |

---

# Part B — Bit manipulation

## 16. Bitwise operators

📄 Example: `examples/11_bit_basics.c`

> 🏠 **Real-life example:** a row of 8 light switches on a wall is one byte. Each switch is a bit.
> - **AND** with a mask: "keep only the switches that are ON in both".
> - **OR** with a mask: "switch these ON (leave the others alone)".
> - **XOR** with a mask: "flip these switches".
> - **Shift left:** slide every switch one position left, and a new OFF switch enters on the right.

| Operator | Name | Rule (per bit) | 12 (1100) op 10 (1010) |
|----------|------|----------------|------------------------|
| `&` | AND | 1 if both are 1 | 1000 = 8 |
| `\|` | OR | 1 if either is 1 | 1110 = 14 |
| `^` | XOR | 1 if they differ | 0110 = 6 |
| `~` | NOT | flip | ~1100 = …0011 |
| `<<` | left shift | move left, fill with 0 | 12 << 1 = 11000 = 24 |
| `>>` | right shift | move right | 12 >> 2 = 11 = 3 |

- `x << k` = x · 2ᵏ and `x >> k` = ⌊x / 2ᵏ⌋ (for non-negative x).
- **Undefined behaviour:** shifting by ≥ the bit width (`1 << 32` on a 32-bit int), left-shifting a negative value, or
  shifting a 1 into the sign bit of an `int`. **Use unsigned types and `1u` / `1ULL`.** Write `1ULL << 40`, never `1 << 40`.
- Right-shifting a negative signed value is implementation-defined (usually an arithmetic shift that copies the sign bit).
- **Precedence trap:** `==` binds tighter than `&`. `x & 1 == 1` means `x & (1 == 1)`. Always write `(x & 1) == 1`.

**Logical vs bitwise:** `&&`, `||`, `!` work on whole truth values and short-circuit. `&`, `|`, `~` work bit by bit.

---

## 17. Single-bit operations

📄 Example: `examples/11_bit_basics.c`

```mermaid
flowchart TD
    A["what do you want to do with bit i?"] --> B{"operation"}
    B -- "check it" --> C["(x >> i) & 1"]
    B -- "turn it ON" --> D["x | (1u << i)"]
    B -- "turn it OFF" --> E["x & ~(1u << i)"]
    B -- "flip it" --> F["x ^ (1u << i)"]
```

Bits are numbered from 0 on the right. The **mask** for bit i is `1u << i`.

| Operation | Code | Example on x = 0010 1001, i = 2 |
|-----------|------|----------------------------------|
| Test bit i | `(x >> i) & 1` | 0 |
| Set bit i | `x \| (1u << i)` | 0010 1101 |
| Clear bit i | `x & ~(1u << i)` | unchanged (already 0) |
| Toggle bit i | `x ^ (1u << i)` | 0010 1101 |
| Keep the low k bits | `x & ((1u << k) - 1)` | k = 4: 0000 1001 |
| Clear the low k bits | `x & ~((1u << k) - 1)` | |

How the masks work: `1u << i` is a single 1 at position i. `~` of it is all 1s except position i.
AND with 0 forces a bit to 0, OR with 1 forces it to 1, XOR with 1 flips it, and the other bits stay unchanged.

---

## 18. Classic bit tricks

📄 Example: `examples/12_bit_tricks.c`

> 🏠 **Real-life example for `x & (x − 1)`:** counting how many lights are on by repeatedly switching off the
> lowest one that's on. Each step switches off exactly one light, so the number of steps equals the number of
> lights that were on. That is Kernighan's popcount.

| Expression | Result | Example on 0101 1000 |
|------------|--------|-----------------------|
| `x & (x - 1)` | removes the **lowest set bit** | 0101 0000 |
| `x & -x` | keeps **only** the lowest set bit | 0000 1000 |
| `x \| (x + 1)` | sets the lowest 0 bit | 0101 1001 |
| `x > 0 && (x & (x-1)) == 0` | x is a power of two | |
| power of two with the bit at an even position | x is a power of 4 | mask `0x55555555` |
| `x ^ (1u << i)` | flip bit i | |
| `(x >> i) & 1` | bit i | |

**Why x & (x − 1) works:**
```
x       = 0101 1000
x - 1   = 0101 0111     (subtracting 1 flips the lowest 1 and every 0 below it)
x&(x-1) = 0101 0000
```

**Why x & −x works:** −x = ~x + 1. ~x flips everything, and the +1 carries up to the position of x's lowest 1,
so only that bit matches in both. (For unsigned values write `x & (~x + 1)`.) This is the core of the Fenwick tree in Phase 9.

Other tricks:
- `x ^ 32` toggles the case of an ASCII letter (bit 5).
- `n & 1` tests odd/even. `n >> 1` divides by 2.
- Swap odd and even bits: `((x & 0xAAAAAAAA) >> 1) | ((x & 0x55555555) << 1)` (Problem 36).
- Gray code: `g = x ^ (x >> 1)`. Consecutive codes differ in exactly one bit (Problem 34).

---

## 19. Counting set bits

📄 Example: `examples/12_bit_tricks.c`

| Method | Cost | Code |
|--------|------|------|
| Check every bit | O(number of bits) | `while (x) { c += x & 1; x >>= 1; }` |
| **Brian Kernighan** | O(number of **set** bits) | `while (x) { x &= x - 1; c++; }` |
| Builtin | ~O(1) (one CPU instruction) | `__builtin_popcount(x)`, `__builtin_popcountll(x)` |
| DP for all 0..n | O(n) total | `bits[i] = bits[i >> 1] + (i & 1)` (Problem 32) |

**Hamming distance** between a and b = `popcount(a ^ b)`, the number of positions where they differ.

---

## 20. XOR

📄 Example: `examples/13_xor_tricks.c`

> 🏠 **Real-life example:** a toggle switch. Pressing it twice brings it back to where it started. If many
> people each press the switches matching their number, every number pressed an even number of times cancels
> out, and only the odd one out remains visible. That's the "single number" trick.

```mermaid
flowchart TD
    A["every value appears twice<br/>except some"] --> B{"how many are unique?"}
    B -- "one" --> C["XOR of everything"]
    B -- "two" --> D["x = XOR of all = a ^ b<br/>split by one set bit of x<br/>XOR each group"]
    A2["every value appears 3 times<br/>except one"] --> E["count each bit position mod 3"]
    A3["one number missing from 0..n"] --> F["XOR of all indices and values"]
```

| Property | |
|----------|---|
| x ^ 0 = x | identity |
| x ^ x = 0 | self-inverse |
| a ^ b = b ^ a, (a ^ b) ^ c = a ^ (b ^ c) | order doesn't matter |
| if a ^ b = c then a ^ c = b | you can "undo" a XOR |

**Consequence:** XOR-ing a list cancels every value that appears an even number of times.

| Problem | Trick |
|---------|-------|
| Every number appears twice except one | XOR everything |
| Missing number in 0..n | XOR of all indices 0..n and all values |
| Two numbers appear once, the rest twice | x = XOR of all = a ^ b. Split by any set bit of x (e.g. x & −x) into two groups, and XOR each group (Problem 28) |
| Every number appears three times except one | count each bit position mod 3 (Problem 27) |
| XOR of 1..n | pattern with period 4: n, 1, n+1, 0 for n mod 4 = 0, 1, 2, 3 |
| Swap a and b without a temporary | `a ^= b; b ^= a; a ^= b;` (fails if a and b are the same variable) |

---

## 21. Bitmasks as subsets

📄 Example: `examples/14_subsets_bitmask.c`

> 🏠 **Real-life example:** a pizza order form with 3 topping tick-boxes (cheese, olives, corn). Each order is
> a pattern of ticks, like `101` = cheese + corn. Listing every number from `000` to `111` lists every possible
> pizza: 2³ = 8 of them.

```mermaid
flowchart TD
    R["start: {}"] --> A0["skip cheese"]
    R --> A1["take cheese"]
    A0 --> B00["skip olives"]
    A0 --> B01["take olives"]
    A1 --> B10["skip olives"]
    A1 --> B11["take olives"]
    B00 --> L0["{} or {corn}"]
    B01 --> L1["{olives} or {olives, corn}"]
    B10 --> L2["{cheese} or {cheese, corn}"]
    B11 --> L3["{cheese, olives} or<br/>{cheese, olives, corn}"]
```

Each level makes one yes/no choice, so n items give 2ⁿ leaves. Phase 4 explores this same tree with recursion.

With n ≤ ~20 items, an integer **mask** can represent any subset: bit i = 1 means item i is in it.

```
items {a, b, c}:  mask 5 = 101 → {a, c}       mask 0 → {}       mask 7 = 111 → {a, b, c}
```

**All subsets:** `for (mask = 0; mask < (1 << n); mask++)`, i.e. 2ⁿ subsets, O(2ⁿ · n) to look at each one.

| Set operation | Mask operation |
|---------------|----------------|
| A ∪ B | `A \| B` |
| A ∩ B | `A & B` |
| A \ B | `A & ~B` |
| complement (n items) | `((1 << n) - 1) ^ A` |
| is i ∈ A? | `(A >> i) & 1` |
| add i / remove i | `A \| (1 << i)` / `A & ~(1 << i)` |
| \|A\| | `popcount(A)` |
| A ⊆ B? | `(A & B) == A` |

**All submasks of m:** `for (s = m; s > 0; s = (s - 1) & m)`, plus s = 0. Over all m this totals 3ⁿ, which is used in bitmask DP (Phase 12).

Bitmasks are the basis of brute force over subsets (Phase 4), bitmask DP like TSP (Phase 12), and state compression.

---

## 22. Bitsets

📄 Example: `examples/15_bitset.c`

> 🏠 **Real-life example:** a school attendance register. Instead of writing "present" or "absent" in full
> (a whole `char` per student), each student gets one tick box (one bit). A single line of 64 boxes covers
> 64 students. That's 8× less paper.

A **bitset** stores N boolean flags in an array of 64-bit words, 64 flags per word:

```
flag i  →  word i >> 6 (= i / 64),  bit i & 63 (= i % 64)
set:   w[i >> 6] |=  1ULL << (i & 63)
clear: w[i >> 6] &= ~(1ULL << (i & 63))
test:  (w[i >> 6] >> (i & 63)) & 1
```

That is **8× less memory** than a `char` array, and whole-set operations (AND/OR/count) process 64 flags per instruction.
A sieve up to 10⁸ needs 100 MB with `char` but only 12.5 MB as a bitset.

---

## 23. GCC builtins

| Builtin | Returns | Note |
|---------|---------|------|
| `__builtin_popcount(x)` / `ll` | number of set bits | |
| `__builtin_ctz(x)` / `ll` | trailing zeros = index of the lowest set bit | **undefined for x = 0** |
| `__builtin_clz(x)` / `ll` | leading zeros | **undefined for x = 0** |
| `31 - __builtin_clz(x)` | ⌊log₂ x⌋ (index of the highest set bit) | x > 0 |
| `__builtin_parity(x)` | popcount mod 2 | |
| `__builtin_add_overflow(a, b, &r)` | 1 on overflow | also `sub`, `mul` |

These are gcc/clang extensions, not standard C, but they are available almost everywhere. Learn the manual
methods first; they're what interviews ask for.

---

## 24. Cheat sheet

| Task | Code / Formula | Time |
|------|----------------|------|
| digits of n | `n % 10`, `n /= 10` | O(log n) |
| gcd | `while (b) { t = a % b; a = b; b = t; }` | O(log n) |
| lcm | `a / gcd(a, b) * b` | O(log n) |
| is prime | trial division up to √n | O(√n) |
| all primes ≤ N | sieve | O(N log log N) |
| factorise one n | trial division | O(√n) |
| factorise many x ≤ N | SPF sieve + division | O(log x) each |
| divisors | pairs up to √n | O(√n) |
| aᵉ mod m | binary exponentiation | O(log e) |
| a⁻¹ mod p (prime) | a^(p−2) | O(log p) |
| a⁻¹ mod m | extended Euclid | O(log m) |
| nCr mod p, many queries | fact + inv_fact tables | O(N) build, O(1) query |
| bit i | `(x >> i) & 1` | O(1) |
| lowest set bit | `x & -x` | O(1) |
| remove lowest set bit | `x & (x - 1)` | O(1) |
| power of two | `x && !(x & (x - 1))` | O(1) |
| popcount | Kernighan / builtin | O(set bits) / O(1) |
| all subsets | masks 0..2ⁿ−1 | O(2ⁿ) |

---

## 25. Phase 2 checklist

- [ ] Convert between decimal, binary, hex and octal by hand, and explain two's complement
- [ ] Name the C overflow rules (signed = UB, unsigned = wraps) and write an overflow-safe add
- [ ] Extract, count, sum and reverse digits, with an overflow check on reverse
- [ ] Prove why Euclid's algorithm is correct and why it is O(log n)
- [ ] Use extended Euclid to solve a·x + b·y = gcd and to find modular inverses
- [ ] Write an O(√n) primality test and a sieve, and explain the p² start and the √N stop
- [ ] Factorise using trial division and using an SPF sieve
- [ ] List divisors in O(√n), and count/sum them from the factorisation
- [ ] Compute φ(n)
- [ ] Apply the modular arithmetic rules, including negative `%` and the overflow limits
- [ ] Write binary exponentiation from memory
- [ ] Compute modular inverses (Fermat and Euclid) and do division mod p
- [ ] Compute nCr three ways and know when each one fits
- [ ] Use AND/OR/XOR/NOT/shifts correctly, avoiding precedence and shift UB traps
- [ ] Test/set/clear/toggle a bit, and use `x & (x-1)` and `x & -x`
- [ ] Count bits with Kernighan's method and know the builtins
- [ ] Solve the XOR "single number" family
- [ ] Enumerate subsets and submasks with bitmasks
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 3 — Arrays & Strings (prefix sums, two pointers, sliding window, Kadane, KMP, Rabin-Karp, Z-algorithm).
