# Phase 6 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. कोड लिखने से पहले list को डिब्बों और तीरों की तरह **बनाएँ**, और हर पॉइंटर बदलाव के बाद दोबारा बनाएँ।
2. हर बार तीन edge-case प्रश्न पूछें: *ख़ाली list? एक node? क्या head बदलता है?*
3. उसी ऑपरेशन के ऐरे संस्करण से परखें (हर समाधान यह करता है, `list_util.h` इस्तेमाल करके)।
4. **valgrind** के अंतर्गत चलाएँ। Leak या invalid read वाला linked-list समाधान पूरा नहीं है।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. मूल बातें | 1 – 8 |
| B. Reversal | 9 – 13 |
| C. Fast और slow pointers, cycles | 14 – 19 |
| D. Merging और sorting | 20 – 24 |
| E. प्रसिद्ध संयोजन | 25 – 34 |
| F. रूप और उपयोग | 35 – 38 |

```mermaid
flowchart TD
    A["linked list प्रश्न"] --> B{"क्या head बदल सकता है?"}
    B -- हाँ --> C["dummy node इस्तेमाल करें<br/>या Node ** (pointer to pointer)"]
    B -- नहीं --> D["साधारण traversal"]
    A --> E{"मध्य, अंत से n-वाँ,<br/>या cycle जानकारी चाहिए?"}
    E -- हाँ --> F["fast और slow pointers"]
    A --> G{"क्रम पलटना है?"}
    G -- हाँ --> H["3-pointer reversal<br/>(शायद आधी list का)"]
    A --> I{"दो sorted lists / sorting?"}
    I -- हाँ --> J["dummy + tail से merge<br/>merge sort"]
```

---

<a id="a-basics"></a>
## A. मूल बातें

<a id="p01--length-iterative-and-recursive-and-evenodd-length-without-counting"></a>
### P01 🟢 लंबाई, iterative और recursive, और बिना गिने सम/विषम लंबाई
<details><summary>संकेत</summary>एक बार में दो nodes कूदें। अगर ठीक NULL पर उतरें, तो लंबाई सम है।</details>

📄 `solutions/p01_length.c`

<a id="p02--search-k-th-node-recursive-contains"></a>
### P02 🟢 खोज, k-वाँ node, recursive contains
📄 `solutions/p02_search_nth.c`

<a id="p03--insert-at-a-1-based-position"></a>
### P03 🟡 1-based स्थान पर insert
स्थान 1 नए node को head बनाता है, और स्थान len+1 tail। ग़लत स्थान अस्वीकार करें।

<details><summary>संकेत</summary>एक <code>Node **link</code> को pos−1 बार आगे चलाएँ, फिर <code>*link</code> पर insert करें।</details>

📄 `solutions/p03_insert_position.c`

<a id="p04--delete-at-a-1-based-position-and-return-the-value"></a>
### P04 🟡 1-based स्थान पर delete और मान लौटाएँ
📄 `solutions/p04_delete_position.c`

<a id="p05--remove-every-node-with-value-v"></a>
### P05 🟢 मान v वाला हर node हटाएँ
<details><summary>संकेत</summary>Dummy node इस्तेमाल करें ताकि head हटाने के लिए विशेष कोड न चाहिए।</details>

📄 `solutions/p05_remove_all_value.c`

<a id="p06--sorted-list-a-keep-one-copy-of-each-value-b-remove-every-value-that-is-duplicated"></a>
### P06 🟡 Sorted list: (a) हर मान की एक प्रति रखें, (b) दोहराया गया हर मान हटाएँ
`[1,2,3,3,4,4,5] → (b) [1,2,5]`

📄 `solutions/p06_dedup_sorted.c`

<a id="p07--remove-duplicates-from-an-unsorted-list-keeping-the-first-occurrences"></a>
### P07 🟡 Unsorted list से डुप्लिकेट हटाएँ, पहली घटनाएँ रखते हुए
<details><summary>संकेत</summary>बिना अतिरिक्त मेमोरी के यह O(n²) है: हर node के लिए, बाद की प्रतियाँ delete करें। <code>seen[]</code> ऐरे के साथ O(n)।</details>

📄 `solutions/p07_dedup_unsorted.c`

<a id="p08--count-a-value-list--new-array-array--reversed-list-deep-copy"></a>
### P08 🟢 मान गिनें, list → नया ऐरे, ऐरे → उल्टी list, deep copy
📄 `solutions/p08_list_array_roundtrip.c`

