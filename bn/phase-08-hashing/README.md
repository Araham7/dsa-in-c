# Phase 8 — Hashing

> **এই phase-এর লক্ষ্য:** বোঝো hash table কীভাবে **O(1) গড়** insert, search আর
> delete দেয়। তুমি hash function লিখবে, C-তে নিজে hash map আর set বানাবে (chaining আর
> open addressing দিয়ে), আর collision, delete ও resizing সামলাবে। তারপর তুমি সেই
> pattern শিখবে যা hashing-কে interview আর আসল code-এ সবচেয়ে কাজের tool বানায়: frequency counting,
> complement lookup, prefix sum + map, rolling hash। শেষে দেখবে এর পরে কী আছে: Bloom
> filter, hash-flooding attack, আর embedded system-এর জন্য CRC checksum।
>
> **আনুমানিক সময়:** 1.5 সপ্তাহ
>
> **পূর্বশর্ত:** Phase 2 (modular arithmetic, bits), Phase 3 (prefix sums, sliding window), Phase 6 (linked lists)।

C-তে **কোনো built-in hash map নেই** (না `unordered_map`, না `dict`)। শেখার জন্য এটি সুখবর:
তুমি প্রতিটি লাইন নিজে লিখবে আর ঠিক বুঝবে এমন map-এর খরচ কত।

---

<a id="how-to-use-this-folder"></a>
## এই ফোল্ডার কীভাবে ব্যবহার করবে

```
phase-08-hashing/
├── README.md            <- তত্ত্ব (এই ফাইল), Mermaid diagram সহ
├── examples/            <- 18টি উদাহরণ প্রোগ্রাম
├── problems/
│   └── PROBLEMS.md      <- ইঙ্গিতসহ 38টি সমস্যা
├── solutions/           <- 38টি সমাধান + hmap.h (একটি পুনর্ব্যবহারযোগ্য hash map), সব brute force দিয়ে যাচাই
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## সূচিপত্র

**অংশ A — Hash table কীভাবে কাজ করে**
1. [Hashing কী?](#1-what-is-hashing)
2. [Direct addressing: নিখুঁত table](#2-direct-addressing)
3. [Hash function](#3-hash-functions)
4. [Collision এড়ানো অসম্ভব](#4-collisions-are-unavoidable)
5. [Separate chaining](#5-separate-chaining)
6. [Open addressing: linear probing](#6-linear-probing)
7. [Delete করা: tombstone](#7-tombstones)
8. [Quadratic probing আর double hashing](#8-quadratic-and-double-hashing)
9. [Load factor আর rehashing](#9-load-factor-and-rehashing)
10. [Chaining নাকি open addressing?](#10-chaining-or-open-addressing)
11. [String key আর composite key](#11-string-and-composite-keys)

**অংশ B — Pattern**

12. [Frequency counting](#12-frequency-counting)
13. [Complement lookup (Two Sum)](#13-complement-lookup)
14. [Prefix sum + hash map](#14-prefix-sum-and-hash-map)
15. [Hash-set কৌশল](#15-hash-set-tricks)
16. [Rolling hash আর Rabin-Karp](#16-rolling-hash)

**অংশ C — Basic table-এর বাইরে**

17. [Bloom filter](#17-bloom-filters)
18. [Hash flooding আর seeded hash](#18-hash-flooding)
19. [Checksum আর CRC-32 (embedded)](#19-checksums-and-crc)
20. [Cryptographic hash](#20-cryptographic-hashes)
21. [Hashing বনাম sorting বনাম tree](#21-hashing-vs-sorting-vs-trees)
22. [সারসংক্ষেপ আর সাধারণ bug](#22-summary-and-common-bugs)
23. [Phase 8 চেকলিস্ট](#23-phase-8-checklist)

---

# অংশ A — Hash table কীভাবে কাজ করে

<a id="1-what-is-hashing"></a>
## 1. Hashing কী?

> **Hashing** একটি key (সংখ্যা, নাম, জোড়া)-কে অ্যারে **index**-এ বদলায়, যাতে তুমি
> খোঁজার বদলে সরাসরি সেখানে লাফ দিতে পারো যেখানে key-এর ডেটা রাখা।

> 🏠 **বাস্তব জীবনের উদাহরণ:** তোমার ফোনের contacts app। তুমি "Rahul" টাইপ করো আর তার নম্বর
> সঙ্গে সঙ্গে আসে, তোমার 50টি contact থাকুক বা 5000। School register-ও এভাবেই কাজ করে: roll number 23
> মানে সারি 23, তাই শিক্ষক 1 থেকে 22 সারি না পড়ে সরাসরি সেখানে যান।

```mermaid
flowchart LR
    K["key<br/>&quot;Rahul&quot;"] --> H["hash function<br/>h(key)"]
    H --> N["বড় সংখ্যা<br/>2918374651"]
    N --> M["mod table size<br/>2918374651 % 16"]
    M --> I["index 11"]
    I --> T["table[11]<br/>Rahul → 98xxxxxx10"]
