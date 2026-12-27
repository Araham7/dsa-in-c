# Phase 7 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. कोड करने से पहले पूछें: **"मुझे अगली कौन-सी वस्तु चाहिए — सबसे नई (stack) या सबसे पुरानी (queue)?"**
2. छोटे इनपुट के लिए stack/queue की सामग्री काग़ज़ पर trace करें। हर push और pop लिखें।
3. Monotonic-stack प्रश्नों के लिए, लिखें *stack में क्या है* (मान या indices? बढ़ता या घटता?) और *वस्तु कब pop होती है*।
4. हर समाधान `rnd.h` इस्तेमाल करके random इनपुट पर धीमे brute-force संस्करण से ख़ुद को जाँचता है। अपने कोड के साथ भी यही करें।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. Stack मूल बातें और कोष्ठक | 1 – 8 |
| B. Expressions | 9 – 14 |
| C. Monotonic stack | 15 – 22 |
| D. विशेष stacks | 23 – 25 |
| E. Queues और deques | 26 – 33 |
| F. उपयोग | 34 – 38 |

```mermaid
flowchart TD
    A["प्रश्न"] --> B{"सबसे हाल की<br/>बिना मेल वाली चीज़ चाहिए?"}
    B -- हाँ --> C["stack<br/>(brackets, undo, nested decode)"]
    A --> D{"अगला / पिछला<br/>बड़ा या छोटा तत्व चाहिए?"}
    D -- हाँ --> E["monotonic stack<br/>(indices सहेजें)"]
    A --> F{"precedence वाले operators?"}
    F -- हाँ --> G["shunting-yard:<br/>operator stack + output / value stack"]
    A --> H{"आगमन क्रम में<br/>या स्तर दर स्तर process?"}
    H -- हाँ --> I["queue / BFS"]
    A --> J{"SLIDING window का<br/>max या min?"}
    J -- हाँ --> K["monotonic deque"]
```

---

<a id="a-stack-basics--brackets"></a>
## A. Stack मूल बातें और कोष्ठक

<a id="p01--reverse-a-string-and-an-array-using-a-stack"></a>
### P01 🟢 Stack इस्तेमाल करके स्ट्रिंग और ऐरे उलटें
📄 `solutions/p01_reverse_with_stack.c`

<a id="p02--balanced-brackets-"></a>
### P02 🟢 संतुलित कोष्ठक `()[]{}`
<details><summary>संकेत</summary>खुलने वाले push करें। बंद होने वाले पर, top मेल खाता खुलने वाला होना चाहिए। अंत में stack ख़ाली होना चाहिए।</details>

📄 `solutions/p02_balanced_brackets.c`

<a id="p03--minimum-number-of-brackets-to-add-to-make-a-string-of---valid"></a>
### P03 🟢 `(` `)` की स्ट्रिंग को मान्य बनाने के लिए जोड़ने वाले न्यूनतम कोष्ठक
<details><summary>संकेत</summary>असली stack नहीं चाहिए, बस बिना मेल <code>(</code> का काउंटर। बिना खुले <code>)</code> को एक अतिरिक्त <code>(</code> चाहिए।</details>

📄 `solutions/p03_min_add_to_valid.c`

<a id="p04--longest-valid-parentheses-substring"></a>
### P04 🔴 सबसे लंबी मान्य कोष्ठक substring
<details><summary>संकेत</summary>Indices push करें, −1 को "base" की तरह शुरू करके। <code>)</code> पर pop करें। अगर stack ख़ाली हो जाए, इस index को नए base की तरह push करें। वरना लंबाई <code>i − top</code> है।</details>

📄 `solutions/p04_longest_valid_parentheses.c`

<a id="p05--repeatedly-remove-adjacent-equal-characters-abbaca--ca"></a>
### P05 🟢 पास-पास के बराबर अक्षर बार-बार हटाएँ (`"abbaca"` → `"ca"`)
📄 `solutions/p05_remove_adjacent_duplicates.c`

<a id="p06--simplify-a-unix-path-abc--c"></a>
### P06 🟡 Unix path सरल करें (`"/a/./b/../../c/"` → `"/c"`)
<details><summary>संकेत</summary><code>/</code> पर तोड़ें। Folder नाम push करें, <code>..</code> पर pop करें, और <code>.</code> और ख़ाली हिस्से अनदेखा करें।</details>

📄 `solutions/p06_simplify_path.c`