---

## B. Reversal

<a id="p09--reverse-iteratively"></a>
### P09 🟢 Iteratively उलटें
जाँचें कि वही nodes दोबारा इस्तेमाल होते हैं।

📄 `solutions/p09_reverse_iterative.c`

<a id="p10--reverse-recursively-two-ways"></a>
### P10 🟡 Recursively उलटें (दो तरीके)
📄 `solutions/p10_reverse_recursive.c`

<a id="p11--reverse-between-positions-m-and-n-in-one-pass"></a>
### P11 🟡 एक पास में स्थान m और n के बीच उलटें
`[1,2,3,4,5], m=2, n=4 → [1,4,3,2,5]`

<details><summary>संकेत</summary>Node m−1 पर रुकें। फिर n−m बार, segment के पहले node के बाद वाला node लें और उसे segment के आगे ले जाएँ।</details>

📄 `solutions/p11_reverse_between.c`

<a id="p12--reverse-in-groups-of-k-with-an-option-to-reverse-a-short-last-group-too"></a>
### P12 🔴 k के समूहों में उलटें (छोटे आख़िरी समूह को भी उलटने के विकल्प के साथ)
📄 `solutions/p12_reverse_k_groups.c`

<a id="p13--swap-adjacent-nodes-in-pairs"></a>
### P13 🟡 पास-पास के nodes को जोड़ियों में स्वैप करें
Nodes ख़ुद स्वैप करें, सिर्फ़ उनके मान नहीं।

📄 `solutions/p13_swap_pairs.c`

---

<a id="c-fast--slow-pointers-cycles"></a>
## C. Fast और slow pointers, cycles

<a id="p14--find-the-middle-then-delete-it"></a>
### P14 🟢 मध्य खोजें, फिर उसे delete करें
<details><summary>संकेत</summary>Delete करने के लिए मध्य से पहले वाला node चाहिए, इसलिए fast पॉइंटर को दो कदम आगे से शुरू करें।</details>

📄 `solutions/p14_middle_node.c`

<a id="p15--remove-the-n-th-node-from-the-end-in-one-pass"></a>
### P15 🟡 एक पास में अंत से n-वाँ node हटाएँ
📄 `solutions/p15_remove_nth_from_end.c`

<a id="p16--detect-a-cycle"></a>
### P16 🟢 Cycle detect करें
📄 `solutions/p16_detect_cycle.c`

<a id="p17--find-the-start-of-the-cycle-and-the-length-of-the-tail-before-it"></a>
### P17 🟡 Cycle की शुरुआत और उससे पहले की पूँछ की लंबाई खोजें
📄 `solutions/p17_cycle_start.c`

<a id="p18--find-the-duplicate-number-with-floyd"></a>
### P18 🔴 Floyd से डुप्लिकेट संख्या खोजें
ऐरे में 1..n में n+1 मान हैं। O(1) स्थान इस्तेमाल करें और ऐरे न बदलें।

<details><summary>संकेत</summary>

`i → a[i]` को index 0 से शुरू होने वाली linked list मानें। डुप्लिकेट मान वही है जहाँ cycle शुरू होती है।
</details>

📄 `solutions/p18_find_duplicate_floyd.c`

<a id="p19--happy-number-floyd-on-a-function-sequence"></a>
### P19 🟡 Happy number (function sequence पर Floyd)
📄 `solutions/p19_happy_number.c`

---

<a id="d-merging--sorting"></a>
## D. Merging और sorting

<a id="p20--merge-two-sorted-lists"></a>
### P20 🟢 दो sorted lists merge करें
📄 `solutions/p20_merge_two_sorted.c`

<a id="p21--merge-k-sorted-lists-in-on-log-k"></a>
### P21 🟡 O(N log k) में k sorted lists merge करें
📄 `solutions/p21_merge_k_lists.c`

<a id="p22--sort-a-list-in-on-log-n-with-o1-extra-space-bottom-up-merge-sort"></a>
### P22 🔴 O(1) अतिरिक्त स्थान के साथ O(n log n) में list sort करें (bottom-up merge sort)
<details><summary>संकेत</summary>

आकार 1, 2, 4, … के runs merge करें। दो सहायक लिखें: `split(h, n)` पहले n nodes काटता है, और `merge_into` दो runs merge करके नया tail लौटाता है।
</details>

📄 `solutions/p22_sort_list.c`