```

| অপারেশন | Unsorted অ্যারে | Sorted অ্যারে | Hash table (গড়) |
|-----------|----------------|--------------|----------------------|
| search | O(n) | O(log n) | **O(1)** |
| insert | O(1) | O(n) | **O(1)** |
| delete | O(n) | O(n) | **O(1)** |
| key ক্রমে | ✗ | ✓ | ✗ (ক্রম হারিয়ে যায়) |
| worst case | O(n) | O(log n) | **O(n)** (সব key সংঘর্ষে) |

যে মূল্য দাও: **কোনো ক্রম নেই** (তুমি "ক্ষুদ্রতম key" বা "10 আর 20-এর মধ্যের key" জিজ্ঞেস করতে পারো না),
বাড়তি মেমরি, আর খারাপ worst case যদি hash দুর্বল হয় বা আক্রমণের শিকার হয় (§18)।

শব্দভান্ডার:
- **key**: যা খোঁজো (roll number, শব্দ, (x, y) বিন্দু)
- **value**: যা এর সাথে রাখো (নাম, গণনা, index)। **set** শুধু key রাখে; **map** key → value রাখে।
- **bucket / slot**: table অ্যারেতে একটি অবস্থান
- **m**: bucket-এর সংখ্যা; **n**: রাখা key-এর সংখ্যা
- **load factor α = n / m**: table কতটা ভরা
- **collision**: দুটি আলাদা key একই index পায়

---

## 2. Direct addressing

📄 উদাহরণ: `examples/01_direct_address.c`

Key ছোট পূর্ণসংখ্যা হলে, **key নিজেই index**: `table[key] = value`।
কোনো hash function নেই, collision নেই, আর প্রতিটি অপারেশন worst case-এ O(1)।

```c
int count[101] = {0};                 // নম্বর 0..100
for (i = 0; i < n; i++) count[marks[i]]++;
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** হোটেল reception-এর key board। Hook নম্বর 204-এ ঘর 204-এর চাবি থাকে।

তুমি এটি বহুবার ব্যবহার করেছ: অক্ষরের জন্য `count[26]` আর byte-এর জন্য `seen[256]`।
**Key-এর পরিসর ছোট হলে সবসময় এটিই বেছে নাও।**

Key space বিশাল হলে এটি ভেঙে পড়ে। দশ-অঙ্কের phone number-এর জন্য 10¹⁰ slot লাগবে
(40 GB int), যদিও তুমি মাত্র 100টি contact রাখো। Hash function সেই বিশাল key
space-কে একটি ছোট table-এ সংকুচিত করে।

---

<a id="3-hash-functions"></a>
## 3. Hash function

📄 উদাহরণ: `examples/02_hash_functions.c`, `examples/03_bad_hash_demo.c`

একটি ভালো hash function:
1. **deterministic**: একই key সবসময় একই hash দেয়
2. **দ্রুত**: প্রতি byte-এ কয়েকটি অপারেশন
3. **uniform**: key bucket-এ সমানভাবে ছড়ায়, এমনকি key নিজেরা কোনো pattern মানলেও
   (পরপর সংখ্যা, 64-এর গুণিতক, একই prefix-এর শব্দ)
4. **পুরো key-এর ওপর নির্ভর**: প্রতিটি bit বা অক্ষর ফলকে প্রভাবিত করে

**Integer hash**

| পদ্ধতি | সূত্র | মন্তব্য |
|--------|---------|-------|
| division | `k % m` | **m prime** বেছে নাও; m = 2ᵖ হলে শুধু নিচের p bit গুরুত্বপূর্ণ |
| multiplication (Knuth) | `(k * 2654435769u) >> (32 − p)` | m = 2ᵖ; 2654435769 ≈ 2³² / golden ratio |
| mixer (murmur/splitmix finaliser) | xor-shift, multiply, xor-shift, … | প্রতিটি bit এলোমেলো করে; তারপর `& (m − 1)` নিরাপদ |

**String hash**

| নাম | Loop body | মন্তব্য |
|------|-----------|-------|
| djb2 | `h = h * 33 + c` (start 5381) | চিরাচরিত, দ্রুত; নিচের bit দুর্বল |
| polynomial | `h = h * 31 + c` | Java's `String.hashCode` |
| FNV-1a | `h = (h ^ c) * 16777619` (start 2166136261) | ভালো বিস্তার, খুব সরল |
| ~~sum of chars~~ | `h += c` | ❌ প্রতিটি anagram সংঘর্ষ করে, আর পরিসর খুব ছোট |

উদাহরণ 02 চালালে যা দেখায়:

```
k%64 on multiples of 64       : spread   403200.0  (all keys in bucket 0!)
djb2   on "user0..user6399": spread     2459.3     <- bad with m = 64
FNV-1a on "user0..user6399": spread       16.6
djb2 % 61 (prime m)         : spread        1.1     <- the same hash is fine with a prime m
mix(djb2) % 64              : spread       56.8     <- ...or after a mixer
(a random hash gives spread about 64)
```

> ⚠️ **শিক্ষা:** `% 2ᵖ` শুধু **নিচের bit** রাখে। তোমার hash-এর নিচের bit দুর্বল হলে (djb2 আর
> polynomial hash-এর থাকে, `k`-এরও), তাহলে **prime** table size ব্যবহার করো বা আগে hash **mix** করো।
> এই phase-এর সমাধান power-of-two table (দ্রুত `& (m−1)`) একটি শক্তিশালী mixer-এর সাথে ব্যবহার করে।

---

<a id="4-collisions-are-unavoidable"></a>
## 4. Collision এড়ানো অসম্ভব

Bucket-এর চেয়ে বেশি সম্ভাব্য key থাকলে (বাস্তবে সবসময় সত্য), দুটি key-কে একটি bucket **ভাগ করতেই হবে**।
এটি **pigeonhole principle**।

Collision তোমার ধারণার চেয়ে অনেক আগে আসে। এটি **birthday paradox**: মাত্র 23 জনের
ঘরে 50%-এর বেশি সম্ভাবনা যে দুজনের জন্মদিন এক, যদিও 365 দিন আছে।
সাধারণভাবে প্রায় **√m**-টি key-এর পরে collision সম্ভাব্য। 1,000,000 slot-এর table-এ
সম্ভবত মাত্র প্রায় 1,200 key-এর পরেই collision হবে।