<a id="p07--decode-a-string-3a2c--accaccacc"></a>
### P07 🟡 स्ट्रिंग decode करें (`"3[a2[c]]"` → `"accaccacc"`)
<details><summary>संकेत</summary><code>[</code> पर, (वर्तमान स्ट्रिंग, repeat count) push करें और नए सिरे से शुरू करें। <code>]</code> पर, pop करें और वर्तमान स्ट्रिंग को count बार popped वाली में जोड़ें।</details>

📄 `solutions/p07_decode_string.c`

<a id="p08--compare-two-strings-typed-with-backspaces-"></a>
### P08 🟢 Backspaces (`#`) के साथ टाइप की दो स्ट्रिंग की तुलना करें
📄 `solutions/p08_backspace_compare.c`

---

## B. Expressions

<a id="p09--infix--postfix-with-multi-digit-numbers-and-variables-output-as-tokens"></a>
### P09 🟡 कई-अंकों की संख्याओं और variables के साथ infix → postfix, tokens के रूप में आउटपुट
उदाहरण: `"12 + a*(3 - b)"` → `"12 a 3 b - * +"`। याद रखें कि `^` right-associative है।

<details><summary>संकेत</summary>तब तक pop करें जब तक top की <b>ज़्यादा</b> precedence हो, या <b>बराबर</b> precedence और नया operator left-associative हो।</details>

📄 `solutions/p09_infix_to_postfix.c`

<a id="p10--evaluate-postfix-with-negative-numbers-and-report-errors"></a>
### P10 🟡 ऋणात्मक संख्याओं के साथ postfix evaluate करें, और errors बताएँ
बताने वाली errors: बहुत कम operands, बचे operands, शून्य से भाग, और ग़लत token।

<details><summary>संकेत</summary>पूरे token को संख्या की तरह पढ़ने के लिए <code>strtoll</code> इस्तेमाल करें, ताकि "-3" संख्या हो जबकि अकेला "-" operator। याद रखें पहला pop <b>दायाँ</b> operand है।</details>

📄 `solutions/p10_eval_postfix.c`

<a id="p11--evaluate-prefix-two-ways-right-to-left-with-a-stack-and-by-recursion"></a>
### P11 🟡 Prefix दो तरीकों से evaluate करें: stack के साथ दाएँ-से-बाएँ, और recursion से
<details><summary>संकेत</summary>दाएँ से बाएँ स्कैन करते हुए, पहला pop <b>बायाँ</b> operand है। Recursive संस्करण में, eval() एक token पढ़ता है। अगर वह operator है, eval() दो operands के लिए ख़ुद को दो बार बुलाता है।</details>

📄 `solutions/p11_eval_prefix.c`

<a id="p12--postfix--fully-parenthesised-infix-abc--abc"></a>
### P12 🟡 Postfix → पूरी तरह कोष्ठक वाला infix (`"abc*+"` → `"(a+(b*c))"`)
<details><summary>संकेत</summary>स्ट्रिंग का stack इस्तेमाल करें। Operator के लिए, b pop करें, फिर a, और "(" a op b ")" push करें।</details>

📄 `solutions/p12_postfix_to_infix.c`

<a id="p13--basic-calculator-----and-unary-minus--23-3----2"></a>
### P13 🔴 Basic calculator: `+ − ( )` और unary minus (`"-(2+3)"`, `"3 - -(2)"`)
<details><summary>संकेत</summary>चलता परिणाम और अगली संख्या का चिह्न रखें। "(" पर, (result, sign) push करें और reset। ")" पर, result = saved + savedSign × result। "-" चिह्न पलटता है।</details>

📄 `solutions/p13_basic_calculator.c`

<a id="p14--calculator-ii-----with-no-parentheses-35--2--5"></a>
### P14 🟡 Calculator II: बिना कोष्ठक के `+ − * /` (`"3+5 / 2"` = 5)
<details><summary>संकेत</summary>पदों का stack इस्तेमाल करें और <b>पिछला</b> operator याद रखें। + v push करता है, − −v push करता है, और * या / top को वहीं बदलते हैं। उत्तर stack का योग है।</details>

📄 `solutions/p14_calculator_ii.c`

---

## C. Monotonic stack

<a id="p15--next-greater-element-to-the-right-and-previous-smaller-element-to-the-left"></a>
### P15 🟢 दाईं ओर next greater element और बाईं ओर previous smaller element
📄 `solutions/p15_next_greater.c`

