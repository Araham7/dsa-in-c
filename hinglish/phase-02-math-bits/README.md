# Phase 2 — Math & Bit Manipulation
<!-- visual-update-v1 -->

> **Is phase ka goal:** wo number tools mein mahir hona jo DSA problems lagatar use karte hain: digits, GCD,
> primes, divisors, modular arithmetic, combinatorics, aur integer ke **bits** par seedha kaam karna.
> Ye hashing (Phase 8), DP (Phase 12), graphs, aur lagbhag har coding
> interview mein aate hain.
>
> **Andaazit samay:** 1–1.5 hafte
>
> **Pehle se zaruri:** Phase 0 (C, overflow, unsigned types) aur Phase 1 (complexity).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-02-math-bits/
├── README.md            <- theory (ye file)
├── examples/            <- 16 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 commented, khud test karne wale solutions
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Number theory**
1. [Number systems aur two's complement](#1-number-systems)
2. [Integer overflow](#2-integer-overflow)
3. [Digits ke saath kaam](#3-digit-manipulation)
4. [GCD aur LCM (Euclid ka algorithm)](#4-gcd-and-lcm)
5. [Extended Euclid aur Bézout](#5-extended-euclid)
6. [Prime numbers aur primality testing](#6-prime-numbers)
7. [Sieve of Eratosthenes](#7-sieve-of-eratosthenes)
8. [Prime factorisation aur SPF sieve](#8-prime-factorisation)
9. [Divisors: list karna, ginna, jodna](#9-divisors)
10. [Euler ka totient φ(n)](#10-eulers-totient)
11. [Modular arithmetic](#11-modular-arithmetic)
12. [Fast exponentiation](#12-fast-exponentiation)
13. [Modular inverse aur division](#13-modular-inverse)
14. [Combinatorics: n!, nPr, nCr](#14-combinatorics)
15. [Chhote par zaruri integer tools](#15-integer-tools)

**Part B — Bit manipulation**

16. [Bitwise operators](#16-bitwise-operators)
17. [Single-bit operations](#17-single-bit-operations)
18. [Classic bit tricks](#18-classic-bit-tricks)
19. [Set bits ginna](#19-counting-set-bits)
20. [XOR aur uska jaadu](#20-xor)
21. [Subsets ke roop mein bitmasks](#21-bitmasks-as-subsets)
22. [Bitsets](#22-bitsets)
23. [GCC builtins](#23-gcc-builtins)
24. [Cheat sheet](#24-cheat-sheet)
25. [Phase 2 checklist](#25-phase-2-checklist)

---

# Part A — Number theory

## 1. Number systems

📄 Udaharan: `examples/01_number_systems.c`

> 🏠 **Asli zindagi ka udaharan:** car ka odometer base 10 mein ginta hai: jab ek pahiya 9 paar karta hai to wapas 0 par aata hai aur
> agle pahiye ko 1 aage badhata hai. Binary odometer ke pahiyon par sirf 0 aur 1 hote, isliye wo 1 ke baad palat jaata.
> Two's complement aisa odometer hai jo 0000 se **ulta** chal raha ho: ek kadam peeche 9999 dikhata hai, jise hum
> −1 padhne par sahmat hain.

**Decimal number ko binary mein badalna:**

```mermaid
flowchart TD
    A["n = 13, digits = khaali"] --> B{"n > 0 ?"}
    B -- Haan --> C["digit = n % 2<br/>use digits ke aage rakho<br/>n = n / 2"]
    C --> B
    B -- Nahi --> D["digits padho<br/>13 se 1101 milta hai"]
```

Number kisi bhi base mein likha ja sakta hai. Base b mein har position b ki ek power ke barabar hai.

```
Decimal 13:   1·10¹ + 3·10⁰
Binary 1101:  1·2³ + 1·2² + 0·2¹ + 1·2⁰ = 8 + 4 + 0 + 1 = 13
Hex D:        13
Octal 15:     1·8¹ + 5·8⁰ = 13
```

| Base | Digits | C literal | printf |
|------|--------|-----------|--------|
| 2 (binary) | 0–1 | (C23: `0b1101`) | koi specifier nahi, bits khud print karo |
| 8 (octal) | 0–7 | `015` — **shuru ka 0 matlab octal!** | `%o` |
| 10 | 0–9 | `13` | `%d` |
| 16 (hex) | 0–9, A–F | `0xD` | `%x` / `%X` |

Ek hex digit = theek 4 bits, isi liye bit patterns ke liye hex use hota hai: `0xF0` = `1111 0000`.

<a id="converting"></a>
### Badalna

- **Decimal mein:** digits ko left se right `value = value * base + digit` se process karo (atoi jaisa).
- **Decimal se:** baar baar `n % base` lo (right se agla digit) aur `n /= base` karo. Aakhir mein reverse karo.

```
13 → base 2:  13%2=1, 6%2=0, 3%2=1, 1%2=1  → ulta padho: 1101
```

<a id="twos-complement--how-negative-integers-are-stored"></a>
### Two's complement — negative integers kaise store hote hain

k bits ke saath unsigned number 0 … 2ᵏ−1 tak hota hai. Signed numbers ke liye sabse upar ke bit ka
**negative** weight −2ᵏ⁻¹ hota hai:

```
8-bit:   bit weights  -128  64  32  16  8  4  2  1
  5   =               0     0   0   0  0  1  0  1
 -5   =               1     1   1   1  1  0  1  1   = -128+64+32+16+8+2+1 = -5
```

**Negate karne ke liye: saare bits palto aur 1 jodo** (`-x == ~x + 1`).

| Bits | Signed range | Unsigned range |
|------|--------------|----------------|
| 8 | −128 … 127 | 0 … 255 |
| 16 | −32,768 … 32,767 | 0 … 65,535 |
| 32 | −2,147,483,648 … 2,147,483,647 | 0 … 4,294,967,295 |
| 64 | ≈ ±9.22 × 10¹⁸ | 0 … ≈ 1.84 × 10¹⁹ |

CPUs ye system kyun use karte hain: jod aur ghatana signed aur unsigned dono ke liye ek jaisa kaam karte hain, aur sirf ek zero hota hai.
Ek side effect: range asamaan hai. `-INT_MIN` `int` mein nahi aata.

> Bit ke kaam ke liye hamesha `<stdint.h>` ke fixed-width types use karo: `uint8_t`, `uint32_t`, `uint64_t`, `int64_t`.

---

## 2. Integer overflow

📄 Udaharan: `examples/02_overflow.c`

> 🏠 **Asli zindagi ka udaharan:** petrol pump ka purana 4-digit meter. 9999 litre ke baad wo 0000 dikhata hai. Ye
> **unsigned** wrap-around hai: predictable aur well defined. C mein **signed** overflow aur bura hai: jaise
> meter *kuch bhi* dikha sakta ho, aur compiler maan sakta hai ki ye kabhi hota hi nahi.

| Type | Overflow par kya hota hai |
|------|--------------------------|
| **signed** (`int`, `long long`) | **Undefined behaviour.** Result anjaan hai, aur compiler ye maankar optimise kar sakta hai ki ye kabhi nahi hota. |
| **unsigned** | Defined: 2ᵏ modulo mein wrap hota hai. `UINT_MAX + 1 == 0`, `0u - 1 == UINT_MAX`. |

<a id="safety-rules"></a>
### Safety ke niyam

1. Agar values lagbhag 2 × 10⁹ se zyada ho sakti hain, to `long long` use karo.
2. Operation se **pehle** convert karo: `(long long)a * b`, `(long long)(a * b)` nahi.
3. Jodne se pehle check karo: `a > INT_MAX - b` ka matlab `a + b` overflow karega.
4. `__builtin_add_overflow(a, b, &res)` / `__builtin_mul_overflow` (gcc aur clang) use karo. Overflow par ye true return karte hain.
5. Beech ka point `lo + (hi - lo) / 2` se nikaalo, kabhi `(lo + hi) / 2` nahi.
6. Signed aur unsigned milate waqt dhyaan rakho: `-1 < 1u` mein -1 `UINT_MAX` ban jaata hai, isliye comparison **false** hai.
7. `abs(INT_MIN)` bhi overflow karta hai.

---

<a id="3-digit-manipulation"></a>
## 3. Digits ke saath kaam

📄 Udaharan: `examples/03_digits.c`

Do operations se har digit milta hai:

```
n % 10   → aakhri digit          1234 % 10 = 4
n / 10   → aakhri digit hatao    1234 / 10 = 123
```

```c
while (n > 0) {
    int d = n % 10;   // digit d process karo (right se left)
    n /= 10;
}
```

Ye loop har digit ke liye ek baar chalta hai, yaani ⌊log₁₀ n⌋ + 1 baar → **O(log n)**.

| Kaam | Idea |
|------|------|
| Digits gino | loop iterations gino (khaas case: n = 0 ka 1 digit hai) |
| Digits ka jod | har `d` jodo |
| Number ulto | `r = r * 10 + d` |
| Palindrome number | `reverse(n) == n` (negatives kabhi palindrome nahi) |
| Armstrong number | Σ dᵏ == n, jahan k = digits ki sankhya (153 = 1³ + 5³ + 3³) |
| Digital root | jab tak ek digit na bache digits jodte raho; shortcut: n > 0 ke liye `1 + (n-1) % 9` |

reverse(123) ka **dry run**: r = 0·10+3 = 3 → 3·10+2 = 32 → 32·10+1 = 321.

Dhyaan do: ultana overflow kar sakta hai (1,999,999,999 ka ulta `int` mein nahi aata). Problem 2 dekho.

---

<a id="4-gcd-and-lcm"></a>
## 4. GCD aur LCM

📄 Udaharan: `examples/04_gcd_lcm.c`

> 🏠 **Asli zindagi ka udaharan:** aap 48 × 18 ka farsh **barabar square tiles** se lagana chahte ho, sabse badi
> tile ke saath aur bina kaate. Jawab GCD hai, 6 × 6 ki tile. Euclid ka algorithm sach mein
> "sabse bada square kaato jo kaat sako, phir bache rectangle par dohrao" hai:
> 48 × 18 → do 18 × 18 squares kaato → 12 × 18 bacha → ek 12 × 12 kaato → 12 × 6 bacha → do 6 × 6 kaato → kuch nahi bacha.
>
> **LCM example:** ek bus har 4 minute aati hai aur doosri har 6 minute. Dono saath mein har
> lcm(4, 6) = **12 minute** aati hain.

```mermaid
flowchart TD
    A["gcd(a, b)"] --> B{"b == 0 ?"}
    B -- Haan --> C["jawab a hai"]
    B -- Nahi --> D["t = a % b<br/>a = b<br/>b = t"]
    D --> B
```

**gcd(a, b)** wo sabse badi sankhya hai jo a aur b dono ko kaat-ti hai. **lcm(a, b)** wo sabse chhoti positive sankhya hai jise dono kaat-te hain.

<a id="euclids-algorithm"></a>
### Euclid ka algorithm

> **gcd(a, b) = gcd(b, a mod b)**, aur **gcd(a, 0) = a**

```
gcd(48, 18) → gcd(18, 48%18 = 12) → gcd(12, 18%12 = 6) → gcd(6, 12%6 = 0) → 6
```

**Ye sahi kyun hai?** Agar d a aur b dono ko kaat-ta hai, to d a − q·b = a mod b ko bhi kaat-ta hai. Ulta, agar d b aur
a mod b ko kaat-ta hai, to d a ko kaat-ta hai. Isliye (a, b) aur (b, a mod b) ke common divisors bilkul same hain.

**Ye tez kyun hai?** Do steps ke baad bada number kam se kam aadha ho jaata hai, isliye ye **O(log min(a, b))** steps leta hai.
Worst case lagatar Fibonacci numbers hain: gcd(F₄₅, F₄₄) sirf lagbhag 44 steps leta hai.

```c
long long gcd(long long a, long long b) {
    while (b != 0) { long long t = a % b; a = b; b = t; }
    return a;
}
```

### LCM

> **lcm(a, b) = a / gcd(a, b) × b**

**Pehle** bhaag do. `a * b / gcd` overflow kar sakta hai tab bhi jab aakhri lcm fit ho jaaye.

Kaam ke tathya:
- gcd(a, b) × lcm(a, b) = a × b
- gcd(a, b, c) = gcd(gcd(a, b), c). lcm ke liye bhi yahi chalta hai, isliye array par fold karo.
- gcd(a, 0) = a, aur gcd(0, 0) aam taur par 0 define kiya jaata hai.
- Agar gcd(a, b) = 1, to a aur b **coprime** hain.

---

## 5. Extended Euclid

📄 Udaharan: `examples/04_gcd_lcm.c`

> 🏠 **Asli zindagi ka udaharan:** aapke paas sirf ₹240 aur ₹46 ke sikke hain, aur aap chhutta *wapas* bhi kar sakte ho.
> Bézout kehta hai ki sabse chhoti positive rakam jo aap chuka sakte ho wo gcd(240, 46) = ₹2 hai, aur extended Euclid batata hai
> theek har sikke ke kitne dene aur lene hain.

**Bézout's identity:** kisi bhi a aur b ke liye aise integers x aur y hain ki
> **a·x + b·y = gcd(a, b)**

Extended algorithm Euclid ki recursion chalate hue x aur y dhoondhta hai. Agar hamare paas pehle se
b·x₁ + (a mod b)·y₁ = g hai, to a mod b = a − ⌊a/b⌋·b rakhne par milta hai

```
a·y₁ + b·(x₁ − ⌊a/b⌋·y₁) = g    →   x = y₁,  y = x₁ − ⌊a/b⌋·y₁
```

Base case: b = 0 se x = 1, y = 0 milta hai (kyunki a·1 + 0·0 = a).

Upyog:
- Kisi bhi modulus ke liye **modular inverse** (section 13).
- **Linear Diophantine equations** a·x + b·y = c: hal **tabhi** ho sakta hai jab gcd(a, b) c ko kaate. Bézout hal ko c/g se scale karo. (Problem 9.)

---

## 6. Prime numbers

📄 Udaharan: `examples/05_primes_sieve.c`

**Prime** ke theek do divisors hote hain: 1 aur khud. 2 ikloota even prime hai, aur 1 prime **nahi** hai.

<a id="trial-division-in-on"></a>
### O(√n) mein trial division

Agar n = a·b jahan a ≤ b, to a ≤ √n. Isliye agar 2..√n mein koi bhi n ko nahi kaat-ta, to n prime hai.

```c
int is_prime(long long n) {
    if (n < 2) return 0;
    for (long long i = 2; i * i <= n; i++)   // i*i <= n: floating sqrt ki zarurat nahi
        if (n % i == 0) return 0;
    return 1;
}
```

**6k ± 1 optimisation:** 3 se upar har prime 6k − 1 ya 6k + 1 roop ka hota hai. 2 aur 3 check karne ke baad,
i = 5, 11, 17, … ke liye sirf i aur i + 2 test karo. Isse loop lagbhag 3× tez ho jaata hai.

n ≈ 10¹² ke liye ise lagbhag 10⁶ steps chahiye, jo theek hai. n ≈ 10¹⁸ ke liye Miller–Rabin chahiye
(ek probabilistic test, is phase ke bahar).

---

## 7. Sieve of Eratosthenes

📄 Udaharan: `examples/05_primes_sieve.c`

> 🏠 **Asli zindagi ka udaharan:** socho 100 students numbered shirts mein ek line mein khade hain. Student 2 apne baad
> har doosre student ko baithne ko kehta hai. Agla khada student (3) har teesre ko baithne ko kehta hai,
> aur aage. Aakhir mein jo bhi khada hai uska number **prime** hai.

```mermaid
flowchart TD
    A["har number 2..N ko prime mark karo"] --> B["p = 2"]
    B --> C{"p × p ≤ N ?"}
    C -- Nahi --> F["jo numbers abhi bhi marked hain wahi primes hain"]
    C -- Haan --> D{"kya p abhi bhi prime marked hai?"}
    D -- Nahi --> E["p = p + 1"] --> C
    D -- Haan --> G["p×p, p×p+p, p×p+2p, ... N tak kaato"]
    G --> E
```

N tak ke **saare** primes dhoondhne ke liye, multiples kaato:

```
2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17 18 19 20
p=2: kaato 4 6 8 10 12 14 16 18 20
p=3: kaato 9 15         (3² = 9 se shuru; 6, 12, 18 pehle se kate hain)
p=5: 25 > 20 → ruko
Bache hue: 2 3 5 7 11 13 17 19
```

```c
for (p = 2; p * p <= N; p++)
    if (is_prime[p])
        for (m = p * p; m <= N; m += p)
            is_prime[m] = 0;
```

**p² se kyun shuru?** Koi bhi chhota multiple k·p jahan k < p ka p se chhota prime factor hai, isliye wo pehle hi kat chuka hai.
**√N par kyun rukein?** N se chhote har composite number ka ek prime factor ≤ √N hota hai.

**Complexity:** N/2 + N/3 + N/5 + … (primes par jod) = **O(N log log N)**, jo vyavaharik roop se linear hai.
Memory O(N) bytes hai. Bitset ise N/8 bytes kar deta hai (section 22).

10⁷ se neeche 664,579 primes hain. Sieve inhe ek second se kaafi kam mein dhoondh leta hai.

---

## 8. Prime factorisation

📄 Udaharan: `examples/06_prime_factorization.c`

```mermaid
flowchart TD
    A["d = 2"] --> B{"d × d ≤ n ?"}
    B -- Haan --> C{"n % d == 0 ?"}
    C -- Haan --> D["d note karo<br/>n = n / d"] --> C
    C -- Nahi --> E["d = d + 1"] --> B
    B -- Nahi --> F{"n > 1 ?"}
    F -- Haan --> G["n note karo<br/>(bacha hua prime hai)"]
    F -- Nahi --> H["ho gaya"]
    G --> H
```

1 se bada har integer primes ka **ek hi** guna hai: 360 = 2³ · 3² · 5.

### Trial division, O(√n)

```c
for (d = 2; d * d <= n; d++)
    while (n % d == 0) { record(d); n /= d; }
if (n > 1) record(n);      // jo bacha wo √(original n) se bada prime hai
```

d ki composite values us point par kabhi nahi kaat-tin, kyunki unke prime factors pehle hi hat chuke hain.

<a id="smallest-prime-factor-spf-sieve-many-queries"></a>
### Smallest-prime-factor (SPF) sieve: bahut saari queries

Badle hue sieve se saare x ≤ N ke liye `spf[x]` = x ko kaatne wala sabse chhota prime pehle se nikaalo. Phir kisi bhi x ko baar baar
`spf[x]` se bhaag dekar factor karo. Har step x ko kam se kam aadha karta hai, isliye query **O(log x)** leti hai.

```
spf:  x=12 → 2, 12/2=6 → 2, 6/2=3 → 3, 3/3=1   isliye 12 = 2·2·3
```

Kuch bade numbers ke liye trial division, aur 10⁶–10⁷ tak ke bahut numbers ke liye SPF sieve use karo.

---

## 9. Divisors

📄 Udaharan: `examples/07_divisors.c`

> 🏠 **Asli zindagi ka udaharan:** 36 kursiyon ko rectangle mein lagane se jodiyan (rows, columns) milti hain: 1 × 36, 2 × 18,
> 3 × 12, 4 × 9, 6 × 6. Rows 6 (= √36) paar karte hi aapko wahi rectangles bas ghoome hue milte hain.
> Isi liye √n tak check karna kaafi hai.

<a id="listing-all-divisors-in-on"></a>
### O(√n) mein saare divisors list karna

Divisors jodiyon (d, n/d) mein aate hain, aur har jodi ka ek ≤ √n hota hai:

```
36: (1,36) (2,18) (3,12) (4,9) (6,6)     ← 6 ek hi baar list hota hai
```

```c
for (d = 1; d * d <= n; d++)
    if (n % d == 0) { add(d); if (d != n / d) add(n / d); }
```

<a id="formulas-from-the-factorisation-n--p₁e₁--p₂e₂--"></a>
### Factorisation n = p₁^e₁ · p₂^e₂ · … se formulas

| Maatra | Formula | 360 = 2³·3²·5 |
|----------|---------|---------------|
| Divisors ki sankhya d(n) | (e₁+1)(e₂+1)… | 4·3·2 = 24 |
| Divisors ka jod σ(n) | ∏ (p^(e+1) − 1)/(p − 1) | 15·13·6 = 1170 |

**(e+1) kyun?** Ek divisor har prime ka exponent alag se chunta hai, 0 se e tak. Ye har prime ke liye e+1 vikalp hain.

**Perfect number:** σ(n) − n = n (jaise 6 = 1 + 2 + 3, aur 28).

**N tak saare numbers ke divisor counts:** har d ke liye, d ke har multiple mein 1 jodo. Ye Phase 1 ka harmonic loop hai,
**O(N log N)**.

---

<a id="10-eulers-totient"></a>
## 10. Euler ka totient

φ(n) = 1..n mein kitne numbers n ke **coprime** hain. φ(9) = 6 (1, 2, 4, 5, 7, 8).

> **φ(n) = n · ∏ (1 − 1/p)** n ko kaatne wale alag primes p par

Ise integers se nikaalo: result = n se shuru karo, aur n ko kaatne wale har prime p ke liye `result -= result / p` karo.
Jaise, φ(36) = 36 · (1/2) · (2/3) = 12.

Tathya:
- Prime p ke liye φ(p) = p − 1.
- **Euler's theorem:** agar gcd(a, n) = 1 to a^φ(n) ≡ 1 (mod n). Fermat's little theorem khaas case n = p hai.
- Ek sieve N tak ke saare numbers ka φ O(N log log N) mein nikaalta hai (Problem 14).

---

## 11. Modular arithmetic

📄 Udaharan: `examples/08_modular_arithmetic.c`

**C mein (a op b) mod m safely nikaalna:**

```mermaid
flowchart TD
    A["(a op b) mod m chahiye"] --> B["pehle dono ghatao:<br/>a = a % m, b = b % m"]
    B --> C{"op?"}
    C -- "+" --> D["(a + b) % m"]
    C -- "−" --> E["(a − b + m) % m<br/>(+m negatives rokta hai)"]
    C -- "×" --> F{"m lagbhag 3·10^9 se kam?"}
    F -- Haan --> G["(a * b) % m<br/>long long mein"]
    F -- Nahi --> H["__int128 ya<br/>binary multiplication"]
    C -- "÷" --> I["a × inverse(b) mod m<br/>(section 13)"]
```

"a mod m" m se bhaag dene ke baad bacha remainder hai. Ghadi socho: 10 baje + 5 ghante = 3 baje (mod 12).
**a ≡ b (mod m)** likho jab a aur b same remainder chhodein.

Ye har jagah kyun hai: "paths ki sankhya" jaise jawab bahut tezi se bade hote hain, isliye problems jawab
**mod 10⁹+7** (ek prime jo `int` mein aata hai) maangte hain. Neeche ke niyam aapko **har step par** ghatane dete hain, numbers chhote rakhte hue.

| Operation | Niyam |
|-----------|------|
| Jod | (a + b) mod m = ((a mod m) + (b mod m)) mod m |
| Ghatana | (a − b) mod m = ((a mod m) − (b mod m) **+ m**) mod m |
| Guna | (a · b) mod m = ((a mod m) · (b mod m)) mod m |
| Bhaag | ❌ (a mod m)/(b mod m) **nahi**. Iske bajaye modular inverse se guna karo (section 13). |

<a id="two-c-specific-traps"></a>
### Do C-specific jaal

1. **C mein `%` negative ho sakta hai:** `-7 % 3 == -1`, kyunki result dividend ka sign leta hai.
   `((a % m) + m) % m` se normalise karo.
2. **Guna overflow kar sakta hai:** m ≈ 10⁹ ke saath `a * b` 10¹⁸ tak pahunch sakta hai. Ye `long long` mein aata hai (max ≈ 9.2 × 10¹⁸) jab tak
   **dono factors pehle se ghate hue** hon. m ≈ 10¹⁸ ke liye `__int128` ya binary multiplication use karo (Problem 21).

<a id="dividing-by-2-inside-a-formula"></a>
### Formula ke andar 2 se bhaag

Bahut bade n ke liye n(n+1)/2 mod m nikaalne ke liye, n aur n+1 mein se even wale ko ghatane se **pehle** 2 se bhaag do, ya inverse(2) se guna karo.

---

## 12. Fast exponentiation

📄 Udaharan: `examples/09_mod_pow_inverse.c` (aur Phase 1, example 11)

> 🏠 **Asli zindagi ka udaharan:** kaagaz ki sheet modna. Har mod motai *double* karta hai, isliye 10 mod se 2¹⁰ = 1024
> parten sirf 10 operations mein milti hain, 1024 mein nahi. Fast power har step par exponent ko aadha "modta" hai.

```mermaid
flowchart TD
    A["result = 1<br/>base = base % m"] --> B{"e > 0 ?"}
    B -- Nahi --> F["result return karo"]
    B -- Haan --> C{"e ka sabse neeche ka bit 1 hai?<br/>(e & 1)"}
    C -- Haan --> D["result = result × base % m"]
    C -- Nahi --> E
    D --> E["base = base × base % m<br/>e = e >> 1"]
    E --> B
```

Loop se aᵉ mod m nikaalne mein e multiplications lagte hain, jo e = 10¹⁸ ke liye bekaar hai.
**Binary exponentiation** O(log e) leta hai:

```
3¹³ :  13 = 1101₂  →  3¹³ = 3⁸ · 3⁴ · 3¹

bit:      1      0      1      1     (right se padhte hue)
base:     3      3²     3⁴     3⁸    (har step square karo)
multiply: haan   nahi   haan   haan  → result = 3 · 3⁴ · 3⁸
```

```c
long long power_mod(long long b, long long e, long long m) {
    long long r = 1;
    b %= m;
    while (e > 0) {
        if (e & 1) r = r * b % m;   // ye bit set hai
        b = b * b % m;              // b^(2^k)
        e >>= 1;
    }
    return r;
}
```

Yahi idea har us cheez ke liye kaam karta hai jise aap associatively guna kar sakte ho. **Matrices** ke saath ye n-th Fibonacci
number O(log n) mein deta hai (Problem 22).

---

## 13. Modular inverse

📄 Udaharan: `examples/09_mod_pow_inverse.c`

```mermaid
flowchart TD
    A["a mod m ka inverse chahiye"] --> B{"gcd(a, m) == 1 ?"}
    B -- Nahi --> C["koi inverse nahi hai"]
    B -- Haan --> D{"kya m prime hai?"}
    D -- Haan --> E["Fermat:<br/>a^(m−2) mod m"]
    D -- Nahi --> F["Extended Euclid:<br/>a·x + m·y = 1 hal karo,<br/>jawab = x mod m"]
    A2["1..n ya factorials ke<br/>inverses chahiye"] --> G["inv_fact ek baar banao<br/>phir neeche chalo"]
```

a mod m ka **inverse** wo x hai jahan **a·x ≡ 1 (mod m)**. Ye **tabhi hota hai jab gcd(a, m) = 1**.
Example: 3 mod 11 ka inverse 4 hai, kyunki 3·4 = 12 ≡ 1.

| Tareeka | Kab | Kharcha |
|--------|------|------|
| **Fermat:** a⁻¹ ≡ a^(p−2) (mod p) | m = p **prime** hai aur p ∤ a | O(log p) |
| **Extended Euclid:** a·x + m·y = 1 hal karo, phir x inverse hai | koi bhi m jahan gcd(a, m) = 1 | O(log m) |

Fermat isliye kaam karta hai kyunki a^(p−1) ≡ 1 (mod p), isliye a · a^(p−2) ≡ 1.

**Mod p bhaag:** (a / b) mod p = a · b⁻¹ mod p.

**Ek saath bahut numbers ke inverses:** inv_fact[n] = (n!)⁻¹ ek baar, phir neeche chalo
inv_fact[i−1] = inv_fact[i] · i ke saath (section 14).

---

## 14. Combinatorics

📄 Udaharan: `examples/10_combinatorics.c`

> 🏠 **Asli zindagi ka udaharan:**
> - **Permutation (nPr):** 11 khiladiyon mein se captain, vice-captain aur wicket-keeper chunna.
>   **Kram/role maayne rakhta hai**: 11 × 10 × 9 = 990 tareeke.
> - **Combination (nCr):** pani le jaane ke liye koi bhi 3 khiladi chunna. Kram maayne nahi rakhta, isliye 990 / 3! = 165 tareeke.

```mermaid
flowchart TD
    A["C(n, r) chahiye"] --> B{"n chhota (lagbhag 60 tak)<br/>aur theek value chahiye?"}
    B -- Haan --> C["Pascal's triangle<br/>ya multiplicative formula"]
    B -- Nahi --> D{"jawab ek prime p ke mod mein chahiye?"}
    D -- Haan --> E["fact[] aur inv_fact[] tables<br/>har query O(1)"]
    D -- Nahi --> F["number 64 bits ke liye<br/>bahut bada hai: problem par phir socho"]
```

| Maatra | Matlab | Formula |
|----------|---------|---------|
| n! | n alag items ko lagane ke tareeke | 1·2·…·n |
| nPr | n mein se r ka kram wala chunav | n!/(n−r)! |
| nCr = C(n, r) | n mein se r ka bina kram ka chunav | n!/(r!(n−r)!) |
| 2ⁿ | n items ke subsets ki sankhya | Σ C(n, r) |
| Catalan Cₙ | n jodi wali balanced bracket strings, n nodes wale BST shapes, … | C(2n, n)/(n+1) |

Factorials phat-te hain: 13! pehle hi 32-bit `int` ko overflow karta hai, 21! 64 bits ko, aur 100! mein 158 digits hain.

<a id="three-ways-to-compute-ncr"></a>
### nCr nikaalne ke teen tareeke

1. **Pascal's triangle:** C(n, r) = C(n−1, r−1) + C(n−1, r), jahan C(n, 0) = C(n, n) = 1.
   Sirf jod aur koi bhaag nahi, O(n²) table. 64 bits mein n ≈ 66 tak theek.
   ```
   1
   1 1
   1 2 1
   1 3 3 1
   1 4 6 4 1
   ```
   Kyun kaam karta hai: n mein se r items chunte waqt, ya to item n chuna gaya (tab n−1 mein se r−1 chuno) ya nahi (n−1 mein se r chuno).

2. **Multiplicative:** C(n, r) = ∏ (i = 1..r) (n − r + i)/i. Pehle guna, phir bhaag. Step i ke baad value C(n−r+i, i) hai,
   jo hamesha integer hai, isliye bhaag theek hai. r = min(r, n−r) use karo.

3. **Prime p ke mod (bada n):** O(N) mein N tak fact[i] aur inv_fact[i] pehle se nikaalo. Phir har query O(1):
   C(n, r) = fact[n] · inv_fact[r] · inv_fact[n−r] mod p.

Jaanne layak identities: C(n, r) = C(n, n−r), Σᵣ C(n, r) = 2ⁿ, aur r·C(n, r) = n·C(n−1, r−1).

**n! ke peeche ke zeros** = ⌊n/5⌋ + ⌊n/25⌋ + ⌊n/125⌋ + … (har zero ko ek factor 2·5 chahiye, aur 5 ke factors kam hote hain). Problem 17.

---

## 15. Integer tools

📄 Udaharan: `examples/16_integer_math_misc.c`

| Tool | Code | Note |
|------|------|------|
| ceil(a/b), a ≥ 0, b > 0 | `(a + b - 1) / b` | floating point nahi |
| theek ⌊√n⌋ | binary search, `mid <= n / mid` test karo | n > 2⁵³ ke liye doubles par `sqrt()` 1 se galat ho sakta hai |
| doubles compare karna | `fabs(a - b) < 1e-9` | floating point mein `0.1 + 0.2 != 0.3` |
| truncation | C mein `-7 / 2 == -3` | zero ki taraf round hota hai, neeche nahi |
| even/odd | `n & 1` | two's complement mein negatives ke liye bhi chalta hai |

---

# Part B — Bit manipulation

## 16. Bitwise operators

📄 Udaharan: `examples/11_bit_basics.c`

> 🏠 **Asli zindagi ka udaharan:** deewar par 8 light switches ki ek line ek byte hai. Har switch ek bit hai.
> - Mask ke saath **AND**: "sirf wo switches rakho jo dono mein ON hain".
> - Mask ke saath **OR**: "in switches ko ON karo (baaki ko mat chhuo)".
> - Mask ke saath **XOR**: "in switches ko palto".
> - **Shift left:** har switch ko ek position left khiskao, aur right se ek naya OFF switch aata hai.

| Operator | Naam | Niyam (har bit) | 12 (1100) op 10 (1010) |
|----------|------|----------------|------------------------|
| `&` | AND | dono 1 hon to 1 | 1000 = 8 |
| `\|` | OR | koi bhi 1 ho to 1 | 1110 = 14 |
| `^` | XOR | alag hon to 1 | 0110 = 6 |
| `~` | NOT | palto | ~1100 = …0011 |
| `<<` | left shift | left khiskao, 0 bharo | 12 << 1 = 11000 = 24 |
| `>>` | right shift | right khiskao | 12 >> 2 = 11 = 3 |

- `x << k` = x · 2ᵏ aur `x >> k` = ⌊x / 2ᵏ⌋ (non-negative x ke liye).
- **Undefined behaviour:** bit width ≥ se shift karna (32-bit int par `1 << 32`), negative value ko left shift karna, ya
  `int` ke sign bit mein 1 shift karna. **Unsigned types aur `1u` / `1ULL` use karo.** `1ULL << 40` likho, kabhi `1 << 40` nahi.
- Negative signed value ko right shift karna implementation-defined hai (aam taur par arithmetic shift jo sign bit copy karta hai).
- **Precedence ka jaal:** `==` `&` se zyada kas ke judta hai. `x & 1 == 1` ka matlab `x & (1 == 1)` hai. Hamesha `(x & 1) == 1` likho.

**Logical vs bitwise:** `&&`, `||`, `!` poori truth values par kaam karte hain aur short-circuit karte hain. `&`, `|`, `~` bit-by-bit kaam karte hain.

---

## 17. Single-bit operations

📄 Udaharan: `examples/11_bit_basics.c`

```mermaid
flowchart TD
    A["bit i ke saath kya karna hai?"] --> B{"operation"}
    B -- "check karo" --> C["(x >> i) & 1"]
    B -- "ON karo" --> D["x | (1u << i)"]
    B -- "OFF karo" --> E["x & ~(1u << i)"]
    B -- "palto" --> F["x ^ (1u << i)"]
```

Bits right se 0 se number kiye jaate hain. Bit i ka **mask** `1u << i` hai.

| Operation | Code | x = 0010 1001, i = 2 par example |
|-----------|------|----------------------------------|
| Bit i test karo | `(x >> i) & 1` | 0 |
| Bit i set karo | `x \| (1u << i)` | 0010 1101 |
| Bit i clear karo | `x & ~(1u << i)` | koi badlav nahi (pehle se 0) |
| Bit i toggle karo | `x ^ (1u << i)` | 0010 1101 |
| Neeche ke k bits rakho | `x & ((1u << k) - 1)` | k = 4: 0000 1001 |
| Neeche ke k bits clear karo | `x & ~((1u << k) - 1)` | |

Masks kaise kaam karte hain: `1u << i` position i par ek akela 1 hai. Uska `~` position i chhodkar sab 1 hai.
0 se AND bit ko 0 karta hai, 1 se OR use 1 karta hai, 1 se XOR use palat-ta hai, aur baaki bits waise hi rehte hain.

---

## 18. Classic bit tricks

📄 Udaharan: `examples/12_bit_tricks.c`

> 🏠 **`x & (x − 1)` ke liye asli zindagi ka udaharan:** jalti lights ginna, baar baar sabse neeche wali jalti light ko
> band karke. Har step theek ek light band karta hai, isliye steps ki sankhya jalti lights ki
> sankhya ke barabar hai. Yahi Kernighan ka popcount hai.

| Expression | Result | 0101 1000 par example |
|------------|--------|-----------------------|
| `x & (x - 1)` | **sabse neeche ka set bit** hatata hai | 0101 0000 |
| `x & -x` | **sirf** sabse neeche ka set bit rakhta hai | 0000 1000 |
| `x \| (x + 1)` | sabse neeche ka 0 bit set karta hai | 0101 1001 |
| `x > 0 && (x & (x-1)) == 0` | x do ki power hai | |
| even position par bit wali do ki power | x 4 ki power hai | mask `0x55555555` |
| `x ^ (1u << i)` | bit i palto | |
| `(x >> i) & 1` | bit i | |

**x & (x − 1) kyun kaam karta hai:**
```
x       = 0101 1000
x - 1   = 0101 0111     (1 ghatane se sabse neeche ka 1 aur uske neeche ke saare 0 palat jaate hain)
x&(x-1) = 0101 0000
```

**x & −x kyun kaam karta hai:** −x = ~x + 1. ~x sab palat-ta hai, aur +1 carry x ke sabse neeche ke 1 ki position tak jaata hai,
isliye sirf wahi bit dono mein milta hai. (Unsigned values ke liye `x & (~x + 1)` likho.) Ye Phase 9 ke Fenwick tree ka dil hai.

Aur tricks:
- `x ^ 32` ASCII letter ka case palat-ta hai (bit 5).
- `n & 1` odd/even test karta hai. `n >> 1` 2 se bhaag deta hai.
- Odd aur even bits swap karo: `((x & 0xAAAAAAAA) >> 1) | ((x & 0x55555555) << 1)` (Problem 36).
- Gray code: `g = x ^ (x >> 1)`. Lagatar codes theek ek bit mein alag hote hain (Problem 34).

---

<a id="19-counting-set-bits"></a>
## 19. Set bits ginna

📄 Udaharan: `examples/12_bit_tricks.c`

| Tareeka | Kharcha | Code |
|--------|------|------|
| Har bit check karo | O(bits ki sankhya) | `while (x) { c += x & 1; x >>= 1; }` |
| **Brian Kernighan** | O(**set** bits ki sankhya) | `while (x) { x &= x - 1; c++; }` |
| Builtin | ~O(1) (ek CPU instruction) | `__builtin_popcount(x)`, `__builtin_popcountll(x)` |
| 0..n sab ke liye DP | kul O(n) | `bits[i] = bits[i >> 1] + (i & 1)` (Problem 32) |

a aur b ke beech **Hamming distance** = `popcount(a ^ b)`, yaani kitni positions par wo alag hain.

---

## 20. XOR

📄 Udaharan: `examples/13_xor_tricks.c`

> 🏠 **Asli zindagi ka udaharan:** ek toggle switch. Do baar dabane se wo wapas shuru wali sthiti mein aa jaata hai. Agar bahut
> log apne number wale switch dabayein, to har number jo even baar daba, wo cancel
> ho jaata hai, aur sirf alag wala dikhta hai. Yahi "single number" trick hai.

```mermaid
flowchart TD
    A["har value do baar aati hai<br/>kuch ko chhodkar"] --> B{"kitne unique hain?"}
    B -- "ek" --> C["sabka XOR"]
    B -- "do" --> D["x = sabka XOR = a ^ b<br/>x ke ek set bit se baanto<br/>har group ka XOR"]
    A2["har value 3 baar aati hai<br/>ek ko chhodkar"] --> E["har bit position mod 3 gino"]
    A3["0..n mein se ek number gayab"] --> F["saare indices aur values ka XOR"]
```

| Gun | |
|----------|---|
| x ^ 0 = x | identity |
| x ^ x = 0 | khud ka inverse |
| a ^ b = b ^ a, (a ^ b) ^ c = a ^ (b ^ c) | kram maayne nahi rakhta |
| agar a ^ b = c to a ^ c = b | aap XOR ko "undo" kar sakte ho |

**Nateeja:** list ka XOR har us value ko cancel kar deta hai jo even baar aati hai.

| Problem | Trick |
|---------|-------|
| Har number do baar aata hai ek ko chhodkar | sab XOR karo |
| 0..n mein gayab number | saare indices 0..n aur saari values ka XOR |
| Do numbers ek baar aate hain, baaki do baar | x = sabka XOR = a ^ b. x ke kisi set bit (jaise x & −x) se do groups mein baanto, aur har group ka XOR karo (Problem 28) |
| Har number teen baar aata hai ek ko chhodkar | har bit position mod 3 gino (Problem 27) |
| 1..n ka XOR | period 4 wala pattern: n mod 4 = 0, 1, 2, 3 ke liye n, 1, n+1, 0 |
| Bina temporary ke a aur b swap karo | `a ^= b; b ^= a; a ^= b;` (agar a aur b same variable hon to fail) |

---

<a id="21-bitmasks-as-subsets"></a>
## 21. Subsets ke roop mein bitmasks

📄 Udaharan: `examples/14_subsets_bitmask.c`

> 🏠 **Asli zindagi ka udaharan:** 3 topping tick-boxes (cheese, olives, corn) wala pizza order form. Har order
> ticks ka ek pattern hai, jaise `101` = cheese + corn. `000` se `111` tak har number list karne se har sambhav
> pizza list ho jaata hai: 2³ = 8.

```mermaid
flowchart TD
    R["shuru: {}"] --> A0["cheese chhodo"]
    R --> A1["cheese lo"]
    A0 --> B00["olives chhodo"]
    A0 --> B01["olives lo"]
    A1 --> B10["olives chhodo"]
    A1 --> B11["olives lo"]
    B00 --> L0["{} ya {corn}"]
    B01 --> L1["{olives} ya {olives, corn}"]
    B10 --> L2["{cheese} ya {cheese, corn}"]
    B11 --> L3["{cheese, olives} ya<br/>{cheese, olives, corn}"]
```

Har level ek haan/na chunav karta hai, isliye n items 2ⁿ leaves dete hain. Phase 4 isi tree ko recursion se explore karta hai.

n ≤ ~20 items ke saath, ek integer **mask** kisi bhi subset ko darsha sakta hai: bit i = 1 matlab item i usmein hai.

```
items {a, b, c}:  mask 5 = 101 → {a, c}       mask 0 → {}       mask 7 = 111 → {a, b, c}
```

**Saare subsets:** `for (mask = 0; mask < (1 << n); mask++)`, yaani 2ⁿ subsets, har ek ko dekhne mein O(2ⁿ · n).

| Set operation | Mask operation |
|---------------|----------------|
| A ∪ B | `A \| B` |
| A ∩ B | `A & B` |
| A \ B | `A & ~B` |
| complement (n items) | `((1 << n) - 1) ^ A` |
| kya i ∈ A? | `(A >> i) & 1` |
| i jodo / i hatao | `A \| (1 << i)` / `A & ~(1 << i)` |
| \|A\| | `popcount(A)` |
| A ⊆ B? | `(A & B) == A` |

**m ke saare submasks:** `for (s = m; s > 0; s = (s - 1) & m)`, plus s = 0. Saare m par ye kul 3ⁿ hota hai, jo bitmask DP (Phase 12) mein use hota hai.

Bitmasks subsets par brute force (Phase 4), TSP jaise bitmask DP (Phase 12), aur state compression ka aadhar hain.

---

## 22. Bitsets

📄 Udaharan: `examples/15_bitset.c`

> 🏠 **Asli zindagi ka udaharan:** school ka attendance register. "present" ya "absent" poora likhne ki jagah
> (har student ka ek poora `char`), har student ko ek tick box (ek bit) milta hai. 64 boxes ki ek line
> 64 students ko cover karti hai. Yaani 8× kam kaagaz.

**Bitset** N boolean flags ko 64-bit words ke array mein rakhta hai, har word mein 64 flags:

```
flag i  →  word i >> 6 (= i / 64),  bit i & 63 (= i % 64)
set:   w[i >> 6] |=  1ULL << (i & 63)
clear: w[i >> 6] &= ~(1ULL << (i & 63))
test:  (w[i >> 6] >> (i & 63)) & 1
```

Ye `char` array se **8× kam memory** hai, aur poore set ke operations (AND/OR/count) ek instruction mein 64 flags process karte hain.
10⁸ tak ke sieve ko `char` ke saath 100 MB chahiye par bitset ke roop mein sirf 12.5 MB.

---

## 23. GCC builtins

| Builtin | Kya return karta hai | Note |
|---------|---------|------|
| `__builtin_popcount(x)` / `ll` | set bits ki sankhya | |
| `__builtin_ctz(x)` / `ll` | peeche ke zeros = sabse neeche ke set bit ka index | **x = 0 ke liye undefined** |
| `__builtin_clz(x)` / `ll` | aage ke zeros | **x = 0 ke liye undefined** |
| `31 - __builtin_clz(x)` | ⌊log₂ x⌋ (sabse upar ke set bit ka index) | x > 0 |
| `__builtin_parity(x)` | popcount mod 2 | |
| `__builtin_add_overflow(a, b, &r)` | overflow par 1 | `sub`, `mul` bhi |

Ye gcc/clang extensions hain, standard C nahi, par lagbhag har jagah milte hain. Pehle manual
tareeke seekho; interviews wahi poochhte hain.

---

## 24. Cheat sheet

| Kaam | Code / Formula | Time |
|------|----------------|------|
| n ke digits | `n % 10`, `n /= 10` | O(log n) |
| gcd | `while (b) { t = a % b; a = b; b = t; }` | O(log n) |
| lcm | `a / gcd(a, b) * b` | O(log n) |
| prime hai? | √n tak trial division | O(√n) |
| N tak saare primes | sieve | O(N log log N) |
| ek n factorise karo | trial division | O(√n) |
| bahut saare x ≤ N factorise karo | SPF sieve + bhaag | har ek O(log x) |
| divisors | √n tak jodiyan | O(√n) |
| aᵉ mod m | binary exponentiation | O(log e) |
| a⁻¹ mod p (prime) | a^(p−2) | O(log p) |
| a⁻¹ mod m | extended Euclid | O(log m) |
| nCr mod p, bahut queries | fact + inv_fact tables | O(N) banana, O(1) query |
| bit i | `(x >> i) & 1` | O(1) |
| sabse neeche ka set bit | `x & -x` | O(1) |
| sabse neeche ka set bit hatao | `x & (x - 1)` | O(1) |
| do ki power | `x && !(x & (x - 1))` | O(1) |
| popcount | Kernighan / builtin | O(set bits) / O(1) |
| saare subsets | masks 0..2ⁿ−1 | O(2ⁿ) |

---

## 25. Phase 2 checklist

- [ ] Haath se decimal, binary, hex aur octal ke beech badlo, aur two's complement samjhao
- [ ] C ke overflow niyam batao (signed = UB, unsigned = wrap) aur overflow-safe add likho
- [ ] Digits nikaalo, gino, jodo aur ulto, ulte par overflow check ke saath
- [ ] Saabit karo Euclid ka algorithm sahi kyun hai aur O(log n) kyun hai
- [ ] a·x + b·y = gcd hal karne aur modular inverse dhoondhne ke liye extended Euclid use karo
- [ ] O(√n) primality test aur sieve likho, aur p² se shuruaat aur √N par rukna samjhao
- [ ] Trial division aur SPF sieve se factorise karo
- [ ] O(√n) mein divisors list karo, aur factorisation se unhe gino/jodo
- [ ] φ(n) nikaalo
- [ ] Modular arithmetic ke niyam lagao, negative `%` aur overflow limits samet
- [ ] Binary exponentiation yaad se likho
- [ ] Modular inverses (Fermat aur Euclid) nikaalo aur mod p bhaag karo
- [ ] nCr teen tareekon se nikaalo aur jaano kab kaunsa fit hota hai
- [ ] AND/OR/XOR/NOT/shifts sahi use karo, precedence aur shift UB ke jaal se bachkar
- [ ] Bit test/set/clear/toggle karo, aur `x & (x-1)` aur `x & -x` use karo
- [ ] Kernighan ke tareeke se bits gino aur builtins jaano
- [ ] XOR "single number" parivaar hal karo
- [ ] Bitmasks se subsets aur submasks enumerate karo
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Agla:** Phase 3 — Arrays & Strings (prefix sums, two pointers, sliding window, Kadane, KMP, Rabin-Karp, Z-algorithm).