তাই প্রতিটি hash table-এর একটি **collision strategy** দরকার। দুটি পরিবার আছে:

```mermaid
flowchart TD
    C["দুটি key, একই index"] --> A["SEPARATE CHAINING<br/>প্রতিটি bucket একটি linked list রাখে"]
    C --> B["OPEN ADDRESSING<br/>একই অ্যারেতে অন্য ফাঁকা slot খোঁজো"]
    B --> B1["linear probing<br/>i, i+1, i+2 ..."]
    B --> B2["quadratic probing<br/>i, i+1, i+4, i+9 ..."]
    B --> B3["double hashing<br/>i, i+s, i+2s ... যেখানে s = h2(key)"]
```

---

## 5. Separate chaining

📄 উদাহরণ: `examples/04_separate_chaining.c`

প্রতিটি bucket একটি **linked list** (Phase 6)-এর head, আর সংঘর্ষী key list ভাগ করে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** লাইব্রেরি যেখানে প্রতিটি অক্ষরের একটি তাক। "S" দিয়ে শুরু সব লেখক S তাক ভাগ করে।
> বই খুঁজতে তুমি সরাসরি সঠিক তাকে যাও আর শুধু সেই একটি তাক দেখো।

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
typedef struct { Node **b; int m, n; } Map;       // b = m-টি list head-এর অ্যারে

put(k, v): i = h(k) % m; scan list i; update if found, else insert at the head
get(k)   : scan list h(k) % m
del(k)   : walk with Node **link and unlink (Phase 6 trick, no special case for the head)
```

- গড় chain দৈর্ঘ্য α = n/m, তাই প্রতিটি অপারেশনের খরচ **O(1 + α)**।
- যেকোনো load factor-এ চলে, α > 1-এও (শুধু ধীর হয়)।
- Delete সহজ আর পরিষ্কার।
- প্রতিটি node একটি `malloc` নেয় আর node মেমরিতে ছড়িয়ে থাকে, তাই cache miss হয়।

---

## 6. Linear probing

📄 উদাহরণ: `examples/05_linear_probing.c`

**Open addressing** প্রতিটি entry একটি অ্যারের ভেতরেই রাখে। Slot `i` ভরা থাকলে `i+1` চেষ্টা করো, তারপর `i+2`,
এভাবে চলো, শেষে ঘুরে এসে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** নম্বরযুক্ত parking spot-এর একটি সারি। তোমার spot ভরা থাকলে পরের ফাঁকায় park করো।
> পরে গাড়ি খুঁজতে নিজের spot থেকে শুরু করে সামনে হাঁটো যতক্ষণ না পাও, বা
> কোনো **ফাঁকা** spot আসে (তখন সেটি সেখানে নেই)।

```mermaid
flowchart TD
    S["key k insert করো"] --> H["i = h(k) & (cap - 1)"]
    H --> Q{"slot i"}
    Q -- "EMPTY বা TOMBSTONE" --> P["k এখানে রাখো<br/>শেষ"]
    Q -- "আগে থেকেই k আছে" --> U["value update করো<br/>শেষ"]
    Q -- "অন্য key আছে" --> N["i = (i + 1) & (cap - 1)"]
    N --> Q
```

cap = 8 আর যেসব key-এর home slot 3, 3, 4 তাদের নিয়ে উদাহরণ:

```
insert A (home 3):  [ . . . A . . . . ]
insert B (home 3):  [ . . . A B . . . ]   3 ভরা -> 4
insert C (home 4):  [ . . . A B C . . ]   4 ভরা -> 5
```

**সুবিধা:** একটি অ্যারে, কোনো malloc নেই, আর পাশের slot একই cache line-এ, তাই বাস্তবে
খুব দ্রুত। বেশিরভাগ production table এর কোনো না কোনো রূপ ব্যবহার করে।

**অসুবিধা:** **primary clustering**। ভরা slot-এর run বাড়ে আর জোড়া লাগে, আর run-এ পড়া সবকিছুকে
তার শেষ পর্যন্ত হাঁটতে হয়। α ≤ 0.5–0.7 রাখো। Table কখনো 100%-এর বেশি ভরা হতে পারে না।

---

<a id="7-tombstones"></a>
## 7. Tombstone

Open-addressing table থেকে delete-এ সাবধানতা দরকার। ধরো তুমি A-র slot EMPTY mark করে delete করলে:

```
আগে:  [ . . . A B C . . ]      B-র home 3, তাই search(B) 3 (A), তারপর 4 (B) দেখে ✓
A খালি করে delete:  [ . . . . B C . . ]
search(B): slot 3 EMPTY -> "পাওয়া যায়নি"   ❌ ভুল — B ঠিক 4-এ আছে
```

সমাধান: delete করা slot-কে **TOMBSTONE** mark করো ("এখানে কেউ ছিল"):
- **search** tombstone *পেরিয়ে* চলে আর শুধু EMPTY-তে থামে
- **insert** tombstone *পুনরায় ব্যবহার* করতে পারে

```mermaid
flowchart TD
    S["key k search করো"] --> H["i = h(k)"]
    H --> Q{"slot i-এর অবস্থা"}
    Q -- EMPTY --> NF["পাওয়া যায়নি"]
    Q -- "FULL আর key == k" --> F["পাওয়া গেছে"]
    Q -- "TOMBSTONE, বা অন্য key-সহ FULL" --> N["i = i + 1 (wrap)"]
    N --> Q