<a id="p23--insertion-sort-on-a-list"></a>
### P23 🟡 List पर insertion sort
📄 `solutions/p23_insertion_sort_list.c`

<a id="p24--partition-around-x-keeping-the-order-in-both-parts"></a>
### P24 🟡 x के चारों ओर partition, दोनों हिस्सों में क्रम रखते हुए
<details><summary>संकेत</summary>दो dummies से दो lists बनाएँ और जोड़ें। आख़िरी node का <code>next</code> NULL करना याद रखें।</details>

📄 `solutions/p24_partition_list.c`

---

<a id="e-classic-combinations"></a>
## E. प्रसिद्ध संयोजन

<a id="p25--palindrome-check-in-o1-space-restoring-the-list"></a>
### P25 🟡 O(1) स्थान में पैलिंड्रोम जाँच, list वापस ठीक करते हुए
📄 `solutions/p25_palindrome_o1.c`

<a id="p26--intersection-of-two-lists-y-shape"></a>
### P26 🟡 दो lists का intersection (Y आकार)
<details><summary>संकेत</summary>A फिर B पर चलें, और B फिर A पर। दोनों पॉइंटर बराबर कुल दूरी तय करते हैं, इसलिए junction पर मिलते हैं।</details>

📄 `solutions/p26_intersection.c`

<a id="p27--add-two-numbers-stored-in-reverse-digit-order"></a>
### P27 🟢 उल्टे अंक क्रम में सहेजी दो संख्याएँ जोड़ें
📄 `solutions/p27_add_numbers_reverse.c`

<a id="p28--add-two-numbers-stored-in-forward-digit-order"></a>
### P28 🟡 सीधे अंक क्रम में सहेजी दो संख्याएँ जोड़ें
📄 `solutions/p28_add_numbers_forward.c`

<a id="p29--rotate-right-by-k"></a>
### P29 🟡 k से दाएँ rotate
📄 `solutions/p29_rotate_list.c`

<a id="p30--odd-positions-first-then-even-positions"></a>
### P30 🟡 पहले विषम स्थान, फिर सम स्थान
📄 `solutions/p30_odd_even_list.c`

### P31 🔴 Reorder L0 Ln L1 Ln−1 …
<details><summary>संकेत</summary>मध्य खोजें, दूसरा आधा उलटें, फिर दोनों आधों को बारी-बारी जोड़ें।</details>

📄 `solutions/p31_reorder_list.c`

<a id="p32--copy-a-list-with-random-pointers-in-o1-extra-space"></a>
### P32 🔴 O(1) अतिरिक्त स्थान में random pointers वाली list कॉपी करें
<details><summary>संकेत</summary>प्रतियाँ बीच-बीच में रखें (A A' B B' …), <code>copy-&gt;random = orig-&gt;random-&gt;next</code> सेट करें, फिर lists अलग करें।</details>

📄 `solutions/p32_copy_random_list.c`

<a id="p33--flatten-a-multilevel-doubly-linked-list"></a>
### P33 🔴 Multilevel doubly linked list को flat करें
📄 `solutions/p33_flatten_multilevel.c`

<a id="p34--delete-a-node-given-only-a-pointer-to-it"></a>
### P34 🟢 सिर्फ़ पॉइंटर दिए गए node को delete करें
📄 `solutions/p34_delete_given_node.c`

---

<a id="f-variants--applications"></a>
## F. रूप और उपयोग

<a id="p35--a-deque-on-a-doubly-linked-list-plus-in-place-reversal"></a>
### P35 🟡 Doubly linked list पर deque, और in-place reversal
📄 `solutions/p35_deque_doubly.c`

<a id="p36--split-a-circular-list-into-two-circular-halves"></a>
### P36 🟡 Circular list को दो circular आधों में तोड़ें
📄 `solutions/p36_split_circular.c`

<a id="p37--lru-cache-with-o1-get-and-put"></a>
### P37 🔴 O(1) get और put के साथ LRU cache
<details><summary>संकेत</summary>Sentinels वाली doubly linked list (सबसे हाल का आगे) और key → node तालिका इस्तेमाल करें।</details>

📄 `solutions/p37_lru_cache.c`

<a id="p38--polynomial-multiplication-with-linked-lists"></a>
### P38 🟡 Linked lists से polynomial गुणा
📄 `solutions/p38_polynomial_multiply.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30+ साफ़ valgrind runs के साथ हल करें, फिर **Phase 7 — Stacks और Queues** पर जाएँ।