<a id="p16--next-greater-element-in-a-circular-array"></a>
### P16 🟡 Circular ऐरे में next greater element
<details><summary>संकेत</summary>i को 2n−1 से 0 तक लूप करें, a[i % n] इस्तेमाल करके। उत्तर सिर्फ़ तब दर्ज करें जब i < n।</details>

📄 `solutions/p16_next_greater_circular.c`

<a id="p17--daily-temperatures-how-many-days-until-a-warmer-day"></a>
### P17 🟢 Daily temperatures: गर्म दिन तक कितने दिन?
<details><summary>संकेत</summary><b>Indices</b> सहेजें। जब गर्म दिन index j pop करे, j का उत्तर i − j है।</details>

📄 `solutions/p17_daily_temperatures.c`

<a id="p18--online-stock-span-prices-arrive-one-per-day"></a>
### P18 🟡 Online stock span (कीमतें रोज़ एक आती हैं)
<details><summary>संकेत</summary>(price, span) जोड़ियों का stack इस्तेमाल करें। आज के ≤ price वाली हर जोड़ी pop करें और उसका span आज में जोड़ें।</details>

📄 `solutions/p18_stock_span.c`

<a id="p19--largest-rectangle-in-a-histogram-leftright-boundary-method"></a>
### P19 🔴 Histogram में सबसे बड़ा आयत (left/right-boundary तरीका)
<details><summary>संकेत</summary>left[i] = previous smaller और right[i] = next smaller खोजें। फिर क्षेत्रफल = h[i] × (right − left − 1)।</details>

📄 `solutions/p19_largest_rectangle.c`

<a id="p20--maximal-rectangle-of-1s-in-a-binary-matrix"></a>
### P20 🔴 Binary matrix में 1s का maximal rectangle
<details><summary>संकेत</summary>हर पंक्ति के बाद, heights[j] = उस पंक्ति पर ख़त्म लगातार 1s। तब हर पंक्ति एक histogram है, इसलिए उसे P19 से हल करें।</details>

📄 `solutions/p20_maximal_rectangle.c`

<a id="p21--sum-of-minsubarray-over-all-subarrays-mod-1e97"></a>
### P21 🔴 सभी subarrays पर min(subarray) का योग, mod 1e9+7
<details><summary>संकेत</summary>a[i] left × right subarrays का न्यूनतम है। एक ओर <b>strict</b> और दूसरी ओर <b>non-strict</b> इस्तेमाल करें ताकि बराबरी एक ही बार गिनी जाए।</details>

📄 `solutions/p21_sum_subarray_minimums.c`

<a id="p22--remove-k-digits-to-get-the-smallest-number-1432219-k3--1219"></a>
### P22 🟡 सबसे छोटी संख्या पाने के लिए k अंक हटाएँ (`"1432219"`, k=3 → `"1219"`)
<details><summary>संकेत</summary>Greedy बनें: जब तक पिछला अंक वर्तमान से बड़ा हो और k > 0, उसे pop करें। बचे k को अंत से हटाएँ, फिर आगे के शून्य हटाएँ।</details>

📄 `solutions/p22_remove_k_digits.c`

---

<a id="d-special-stacks"></a>
## D. विशेष stacks

<a id="p23--stack-with-o1-get_min-and-get_max-space-saving-version"></a>
### P23 🟡 O(1) get_min और get_max वाला stack (जगह बचाने वाला संस्करण)
<details><summary>संकेत</summary><code>mins</code> पर सिर्फ़ तब push करें जब x ≤ वर्तमान min। Pop करते समय, अगर मान उसके top के बराबर हो तो <code>mins</code> भी pop करें।</details>

📄 `solutions/p23_min_max_stack.c`

<a id="p24--two-stacks-in-one-array-without-wasting-space"></a>
### P24 🟢 एक ऐरे में दो stacks बिना जगह बर्बाद किए
<details><summary>संकेत</summary>एक stack बाएँ से बढ़ता है और दूसरा दाएँ से। ऐरे तभी भरा है जब दोनों tops मिलें।</details>

📄 `solutions/p24_two_stacks_one_array.c`

<a id="p25--sort-a-stack-a-using-one-extra-stack-b-using-only-recursion"></a>
### P25 🟡 Stack sort करें (a) एक अतिरिक्त stack से, (b) सिर्फ़ recursion से
📄 `solutions/p25_sort_stack.c`