```

সময়ের সাথে tombstone জমে আর search লম্বা করে। এগুলো গোনো, আর যখন
**used + tombstones** খুব বেশি হয়, table **আবার বানাও**। শুধু জীবিত key আবার insert করলে প্রতিটি
tombstone পরিষ্কার হয়। উদাহরণ 05-এ table বাড়ে যদি সত্যিই জীবিত key-তে ভরা থাকে, আর
বেশিরভাগ tombstone হলে **একই আকারে** আবার তৈরি হয়।

> 💡 Probe loop সবসময় শেষ হয় কারণ table কখনো FULL+TOMB slot-এ 100% ভরে না:
> rebuild নিয়ম অন্তত অর্ধেক slot EMPTY রাখে।

---

<a id="8-quadratic-and-double-hashing"></a>
## 8. Quadratic আর double hashing

📄 উদাহরণ: `examples/06_probing_compare.c`

| Strategy | j-তম probe | কী ঠিক করে |
|----------|-----------|-------|
| linear | `h + j` | — (primary clustering) |
| quadratic | `h + j²` | primary clustering। একই home-এর key তবুও একই পথ মানে ("secondary clustering")। Prime table-এ ফাঁকা slot পাওয়ার নিশ্চয়তা শুধু α ≤ 0.5 পর্যন্ত। |
| double hashing | `h1 + j·h2(k)` | দুই ধরনের clustering। `h2(k)` কখনো 0 হবে না, আর m-এর সাথে coprime হতে হবে: prime m নাও, বা বিজোড় step-সহ m = 2ᵖ। |

সফল search-এ মাপা গড় probe (10007 slot-এর table):

```
load   linear  quadratic  double   | theory linear  double
0.25     1.16       1.15    1.16   |          1.17    1.15
0.50     1.50       1.42    1.39   |          1.50    1.39
0.75     2.42       1.96    1.86   |          2.50    1.85
0.90     4.96       2.75    2.59   |          5.50    2.56
```

α = 0.5-এ দুই strategy প্রায় সমান, কিন্তু table ভরলে linear probing ভেঙে পড়ে।
**নিয়ম:** linear probing-এ α ≤ 0.5 থেকে 0.7 রাখো আর আগেভাগে resize করো।

---

<a id="9-load-factor-and-rehashing"></a>
## 9. Load factor আর rehashing

📄 উদাহরণ: `examples/09_rehash_growth.c`

n বাড়লে chain লম্বা হয় (বা probe run লম্বা হয়)। তাই α কোনো সীমা পেরোলে
(chaining: প্রায় 1; open addressing: প্রায় 0.5–0.7):
1. **দ্বিগুণ** bucket-এর table allocate করো
2. **প্রতিটি key আবার insert করো**। এটি দরকার কারণ index m-এর ওপর নির্ভর, তাই `h(k) % m` বদলায়।
3. পুরোনো table free করো

```mermaid
flowchart LR
    A["insert"] --> B{"n / m > সীমা?"}
    B -- না --> C["শেষ, O(1)"]
    B -- হ্যাঁ --> D["নতুন table, 2m bucket"]
    D --> E["সব n key আবার insert<br/>এবার O(n)"]
    E --> F["পুরোনো table free"]
    F --> C
```

একটি insert O(n) নিতে পারে, কিন্তু এটি Phase 1-এর dynamic অ্যারের মতো। দ্বিগুণ করলে resize কম হয়,
তাই N-টি insert-এর মোট কাজ 2N move-এর কম। প্রতি insert-এ এটি **O(1) amortised**।
উদাহরণ 09 100,000 insert-এ প্রতি insert-এ 1.31 move মাপে।

> 🏠 **বাস্তব জীবনের উদাহরণ:** একটি বাড়ন্ত দোকান যা প্রতিবার ভরলে **দ্বিগুণ** বড় দোকানে চলে যায়।
> প্রতিটি স্থানান্তর বড় কাজ, কিন্তু স্থানান্তরের মধ্যে ব্যবধান বাড়তে থাকে।

> 💡 n আগে থেকে জানলে (প্রায়ই জানো: "n-টি সংখ্যা দেওয়া"), table একবার
> প্রায় 2n-এর বানাও আর **কখনো rehash কোরো না**। এই phase-এর বেশিরভাগ সমাধান ঠিক এটাই করে।

---

<a id="10-chaining-or-open-addressing"></a>
## 10. Chaining নাকি open addressing?

| | Separate chaining | Open addressing (linear probing) |
|--|-------------------|-------------------------------|
| মেমরি | অ্যারে + প্রতি key-তে একটি node | একটি flat অ্যারে |
| বাস্তবে গতি | ধীর (pointer chasing) | দ্রুত (cache friendly) |
| load factor | 1-এর ওপরেও ঠিক | ≤ 0.5–0.7 রাখো |
| delete | সহজ unlink | tombstone |
| খারাপ hash | লম্বা chain | বিশাল cluster, আরও খারাপ |
| কখন ব্যবহার | বড় বা পরিবর্তনশীল মান, ঘনঘন delete, সরল code | ছোট key (int, pointer), গতি জরুরি, **embedded** (malloc নেই) |

> 🔧 **Embedded টিপ:** static অ্যারেতে fixed-size open-addressing table (power-of-two ক্ষমতা
> আর `malloc` ছাড়া) firmware-এ CAN ID, Modbus register number বা sensor ID-কে handler-এ map করার প্রচলিত উপায়।

`solutions/hmap.h`-এর পুনর্ব্যবহারযোগ্য map হলো linear probing-সহ open addressing:
key `long long`, value `long long`, tombstone আছে, আর এটি নিজে থেকে বাড়ে।
এটি পড়ো। এটি ছোট আর এই অংশের সবকিছু ব্যবহার করে।

---

<a id="11-string-and-composite-keys"></a>
## 11. String আর composite key

📄 উদাহরণ: `examples/07_string_map_word_count.c`, `examples/15_composite_keys.c`

**String key**
- `strcmp` দিয়ে তুলনা করো, কখনো `==` দিয়ে নয়। `==` pointer তুলনা করে, text নয়।
- Map-কে প্রতিটি key-এর **নিজস্ব copy রাখতে** হবে (`malloc` + `memcpy`)। Caller-এর buffer পরের শব্দের জন্য
  আবার ব্যবহার হবে। Map free করার সময় সেই copy free করো।
- `strdup` POSIX, C11 নয়। নিজের 3-লাইনের `dupstr` লেখো।

**Composite key**, যেমন (x, y), (row, col, value) বা একটি struct:

```c
// (a) একটি 64-bit integer-এ PACK করো: নির্ভুল, তারপর সেই integer hash করো
uint64_t key = ((uint64_t)(uint32_t)x << 32) | (uint32_t)y;

