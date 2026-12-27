# Phase 8 — Hashing

> **Is phase ka lakshya:** samjho ki hash table kaise **O(1) average** insert, search aur
> delete deta hai. Tum hash functions likhoge, C mein khud hash maps aur sets banaoge (chaining aur
> open addressing ke saath), aur collisions, deletes aur resizing sambhaaloge. Phir tum woh
> patterns seekhoge jo hashing ko interviews aur asli code mein sabse kaam ka tool banaate hain: frequency counting,
> complement lookup, prefix sum + map, rolling hash. Aakhir mein, tum dekhoge aage kya hai: Bloom
> filters, hash-flooding attacks, aur embedded systems ke liye CRC checksums.
>
> **Andaazit samay:** 1.5 hafte
>
> **Zaroori pehle:** Phase 2 (modular arithmetic, bits), Phase 3 (prefix sums, sliding window), Phase 6 (linked lists).

C mein **koi built-in hash map nahi** hai (na `unordered_map`, na `dict`). Seekhne ke liye yeh achhi khabar hai:
tum har line khud likhoge aur theek samjhoge ki aisa map kitna mehenga hai.

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-08-hashing/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions + hmap.h (ek dobara use hone wala hash map), sab brute force se jaanche gaye
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Hash table kaise kaam karta hai**
1. [Hashing kya hai?](#1-what-is-hashing)
2. [Direct addressing: perfect table](#2-direct-addressing)
3. [Hash functions](#3-hash-functions)
4. [Collisions se bachna namumkin hai](#4-collisions-are-unavoidable)
5. [Separate chaining](#5-separate-chaining)
6. [Open addressing: linear probing](#6-linear-probing)
7. [Delete karna: tombstones](#7-tombstones)
8. [Quadratic probing aur double hashing](#8-quadratic-and-double-hashing)
9. [Load factor aur rehashing](#9-load-factor-and-rehashing)
10. [Chaining ya open addressing?](#10-chaining-or-open-addressing)
11. [String keys aur composite keys](#11-string-and-composite-keys)

**Part B — Patterns**

12. [Frequency counting](#12-frequency-counting)
13. [Complement lookup (Two Sum)](#13-complement-lookup)
14. [Prefix sum + hash map](#14-prefix-sum-and-hash-map)
15. [Hash-set tricks](#15-hash-set-tricks)
16. [Rolling hash aur Rabin-Karp](#16-rolling-hash)

**Part C — Basic table se aage**

17. [Bloom filters](#17-bloom-filters)
18. [Hash flooding aur seeded hashes](#18-hash-flooding)
19. [Checksums aur CRC-32 (embedded)](#19-checksums-and-crc)
20. [Cryptographic hashes](#20-cryptographic-hashes)
21. [Hashing vs sorting vs trees](#21-hashing-vs-sorting-vs-trees)
22. [Saaraansh aur aam bugs](#22-summary-and-common-bugs)
23. [Phase 8 checklist](#23-phase-8-checklist)

---

# Part A — Hash table kaise kaam karta hai

<a id="1-what-is-hashing"></a>
## 1. Hashing kya hai?

> **Hashing** ek key (number, naam, jodi) ko array **index** mein badalta hai, taaki tum
> seedhe wahan kood sako jahan key ka data rakha hai, use dhoondhne ke bajaye.

> 🏠 **Asli zindagi ka udaharan:** tumhare phone ka contacts app. Tum "Rahul" type karte ho aur uska number
> turant aa jaata hai, chahe tumhare 50 contacts hon ya 5000. School register bhi aise hi kaam karta hai: roll number 23
> matlab row 23, to teacher rows 1 se 22 padhe bina seedha wahan jaati hai.

```mermaid
flowchart LR
    K["key<br/>&quot;Rahul&quot;"] --> H["hash function<br/>h(key)"]
    H --> N["bada number<br/>2918374651"]
    N --> M["mod table size<br/>2918374651 % 16"]
    M --> I["index 11"]
    I --> T["table[11]<br/>Rahul → 98xxxxxx10"]
```

| Operation | Unsorted array | Sorted array | Hash table (average) |
|-----------|----------------|--------------|----------------------|
| search | O(n) | O(log n) | **O(1)** |
| insert | O(1) | O(n) | **O(1)** |
| delete | O(n) | O(n) | **O(1)** |
| keys kram mein | ✗ | ✓ | ✗ (kram kho jaata hai) |
| worst case | O(n) | O(log n) | **O(n)** (saari keys takraati hain) |

Tum jo keemat chukaate ho: **koi kram nahi** (tum "sabse chhoti key" ya "10 aur 20 ke beech ki keys" nahi pooch sakte),
extra memory, aur kharab worst case agar hash kamzor ho ya hamle mein ho (§18).

Shabdavali:
- **key**: jo tum dhoondhte ho (roll number, word, (x, y) point)
- **value**: jo tum uske saath rakhte ho (naam, count, index). **set** sirf keys rakhta hai; **map** key → value rakhta hai.
- **bucket / slot**: table array mein ek position
- **m**: buckets ki sankhya; **n**: rakhi gayi keys ki sankhya
- **load factor α = n / m**: table kitna bhara hai
- **collision**: do alag keys ko same index milta hai

---

## 2. Direct addressing

📄 Udaharan: `examples/01_direct_address.c`

Jab keys chhote integers hon, **key khud hi index hai**: `table[key] = value`.
Na koi hash function hai na collisions, aur har operation worst case mein O(1) hai.

```c
int count[101] = {0};                 // marks 0..100
for (i = 0; i < n; i++) count[marks[i]]++;
```

> 🏠 **Asli zindagi ka udaharan:** hotel reception ka key board. Hook number 204 par room 204 ki chaabi hoti hai.

Tum ise kai baar use kar chuke ho: letters ke liye `count[26]` aur bytes ke liye `seen[256]`.
**Jab key range chhoti ho to hamesha ise hi chuno.**

Jab key space bahut bada ho to yeh toot jaata hai. Das-digit phone numbers ko 10¹⁰ slots chahiye honge
(40 GB ints), bhale hi tum sirf 100 contacts rakho. Hash function us bade key
space ko ek chhote table mein dabaata hai.

---

## 3. Hash functions

📄 Udaharan: `examples/02_hash_functions.c`, `examples/03_bad_hash_demo.c`

Ek achha hash function:
1. **deterministic**: same key hamesha same hash deti hai
2. **tez**: har byte par kuch operations
3. **uniform**: keys buckets par barabar phailti hain, tab bhi jab keys khud ek pattern follow karein
   (lagaatar numbers, 64 ke multiples, ek hi prefix wale words)
4. **poori key par nirbhar**: har bit ya character result par asar daale

**Integer hashes**

| Tareeka | Formula | Notes |
|--------|---------|-------|
| division | `k % m` | **m prime** chuno; m = 2ᵖ ke saath sirf neeche ke p bits maayne rakhte hain |
| multiplication (Knuth) | `(k * 2654435769u) >> (32 − p)` | m = 2ᵖ; 2654435769 ≈ 2³² / golden ratio |
| mixer (murmur/splitmix finaliser) | xor-shift, multiply, xor-shift, … | har bit ko phenta hai; phir `& (m − 1)` surakshit hai |

**String hashes**

| Naam | Loop body | Notes |
|------|-----------|-------|
| djb2 | `h = h * 33 + c` (start 5381) | classic, tez; kamzor neeche ke bits |
| polynomial | `h = h * 31 + c` | Java's `String.hashCode` |
| FNV-1a | `h = (h ^ c) * 16777619` (start 2166136261) | achha phailaav, bahut saral |
| ~~sum of chars~~ | `h += c` | ❌ har anagram takraata hai, aur range bahut chhoti hai |

Example 02 chalaane par kya dikhata hai:

```
k%64 on multiples of 64       : spread   403200.0  (all keys in bucket 0!)
djb2   on "user0..user6399": spread     2459.3     <- bad with m = 64
FNV-1a on "user0..user6399": spread       16.6
djb2 % 61 (prime m)         : spread        1.1     <- the same hash is fine with a prime m
mix(djb2) % 64              : spread       56.8     <- ...or after a mixer
(a random hash gives spread about 64)
```

> ⚠️ **Seekh:** `% 2ᵖ` sirf **neeche ke bits** rakhta hai. Agar tumhare hash ke neeche ke bits kamzor hain (djb2 aur
> polynomial hashes ke hote hain, aur `k` khud ke bhi), to **prime** table size use karo ya pehle hash ko **mix** karo.
> Is phase ke solutions power-of-two tables (tez `& (m−1)`) ek mazboot mixer ke saath use karte hain.

---

<a id="4-collisions-are-unavoidable"></a>
## 4. Collisions se bachna namumkin hai

Agar buckets se zyada sambhav keys hain (vyavhaar mein hamesha sach), to do keys ko ek bucket **share karna hi padega**.
Yeh **pigeonhole principle** hai.

Collisions tumhari soch se kahin jaldi bhi aate hain. Yeh **birthday paradox** hai: sirf 23 logon ke
kamre mein, 50% se zyada sambhavna hai ki do ka birthday ek ho, bhale hi 365 din hain.
Aam taur par, lagbhag **√m** keys ke baad collision hone ki sambhavna hai. 1,000,000 slots wale table mein
shaayad sirf lagbhag 1,200 keys ke baad hi collision ho jaayega.

Isliye har hash table ko ek **collision strategy** chahiye. Do parivaar hain:

```mermaid
flowchart TD
    C["do keys, same index"] --> A["SEPARATE CHAINING<br/>har bucket ek linked list rakhta hai"]
    C --> B["OPEN ADDRESSING<br/>usi array mein doosra khaali slot dhoondho"]
    B --> B1["linear probing<br/>i, i+1, i+2 ..."]
    B --> B2["quadratic probing<br/>i, i+1, i+4, i+9 ..."]
    B --> B3["double hashing<br/>i, i+s, i+2s ... jahan s = h2(key)"]
```

---

## 5. Separate chaining

📄 Udaharan: `examples/04_separate_chaining.c`

Har bucket ek **linked list** (Phase 6) ka head hai, aur takraane wali keys list share karti hain.

> 🏠 **Asli zindagi ka udaharan:** library jismein har letter ki ek shelf hai. "S" se shuru hone wale saare authors S shelf share karte hain.
> Kitaab dhoondhne ke liye tum seedhe sahi shelf par jaate ho aur sirf wahi ek shelf dekhte ho.

```mermaid
flowchart LR
    subgraph T["bucket array (m = 4)"]
        B0["0"]
        B1["1"]
        B2["2"]
        B3["3"]
    end
    B0 --> N1["key 8 : 80"] --> N2["key 4 : 40"] --> X0["NULL"]
    B1 --> X1["NULL"]
    B2 --> N3["key 6 : 60"] --> X2["NULL"]
    B3 --> N4["key 7 : 70"] --> X3["NULL"]
```

```c
typedef struct Node { int key, val; struct Node *next; } Node;
typedef struct { Node **b; int m, n; } Map;       // b = m list heads ka array

put(k, v): i = h(k) % m; scan list i; update if found, else insert at the head
get(k)   : scan list h(k) % m
del(k)   : walk with Node **link and unlink (Phase 6 trick, no special case for the head)
```

- Average chain lambai α = n/m hai, isliye har operation ki keemat **O(1 + α)** hai.
- Kisi bhi load factor par chalta hai, α > 1 par bhi (bas dheema ho jaata hai).
- Delete aasaan aur saaf hai.
- Har node ek `malloc` leta hai aur nodes memory mein bikhre hote hain, isliye cache misses hote hain.

---

## 6. Linear probing

📄 Udaharan: `examples/05_linear_probing.c`

**Open addressing** har entry ko ek hi array ke andar rakhta hai. Agar slot `i` bhara hai, to `i+1` try karo, phir `i+2`,
aur aage, aakhir par wrap karte hue.

> 🏠 **Asli zindagi ka udaharan:** numbered parking spots ki ek line. Agar tumhara spot bhara hai, agle khaali mein park karo.
> Baad mein apni car dhoondhne ke liye, apne spot se shuru karo aur aage chalo jab tak woh na mile, ya
> koi **khaali** spot na aa jaaye (tab woh wahan nahi hai).

```mermaid
flowchart TD
    S["key k insert karo"] --> H["i = h(k) & (cap - 1)"]
    H --> Q{"slot i"}
    Q -- "EMPTY ya TOMBSTONE" --> P["k yahan rakho<br/>ho gaya"]
    Q -- "pehle se k hai" --> U["value update karo<br/>ho gaya"]
    Q -- "koi aur key hai" --> N["i = (i + 1) & (cap - 1)"]
    N --> Q
```

cap = 8 aur aisi keys ke saath udaharan jinka home slot 3, 3, 4 hai:

```
insert A (home 3):  [ . . . A . . . . ]
insert B (home 3):  [ . . . A B . . . ]   3 bhara -> 4
insert C (home 4):  [ . . . A B C . . ]   4 bhara -> 5
```

**Fayde:** ek array, koi mallocs nahi, aur padosi slots same cache line mein hote hain, isliye vyavhaar mein
bahut tez hai. Zyadatar production tables iska koi na koi roop use karte hain.

**Nuksaan:** **primary clustering**. Bhare slots ke runs badhte aur judte hain, aur run mein girne wali har cheez ko
uske aakhir tak chalna padta hai. α ≤ 0.5–0.7 rakho. Table kabhi 100% se zyada bhara nahi ho sakta.

---

## 7. Tombstones

Open-addressing table se delete karne mein saavdhani chahiye. Maan lo tum A ko uska slot EMPTY mark karke delete karte ho:

```
pehle:  [ . . . A B C . . ]      B ka home 3 hai, isliye search(B) 3 (A), phir 4 (B) dekhta hai ✓
A ko khaali karke delete:  [ . . . . B C . . ]
search(B): slot 3 EMPTY hai -> "nahi mila"   ❌ GALAT — B wahin 4 par hai
```

Hal yeh hai ki delete kiye slots ko **TOMBSTONE** mark karo ("yahan koi hua karta tha"):
- **search** tombstones ke *paar* chalta hai aur sirf EMPTY par rukta hai
- **insert** tombstone ko *dobara use* kar sakta hai

```mermaid
flowchart TD
    S["key k search karo"] --> H["i = h(k)"]
    H --> Q{"slot i ki sthiti"}
    Q -- EMPTY --> NF["nahi mila"]
    Q -- "FULL aur key == k" --> F["mil gaya"]
    Q -- "TOMBSTONE, ya doosri key ke saath FULL" --> N["i = i + 1 (wrap)"]
    N --> Q
```

Tombstones samay ke saath jamte hain aur searches lambe karte hain. Unhe gino, aur jab
**used + tombstones** bahut zyada ho jaaye, table **dobara banao**. Sirf zinda keys dobara insert karne se har
tombstone saaf ho jaata hai. Example 05 mein table badhta hai agar sach mein zinda keys se bhara ho, aur
**usi size** par dobara banta hai agar zyadatar tombstones the.

> 💡 Probe loop hamesha khatam hota hai kyunki table kabhi FULL+TOMB slots se 100% nahi bharta:
> rebuild niyam kam se kam aadhe slots EMPTY rakhta hai.

---

<a id="8-quadratic-and-double-hashing"></a>
## 8. Quadratic aur double hashing

📄 Udaharan: `examples/06_probing_compare.c`

| Strategy | j-th probe | Kya theek karta hai |
|----------|-----------|-------|
| linear | `h + j` | — (primary clustering) |
| quadratic | `h + j²` | primary clustering. Same home wali keys phir bhi same raasta follow karti hain ("secondary clustering"). Prime table ke saath free slot milne ki guarantee sirf α ≤ 0.5 tak hai. |
| double hashing | `h1 + j·h2(k)` | dono tarah ki clustering. `h2(k)` kabhi 0 nahi hona chahiye, aur m ke saath coprime hona chahiye: prime m use karo, ya odd step ke saath m = 2ᵖ. |

Safal search ke liye maape gaye average probes (10007 slots ka table):

```
load   linear  quadratic  double   | theory linear  double
0.25     1.16       1.15    1.16   |          1.17    1.15
0.50     1.50       1.42    1.39   |          1.50    1.39
0.75     2.42       1.96    1.86   |          2.50    1.85
0.90     4.96       2.75    2.59   |          5.50    2.56
```

Dono strategies α = 0.5 par lagbhag same hain, par table bharne ke saath linear probing bikhar jaata hai.
**Niyam:** linear probing ke saath, α ≤ 0.5 se 0.7 rakho aur jaldi resize karo.

---

<a id="9-load-factor-and-rehashing"></a>
## 9. Load factor aur rehashing

📄 Udaharan: `examples/09_rehash_growth.c`

Jaise n badhta hai, chains lambi hoti hain (ya probe runs lambe hote hain). Isliye jab α ek seema paar kare
(chaining: lagbhag 1; open addressing: lagbhag 0.5–0.7):
1. **dugne** buckets wala table allocate karo
2. **har key dobara insert karo**. Yeh zaroori hai kyunki index m par nirbhar hai, to `h(k) % m` badal jaata hai.
3. purana table free karo

```mermaid
flowchart LR
    A["insert"] --> B{"n / m > seema?"}
    B -- Nahi --> C["ho gaya, O(1)"]
    B -- Haan --> D["naya table, 2m buckets"]
    D --> E["saari n keys dobara insert<br/>is baar O(n)"]
    E --> F["purana table free"]
    F --> C
```

Ek insert O(n) le sakta hai, par yeh Phase 1 ke dynamic array jaisa hai. Dugna karne se resizes kam hote hain,
isliye N inserts ka kul kaam 2N moves se kam hai. Yeh har insert par **O(1) amortised** hai.
Example 09 100,000 inserts ke liye har insert par 1.31 moves maapta hai.

> 🏠 **Asli zindagi ka udaharan:** ek badhti dukaan jo har baar bharne par **dugni** badi dukaan mein chali jaati hai.
> Har shift bada kaam hai, par shifts ke beech ka antar badhta jaata hai.

> 💡 Agar tum n pehle se jaante ho (aksar jaante ho: "n numbers diye hain"), table ek baar
> lagbhag 2n ka banao aur **kabhi rehash mat karo**. Is phase ke zyadatar solutions theek yahi karte hain.

---

<a id="10-chaining-or-open-addressing"></a>
## 10. Chaining ya open addressing?

| | Separate chaining | Open addressing (linear probing) |
|--|-------------------|-------------------------------|
| memory | array + har key par ek node | ek flat array |
| vyavhaar mein speed | dheema (pointer chasing) | tez (cache friendly) |
| load factor | 1 se upar bhi theek | ≤ 0.5–0.7 rakho |
| delete | aasaan unlink | tombstones |
| kharab hash | lambi chains | bade clusters, aur bura |
| kab use karein | badi ya badalti values, baar-baar deletes, saral code | chhoti keys (ints, pointers), speed zaroori, **embedded** (koi malloc nahi) |

> 🔧 **Embedded tip:** static array mein fixed-size open-addressing table (power-of-two capacity
> aur bina `malloc` ke) firmware mein CAN IDs, Modbus register numbers ya sensor IDs ko handlers se map karne ka aam tareeka hai.

`solutions/hmap.h` ka dobara use hone wala map linear probing ke saath open addressing hai:
keys `long long` hain, values `long long` hain, tombstones hain, aur yeh apne aap badhta hai.
Ise padho. Yeh chhota hai aur is part ki har cheez use karta hai.

---

<a id="11-string-and-composite-keys"></a>
## 11. String aur composite keys

📄 Udaharan: `examples/07_string_map_word_count.c`, `examples/15_composite_keys.c`

**String keys**
- `strcmp` se compare karo, kabhi `==` se nahi. `==` pointers compare karta hai, text nahi.
- Map ko har key ki **apni copy rakhni** chahiye (`malloc` + `memcpy`). Caller ka buffer agle word ke liye
  dobara use hoga. Map free karte waqt woh copies free karo.
- `strdup` POSIX hai, C11 nahi. Apna 3-line `dupstr` likho.

**Composite keys**, jaise (x, y), (row, col, value) ya ek struct:

```c
// (a) ek 64-bit integer mein PACK karo: exact, phir us integer ko hash karo
uint64_t key = ((uint64_t)(uint32_t)x << 32) | (uint32_t)y;

// (b) fields ke hashes ko COMBINE karo (boost::hash_combine)
h = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
```

| Bura idea | Kyun |
|----------|-----|
| `x + y` | (1,2), (2,1) aur (0,3) sab takraate hain. 100×100 grid ne 4096 mein se sirf 199 buckets use kiye. |
| `x ^ y` | har (x, x) 0 deta hai. Isne sirf 128 buckets use kiye. |
| struct ke raw bytes ko hash karna | **padding bytes** kachra hote hain, isliye barabar structs alag hash dete hain. Field dar field hash karo. |

---

# Part B — Patterns

Yeh paanch patterns zyadatar hashing problems cover karte hain. Inhe pehchaanna seekho.

```mermaid
flowchart TD
    P["problem mein likha hai..."] --> A{"kitni baar /<br/>same letters / duplicates?"}
    A -- Haan --> A1["FREQUENCY COUNT<br/>count[] ya map key → count"]
    P --> B{"jodi jiska sum / difference = target?"}
    B -- Haan --> B1["COMPLEMENT LOOKUP<br/>seen map: value → index"]
    P --> C{"subarray jiska sum / balance = k?"}
    C -- Haan --> C1["PREFIX SUM + MAP<br/>prefix value → count ya pehla index"]
    P --> D{"kya x maujood hai? / sabse lamba run?"}
    D -- Haan --> D1["HASH SET"]
    P --> E{"substrings tezi se compare karne hain?"}
    E -- Haan --> E1["ROLLING HASH"]
```

## 12. Frequency counting

📄 Udaharan: `examples/11_frequency_patterns.c`

Gino har cheez kitni baar aati hai, phir counts se sawaal ka jawab do.

| Sawaal | Ginne ki trick |
|----------|----------------|
| kya do strings anagrams hain? | a ke har char ke liye +1, b ke har char ke liye −1; saare counts zero hone chahiye |
| pehla na dohraya character | pass 1 ginta hai, pass 2 pehla count == 1 dhoondhta hai |
| sabse zyada aane wala element | map value → count, maximum track karo |
| anagrams ko group karo | key = sorted word (ya 26 counts) → words ki list |
| top-k frequent | gino, phir count se bucket karo (count ≤ n) |

> 🏠 **Asli zindagi ka udaharan:** booth par vote ginna. Har candidate ki ek line wali tally sheet hoti hai,
> aur har baar naam aane par tum ek lakeer jodte ho.

Chhote letters ke liye, `int count[26]` hi ek hash table **hai** (direct addressing, §2).
Asli map sirf tab use karo jab values badi ya anjaan hon.

---

## 13. Complement lookup

📄 Udaharan: `examples/12_two_sum.c`

**Two Sum:** i < j dhoondho jahan `a[i] + a[j] == target`.

```mermaid
flowchart TD
    S["for j = 0 .. n-1"] --> N["need = target - a[j]"]
    N --> Q{"need map mein hai?"}
    Q -- Haan --> F["jawab: (map[need], j)"]
    Q -- Nahi --> P["map[a[j]] = j"]
    P --> S
```

Yeh ek pass hai aur average O(n), do loops ke O(n²) ke mukaable.
Kram maayne rakhta hai: **pehle lookup, phir insert**, taaki koi element khud se jodi na banaye.

> 🏠 **Asli zindagi ka udaharan:** party mein aise logon ki jodi banana jinki umar milkar 50 ho. Jab koi aata hai,
> woh pehle board par "50 − meri umar" dekhta hai, aur uske baad hi apni umar us par likhta hai.

Variations: sum k wali saari jodiyan gino (har baar count mein `map[need]` jodo), difference k wali jodiyan,
aur chaar arrays (A+B+C+D = 0: saare A+B sums map mein daalo, phir −(C+D) lookup karo).

> ⚠️ `target − a[j]` ko `long long` mein nikaalo. INT_MAX ke paas `int` values ke saath yeh overflow hota hai.

---

<a id="14-prefix-sum-and-hash-map"></a>
## 14. Prefix sum aur hash map

📄 Udaharan: `examples/13_prefix_sum_hash.c`

Maan lo `P` chalta jod hai. Subarray `a[l..r]` ka sum `P[r+1] − P[l]` hai.
"Sum k ke barabar" ban jaata hai "**kya maine prefix value P − k pehle dekhi hai?**"

```mermaid
flowchart TD
    I["map = { 0 : 1 }  (khaali prefix)<br/>P = 0, ans = 0"] --> L["har x ke liye"]
    L --> A["P = P + x"]
    A --> B["ans = ans + map[P - k]"]
    B --> C["map[P] = map[P] + 1"]
    C --> L
```

> 🏠 **Asli zindagi ka udaharan:** bank passbook. Do entries ke beech tumne jo kharch kiya woh tab ka balance
> minus ab ka balance hai. "Kya maine kabhi do entries ke beech theek ₹500 kharch kiye?" poochne ke liye, poocho
> "kya maine (current + 500) ka balance pehle dekha hai?"

Yeh **negative numbers** ke saath chalta hai, jo sliding window (Phase 3) nahi sambhaal sakta.
Kuch aam variations:

| Problem | Map mein kya rakho |
|---------|------------------|
| sum k wale subarrays gino | prefix → **count** |
| sum k wala sabse lamba subarray | prefix → **pehla index** (kabhi overwrite mat karo) |
| 0s aur 1s ki barabar sankhya | 0 ko −1 maano, phir yeh "sum 0" ban jaata hai |
| k se divisible sum | prefix **mod k** → count (negative mods ko `((p % k) + k) % k` se theek karo) |

---

## 15. Hash-set tricks

📄 Udaharan: `examples/08_hash_set_ops.c`, `examples/14_longest_consecutive.c`

- Do arrays ka **union, intersection aur difference** O(n·m) ki jagah O(n + m) leta hai.
- **Duplicates hatao par kram rakho**: x ko sirf tab output karo jab `add(x)` kahe ki woh naya hai.
- O(n) mein **sabse lamba lagaatar sequence**: sab kuch ek set mein daalo. x run **shuru** karta hai sirf jab
  x − 1 gayab ho; har start se, x+1, x+2, aur aage chalo. Har number zyada se zyada do baar dekha jaata hai.
- **Doori k ke andar duplicate**: aakhri k elements ka set rakho (set par sliding window).

```
[100, 4, 200, 1, 3, 2]   set = {100, 4, 200, 1, 3, 2}
1   : 0 gayab  -> start, 2,3,4 chalo  -> lambai 4
100 : 99 gayab -> start, lambai 1
4   : 3 maujood  -> chhodo (start nahi)
```

---

## 16. Rolling hash

📄 Udaharan: `examples/10_rabin_karp.c`

Lambai m ke kai substrings tezi se compare karne ke liye, har window ko base B mein ek number maano, mod M:

```
H(s[i..i+m-1]) = s[i]·B^(m-1) + s[i+1]·B^(m-2) + ... + s[i+m-1]      (mod M)
right khiskao:   H' = (H − s[i]·B^(m-1)) · B + s[i+m]                   O(1)
```

```mermaid
flowchart LR
    W1["window a b c<br/>H"] -- "'a'·B² hatao" --> X["b c"]
    X -- "× B" --> Y["b c _"]
    Y -- "+ 'd'" --> W2["window b c d<br/>H'"]
```

> 🏠 **Asli zindagi ka udaharan:** pichhle 7 dinon ki baarish ka chalta jod. Har subah tum aaj ki
> baarish jodte ho aur window se bahar gaye din ko ghataate ho. Tum kabhi saare 7 din dobara nahi jodte.

**Rabin-Karp:** pattern ka hash nikaalo, phir text par khiskao. Jahan hashes match karein,
**asli characters compare karo**, kyunki collision sambhav hai. Jawab hamesha sahi hota hai,
aur expected time O(n + m) hai. Example 10 M = 13 ke saath chalta hai aur phir bhi sahi jawab deta hai
(11,152 jhoothe alarms ke saath jinhe comparison reject karta hai).

**Rolling hash ke niyam**
- Bada prime M use karo (10⁹+7 ya 2⁶¹−1). Arithmetic `uint64_t` mein karo, aur sirf 2³² se chhote numbers guna karo.
- Ghataate waqt, pehle M jodo taaki result non-negative rahe: `(H + M − x % M) % M`.
- "Bina compare kiye hash par bharosa" wale upyogon ke liye (§ problems 24–25), **do alag moduli** use karo (double hash)
  taaki collision ki sambhavna khagoliya roop se kam ho.

Yeh inhe bhi chalaata hai: sabse lamba dohraya substring (lambai par binary search + window hashes ka set),
plagiarism detection, aur `rsync`.

---

# Part C — Basic table se aage

## 17. Bloom filters

📄 Udaharan: `examples/16_bloom_filter.c`

**Bloom filter** ek bit array plus k hash functions hai.
- `add(x)`: bits h₁(x), …, hₖ(x) set karo
- `maybe_contains(x)`: haan sirf tab kaho jab **saare** k bits set hon

```mermaid
flowchart LR
    X["add(&quot;cat&quot;)"] --> H1["h1 → bit 2"]
    X --> H2["h2 → bit 7"]
    X --> H3["h3 → bit 11"]
    Q["query(&quot;dog&quot;)"] --> G1["h1 → bit 2 ✓"]
    Q --> G2["h2 → bit 5 ✗"]
    G2 --> R["pakka maujood NAHI"]
```

- "**nahi**" hamesha sahi hai; koi false negatives nahi.
- "**haan**" galat ho sakta hai (false positive). Sambhavna lagbhag (1 − e^(−kn/m))^k hai.
- Yeh bahut chhota hai. Maapa gaya: k = 7 ke saath har key par 10 bits 12.5 KB use karke 0.87% false-positive rate deta hai,
  jabki sirf keys rakhne ke liye 80 KB chahiye.
- Tum delete nahi kar sakte (counting Bloom filter kar sakta hai).

> 🏠 **Asli zindagi ka udaharan:** ek bouncer jo har banned insaan ke liye sirf "lamba, laal shirt, chashma" yaad rakhta hai.
> Woh kisi begunah ko rok sakta hai jo sanyog se match kare, par kabhi banned insaan ko andar nahi jaane deta.

Asli upyog: databases (agar key pakka gayab ho to disk read chhodo), browsers (unsafe URLs ki lists),
aur networking. Example 16 k = 1, 3 aur 7 ko double-hashing trick hᵢ = h₁ + i·h₂ ke saath use karta hai.

---

## 18. Hash flooding

📄 Udaharan: `examples/17_hash_flooding.c`

Agar hash fixed aur public hai (`h(k) = k % 1024`), to hamlawar keys 0, 1024, 2048, … bhej sakta hai.
Har key ek hi bucket mein girti hai, isliye n inserts ki keemat **O(n²)** hai:

```
plain  hash, normal keys:     185440 comparisons
plain  hash, ATTACK keys:  199990000 comparisons  (all in one bucket!)
seeded hash, ATTACK keys:     196302 comparisons
```

Bachaav hai **seeded hash**: start-up par chuna gaya ek gupt random seed har hash mein milao.
Python, Rust, Go aur Linux kernel sab yahi karte hain. Firmware mein, jahan keys *tum* control karte ho
(register IDs, sensor IDs), fixed hash theek hai.

---

<a id="19-checksums-and-crc"></a>
## 19. Checksums aur CRC

📄 Udaharan: `examples/18_checksums_crc32.c`

Checksum wahi idea hai (bahut data → ek chhota number) par alag lakshya ke saath:
UART frame, flash image, Ethernet packet ya ZIP file mein **corruption pakadna**.

| Tareeka | Bytes ki adla-badli jodi pakadta hai? | Do bytes mein same bit palta pakadta hai? | Kahan use |
|--------|----------------------|--------------------------------|---------|
| bytes ka jod | ❌ | kuch had tak | purane protocols |
| bytes ka XOR | ❌ | ❌ | NMEA (GPS) sentences |
| Fletcher-16 | ✓ lagbhag hamesha | ✓ | kuch embedded protocols |
| **CRC-32** | ✓ | ✓ | Ethernet, ZIP, PNG, SD cards |
| CRC-16 / CRC-8 | ✓ | ✓ | Modbus RTU, CAN bus (CRC-15), sensors |

Yeh results example 18 se hain (10,000 random 64-byte frames). CRC-32
**table-driven** hai: 256-entry table aur har byte par ek lookup. Standard check value hai
`CRC32("123456789") = 0xCBF43926`.

> ⚠️ CRC **security nahi** hai. Koi bhi data badal kar CRC theek kar sakta hai.

---

## 20. Cryptographic hashes

**SHA-256** aur **BLAKE3** aise banaye gaye hain ki koi same hash wale do inputs na dhoondh sake, ya
diya gaya hash banane wala input. Yeh passwords (salt aur dheeme algorithm jaise
bcrypt ya Argon2 ke saath), digital signatures, Git commit IDs, firmware-update verification aur blockchains ke liye use hote hain.
Yeh table hashes se **bahut dheeme** hain, isliye inhe kabhi hash table ke andar use mat karo. Asli upyog ke liye
apna kabhi mat likho; microcontrollers par mbedTLS jaisi jaanchi-parkhi library use karo.

| Prakaar | Lakshya | Udaharan |
|------|------|---------|
| table hash | speed + phailaav | FNV-1a, murmur, xxHash |
| checksum | galti se hui errors pakadna | CRC-32, Fletcher |
| cryptographic | jaan-boojhkar hamlon ka saamna | SHA-256, BLAKE3 |

---

## 21. Hashing vs sorting vs trees

```mermaid
flowchart TD
    Q{"tumhe kya chahiye?"} -- "sirf exact lookup:<br/>kya x hai? x ki count?" --> H["HASH TABLE<br/>O(1) average"]
    Q -- "kram: min, max, range,<br/>agli badi key" --> T["BALANCED BST (Phase 9)<br/>ya SORTED ARRAY + binary search"]
    Q -- "data fixed, bahut queries,<br/>kam memory" --> S["EK BAAR SORT + binary search<br/>O(log n), koi extra memory nahi"]
    Q -- "chhoti integer keys" --> D["DIRECT ARRAY<br/>count[k]"]
```

| Zaroorat | Sabse achha vikalp |
|------|-------------|
| "kya x maujood hai", counts, grouping | hash table |
| sorted kram, k-th smallest, range queries | sorting / BST |
| guaranteed worst case (real-time, safety-critical) | BST ya sorted array. Hash table ka worst case O(n) hai. |
| keys 0..K jahan K chhota | direct array |

---

<a id="22-summary-and-common-bugs"></a>
## 22. Saaraansh aur aam bugs

| Structure | Search | Insert | Delete | Kram mein? |
|-----------|--------|--------|--------|----------|
| direct array | O(1) | O(1) | O(1) | key se |
| chaining table | O(1) avg, O(n) worst | O(1) avg | O(1) avg | ✗ |
| open addressing | O(1) avg, O(n) worst | O(1) amortised | tombstones ke saath O(1) | ✗ |
| Bloom filter | O(k), jhootha haan keh sakta hai | O(k) | ✗ | ✗ |

| Bug | Sudhaar |
|-----|-----|
| string keys ko `==` se compare karna | `strcmp` use karo |
| caller ke pointer ko string key ki tarah rakhna | string copy karo (`dupstr`) aur baad mein free karo |
| open addressing mein delete par slot khaali karna | **tombstone** use karo |
| anant probe loop | table ko kabhi poora bharne mat do; jaldi resize karo |
| negative k ke saath `k % m` (C negative result deta hai) | unsigned version hash karo: `(uint32_t)k` |
| kamzor hash ke saath power-of-two m | prime m, ya mixer use karo |
| prefix-sum counting mein `map[0] = 1` bhoolna | khaali prefix bhi ginta hai |
| longest-subarray problems mein "pehla index" overwrite karna | sirf tab rakho jab key nayi ho |
| `target − x` ka int overflow | `long long` use karo |
| output ke liye hash kram par bharosa | hash kram manmaana hai; kram zaroori ho to sort karo |
| bina compare kiye rolling hash par bharosa | characters compare karo, ya double hash use karo |

---

## 23. Phase 8 checklist

- [ ] Hashing, load factor aur collisions samjhao, aur collisions jaldi kyun aate hain (birthday paradox)
- [ ] Key range chhoti ho to direct-address array use karo
- [ ] Integer hashes (division, multiplicative, mixer) aur string hashes (djb2, FNV-1a) likho
- [ ] Samjhao ki kamzor hash ke saath `% 2ᵖ` kyun gucchhe banata hai, aur use theek karo
- [ ] put/get/delete aur rehashing ke saath chaining hash map banao
- [ ] Tombstones aur rebuild niyam ke saath linear-probing table banao
- [ ] Linear, quadratic aur double hashing ki tulna karo, aur jaano har ek kab fail ho sakta hai
- [ ] Samjhao rehashing O(1) amortised kyun hai
- [ ] Strings ko surakshit hash karo (copy, strcmp, free) aur composite keys (pack ya combine)
- [ ] 5 patterns pehchaano aur use karo: frequency, complement, prefix + map, set tricks, rolling hash
- [ ] Bloom filters, hash flooding, CRC vs cryptographic hashes samjhao
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 9 — Trees (BST, AVL, heap, trie, segment tree, Fenwick).
