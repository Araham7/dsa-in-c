# Phase 8 — Hashing

> **इस phase का लक्ष्य:** समझें कि hash table कैसे **O(1) औसत** insert, search और
> delete देता है। आप hash functions लिखेंगे, C में ख़ुद hash maps और sets बनाएँगे (chaining और
> open addressing के साथ), और collisions, deletes और resizing सँभालेंगे। फिर आप वे
> patterns सीखेंगे जो hashing को interviews और असली code में सबसे उपयोगी tool बनाते हैं: frequency counting,
> complement lookup, prefix sum + map, rolling hash। अंत में, आप देखेंगे आगे क्या है: Bloom
> filters, hash-flooding attacks, और embedded systems के लिए CRC checksums।
>
> **अनुमानित समय:** 1.5 सप्ताह
>
> **पूर्वापेक्षाएँ:** Phase 2 (modular arithmetic, bits), Phase 3 (prefix sums, sliding window), Phase 6 (linked lists)।

C में **कोई built-in hash map नहीं** है (न `unordered_map`, न `dict`)। सीखने के लिए यह अच्छी ख़बर है:
आप हर लाइन ख़ुद लिखेंगे और ठीक समझेंगे कि ऐसा map कितना महँगा है।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-08-hashing/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान + hmap.h (एक पुन: प्रयोज्य hash map), सब brute force से जाँचे गए
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — Hash table कैसे काम करता है**
1. [Hashing क्या है?](#1-what-is-hashing)
2. [Direct addressing: perfect table](#2-direct-addressing)
3. [Hash functions](#3-hash-functions)
4. [Collisions से बचना असंभव है](#4-collisions-are-unavoidable)
5. [Separate chaining](#5-separate-chaining)
6. [Open addressing: linear probing](#6-linear-probing)
7. [Delete करना: tombstones](#7-tombstones)
8. [Quadratic probing और double hashing](#8-quadratic-and-double-hashing)
9. [Load factor और rehashing](#9-load-factor-and-rehashing)
10. [Chaining या open addressing?](#10-chaining-or-open-addressing)
11. [String keys और composite keys](#11-string-and-composite-keys)

**भाग B — Patterns**

12. [Frequency counting](#12-frequency-counting)
13. [Complement lookup (Two Sum)](#13-complement-lookup)
14. [Prefix sum + hash map](#14-prefix-sum-and-hash-map)
15. [Hash-set तरकीबें](#15-hash-set-tricks)
16. [Rolling hash और Rabin-Karp](#16-rolling-hash)

**भाग C — Basic table से आगे**

17. [Bloom filters](#17-bloom-filters)
18. [Hash flooding और seeded hashes](#18-hash-flooding)
19. [Checksums और CRC-32 (embedded)](#19-checksums-and-crc)
20. [Cryptographic hashes](#20-cryptographic-hashes)
21. [Hashing बनाम sorting बनाम trees](#21-hashing-vs-sorting-vs-trees)
22. [सारांश और आम bugs](#22-summary-and-common-bugs)
23. [Phase 8 चेकलिस्ट](#23-phase-8-checklist)

---

# भाग A — Hash table कैसे काम करता है

<a id="1-what-is-hashing"></a>
## 1. Hashing क्या है?

> **Hashing** एक key (संख्या, नाम, जोड़ी) को ऐरे **index** में बदलता है, ताकि आप
> सीधे वहाँ कूद सकें जहाँ key का डेटा रखा है, उसे खोजने की बजाय।

> 🏠 **असल ज़िंदगी का उदाहरण:** आपके फ़ोन का contacts app। आप "Rahul" टाइप करते हैं और उसका नंबर
> तुरंत आ जाता है, चाहे आपके 50 contacts हों या 5000। School register भी ऐसे ही काम करता है: roll number 23
> मतलब पंक्ति 23, तो शिक्षक पंक्तियाँ 1 से 22 पढ़े बिना सीधे वहाँ जाते हैं।

```mermaid
flowchart LR
    K["key<br/>&quot;Rahul&quot;"] --> H["hash function<br/>h(key)"]
    H --> N["बड़ी संख्या<br/>2918374651"]
    N --> M["mod table size<br/>2918374651 % 16"]
    M --> I["index 11"]
    I --> T["table[11]<br/>Rahul → 98xxxxxx10"]
```

| ऑपरेशन | Unsorted ऐरे | Sorted ऐरे | Hash table (औसत) |
|-----------|----------------|--------------|----------------------|
| search | O(n) | O(log n) | **O(1)** |
| insert | O(1) | O(n) | **O(1)** |
| delete | O(n) | O(n) | **O(1)** |
| keys क्रम में | ✗ | ✓ | ✗ (क्रम खो जाता है) |
| worst case | O(n) | O(log n) | **O(n)** (सभी keys टकराती हैं) |

आप जो कीमत चुकाते हैं: **कोई क्रम नहीं** (आप "सबसे छोटी key" या "10 और 20 के बीच की keys" नहीं पूछ सकते),
अतिरिक्त मेमोरी, और ख़राब worst case अगर hash कमज़ोर हो या हमले में हो (§18)।

शब्दावली:
- **key**: जो आप खोजते हैं (roll number, शब्द, (x, y) बिंदु)
- **value**: जो आप उसके साथ रखते हैं (नाम, गिनती, index)। **set** सिर्फ़ keys रखता है; **map** key → value रखता है।
- **bucket / slot**: table ऐरे में एक स्थान
- **m**: buckets की संख्या; **n**: रखी गई keys की संख्या
- **load factor α = n / m**: table कितना भरा है
- **collision**: दो अलग keys को समान index मिलता है

---

## 2. Direct addressing

📄 उदाहरण: `examples/01_direct_address.c`

जब keys छोटे पूर्णांक हों, **key ख़ुद ही index है**: `table[key] = value`।
न कोई hash function है न collisions, और हर ऑपरेशन worst case में O(1) है।

```c
int count[101] = {0};                 // अंक 0..100
for (i = 0; i < n; i++) count[marks[i]]++;
```

> 🏠 **असल ज़िंदगी का उदाहरण:** होटल reception का key board। Hook नंबर 204 पर कमरा 204 की चाबी होती है।

आप इसे कई बार इस्तेमाल कर चुके हैं: अक्षरों के लिए `count[26]` और bytes के लिए `seen[256]`।
**जब key range छोटी हो तो हमेशा इसे ही चुनें।**

जब key space बहुत बड़ा हो तो यह टूट जाता है। दस-अंकों के phone numbers को 10¹⁰ slots चाहिए होंगे
(40 GB ints), भले ही आप सिर्फ़ 100 contacts रखें। Hash function उस बड़े key
space को एक छोटे table में दबाता है।

---

## 3. Hash functions

📄 उदाहरण: `examples/02_hash_functions.c`, `examples/03_bad_hash_demo.c`

एक अच्छा hash function:
1. **deterministic**: समान key हमेशा समान hash देती है
2. **तेज़**: हर byte पर कुछ ऑपरेशन
3. **uniform**: keys buckets पर बराबर फैलती हैं, तब भी जब keys ख़ुद एक pattern का पालन करें
   (लगातार संख्याएँ, 64 के गुणज, एक ही prefix वाले शब्द)
4. **पूरी key पर निर्भर**: हर bit या अक्षर परिणाम पर असर डाले

**Integer hashes**

| तरीका | सूत्र | टिप्पणी |
|--------|---------|-------|
| division | `k % m` | **m prime** चुनें; m = 2ᵖ के साथ सिर्फ़ नीचे के p bits मायने रखते हैं |
| multiplication (Knuth) | `(k * 2654435769u) >> (32 − p)` | m = 2ᵖ; 2654435769 ≈ 2³² / golden ratio |
| mixer (murmur/splitmix finaliser) | xor-shift, multiply, xor-shift, … | हर bit को फेंटता है; फिर `& (m − 1)` सुरक्षित है |

**String hashes**

| नाम | Loop body | टिप्पणी |
|------|-----------|-------|
| djb2 | `h = h * 33 + c` (start 5381) | प्रसिद्ध, तेज़; कमज़ोर नीचे के bits |
| polynomial | `h = h * 31 + c` | Java's `String.hashCode` |
| FNV-1a | `h = (h ^ c) * 16777619` (start 2166136261) | अच्छा फैलाव, बहुत सरल |
| ~~sum of chars~~ | `h += c` | ❌ हर anagram टकराता है, और range बहुत छोटी है |

उदाहरण 02 चलाने पर क्या दिखाता है:

```
k%64 on multiples of 64       : spread   403200.0  (all keys in bucket 0!)
djb2   on "user0..user6399": spread     2459.3     <- bad with m = 64
FNV-1a on "user0..user6399": spread       16.6
djb2 % 61 (prime m)         : spread        1.1     <- the same hash is fine with a prime m
mix(djb2) % 64              : spread       56.8     <- ...or after a mixer
(a random hash gives spread about 64)
```

> ⚠️ **सीख:** `% 2ᵖ` सिर्फ़ **नीचे के bits** रखता है। अगर आपके hash के नीचे के bits कमज़ोर हैं (djb2 और
> polynomial hashes के होते हैं, और `k` ख़ुद के भी), तो **prime** table size इस्तेमाल करें या पहले hash को **mix** करें।
> इस phase के समाधान power-of-two tables (तेज़ `& (m−1)`) एक मज़बूत mixer के साथ इस्तेमाल करते हैं।

---

<a id="4-collisions-are-unavoidable"></a>
## 4. Collisions से बचना असंभव है

अगर buckets से ज़्यादा संभव keys हैं (व्यवहार में हमेशा सच), तो दो keys को एक bucket **साझा करना ही पड़ेगा**।
यह **pigeonhole principle** है।

Collisions आपकी सोच से कहीं जल्दी भी आते हैं। यह **birthday paradox** है: सिर्फ़ 23 लोगों के
कमरे में, 50% से ज़्यादा संभावना है कि दो का जन्मदिन एक हो, भले ही 365 दिन हैं।
आम तौर पर, लगभग **√m** keys के बाद collision होने की संभावना है। 1,000,000 slots वाले table में
शायद सिर्फ़ लगभग 1,200 keys के बाद ही collision हो जाएगा।

इसलिए हर hash table को एक **collision strategy** चाहिए। दो परिवार हैं:

```mermaid
flowchart TD
    C["दो keys, समान index"] --> A["SEPARATE CHAINING<br/>हर bucket एक linked list रखता है"]
    C --> B["OPEN ADDRESSING<br/>उसी ऐरे में दूसरा ख़ाली slot खोजें"]
    B --> B1["linear probing<br/>i, i+1, i+2 ..."]
    B --> B2["quadratic probing<br/>i, i+1, i+4, i+9 ..."]
    B --> B3["double hashing<br/>i, i+s, i+2s ... जहाँ s = h2(key)"]
```

---

## 5. Separate chaining

📄 उदाहरण: `examples/04_separate_chaining.c`

हर bucket एक **linked list** (Phase 6) का head है, और टकराने वाली keys list साझा करती हैं।

> 🏠 **असल ज़िंदगी का उदाहरण:** library जिसमें हर अक्षर की एक shelf है। "S" से शुरू होने वाले सभी लेखक S shelf साझा करते हैं।
> किताब खोजने के लिए आप सीधे सही shelf पर जाते हैं और सिर्फ़ वही एक shelf देखते हैं।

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
typedef struct { Node **b; int m, n; } Map;       // b = m list heads का ऐरे

put(k, v): i = h(k) % m; scan list i; update if found, else insert at the head
get(k)   : scan list h(k) % m
del(k)   : walk with Node **link and unlink (Phase 6 trick, no special case for the head)
```

- औसत chain लंबाई α = n/m है, इसलिए हर ऑपरेशन की लागत **O(1 + α)** है।
- किसी भी load factor पर चलता है, α > 1 पर भी (बस धीमा हो जाता है)।
- Delete आसान और साफ़ है।
- हर node एक `malloc` लेता है और nodes मेमोरी में बिखरे होते हैं, इसलिए cache misses होते हैं।

---

## 6. Linear probing

📄 उदाहरण: `examples/05_linear_probing.c`

**Open addressing** हर entry को एक ही ऐरे के अंदर रखता है। अगर slot `i` भरा है, तो `i+1` आज़माएँ, फिर `i+2`,
और आगे, अंत पर wrap करते हुए।

> 🏠 **असल ज़िंदगी का उदाहरण:** नंबर वाले parking spots की एक लाइन। अगर आपका spot भरा है, अगले ख़ाली में park करें।
> बाद में अपनी कार खोजने के लिए, अपने spot से शुरू करें और आगे चलें जब तक वह न मिले, या
> कोई **ख़ाली** spot न आ जाए (तब वह वहाँ नहीं है)।

```mermaid
flowchart TD
    S["key k insert करें"] --> H["i = h(k) & (cap - 1)"]
    H --> Q{"slot i"}
    Q -- "EMPTY या TOMBSTONE" --> P["k यहाँ रखें<br/>हो गया"]
    Q -- "पहले से k है" --> U["value update करें<br/>हो गया"]
    Q -- "कोई और key है" --> N["i = (i + 1) & (cap - 1)"]
    N --> Q
```

cap = 8 और ऐसी keys के साथ उदाहरण जिनका home slot 3, 3, 4 है:

```
insert A (home 3):  [ . . . A . . . . ]
insert B (home 3):  [ . . . A B . . . ]   3 भरा -> 4
insert C (home 4):  [ . . . A B C . . ]   4 भरा -> 5
```

**फ़ायदे:** एक ऐरे, कोई mallocs नहीं, और पड़ोसी slots एक ही cache line में होते हैं, इसलिए व्यवहार में
बहुत तेज़ है। ज़्यादातर production tables इसका कोई न कोई रूप इस्तेमाल करते हैं।

**नुक़सान:** **primary clustering**। भरे slots के runs बढ़ते और जुड़ते हैं, और run में गिरने वाली हर चीज़ को
उसके अंत तक चलना पड़ता है। α ≤ 0.5–0.7 रखें। Table कभी 100% से ज़्यादा भरा नहीं हो सकता।

---

## 7. Tombstones

Open-addressing table से delete करने में सावधानी चाहिए। मान लीजिए आप A को उसका slot EMPTY mark करके delete करते हैं:

```
पहले:  [ . . . A B C . . ]      B का home 3 है, इसलिए search(B) 3 (A), फिर 4 (B) देखता है ✓
A को ख़ाली करके delete:  [ . . . . B C . . ]
search(B): slot 3 EMPTY है -> "नहीं मिला"   ❌ ग़लत — B वहीं 4 पर है
```

हल यह है कि delete किए slots को **TOMBSTONE** mark करें ("यहाँ कोई हुआ करता था"):
- **search** tombstones के *पार* चलता है और सिर्फ़ EMPTY पर रुकता है
- **insert** tombstone को *दोबारा इस्तेमाल* कर सकता है

```mermaid
flowchart TD
    S["key k search करें"] --> H["i = h(k)"]
    H --> Q{"slot i की स्थिति"}
    Q -- EMPTY --> NF["नहीं मिला"]
    Q -- "FULL और key == k" --> F["मिल गया"]
    Q -- "TOMBSTONE, या दूसरी key के साथ FULL" --> N["i = i + 1 (wrap)"]
    N --> Q
```

Tombstones समय के साथ जमते हैं और searches लंबे करते हैं। उन्हें गिनें, और जब
**used + tombstones** बहुत ज़्यादा हो जाए, table **दोबारा बनाएँ**। सिर्फ़ जीवित keys दोबारा insert करने से हर
tombstone साफ़ हो जाता है। उदाहरण 05 में table बढ़ता है अगर सच में जीवित keys से भरा हो, और
**उसी आकार** पर दोबारा बनता है अगर ज़्यादातर tombstones थे।

> 💡 Probe loop हमेशा ख़त्म होता है क्योंकि table कभी FULL+TOMB slots से 100% नहीं भरता:
> rebuild नियम कम से कम आधे slots EMPTY रखता है।

---

<a id="8-quadratic-and-double-hashing"></a>
## 8. Quadratic और double hashing

📄 उदाहरण: `examples/06_probing_compare.c`

| Strategy | j-वाँ probe | क्या ठीक करता है |
|----------|-----------|-------|
| linear | `h + j` | — (primary clustering) |
| quadratic | `h + j²` | primary clustering। समान home वाली keys फिर भी समान रास्ता अपनाती हैं ("secondary clustering")। Prime table के साथ free slot मिलने की गारंटी सिर्फ़ α ≤ 0.5 तक है। |
| double hashing | `h1 + j·h2(k)` | दोनों तरह की clustering। `h2(k)` कभी 0 नहीं होना चाहिए, और m के साथ coprime होना चाहिए: prime m इस्तेमाल करें, या odd step के साथ m = 2ᵖ। |

सफल search के लिए मापे गए औसत probes (10007 slots का table):

```
load   linear  quadratic  double   | theory linear  double
0.25     1.16       1.15    1.16   |          1.17    1.15
0.50     1.50       1.42    1.39   |          1.50    1.39
0.75     2.42       1.96    1.86   |          2.50    1.85
0.90     4.96       2.75    2.59   |          5.50    2.56
```

दोनों strategies α = 0.5 पर लगभग समान हैं, पर table भरने के साथ linear probing बिखर जाता है।
**नियम:** linear probing के साथ, α ≤ 0.5 से 0.7 रखें और जल्दी resize करें।

---

<a id="9-load-factor-and-rehashing"></a>
## 9. Load factor और rehashing

📄 उदाहरण: `examples/09_rehash_growth.c`

जैसे n बढ़ता है, chains लंबी होती हैं (या probe runs लंबे होते हैं)। इसलिए जब α एक सीमा पार करे
(chaining: लगभग 1; open addressing: लगभग 0.5–0.7):
1. **दोगुने** buckets वाला table allocate करें
2. **हर key दोबारा insert करें**। यह ज़रूरी है क्योंकि index m पर निर्भर है, तो `h(k) % m` बदल जाता है।
3. पुराना table free करें

```mermaid
flowchart LR
    A["insert"] --> B{"n / m > सीमा?"}
    B -- नहीं --> C["हो गया, O(1)"]
    B -- हाँ --> D["नया table, 2m buckets"]
    D --> E["सभी n keys दोबारा insert<br/>इस बार O(n)"]
    E --> F["पुराना table free"]
    F --> C
```

एक insert O(n) ले सकता है, पर यह Phase 1 के dynamic ऐरे जैसा है। दोगुना करने से resizes कम होते हैं,
इसलिए N inserts का कुल काम 2N moves से कम है। यह हर insert पर **O(1) amortised** है।
उदाहरण 09 100,000 inserts के लिए हर insert पर 1.31 moves मापता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** एक बढ़ती दुकान जो हर बार भरने पर **दोगुनी** बड़ी दुकान में चली जाती है।
> हर shift बड़ा काम है, पर shifts के बीच का अंतर बढ़ता जाता है।

> 💡 अगर आप n पहले से जानते हैं (अक्सर जानते हैं: "n संख्याएँ दी गई हैं"), table एक बार
> लगभग 2n का बनाएँ और **कभी rehash न करें**। इस phase के ज़्यादातर समाधान ठीक यही करते हैं।

---

<a id="10-chaining-or-open-addressing"></a>
## 10. Chaining या open addressing?

| | Separate chaining | Open addressing (linear probing) |
|--|-------------------|-------------------------------|
| मेमोरी | ऐरे + हर key पर एक node | एक flat ऐरे |
| व्यवहार में गति | धीमा (pointer chasing) | तेज़ (cache friendly) |
| load factor | 1 से ऊपर भी ठीक | ≤ 0.5–0.7 रखें |
| delete | आसान unlink | tombstones |
| ख़राब hash | लंबी chains | बड़े clusters, और बुरा |
| कब इस्तेमाल करें | बड़े या बदलते मान, बार-बार deletes, सरल code | छोटी keys (ints, pointers), गति ज़रूरी, **embedded** (कोई malloc नहीं) |

> 🔧 **Embedded सुझाव:** static ऐरे में fixed-size open-addressing table (power-of-two क्षमता
> और बिना `malloc` के) firmware में CAN IDs, Modbus register numbers या sensor IDs को handlers से map करने का आम तरीका है।

`solutions/hmap.h` का पुन: प्रयोज्य map linear probing के साथ open addressing है:
keys `long long` हैं, values `long long` हैं, tombstones हैं, और यह अपने आप बढ़ता है।
इसे पढ़ें। यह छोटा है और इस भाग की हर चीज़ इस्तेमाल करता है।

---

<a id="11-string-and-composite-keys"></a>
## 11. String और composite keys

📄 उदाहरण: `examples/07_string_map_word_count.c`, `examples/15_composite_keys.c`

**String keys**
- `strcmp` से compare करें, कभी `==` से नहीं। `==` pointers compare करता है, text नहीं।
- Map को हर key की **अपनी copy रखनी** चाहिए (`malloc` + `memcpy`)। Caller का buffer अगले शब्द के लिए
  दोबारा इस्तेमाल होगा। Map free करते समय वे copies free करें।
- `strdup` POSIX है, C11 नहीं। अपना 3-लाइन `dupstr` लिखें।

**Composite keys**, जैसे (x, y), (row, col, value) या एक struct:

```c
// (a) एक 64-bit integer में PACK करें: सटीक, फिर उस integer को hash करें
uint64_t key = ((uint64_t)(uint32_t)x << 32) | (uint32_t)y;

// (b) fields के hashes को COMBINE करें (boost::hash_combine)
h = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
```

| बुरा विचार | क्यों |
|----------|-----|
| `x + y` | (1,2), (2,1) और (0,3) सब टकराते हैं। 100×100 grid ने 4096 में से सिर्फ़ 199 buckets इस्तेमाल किए। |
| `x ^ y` | हर (x, x) 0 देता है। इसने सिर्फ़ 128 buckets इस्तेमाल किए। |
| struct के raw bytes को hash करना | **padding bytes** कचरा होते हैं, इसलिए बराबर structs अलग hash देते हैं। Field दर field hash करें। |

---

# भाग B — Patterns

ये पाँच patterns ज़्यादातर hashing प्रश्न cover करते हैं। इन्हें पहचानना सीखें।

```mermaid
flowchart TD
    P["प्रश्न में लिखा है..."] --> A{"कितनी बार /<br/>समान अक्षर / duplicates?"}
    A -- हाँ --> A1["FREQUENCY COUNT<br/>count[] या map key → count"]
    P --> B{"जोड़ी जिसका sum / difference = target?"}
    B -- हाँ --> B1["COMPLEMENT LOOKUP<br/>seen map: value → index"]
    P --> C{"subarray जिसका sum / balance = k?"}
    C -- हाँ --> C1["PREFIX SUM + MAP<br/>prefix value → count या पहला index"]
    P --> D{"क्या x मौजूद है? / सबसे लंबा run?"}
    D -- हाँ --> D1["HASH SET"]
    P --> E{"substrings तेज़ी से compare करने हैं?"}
    E -- हाँ --> E1["ROLLING HASH"]
```

## 12. Frequency counting

📄 उदाहरण: `examples/11_frequency_patterns.c`

गिनें हर चीज़ कितनी बार आती है, फिर गिनती से प्रश्न का उत्तर दें।

| प्रश्न | गिनने की तरकीब |
|----------|----------------|
| क्या दो स्ट्रिंग anagrams हैं? | a के हर char के लिए +1, b के हर char के लिए −1; सभी गिनतियाँ शून्य होनी चाहिए |
| पहला न दोहराया अक्षर | pass 1 गिनता है, pass 2 पहला count == 1 खोजता है |
| सबसे ज़्यादा आने वाला तत्व | map value → count, अधिकतम track करें |
| anagrams को group करें | key = sorted शब्द (या 26 गिनतियाँ) → शब्दों की list |
| top-k frequent | गिनें, फिर count से bucket करें (count ≤ n) |

> 🏠 **असल ज़िंदगी का उदाहरण:** booth पर वोट गिनना। हर उम्मीदवार की एक लाइन वाली tally sheet होती है,
> और हर बार नाम आने पर आप एक लकीर जोड़ते हैं।

छोटे अक्षरों के लिए, `int count[26]` ही एक hash table **है** (direct addressing, §2)।
असली map सिर्फ़ तब इस्तेमाल करें जब मान बड़े या अज्ञात हों।

---

## 13. Complement lookup

📄 उदाहरण: `examples/12_two_sum.c`

**Two Sum:** i < j खोजें जहाँ `a[i] + a[j] == target`।

```mermaid
flowchart TD
    S["for j = 0 .. n-1"] --> N["need = target - a[j]"]
    N --> Q{"need map में है?"}
    Q -- हाँ --> F["उत्तर: (map[need], j)"]
    Q -- नहीं --> P["map[a[j]] = j"]
    P --> S
```

यह एक pass है और औसत O(n), दो loops के O(n²) के मुक़ाबले।
क्रम मायने रखता है: **पहले lookup, फिर insert**, ताकि कोई तत्व ख़ुद से जोड़ी न बनाए।

> 🏠 **असल ज़िंदगी का उदाहरण:** पार्टी में ऐसे लोगों की जोड़ी बनाना जिनकी उम्र मिलकर 50 हो। जब कोई आता है,
> वह पहले board पर "50 − मेरी उम्र" देखता है, और उसके बाद ही अपनी उम्र उस पर लिखता है।

Variations: sum k वाली सभी जोड़ियाँ गिनें (हर बार गिनती में `map[need]` जोड़ें), difference k वाली जोड़ियाँ,
और चार ऐरे (A+B+C+D = 0: सभी A+B sums map में डालें, फिर −(C+D) lookup करें)।

> ⚠️ `target − a[j]` को `long long` में निकालें। INT_MAX के पास `int` मानों के साथ यह overflow होता है।

---

<a id="14-prefix-sum-and-hash-map"></a>
## 14. Prefix sum और hash map

📄 उदाहरण: `examples/13_prefix_sum_hash.c`

मान लीजिए `P` चलता योग है। Subarray `a[l..r]` का योग `P[r+1] − P[l]` है।
"योग k के बराबर" बन जाता है "**क्या मैंने prefix मान P − k पहले देखा है?**"

```mermaid
flowchart TD
    I["map = { 0 : 1 }  (ख़ाली prefix)<br/>P = 0, ans = 0"] --> L["हर x के लिए"]
    L --> A["P = P + x"]
    A --> B["ans = ans + map[P - k]"]
    B --> C["map[P] = map[P] + 1"]
    C --> L
```

> 🏠 **असल ज़िंदगी का उदाहरण:** bank passbook। दो entries के बीच आपने जो ख़र्च किया वह तब का balance
> घटा अब का balance है। "क्या मैंने कभी दो entries के बीच ठीक ₹500 ख़र्च किए?" पूछने के लिए, पूछें
> "क्या मैंने (current + 500) का balance पहले देखा है?"

यह **ऋणात्मक संख्याओं** के साथ चलता है, जो sliding window (Phase 3) नहीं सँभाल सकता।
कुछ आम variations:

| प्रश्न | Map में क्या रखें |
|---------|------------------|
| योग k वाले subarrays गिनें | prefix → **count** |
| योग k वाला सबसे लंबा subarray | prefix → **पहला index** (कभी overwrite न करें) |
| 0s और 1s की बराबर संख्या | 0 को −1 मानें, फिर यह "योग 0" बन जाता है |
| k से विभाज्य योग | prefix **mod k** → count (ऋणात्मक mods को `((p % k) + k) % k` से ठीक करें) |

---

<a id="15-hash-set-tricks"></a>
## 15. Hash-set तरकीबें

📄 उदाहरण: `examples/08_hash_set_ops.c`, `examples/14_longest_consecutive.c`

- दो ऐरे का **union, intersection और difference** O(n·m) की बजाय O(n + m) लेता है।
- **Duplicates हटाएँ पर क्रम रखें**: x को सिर्फ़ तब output करें जब `add(x)` कहे कि वह नया है।
- O(n) में **सबसे लंबा लगातार sequence**: सब कुछ एक set में डालें। x run **शुरू** करता है सिर्फ़ जब
  x − 1 ग़ायब हो; हर start से, x+1, x+2, और आगे चलें। हर संख्या अधिकतम दो बार देखी जाती है।
- **दूरी k के अंदर duplicate**: आख़िरी k तत्वों का set रखें (set पर sliding window)।

```
[100, 4, 200, 1, 3, 2]   set = {100, 4, 200, 1, 3, 2}
1   : 0 ग़ायब  -> start, 2,3,4 चलें  -> लंबाई 4
100 : 99 ग़ायब -> start, लंबाई 1
4   : 3 मौजूद  -> छोड़ें (start नहीं)
```

---

## 16. Rolling hash

📄 उदाहरण: `examples/10_rabin_karp.c`

लंबाई m के कई substrings तेज़ी से compare करने के लिए, हर window को base B में एक संख्या मानें, mod M:

```
H(s[i..i+m-1]) = s[i]·B^(m-1) + s[i+1]·B^(m-2) + ... + s[i+m-1]      (mod M)
दाएँ खिसकाएँ:   H' = (H − s[i]·B^(m-1)) · B + s[i+m]                   O(1)
```

```mermaid
flowchart LR
    W1["window a b c<br/>H"] -- "'a'·B² हटाएँ" --> X["b c"]
    X -- "× B" --> Y["b c _"]
    Y -- "+ 'd'" --> W2["window b c d<br/>H'"]
```

> 🏠 **असल ज़िंदगी का उदाहरण:** पिछले 7 दिनों की बारिश का चलता योग। हर सुबह आप आज की
> बारिश जोड़ते हैं और window से बाहर गए दिन को घटाते हैं। आप कभी सभी 7 दिन दोबारा नहीं जोड़ते।

**Rabin-Karp:** pattern का hash निकालें, फिर text पर खिसकाएँ। जहाँ hashes मेल खाएँ,
**असली अक्षर compare करें**, क्योंकि collision संभव है। उत्तर हमेशा सही होता है,
और अपेक्षित समय O(n + m) है। उदाहरण 10 M = 13 के साथ चलता है और फिर भी सही उत्तर देता है
(11,152 झूठे alarms के साथ जिन्हें comparison reject करता है)।

**Rolling hash के नियम**
- बड़ा prime M इस्तेमाल करें (10⁹+7 या 2⁶¹−1)। अंकगणित `uint64_t` में करें, और सिर्फ़ 2³² से छोटी संख्याएँ गुणा करें।
- घटाते समय, पहले M जोड़ें ताकि परिणाम ऋणेतर रहे: `(H + M − x % M) % M`।
- "बिना compare किए hash पर भरोसा" वाले उपयोगों के लिए (§ प्रश्न 24–25), **दो अलग moduli** इस्तेमाल करें (double hash)
  ताकि collision की संभावना खगोलीय रूप से कम हो।

यह इन्हें भी चलाता है: सबसे लंबा दोहराया substring (लंबाई पर binary search + window hashes का set),
plagiarism detection, और `rsync`।

---

# भाग C — Basic table से आगे

## 17. Bloom filters

📄 उदाहरण: `examples/16_bloom_filter.c`

**Bloom filter** एक bit ऐरे और k hash functions है।
- `add(x)`: bits h₁(x), …, hₖ(x) set करें
- `maybe_contains(x)`: हाँ सिर्फ़ तब कहें जब **सभी** k bits set हों

```mermaid
flowchart LR
    X["add(&quot;cat&quot;)"] --> H1["h1 → bit 2"]
    X --> H2["h2 → bit 7"]
    X --> H3["h3 → bit 11"]
    Q["query(&quot;dog&quot;)"] --> G1["h1 → bit 2 ✓"]
    Q --> G2["h2 → bit 5 ✗"]
    G2 --> R["निश्चित रूप से मौजूद नहीं"]
```

- "**नहीं**" हमेशा सही है; कोई false negatives नहीं।
- "**हाँ**" ग़लत हो सकता है (false positive)। संभावना लगभग (1 − e^(−kn/m))^k है।
- यह बहुत छोटा है। मापा गया: k = 7 के साथ हर key पर 10 bits 12.5 KB इस्तेमाल करके 0.87% false-positive rate देता है,
  जबकि सिर्फ़ keys रखने के लिए 80 KB चाहिए।
- आप delete नहीं कर सकते (counting Bloom filter कर सकता है)।

> 🏠 **असल ज़िंदगी का उदाहरण:** एक bouncer जो हर banned इंसान के लिए सिर्फ़ "लंबा, लाल shirt, चश्मा" याद रखता है।
> वह किसी बेगुनाह को रोक सकता है जो संयोग से मेल खाए, पर कभी banned इंसान को अंदर नहीं जाने देता।

असली उपयोग: databases (अगर key निश्चित रूप से ग़ायब हो तो disk read छोड़ें), browsers (unsafe URLs की lists),
और networking। उदाहरण 16 k = 1, 3 और 7 को double-hashing तरकीब hᵢ = h₁ + i·h₂ के साथ इस्तेमाल करता है।

---

## 18. Hash flooding

📄 उदाहरण: `examples/17_hash_flooding.c`

अगर hash fixed और public है (`h(k) = k % 1024`), तो हमलावर keys 0, 1024, 2048, … भेज सकता है।
हर key एक ही bucket में गिरती है, इसलिए n inserts की लागत **O(n²)** है:

```
plain  hash, normal keys:     185440 comparisons
plain  hash, ATTACK keys:  199990000 comparisons  (all in one bucket!)
seeded hash, ATTACK keys:     196302 comparisons
```

बचाव है **seeded hash**: start-up पर चुना गया एक गुप्त random seed हर hash में मिलाएँ।
Python, Rust, Go और Linux kernel सब यही करते हैं। Firmware में, जहाँ keys *आप* control करते हैं
(register IDs, sensor IDs), fixed hash ठीक है।

---

<a id="19-checksums-and-crc"></a>
## 19. Checksums और CRC

📄 उदाहरण: `examples/18_checksums_crc32.c`

Checksum वही विचार है (बहुत डेटा → एक छोटी संख्या) पर अलग लक्ष्य के साथ:
UART frame, flash image, Ethernet packet या ZIP file में **corruption पकड़ना**।

| तरीका | Bytes की अदला-बदली जोड़ी पकड़ता है? | दो bytes में समान bit पलटा पकड़ता है? | कहाँ इस्तेमाल |
|--------|----------------------|--------------------------------|---------|
| bytes का योग | ❌ | आंशिक रूप से | पुराने protocols |
| bytes का XOR | ❌ | ❌ | NMEA (GPS) sentences |
| Fletcher-16 | ✓ लगभग हमेशा | ✓ | कुछ embedded protocols |
| **CRC-32** | ✓ | ✓ | Ethernet, ZIP, PNG, SD cards |
| CRC-16 / CRC-8 | ✓ | ✓ | Modbus RTU, CAN bus (CRC-15), sensors |

ये परिणाम उदाहरण 18 से हैं (10,000 random 64-byte frames)। CRC-32
**table-driven** है: 256-entry table और हर byte पर एक lookup। Standard check मान है
`CRC32("123456789") = 0xCBF43926`.

> ⚠️ CRC **security नहीं** है। कोई भी डेटा बदलकर CRC ठीक कर सकता है।

---

## 20. Cryptographic hashes

**SHA-256** और **BLAKE3** ऐसे बनाए गए हैं कि कोई समान hash वाले दो inputs न खोज सके, या
दिया गया hash बनाने वाला input। ये passwords (salt और धीमे एल्गोरिदम जैसे
bcrypt या Argon2 के साथ), digital signatures, Git commit IDs, firmware-update verification और blockchains के लिए इस्तेमाल होते हैं।
ये table hashes से **बहुत धीमे** हैं, इसलिए इन्हें कभी hash table के अंदर इस्तेमाल न करें। असली उपयोग के लिए
अपना कभी न लिखें; microcontrollers पर mbedTLS जैसी जाँची-परखी library इस्तेमाल करें।

| प्रकार | लक्ष्य | उदाहरण |
|------|------|---------|
| table hash | गति + फैलाव | FNV-1a, murmur, xxHash |
| checksum | ग़लती से हुई errors पकड़ना | CRC-32, Fletcher |
| cryptographic | जान-बूझकर हमलों का सामना | SHA-256, BLAKE3 |

---

<a id="21-hashing-vs-sorting-vs-trees"></a>
## 21. Hashing बनाम sorting बनाम trees

```mermaid
flowchart TD
    Q{"आपको क्या चाहिए?"} -- "सिर्फ़ exact lookup:<br/>क्या x है? x की गिनती?" --> H["HASH TABLE<br/>O(1) औसत"]
    Q -- "क्रम: min, max, range,<br/>अगली बड़ी key" --> T["BALANCED BST (Phase 9)<br/>या SORTED ARRAY + binary search"]
    Q -- "डेटा fixed, बहुत queries,<br/>कम मेमोरी" --> S["एक बार SORT + binary search<br/>O(log n), कोई अतिरिक्त मेमोरी नहीं"]
    Q -- "छोटी integer keys" --> D["DIRECT ARRAY<br/>count[k]"]
```

| ज़रूरत | सबसे अच्छा विकल्प |
|------|-------------|
| "क्या x मौजूद है", गिनतियाँ, grouping | hash table |
| sorted क्रम, k-वाँ सबसे छोटा, range queries | sorting / BST |
| गारंटीकृत worst case (real-time, safety-critical) | BST या sorted ऐरे। Hash table का worst case O(n) है। |
| keys 0..K जहाँ K छोटा | direct ऐरे |

---

<a id="22-summary-and-common-bugs"></a>
## 22. सारांश और आम bugs

| Structure | Search | Insert | Delete | क्रम में? |
|-----------|--------|--------|--------|----------|
| direct ऐरे | O(1) | O(1) | O(1) | key से |
| chaining table | O(1) avg, O(n) worst | O(1) avg | O(1) avg | ✗ |
| open addressing | O(1) avg, O(n) worst | O(1) amortised | tombstones के साथ O(1) | ✗ |
| Bloom filter | O(k), झूठा हाँ कह सकता है | O(k) | ✗ | ✗ |

| Bug | सुधार |
|-----|-----|
| string keys को `==` से compare करना | `strcmp` इस्तेमाल करें |
| caller के pointer को string key की तरह रखना | string copy करें (`dupstr`) और बाद में free करें |
| open addressing में delete पर slot ख़ाली करना | **tombstone** इस्तेमाल करें |
| अनंत probe loop | table को कभी पूरा भरने न दें; जल्दी resize करें |
| ऋणात्मक k के साथ `k % m` (C ऋणात्मक परिणाम देता है) | unsigned संस्करण hash करें: `(uint32_t)k` |
| कमज़ोर hash के साथ power-of-two m | prime m, या mixer इस्तेमाल करें |
| prefix-sum counting में `map[0] = 1` भूलना | ख़ाली prefix भी गिनता है |
| longest-subarray प्रश्नों में "पहला index" overwrite करना | सिर्फ़ तब रखें जब key नई हो |
| `target − x` का int overflow | `long long` इस्तेमाल करें |
| output के लिए hash क्रम पर भरोसा | hash क्रम मनमाना है; क्रम ज़रूरी हो तो sort करें |
| बिना compare किए rolling hash पर भरोसा | अक्षर compare करें, या double hash इस्तेमाल करें |

---

<a id="23-phase-8-checklist"></a>
## 23. Phase 8 चेकलिस्ट

- [ ] Hashing, load factor और collisions समझाएँ, और collisions जल्दी क्यों आते हैं (birthday paradox)
- [ ] Key range छोटी हो तो direct-address ऐरे इस्तेमाल करें
- [ ] Integer hashes (division, multiplicative, mixer) और string hashes (djb2, FNV-1a) लिखें
- [ ] समझाएँ कि कमज़ोर hash के साथ `% 2ᵖ` क्यों गुच्छे बनाता है, और उसे ठीक करें
- [ ] put/get/delete और rehashing के साथ chaining hash map बनाएँ
- [ ] Tombstones और rebuild नियम के साथ linear-probing table बनाएँ
- [ ] Linear, quadratic और double hashing की तुलना करें, और जानें हर एक कब fail हो सकता है
- [ ] समझाएँ rehashing O(1) amortised क्यों है
- [ ] स्ट्रिंग को सुरक्षित hash करें (copy, strcmp, free) और composite keys (pack या combine)
- [ ] 5 patterns पहचानें और इस्तेमाल करें: frequency, complement, prefix + map, set tricks, rolling hash
- [ ] Bloom filters, hash flooding, CRC बनाम cryptographic hashes समझाएँ
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 9 — Trees (BST, AVL, heap, trie, segment tree, Fenwick)।