// (b) field-এর hash COMBINE করো (boost::hash_combine)
h = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
```

| খারাপ ধারণা | কেন |
|----------|-----|
| `x + y` | (1,2), (2,1) আর (0,3) সব সংঘর্ষ করে। 100×100 grid 4096-এর মধ্যে মাত্র 199টি bucket ব্যবহার করেছে। |
| `x ^ y` | প্রতিটি (x, x) 0 দেয়। এটি মাত্র 128টি bucket ব্যবহার করেছে। |
| struct-এর raw byte hash করা | **padding byte** আবর্জনা, তাই সমান struct আলাদা hash দেয়। Field ধরে ধরে hash করো। |

---

# অংশ B — Pattern

এই পাঁচটি pattern বেশিরভাগ hashing সমস্যা ঢাকে। এগুলো চিনতে শেখো।

```mermaid
flowchart TD
    P["সমস্যায় লেখা..."] --> A{"কতবার /<br/>একই অক্ষর / duplicate?"}
    A -- হ্যাঁ --> A1["FREQUENCY COUNT<br/>count[] বা map key → count"]
    P --> B{"জোড়া যার sum / difference = target?"}
    B -- হ্যাঁ --> B1["COMPLEMENT LOOKUP<br/>seen map: value → index"]
    P --> C{"subarray যার sum / balance = k?"}
    C -- হ্যাঁ --> C1["PREFIX SUM + MAP<br/>prefix value → count বা প্রথম index"]
    P --> D{"x কি আছে? / দীর্ঘতম run?"}
    D -- হ্যাঁ --> D1["HASH SET"]
    P --> E{"substring দ্রুত তুলনা করতে হবে?"}
    E -- হ্যাঁ --> E1["ROLLING HASH"]
```

## 12. Frequency counting

📄 উদাহরণ: `examples/11_frequency_patterns.c`

প্রতিটি জিনিস কতবার আসে গোনো, তারপর গণনা থেকে প্রশ্নের উত্তর দাও।

| প্রশ্ন | গোনার কৌশল |
|----------|----------------|
| দুটি স্ট্রিং কি anagram? | a-এর প্রতিটি char-এ +1, b-এর প্রতিটি char-এ −1; সব গণনা শূন্য হতে হবে |
| প্রথম অপুনরাবৃত্ত অক্ষর | pass 1 গোনে, pass 2 প্রথম count == 1 খোঁজে |
| সবচেয়ে বেশি আসা উপাদান | map value → count, সর্বোচ্চ track করো |
| anagram group করো | key = sorted শব্দ (বা 26টি গণনা) → শব্দের list |
| top-k frequent | গোনো, তারপর count দিয়ে bucket করো (count ≤ n) |

> 🏠 **বাস্তব জীবনের উদাহরণ:** booth-এ ভোট গোনা। প্রতিটি প্রার্থীর একটি লাইনের tally sheet থাকে,
> আর প্রতিবার নাম এলে তুমি একটি দাগ যোগ করো।

ছোট হাতের অক্ষরের জন্য `int count[26]` **নিজেই** একটি hash table (direct addressing, §2)।
আসল map ব্যবহার করো শুধু মান বড় বা অজানা হলে।

---

## 13. Complement lookup

📄 উদাহরণ: `examples/12_two_sum.c`

**Two Sum:** i < j খোঁজো যেখানে `a[i] + a[j] == target`।

```mermaid
flowchart TD
    S["for j = 0 .. n-1"] --> N["need = target - a[j]"]
    N --> Q{"need কি map-এ আছে?"}
    Q -- হ্যাঁ --> F["উত্তর: (map[need], j)"]
    Q -- না --> P["map[a[j]] = j"]
    P --> S