---

<a id="e-queues--deques"></a>
## E. Queues और deques

<a id="p26--design-a-circular-queue-enqueue-dequeue-front-rear-full-empty"></a>
### P26 🟢 Circular queue डिज़ाइन करें (enqueue, dequeue, front, rear, full, empty)
📄 `solutions/p26_circular_queue.c`

<a id="p27--design-a-circular-deque"></a>
### P27 🟡 Circular deque डिज़ाइन करें
<details><summary>संकेत</summary>head को पीछे ले जाने के लिए <code>(head − 1 + k) % k</code> इस्तेमाल करें। + k index को ऋणात्मक होने से रोकता है।</details>

📄 `solutions/p27_circular_deque.c`

<a id="p28--queue-using-two-stacks-and-count-the-moves-to-prove-o1-amortised"></a>
### P28 🟡 दो stacks से queue, और O(1) amortised सिद्ध करने के लिए moves गिनें
📄 `solutions/p28_queue_two_stacks.c`

<a id="p29--stack-using-one-queue"></a>
### P29 🟢 एक queue से stack
<details><summary>संकेत</summary>x enqueue करने के बाद, पुराने size तत्वों को पीछे घुमाएँ। x अब आगे है।</details>

📄 `solutions/p29_stack_one_queue.c`

<a id="p30--first-non-repeating-character-in-a-stream"></a>
### P30 🟡 Stream में पहला न दोहराया अक्षर
<details><summary>संकेत</summary>एक count ऐरे और उम्मीदवारों की queue रखें। जब तक front की गिनती 1 से ज़्यादा हो, उसे हटाएँ।</details>

📄 `solutions/p30_first_non_repeating_stream.c`

<a id="p31--generate-the-binary-numbers-1n-with-a-queue"></a>
### P31 🟢 Queue से बाइनरी संख्याएँ 1..n बनाएँ
📄 `solutions/p31_binary_numbers.c`

<a id="p32--reverse-the-first-k-elements-of-a-queue"></a>
### P32 🟢 Queue के पहले k तत्व उलटें
📄 `solutions/p32_reverse_first_k.c`

<a id="p33--interleave-the-first-half-of-a-queue-with-the-second-half"></a>
### P33 🟡 Queue के पहले आधे को दूसरे आधे के साथ बारी-बारी मिलाएँ
📄 `solutions/p33_interleave_halves.c`

---

<a id="f-applications"></a>
## F. उपयोग

<a id="p34--sliding-window-maximum-in-on"></a>
### P34 🔴 O(n) में sliding window maximum
<details><summary>संकेत</summary>आगे से पीछे घटते मानों वाले indices का deque रखें। पीछे से छोटे मान pop करें, और front को window से बाहर खिसकते ही pop करें।</details>

📄 `solutions/p34_sliding_window_max.c`

<a id="p35--rotting-oranges-multi-source-bfs"></a>
### P35 🟡 सड़ते संतरे (multi-source BFS)
<details><summary>संकेत</summary>समय 0 पर <b>हर</b> सड़ा संतरा queue में डालें। Cell का BFS स्तर वह मिनट है जब वह सड़ता है।</details>

📄 `solutions/p35_rotting_oranges.c`

<a id="p36--shortest-path-in-a-binary-maze-8-directions"></a>
### P36 🟡 Binary maze में shortest path (8 दिशाएँ)
📄 `solutions/p36_shortest_path_maze.c`

<a id="p37--round-robin-cpu-scheduling-completion-and-waiting-times"></a>
### P37 🟡 Round-robin CPU scheduling: completion और waiting times
<details><summary>संकेत</summary>आगे वाले process को min(q, remaining) के लिए चलाएँ। अगर ख़त्म नहीं हुआ, उसे फिर पीछे enqueue करें।</details>

📄 `solutions/p37_round_robin.c`

### P38 🟡 Asteroid collision
<details><summary>संकेत</summary>बचने वालों का stack रखें। बाएँ जाने वाला stack के ऊपर के दाएँ जाने वालों से तब तक लड़ता है जब तक वह मर न जाए या कोई दाएँ जाने वाला न बचे।</details>

📄 `solutions/p38_asteroid_collision.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30 या ज़्यादा हल करें, P04, P13, P19 और P34 (चार 🔴 प्रसिद्ध) समेत, फिर **Phase 8 — Hashing** पर जाएँ।
