# Phase 8 — Hashing

> **Goal of this phase:** understand how a hash table gives **O(1) average** insert, search and
> delete. You will write hash functions, build hash maps and sets in C yourself (with chaining and
> with open addressing), and handle collisions, deletes and resizing. Then you will learn the
> patterns that make hashing the most useful tool in interviews and real code: frequency counting,
> complement lookup, prefix sum + map, rolling hash. Last, you will see what lies beyond: Bloom
> filters, hash-flooding attacks, and CRC checksums for embedded systems.
>
> **Estimated time:** 1.5 weeks
>
> **Prerequisites:** Phase 2 (modular arithmetic, bits), Phase 3 (prefix sums, sliding window), Phase 6 (linked lists).

C has **no built-in hash map** (no `unordered_map`, no `dict`). That is good news for learning:
you will write every line yourself and understand exactly what such a map costs.

---

## How to use this folder

```
phase-08-hashing/
├── README.md            <- theory (this file), with Mermaid diagrams
├── examples/            <- 18 example programs
├── problems/
│   └── PROBLEMS.md      <- 38 problems with hints
├── solutions/           <- 38 solutions + hmap.h (a reusable hash map), all verified against brute force
└── Makefile             <- make / make test / make clean
```

---

## Table of Contents

**Part A — How a hash table works**
1. [What is hashing?](#1-what-is-hashing)
2. [Direct addressing: the perfect table](#2-direct-addressing)
3. [Hash functions](#3-hash-functions)
4. [Collisions are unavoidable](#4-collisions-are-unavoidable)
5. [Separate chaining](#5-separate-chaining)
6. [Open addressing: linear probing](#6-linear-probing)
7. [Deleting: tombstones](#7-tombstones)
8. [Quadratic probing and double hashing](#8-quadratic-and-double-hashing)
9. [Load factor and rehashing](#9-load-factor-and-rehashing)
10. [Chaining or open addressing?](#10-chaining-or-open-addressing)
11. [String keys and composite keys](#11-string-and-composite-keys)

**Part B — Patterns**

12. [Frequency counting](#12-frequency-counting)
13. [Complement lookup (Two Sum)](#13-complement-lookup)
14. [Prefix sum + hash map](#14-prefix-sum-and-hash-map)
15. [Hash-set tricks](#15-hash-set-tricks)
16. [Rolling hash and Rabin-Karp](#16-rolling-hash)

**Part C — Beyond the basic table**

17. [Bloom filters](#17-bloom-filters)
18. [Hash flooding and seeded hashes](#18-hash-flooding)
19. [Checksums and CRC-32 (embedded)](#19-checksums-and-crc)
20. [Cryptographic hashes](#20-cryptographic-hashes)
21. [Hashing vs sorting vs trees](#21-hashing-vs-sorting-vs-trees)
22. [Summary and common bugs](#22-summary-and-common-bugs)
23. [Phase 8 checklist](#23-phase-8-checklist)

---

# Part A — How a hash table works

## 1. What is hashing?

> **Hashing** turns a key (a number, a name, a pair) into an array **index**, so you can jump
> straight to where the key's data is stored instead of searching for it.

> 🏠 **Real-life example:** the contacts app on your phone. You type "Rahul" and his number appears
> instantly, whether you have 50 contacts or 5000. A school register works the same way: roll number 23
> means row 23, so the teacher goes straight there without reading rows 1 to 22.

```mermaid
flowchart LR
    K["key<br/>&quot;Rahul&quot;"] --> H["hash function<br/>h(key)"]
    H --> N["big number<br/>2918374651"]
    N --> M["mod table size<br/>2918374651 % 16"]
    M --> I["index 11"]
    I --> T["table[11]<br/>Rahul → 98xxxxxx10"]
```

| Operation | Unsorted array | Sorted array | Hash table (average) |
|-----------|----------------|--------------|----------------------|
| search | O(n) | O(log n) | **O(1)** |
| insert | O(1) | O(n) | **O(1)** |
| delete | O(n) | O(n) | **O(1)** |
| keys in order | ✗ | ✓ | ✗ (order is lost) |
| worst case | O(n) | O(log n) | **O(n)** (all keys collide) |

The price you pay: **no ordering** (you can't ask "smallest key" or "keys between 10 and 20"),
extra memory, and a bad worst case if the hash is poor or under attack (§18).

Vocabulary:
- **key**: what you look up (roll number, word, (x, y) point)
- **value**: what you store with it (name, count, index). A **set** stores keys only; a **map** stores key → value.
- **bucket / slot**: one position in the table array
- **m**: number of buckets; **n**: number of stored keys
- **load factor α = n / m**: how full the table is
- **collision**: two different keys get the same index

---

## 2. Direct addressing

📄 Example: `examples/01_direct_address.c`

When keys are small integers, **the key itself is the index**: `table[key] = value`.
There's no hash function and no collisions, and every operation is O(1) worst case.

```c
int count[101] = {0};                 // marks 0..100
for (i = 0; i < n; i++) count[marks[i]]++;
```

> 🏠 **Real-life example:** the key board at a hotel reception. Hook number 204 holds the key for room 204.

You have already used this many times: `count[26]` for letters and `seen[256]` for bytes.
**Always prefer it when the key range is small.**

It breaks down when the key space is huge. Ten-digit phone numbers would need 10¹⁰ slots
(40 GB of ints), even if you only store 100 contacts. A hash function squeezes that huge key
space into a small table.

---

## 3. Hash functions

📄 Examples: `examples/02_hash_functions.c`, `examples/03_bad_hash_demo.c`

A good hash function is:
1. **deterministic**: the same key always gives the same hash
2. **fast**: a few operations per byte
3. **uniform**: keys spread evenly over the buckets, even when the keys themselves follow a pattern
   (consecutive numbers, multiples of 64, words that share a prefix)
4. **dependent on the whole key**: every bit or character must affect the result

**Integer hashes**

| Method | Formula | Notes |
|--------|---------|-------|
| division | `k % m` | choose **m prime**; with m = 2ᵖ only the low p bits matter |
| multiplication (Knuth) | `(k * 2654435769u) >> (32 − p)` | m = 2ᵖ; 2654435769 ≈ 2³² / golden ratio |
| mixer (murmur/splitmix finaliser) | xor-shift, multiply, xor-shift, … | scrambles every bit; then `& (m − 1)` is safe |

**String hashes**

| Name | Loop body | Notes |
|------|-----------|-------|
| djb2 | `h = h * 33 + c` (start 5381) | classic, fast; weak low bits |
| polynomial | `h = h * 31 + c` | Java's `String.hashCode` |
| FNV-1a | `h = (h ^ c) * 16777619` (start 2166136261) | good spread, very simple |
| ~~sum of chars~~ | `h += c` | ❌ every anagram collides, and the range is tiny |

What example 02 shows when you run it:

```
k%64 on multiples of 64       : spread   403200.0  (all keys in bucket 0!)
djb2   on "user0..user6399": spread     2459.3     <- bad with m = 64
FNV-1a on "user0..user6399": spread       16.6
djb2 % 61 (prime m)         : spread        1.1     <- the same hash is fine with a prime m
mix(djb2) % 64              : spread       56.8     <- ...or after a mixer
(a random hash gives spread about 64)
```

> ⚠️ **Lesson:** `% 2ᵖ` keeps only the **low bits**. If your hash has weak low bits (djb2 and
> polynomial hashes do, and so does `k` itself), use a **prime** table size or **mix** the hash first.
> The solutions in this phase use power-of-two tables (fast `& (m−1)`) together with a strong mixer.

---

## 4. Collisions are unavoidable

If there are more possible keys than buckets (always true in practice), two keys **must** share a bucket.
This is the **pigeonhole principle**.

Collisions also come much sooner than you might think. This is the **birthday paradox**: in a room of
just 23 people, there is a better than 50% chance that two share a birthday, even though there are 365 days.
In general, a collision is likely after about **√m** keys. A table with 1,000,000 slots will probably have
a collision after only about 1,200 keys.

So every hash table needs a **collision strategy**. There are two families:

```mermaid
flowchart TD
    C["two keys, same index"] --> A["SEPARATE CHAINING<br/>each bucket holds a linked list"]
    C --> B["OPEN ADDRESSING<br/>find another empty slot in the same array"]
    B --> B1["linear probing<br/>i, i+1, i+2 ..."]
    B --> B2["quadratic probing<br/>i, i+1, i+4, i+9 ..."]
    B --> B3["double hashing<br/>i, i+s, i+2s ... with s = h2(key)"]
```

---

## 5. Separate chaining

📄 Example: `examples/04_separate_chaining.c`

Each bucket is the head of a **linked list** (Phase 6), and colliding keys share the list.

> 🏠 **Real-life example:** a library with one shelf per letter. All authors starting with "S" share the S shelf.
> To find a book you go straight to the right shelf and scan just that one shelf.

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
typedef struct { Node **b; int m, n; } Map;       // b = array of m list heads

put(k, v): i = h(k) % m; scan list i; update if found, else insert at the head
get(k)   : scan list h(k) % m
del(k)   : walk with Node **link and unlink (Phase 6 trick, no special case for the head)
```

- Average chain length is α = n/m, so every operation costs **O(1 + α)**.
- Works at any load factor, even α > 1 (it just gets slower).
- Delete is easy and clean.
- Each node costs a `malloc` and the nodes are scattered in memory, so there are cache misses.

---

## 6. Linear probing

📄 Example: `examples/05_linear_probing.c`

**Open addressing** stores every entry inside one array. If slot `i` is taken, try `i+1`, then `i+2`,
and so on, wrapping around at the end.

> 🏠 **Real-life example:** a row of numbered parking spots. If your spot is taken, park in the next free one.
> To find your car later, start at your spot and walk forward until you find it, or reach an
> **empty** spot (then it isn't there).

```mermaid
flowchart TD
    S["insert key k"] --> H["i = h(k) & (cap - 1)"]
    H --> Q{"slot i"}
    Q -- "EMPTY or TOMBSTONE" --> P["put k here<br/>done"]
    Q -- "holds k already" --> U["update value<br/>done"]
    Q -- "holds another key" --> N["i = (i + 1) & (cap - 1)"]
    N --> Q
```

Example with cap = 8 and keys whose home slot is 3, 3, 4:

```
insert A (home 3):  [ . . . A . . . . ]
insert B (home 3):  [ . . . A B . . . ]   3 taken -> 4
insert C (home 4):  [ . . . A B C . . ]   4 taken -> 5
```

**Pros:** one array, no mallocs, and neighbouring slots are in the same cache line, so it's very fast
in practice. Most production tables use some form of this.

**Cons:** **primary clustering**. Runs of full slots grow and merge, and anything landing in a run must
walk to its end. Keep α ≤ 0.5–0.7. The table can never be more than 100% full.

---

## 7. Tombstones

Deleting from an open-addressing table needs care. Suppose you delete A by marking its slot EMPTY:

```
before:  [ . . . A B C . . ]      B's home is 3, so search(B) checks 3 (A), then 4 (B) ✓
delete A by emptying:  [ . . . . B C . . ]
search(B): slot 3 is EMPTY -> "not found"   ❌ WRONG — B is right there at 4
```

The fix is to mark deleted slots as **TOMBSTONE** ("someone used to be here"):
- **search** walks *past* tombstones and stops only at EMPTY
- **insert** may *reuse* a tombstone

```mermaid
flowchart TD
    S["search key k"] --> H["i = h(k)"]
    H --> Q{"state of slot i"}
    Q -- EMPTY --> NF["not found"]
    Q -- "FULL and key == k" --> F["found"]
    Q -- "TOMBSTONE, or FULL with another key" --> N["i = i + 1 (wrap)"]
    N --> Q
```

Tombstones pile up over time and make searches longer. Count them, and when
**used + tombstones** gets too high, **rebuild** the table. Re-inserting only the live keys clears every
tombstone. In example 05 the table grows if it is really full of live keys, and is rebuilt at the
**same size** if it was mostly tombstones.

> 💡 The probe loop always ends because the table is never 100% full of FULL+TOMB slots:
> the rebuild rule keeps at least half the slots EMPTY.

---

## 8. Quadratic and double hashing

📄 Example: `examples/06_probing_compare.c`

| Strategy | j-th probe | Fixes |
|----------|-----------|-------|
| linear | `h + j` | — (primary clustering) |
| quadratic | `h + j²` | primary clustering. Keys with the same home still follow the same path ("secondary clustering"). With a prime table it is only guaranteed to find a free slot while α ≤ 0.5. |
| double hashing | `h1 + j·h2(k)` | both kinds of clustering. `h2(k)` must never be 0, and must be coprime with m: use a prime m, or m = 2ᵖ with an odd step. |

Measured average probes for a successful search (table of 10007 slots):

```
load   linear  quadratic  double   | theory linear  double
0.25     1.16       1.15    1.16   |          1.17    1.15
0.50     1.50       1.42    1.39   |          1.50    1.39
0.75     2.42       1.96    1.86   |          2.50    1.85
0.90     4.96       2.75    2.59   |          5.50    2.56
```

The two strategies are almost the same at α = 0.5, but linear probing falls apart as the table fills up.
**The rule:** with linear probing, keep α ≤ 0.5 to 0.7 and resize early.

---

## 9. Load factor and rehashing

📄 Example: `examples/09_rehash_growth.c`

As n grows, chains get longer (or probe runs get longer). So when α passes a limit
(chaining: about 1; open addressing: about 0.5–0.7):
1. allocate a table with **double** the buckets
2. **re-insert every key**. This is needed because the index depends on m, so `h(k) % m` changes.
3. free the old table

```mermaid
flowchart LR
    A["insert"] --> B{"n / m > limit?"}
    B -- No --> C["done, O(1)"]
    B -- Yes --> D["new table, 2m buckets"]
    D --> E["re-insert all n keys<br/>O(n) this time"]
    E --> F["free old table"]
    F --> C
```

A single insert can cost O(n), but it's like the dynamic array in Phase 1. Doubling makes resizes rare,
so the total work for N inserts is less than 2N moves. That's **O(1) amortised** per insert.
Example 09 measures 1.31 moves per insert for 100,000 inserts.

> 🏠 **Real-life example:** a growing shop that moves to a shop **twice** as big every time it is full.
> Each move is a big job, but the moves come further and further apart.

> 💡 If you know n in advance (you often do: "n numbers are given"), size the table once at
> about 2n and **never rehash**. Most solutions in this phase do exactly this.

---

## 10. Chaining or open addressing?

| | Separate chaining | Open addressing (linear probing) |
|--|-------------------|-------------------------------|
| memory | array + one node per key | one flat array |
| speed in practice | slower (pointer chasing) | faster (cache friendly) |
| load factor | fine even above 1 | keep ≤ 0.5–0.7 |
| delete | easy unlink | tombstones |
| bad hash | long chains | huge clusters, worse |
| when to use | big or variable values, frequent deletes, simple code | small keys (ints, pointers), speed matters, **embedded** (no malloc) |

> 🔧 **Embedded tip:** a fixed-size open-addressing table in a static array (with a power-of-two capacity
> and no `malloc`) is a common way to map CAN IDs, Modbus register numbers or sensor IDs to handlers in firmware.

The reusable map in `solutions/hmap.h` is open addressing with linear probing:
keys are `long long`, values are `long long`, there are tombstones, and it grows automatically.
Read it. It is short and uses everything from this part.

---

## 11. String and composite keys

📄 Examples: `examples/07_string_map_word_count.c`, `examples/15_composite_keys.c`

**String keys**
- Compare with `strcmp`, never with `==`. `==` compares pointers, not text.
- The map must **own a copy** of every key (`malloc` + `memcpy`). The caller's buffer will be reused
  for the next word. Free those copies when you free the map.
- `strdup` is POSIX, not C11. Write your own 3-line `dupstr`.

**Composite keys**, such as (x, y), (row, col, value) or a struct:

```c
// (a) PACK into one 64-bit integer: exact, then hash that integer
uint64_t key = ((uint64_t)(uint32_t)x << 32) | (uint32_t)y;

// (b) COMBINE the field hashes (boost::hash_combine)
h = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
```

| Bad idea | Why |
|----------|-----|
| `x + y` | (1,2), (2,1) and (0,3) all collide. A 100×100 grid used only 199 of 4096 buckets. |
| `x ^ y` | every (x, x) gives 0. It used only 128 buckets. |
| hashing a struct's raw bytes | **padding bytes** are garbage, so equal structs hash differently. Hash field by field. |

---

# Part B — Patterns

These five patterns cover most hashing problems. Learn to recognise them.

```mermaid
flowchart TD
    P["problem mentions..."] --> A{"how many times /<br/>same letters / duplicates?"}
    A -- Yes --> A1["FREQUENCY COUNT<br/>count[] or map key → count"]
    P --> B{"pair with sum / difference = target?"}
    B -- Yes --> B1["COMPLEMENT LOOKUP<br/>seen map: value → index"]
    P --> C{"subarray with sum / balance = k?"}
    C -- Yes --> C1["PREFIX SUM + MAP<br/>prefix value → count or first index"]
    P --> D{"is x present? / longest run?"}
    D -- Yes --> D1["HASH SET"]
    P --> E{"compare substrings fast?"}
    E -- Yes --> E1["ROLLING HASH"]
```

## 12. Frequency counting

📄 Example: `examples/11_frequency_patterns.c`

Count how many times each thing appears, then answer the question from the counts.

| Question | Counting trick |
|----------|----------------|
| are two strings anagrams? | +1 for each char of a, −1 for each char of b; all counts must be zero |
| first non-repeating character | pass 1 counts, pass 2 finds the first count == 1 |
| most frequent element | map value → count, track the maximum |
| group anagrams | key = sorted word (or the 26 counts) → list of words |
| top-k frequent | count, then bucket by count (count ≤ n) |

> 🏠 **Real-life example:** counting votes at a booth. There's a tally sheet with one line per candidate,
> and you add a stroke each time a name comes up.

For lowercase letters, `int count[26]` **is** a hash table (direct addressing, §2).
Use a real map only when the values are large or unknown.

---

## 13. Complement lookup

📄 Example: `examples/12_two_sum.c`

**Two Sum:** find i < j with `a[i] + a[j] == target`.

```mermaid
flowchart TD
    S["for j = 0 .. n-1"] --> N["need = target - a[j]"]
    N --> Q{"need in map?"}
    Q -- Yes --> F["answer: (map[need], j)"]
    Q -- No --> P["map[a[j]] = j"]
    P --> S
```

It's one pass and O(n) on average, compared with O(n²) for two loops.
The order matters: **look up first, then insert**, so an element never pairs with itself.

> 🏠 **Real-life example:** pairing people at a party whose ages add up to 50. When someone arrives,
> they first check the board for "50 − my age", and only then write their own age on it.

Variations: count all pairs with sum k (add `map[need]` to the count each time), pairs with difference k,
and four arrays (A+B+C+D = 0: put all A+B sums in a map, then look up −(C+D)).

> ⚠️ Compute `target − a[j]` in `long long`. With `int` values near INT_MAX it overflows.

---

## 14. Prefix sum and hash map

📄 Example: `examples/13_prefix_sum_hash.c`

Let `P` be the running sum. The subarray `a[l..r]` has sum `P[r+1] − P[l]`.
"Sum equals k" becomes "**have I seen the prefix value P − k before?**"

```mermaid
flowchart TD
    I["map = { 0 : 1 }  (empty prefix)<br/>P = 0, ans = 0"] --> L["for each x"]
    L --> A["P = P + x"]
    A --> B["ans = ans + map[P - k]"]
    B --> C["map[P] = map[P] + 1"]
    C --> L
```

> 🏠 **Real-life example:** a bank passbook. What you spent between two entries is the balance then
> minus the balance now. To ask "did I ever spend exactly ₹500 between two entries?", ask
> "have I seen a balance of (current + 500) before?"

It works with **negative numbers**, which sliding window (Phase 3) can't handle.
Some common variations:

| Problem | Store in the map |
|---------|------------------|
| count subarrays with sum k | prefix → **count** |
| longest subarray with sum k | prefix → **first index** (never overwrite it) |
| equal number of 0s and 1s | treat 0 as −1, then it becomes "sum 0" |
| sum divisible by k | prefix **mod k** → count (fix negative mods with `((p % k) + k) % k`) |

---

## 15. Hash-set tricks

📄 Examples: `examples/08_hash_set_ops.c`, `examples/14_longest_consecutive.c`

- **Union, intersection and difference** of two arrays take O(n + m) instead of O(n·m).
- **Remove duplicates but keep order**: output x only if `add(x)` says it is new.
- **Longest consecutive sequence** in O(n): put everything in a set. x **starts** a run only if
  x − 1 is missing; from each start, walk x+1, x+2, and so on. Every number is visited at most twice.
- **Duplicate within distance k**: keep a set of the last k elements (a sliding window over a set).

```
[100, 4, 200, 1, 3, 2]   set = {100, 4, 200, 1, 3, 2}
1   : 0 missing  -> start, walk 2,3,4  -> length 4
100 : 99 missing -> start, length 1
4   : 3 present  -> skip (not a start)
```

---

## 16. Rolling hash

📄 Example: `examples/10_rabin_karp.c`

To compare many substrings of length m quickly, treat each window as a number in base B, mod M:

```
H(s[i..i+m-1]) = s[i]·B^(m-1) + s[i+1]·B^(m-2) + ... + s[i+m-1]      (mod M)
slide right:   H' = (H − s[i]·B^(m-1)) · B + s[i+m]                   O(1)
```

```mermaid
flowchart LR
    W1["window a b c<br/>H"] -- "remove 'a'·B²" --> X["b c"]
    X -- "× B" --> Y["b c _"]
    Y -- "+ 'd'" --> W2["window b c d<br/>H'"]
```

> 🏠 **Real-life example:** a running total of the last 7 days of rainfall. Each morning you add today's
> rain and subtract the day that dropped out of the window. You never re-add all 7 days.

**Rabin-Karp:** compute the pattern's hash, then slide over the text. Where the hashes match,
**compare the actual characters**, because a collision is possible. The answer is always right,
and the expected time is O(n + m). Example 10 runs with M = 13 and still gives correct answers
(with 11,152 false alarms that the comparison rejects).

**Rules for a rolling hash**
- Use a large prime M (10⁹+7 or 2⁶¹−1). Do the arithmetic in `uint64_t`, and only multiply numbers below 2³².
- When subtracting, add M first so the result stays non-negative: `(H + M − x % M) % M`.
- For "trust the hash without comparing" uses (§ problems 24–25), use **two different moduli** (a double hash)
  so a collision is astronomically unlikely.

It also powers: longest repeated substring (binary search on length + a set of window hashes),
plagiarism detection, and `rsync`.

---

# Part C — Beyond the basic table

## 17. Bloom filters

📄 Example: `examples/16_bloom_filter.c`

A **Bloom filter** is a bit array plus k hash functions.
- `add(x)`: set bits h₁(x), …, hₖ(x)
- `maybe_contains(x)`: answer yes only if **all** k bits are set

```mermaid
flowchart LR
    X["add(&quot;cat&quot;)"] --> H1["h1 → bit 2"]
    X --> H2["h2 → bit 7"]
    X --> H3["h3 → bit 11"]
    Q["query(&quot;dog&quot;)"] --> G1["h1 → bit 2 ✓"]
    Q --> G2["h2 → bit 5 ✗"]
    G2 --> R["definitely NOT present"]
```

- A "**no**" is always correct; there are no false negatives.
- A "**yes**" may be wrong (a false positive). The probability is about (1 − e^(−kn/m))^k.
- It is tiny. Measured: 10 bits per key with k = 7 gives a 0.87% false-positive rate using 12.5 KB,
  compared with 80 KB just to store the keys.
- You can't delete (a counting Bloom filter can).

> 🏠 **Real-life example:** a bouncer who remembers only "tall, red shirt, glasses" for each banned person.
> He might stop an innocent person who happens to match, but he never lets a banned person in.

Real uses: databases (skip a disk read if the key is definitely absent), browsers (lists of unsafe URLs),
and networking. Example 16 uses k = 1, 3 and 7 together with the double-hashing trick hᵢ = h₁ + i·h₂.

---

## 18. Hash flooding

📄 Example: `examples/17_hash_flooding.c`

If the hash is fixed and public (`h(k) = k % 1024`), an attacker can send keys 0, 1024, 2048, …
Every key lands in the same bucket, so n inserts cost **O(n²)**:

```
plain  hash, normal keys:     185440 comparisons
plain  hash, ATTACK keys:  199990000 comparisons  (all in one bucket!)
seeded hash, ATTACK keys:     196302 comparisons
```

The defence is a **seeded hash**: mix a secret random seed, chosen at start-up, into every hash.
Python, Rust, Go and the Linux kernel all do this. In firmware, where *you* control the keys
(register IDs, sensor IDs), a fixed hash is fine.

---

## 19. Checksums and CRC

📄 Example: `examples/18_checksums_crc32.c`

A checksum is the same idea (lots of data → a small number) with a different goal:
**detecting corruption** in a UART frame, a flash image, an Ethernet packet or a ZIP file.

| Method | Catches a swapped pair of bytes? | Catches the same bit flipped in two bytes? | Used in |
|--------|----------------------|--------------------------------|---------|
| sum of bytes | ❌ | partly | old protocols |
| XOR of bytes | ❌ | ❌ | NMEA (GPS) sentences |
| Fletcher-16 | ✓ almost always | ✓ | some embedded protocols |
| **CRC-32** | ✓ | ✓ | Ethernet, ZIP, PNG, SD cards |
| CRC-16 / CRC-8 | ✓ | ✓ | Modbus RTU, CAN bus (CRC-15), sensors |

These results are from example 18 (10,000 random 64-byte frames). CRC-32 is
**table-driven**: a 256-entry table and one lookup per byte. The standard check value is
`CRC32("123456789") = 0xCBF43926`.

> ⚠️ A CRC is **not security**. Anyone can change the data and fix the CRC.

---

## 20. Cryptographic hashes

**SHA-256** and **BLAKE3** are designed so that nobody can find two inputs with the same hash, or
an input that produces a given hash. They are used for passwords (with a salt and a slow algorithm such as
bcrypt or Argon2), digital signatures, Git commit IDs, firmware-update verification and blockchains.
They are **much slower** than table hashes, so never use them inside a hash table. Never write your own
for real use, either; use a vetted library such as mbedTLS on microcontrollers.

| Kind | Goal | Example |
|------|------|---------|
| table hash | speed + spread | FNV-1a, murmur, xxHash |
| checksum | catch accidental errors | CRC-32, Fletcher |
| cryptographic | resist deliberate attacks | SHA-256, BLAKE3 |

---

## 21. Hashing vs sorting vs trees

```mermaid
flowchart TD
    Q{"what do you need?"} -- "exact lookup only:<br/>is x there? count of x?" --> H["HASH TABLE<br/>O(1) average"]
    Q -- "order: min, max, range,<br/>next bigger key" --> T["BALANCED BST (Phase 9)<br/>or SORTED ARRAY + binary search"]
    Q -- "data fixed, many queries,<br/>little memory" --> S["SORT ONCE + binary search<br/>O(log n), no extra memory"]
    Q -- "small integer keys" --> D["DIRECT ARRAY<br/>count[k]"]
```

| Need | Best choice |
|------|-------------|
| "is x present", counts, grouping | hash table |
| sorted order, k-th smallest, range queries | sorting / BST |
| guaranteed worst case (real-time, safety-critical) | BST or a sorted array. A hash table's worst case is O(n). |
| keys 0..K with small K | direct array |

---

## 22. Summary and common bugs

| Structure | Search | Insert | Delete | Ordered? |
|-----------|--------|--------|--------|----------|
| direct array | O(1) | O(1) | O(1) | by key |
| chaining table | O(1) avg, O(n) worst | O(1) avg | O(1) avg | ✗ |
| open addressing | O(1) avg, O(n) worst | O(1) amortised | O(1) with tombstones | ✗ |
| Bloom filter | O(k), may say a false yes | O(k) | ✗ | ✗ |

| Bug | Fix |
|-----|-----|
| comparing string keys with `==` | use `strcmp` |
| storing the caller's pointer as a string key | copy the string (`dupstr`) and free it later |
| emptying a slot on delete in open addressing | use a **tombstone** |
| infinite probe loop | never let the table get completely full; resize early |
| `k % m` with negative k (C gives a negative result) | hash an unsigned version: `(uint32_t)k` |
| power-of-two m with a weak hash | use a prime m, or a mixer |
| forgetting `map[0] = 1` in prefix-sum counting | the empty prefix counts too |
| overwriting the "first index" in longest-subarray problems | store only if the key is new |
| `target − x` overflowing an int | use `long long` |
| relying on hash order for output | hash order is arbitrary; sort if order matters |
| trusting a rolling hash without comparing | compare the characters, or use a double hash |

---

## 23. Phase 8 checklist

- [ ] Explain hashing, load factor and collisions, and why collisions come early (birthday paradox)
- [ ] Use a direct-address array when the key range is small
- [ ] Write integer hashes (division, multiplicative, mixer) and string hashes (djb2, FNV-1a)
- [ ] Explain why `% 2ᵖ` with a weak hash clumps, and fix it
- [ ] Build a chaining hash map with put/get/delete and rehashing
- [ ] Build a linear-probing table with tombstones and a rebuild rule
- [ ] Compare linear, quadratic and double hashing, and know when each one can fail
- [ ] Explain why rehashing is O(1) amortised
- [ ] Hash strings safely (copy, strcmp, free) and composite keys (pack or combine)
- [ ] Recognise and use the 5 patterns: frequency, complement, prefix + map, set tricks, rolling hash
- [ ] Explain Bloom filters, hash flooding, CRC vs cryptographic hashes
- [ ] Solve at least 30 of the 38 problems in `problems/PROBLEMS.md`

**Next:** Phase 9 — Trees (BST, AVL, heap, trie, segment tree, Fenwick).