```

এটি এক pass আর গড়ে O(n), দুটি loop-এর O(n²)-এর তুলনায়।
ক্রম গুরুত্বপূর্ণ: **আগে lookup, তারপর insert**, যাতে কোনো উপাদান নিজের সাথে জোড়া না বানায়।

> 🏠 **বাস্তব জীবনের উদাহরণ:** পার্টিতে এমন লোকদের জোড়া বানানো যাদের বয়স মিলিয়ে 50। কেউ এলে
> সে আগে board-এ "50 − আমার বয়স" দেখে, তারপরই নিজের বয়স লেখে।

ভিন্নরূপ: sum k-এর সব জোড়া গোনো (প্রতিবার গণনায় `map[need]` যোগ করো), difference k-এর জোড়া,
আর চারটি অ্যারে (A+B+C+D = 0: সব A+B sum map-এ রাখো, তারপর −(C+D) lookup করো)।

> ⚠️ `target − a[j]` `long long`-এ বের করো। INT_MAX-এর কাছে `int` মানে এটি overflow করে।

---

<a id="14-prefix-sum-and-hash-map"></a>
## 14. Prefix sum আর hash map

📄 উদাহরণ: `examples/13_prefix_sum_hash.c`

ধরো `P` চলতি যোগফল। Subarray `a[l..r]`-এর যোগফল `P[r+1] − P[l]`।
"যোগফল k-এর সমান" হয়ে যায় "**আমি কি prefix মান P − k আগে দেখেছি?**"

```mermaid
flowchart TD
    I["map = { 0 : 1 }  (ফাঁকা prefix)<br/>P = 0, ans = 0"] --> L["প্রতিটি x-এর জন্য"]
    L --> A["P = P + x"]
    A --> B["ans = ans + map[P - k]"]
    B --> C["map[P] = map[P] + 1"]
    C --> L
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** ব্যাংক পাসবই। দুটি entry-র মধ্যে যা খরচ করেছ তা তখনকার balance
> বিয়োগ এখনকার balance। "আমি কি কখনো দুটি entry-র মধ্যে ঠিক ₹500 খরচ করেছি?" জানতে জিজ্ঞেস করো
> "আমি কি (current + 500)-এর balance আগে দেখেছি?"

এটি **ঋণাত্মক সংখ্যায়** চলে, যা sliding window (Phase 3) সামলাতে পারে না।
কিছু প্রচলিত ভিন্নরূপ:

| সমস্যা | Map-এ কী রাখবে |
|---------|------------------|
| যোগফল k-এর subarray গোনো | prefix → **count** |
| যোগফল k-এর দীর্ঘতম subarray | prefix → **প্রথম index** (কখনো overwrite কোরো না) |
| 0 আর 1-এর সমান সংখ্যা | 0-কে −1 ধরো, তখন এটি "যোগফল 0" হয় |
| k দিয়ে বিভাজ্য যোগফল | prefix **mod k** → count (ঋণাত্মক mod `((p % k) + k) % k` দিয়ে ঠিক করো) |

---

<a id="15-hash-set-tricks"></a>
## 15. Hash-set কৌশল

📄 উদাহরণ: `examples/08_hash_set_ops.c`, `examples/14_longest_consecutive.c`

- দুটি অ্যারের **union, intersection আর difference** O(n·m)-এর বদলে O(n + m) নেয়।
- **Duplicate সরাও কিন্তু ক্রম রাখো**: x output করো শুধু `add(x)` নতুন বললে।
- O(n)-এ **দীর্ঘতম পরপর sequence**: সবকিছু একটি set-এ রাখো। x run **শুরু** করে শুধু যখন
  x − 1 নেই; প্রতিটি start থেকে x+1, x+2, এভাবে চলো। প্রতিটি সংখ্যা সর্বোচ্চ দুবার দেখা হয়।
- **দূরত্ব k-এর মধ্যে duplicate**: শেষ k-টি উপাদানের set রাখো (set-এর ওপর sliding window)।

```
[100, 4, 200, 1, 3, 2]   set = {100, 4, 200, 1, 3, 2}
1   : 0 নেই  -> start, 2,3,4 চলো  -> দৈর্ঘ্য 4
100 : 99 নেই -> start, দৈর্ঘ্য 1
4   : 3 আছে  -> বাদ (start নয়)
```

---

## 16. Rolling hash

📄 উদাহরণ: `examples/10_rabin_karp.c`

দৈর্ঘ্য m-এর অনেক substring দ্রুত তুলনা করতে প্রতিটি window-কে base B-তে একটি সংখ্যা ধরো, mod M:

```
H(s[i..i+m-1]) = s[i]·B^(m-1) + s[i+1]·B^(m-2) + ... + s[i+m-1]      (mod M)
ডানে সরাও:   H' = (H − s[i]·B^(m-1)) · B + s[i+m]                   O(1)
```

```mermaid
flowchart LR
    W1["window a b c<br/>H"] -- "'a'·B² সরাও" --> X["b c"]
    X -- "× B" --> Y["b c _"]
    Y -- "+ 'd'" --> W2["window b c d<br/>H'"]
```

> 🏠 **বাস্তব জীবনের উদাহরণ:** গত 7 দিনের বৃষ্টির চলতি যোগফল। প্রতিদিন সকালে তুমি আজকের
> বৃষ্টি যোগ করো আর window ছেড়ে যাওয়া দিন বিয়োগ করো। কখনো সব 7 দিন আবার যোগ করো না।

**Rabin-Karp:** pattern-এর hash বের করো, তারপর text-এর ওপর সরাও। যেখানে hash মেলে,
**আসল অক্ষর তুলনা করো**, কারণ collision সম্ভব। উত্তর সবসময় সঠিক,
আর প্রত্যাশিত সময় O(n + m)। উদাহরণ 10 M = 13 দিয়ে চলে আর তবুও সঠিক উত্তর দেয়
(11,152টি ভুয়া alarm-সহ যা তুলনা বাতিল করে)।

**Rolling hash-এর নিয়ম**
- বড় prime M নাও (10⁹+7 বা 2⁶¹−1)। গণনা `uint64_t`-তে করো, আর শুধু 2³²-এর ছোট সংখ্যা গুণ করো।
- বিয়োগের সময় আগে M যোগ করো যাতে ফল অ-ঋণাত্মক থাকে: `(H + M − x % M) % M`।
- "তুলনা ছাড়া hash-এ ভরসা" ধরনের ব্যবহারে (§ সমস্যা 24–25) **দুটি আলাদা modulus** নাও (double hash)
  যাতে collision-এর সম্ভাবনা অকল্পনীয়ভাবে কম হয়।

এটি এগুলোও চালায়: দীর্ঘতম পুনরাবৃত্ত substring (দৈর্ঘ্যে binary search + window hash-এর set),
plagiarism detection, আর `rsync`।

---

# অংশ C — Basic table-এর বাইরে

<a id="17-bloom-filters"></a>
## 17. Bloom filter

📄 উদাহরণ: `examples/16_bloom_filter.c`

**Bloom filter** হলো একটি bit অ্যারে আর k-টি hash function।
- `add(x)`: bit h₁(x), …, hₖ(x) set করো
- `maybe_contains(x)`: হ্যাঁ বলো শুধু **সব** k-টি bit set থাকলে

```mermaid
flowchart LR
    X["add(&quot;cat&quot;)"] --> H1["h1 → bit 2"]
    X --> H2["h2 → bit 7"]
    X --> H3["h3 → bit 11"]
    Q["query(&quot;dog&quot;)"] --> G1["h1 → bit 2 ✓"]
    Q --> G2["h2 → bit 5 ✗"]
    G2 --> R["নিশ্চিতভাবে নেই"]
```

- "**না**" সবসময় সঠিক; কোনো false negative নেই।
- "**হ্যাঁ**" ভুল হতে পারে (false positive)। সম্ভাবনা প্রায় (1 − e^(−kn/m))^k।
- এটি খুব ছোট। মাপা: k = 7-এ প্রতি key-তে 10 bit 12.5 KB ব্যবহার করে 0.87% false-positive rate দেয়,
  যেখানে শুধু key রাখতে 80 KB লাগে।
- Delete করা যায় না (counting Bloom filter পারে)।

> 🏠 **বাস্তব জীবনের উদাহরণ:** একজন bouncer যে প্রতিটি নিষিদ্ধ ব্যক্তির জন্য শুধু "লম্বা, লাল শার্ট, চশমা" মনে রাখে।
> সে কোনো নির্দোষকে আটকাতে পারে যে কাকতালীয়ভাবে মেলে, কিন্তু কখনো নিষিদ্ধ কাউকে ঢুকতে দেয় না।

আসল ব্যবহার: database (key নিশ্চিতভাবে না থাকলে disk read বাদ দাও), browser (অনিরাপদ URL-এর list),
আর networking। উদাহরণ 16 k = 1, 3 আর 7 double-hashing কৌশল hᵢ = h₁ + i·h₂-সহ ব্যবহার করে।

---

## 18. Hash flooding

📄 উদাহরণ: `examples/17_hash_flooding.c`

Hash স্থির আর প্রকাশ্য হলে (`h(k) = k % 1024`), আক্রমণকারী key 0, 1024, 2048, … পাঠাতে পারে।
প্রতিটি key একই bucket-এ পড়ে, তাই n-টি insert-এর খরচ **O(n²)**:

```
plain  hash, normal keys:     185440 comparisons
plain  hash, ATTACK keys:  199990000 comparisons  (all in one bucket!)
seeded hash, ATTACK keys:     196302 comparisons
```

প্রতিরক্ষা হলো **seeded hash**: start-up-এ বাছা একটি গোপন random seed প্রতিটি hash-এ মেশাও।
Python, Rust, Go আর Linux kernel সবাই এটা করে। Firmware-এ, যেখানে key *তুমি* নিয়ন্ত্রণ করো
(register ID, sensor ID), স্থির hash ঠিক আছে।

---

<a id="19-checksums-and-crc"></a>
## 19. Checksum আর CRC

📄 উদাহরণ: `examples/18_checksums_crc32.c`

Checksum একই ভাবনা (প্রচুর ডেটা → একটি ছোট সংখ্যা) কিন্তু ভিন্ন লক্ষ্যে:
UART frame, flash image, Ethernet packet বা ZIP file-এ **ক্ষতি শনাক্ত করা**।

| পদ্ধতি | Byte-এর অদলবদল জোড়া ধরে? | দুটি byte-এ একই bit উল্টানো ধরে? | কোথায় ব্যবহৃত |
|--------|----------------------|--------------------------------|---------|
| byte-এর যোগফল | ❌ | আংশিক | পুরোনো protocol |
| byte-এর XOR | ❌ | ❌ | NMEA (GPS) sentence |
| Fletcher-16 | ✓ প্রায় সবসময় | ✓ | কিছু embedded protocol |
| **CRC-32** | ✓ | ✓ | Ethernet, ZIP, PNG, SD cards |
| CRC-16 / CRC-8 | ✓ | ✓ | Modbus RTU, CAN bus (CRC-15), sensors |

এই ফল উদাহরণ 18 থেকে (10,000টি random 64-byte frame)। CRC-32
**table-driven**: 256-entry table আর প্রতি byte-এ একটি lookup। Standard check মান হলো
`CRC32("123456789") = 0xCBF43926`.

> ⚠️ CRC **নিরাপত্তা নয়**। যে কেউ ডেটা বদলে CRC ঠিক করতে পারে।

---

<a id="20-cryptographic-hashes"></a>
## 20. Cryptographic hash

**SHA-256** আর **BLAKE3** এমনভাবে তৈরি যাতে কেউ একই hash-এর দুটি input খুঁজে না পায়, বা
প্রদত্ত hash তৈরি করা input। এগুলো password (salt আর ধীর অ্যালগরিদম যেমন
bcrypt বা Argon2-সহ), digital signature, Git commit ID, firmware-update যাচাই আর blockchain-এ ব্যবহৃত হয়।
এগুলো table hash-এর চেয়ে **অনেক ধীর**, তাই কখনো hash table-এর ভেতরে ব্যবহার কোরো না। আসল ব্যবহারে
নিজে কখনো লিখো না; microcontroller-এ mbedTLS-এর মতো যাচাইকৃত library ব্যবহার করো।

| ধরন | লক্ষ্য | উদাহরণ |
|------|------|---------|
| table hash | গতি + বিস্তার | FNV-1a, murmur, xxHash |
| checksum | দুর্ঘটনাজনিত error ধরা | CRC-32, Fletcher |
| cryptographic | ইচ্ছাকৃত আক্রমণ প্রতিরোধ | SHA-256, BLAKE3 |

---

<a id="21-hashing-vs-sorting-vs-trees"></a>
## 21. Hashing বনাম sorting বনাম tree

```mermaid
flowchart TD
    Q{"তোমার কী দরকার?"} -- "শুধু exact lookup:<br/>x কি আছে? x-এর গণনা?" --> H["HASH TABLE<br/>O(1) গড়"]
    Q -- "ক্রম: min, max, range,<br/>পরের বড় key" --> T["BALANCED BST (Phase 9)<br/>বা SORTED ARRAY + binary search"]
    Q -- "ডেটা স্থির, অনেক query,<br/>কম মেমরি" --> S["একবার SORT + binary search<br/>O(log n), বাড়তি মেমরি নেই"]
    Q -- "ছোট integer key" --> D["DIRECT ARRAY<br/>count[k]"]
```

| প্রয়োজন | সেরা বিকল্প |
|------|-------------|
| "x কি আছে", গণনা, grouping | hash table |
| sorted ক্রম, k-তম ক্ষুদ্রতম, range query | sorting / BST |
| নিশ্চিত worst case (real-time, safety-critical) | BST বা sorted অ্যারে। Hash table-এর worst case O(n)। |
| key 0..K যেখানে K ছোট | direct অ্যারে |

---

<a id="22-summary-and-common-bugs"></a>
## 22. সারসংক্ষেপ আর সাধারণ bug

| Structure | Search | Insert | Delete | ক্রমে? |
|-----------|--------|--------|--------|----------|
| direct অ্যারে | O(1) | O(1) | O(1) | key অনুযায়ী |
| chaining table | O(1) avg, O(n) worst | O(1) avg | O(1) avg | ✗ |
| open addressing | O(1) avg, O(n) worst | O(1) amortised | tombstone-সহ O(1) | ✗ |
| Bloom filter | O(k), ভুল হ্যাঁ বলতে পারে | O(k) | ✗ | ✗ |

| Bug | সমাধান |
|-----|-----|
| string key `==` দিয়ে তুলনা | `strcmp` ব্যবহার করো |
| caller-এর pointer string key হিসেবে রাখা | string copy করো (`dupstr`) আর পরে free করো |
| open addressing-এ delete-এ slot খালি করা | **tombstone** ব্যবহার করো |
| অসীম probe loop | table কখনো পুরো ভরতে দিও না; আগেভাগে resize করো |
| ঋণাত্মক k-তে `k % m` (C ঋণাত্মক ফল দেয়) | unsigned সংস্করণ hash করো: `(uint32_t)k` |
| দুর্বল hash-এ power-of-two m | prime m, বা mixer ব্যবহার করো |
| prefix-sum counting-এ `map[0] = 1` ভুলে যাওয়া | ফাঁকা prefix-ও গণ্য |
| longest-subarray সমস্যায় "প্রথম index" overwrite করা | key নতুন হলেই রাখো |
| `target − x`-এর int overflow | `long long` ব্যবহার করো |
| output-এর জন্য hash ক্রমে ভরসা | hash ক্রম এলোমেলো; ক্রম দরকার হলে sort করো |
| তুলনা ছাড়া rolling hash-এ ভরসা | অক্ষর তুলনা করো, বা double hash ব্যবহার করো |

---

<a id="23-phase-8-checklist"></a>
## 23. Phase 8 চেকলিস্ট

- [ ] Hashing, load factor আর collision ব্যাখ্যা করো, আর collision কেন আগে আসে (birthday paradox)
- [ ] Key-এর পরিসর ছোট হলে direct-address অ্যারে ব্যবহার করো
- [ ] Integer hash (division, multiplicative, mixer) আর string hash (djb2, FNV-1a) লেখো
- [ ] ব্যাখ্যা করো দুর্বল hash-এ `% 2ᵖ` কেন গুচ্ছ বানায়, আর ঠিক করো
- [ ] put/get/delete আর rehashing-সহ chaining hash map বানাও
- [ ] Tombstone আর rebuild নিয়ম-সহ linear-probing table বানাও
- [ ] Linear, quadratic আর double hashing তুলনা করো, আর জানো প্রতিটি কখন ব্যর্থ হতে পারে
- [ ] ব্যাখ্যা করো rehashing কেন O(1) amortised
- [ ] স্ট্রিং নিরাপদে hash করো (copy, strcmp, free) আর composite key (pack বা combine)
- [ ] 5টি pattern চেনো আর ব্যবহার করো: frequency, complement, prefix + map, set কৌশল, rolling hash
- [ ] Bloom filter, hash flooding, CRC বনাম cryptographic hash ব্যাখ্যা করো
- [ ] `problems/PROBLEMS.md`-এর 38টির মধ্যে অন্তত 30টি সমাধান করো

**পরবর্তী:** Phase 9 — Trees (BST, AVL, heap, trie, segment tree, Fenwick)।
