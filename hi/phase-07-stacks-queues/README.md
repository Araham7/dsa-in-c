# Phase 7 — Stacks और Queues

> **इस फ़ेज़ का लक्ष्य:** stacks, queues, circular buffers, deques और साधारण priority
> queues को कई तरीकों से लागू करना, और उनके प्रसिद्ध उपयोग सीखना: bracket matching, expression
> conversion और evaluation, **monotonic stack** (next greater element, histogram), undo/redo,
> embedded I/O के लिए ring buffers, और **BFS**। ये दो "सीमित" lists computing की सबसे ज़्यादा
> इस्तेमाल होने वाली structures में से हैं।
>
> **अनुमानित समय:** 1.5 सप्ताह
>
> **पूर्व-आवश्यकताएँ:** Phase 0 (ऐरे, structs), Phase 3 (sliding window, deque विचार), Phase 6 (linked lists)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-07-stacks-queues/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 19 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान, brute force / reference models से जाँचे
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — Stacks**
1. [Stack क्या है?](#1-what-is-a-stack)
2. [ऐरे-आधारित stack](#2-array-based-stack)
3. [बढ़ने वाले और linked-list stacks](#3-growable-and-linked-stacks)
4. [Stacks कहाँ दिखते हैं](#4-where-stacks-appear)
5. [संतुलित कोष्ठक](#5-balanced-brackets)
6. [Infix, prefix, postfix](#6-infix-prefix-postfix)
7. [Infix → postfix (shunting-yard)](#7-shunting-yard)
8. [Expressions evaluate करना](#8-evaluating-expressions)
9. [Monotonic stack](#9-the-monotonic-stack)
10. [Histogram में सबसे बड़ा आयत](#10-largest-rectangle)
11. [Min stack और दूसरे augmented stacks](#11-min-stack)
12. [Undo / redo](#12-undo-redo)

**भाग B — Queues**

13. [Queue क्या है?](#13-what-is-a-queue)
14. [सीधी ऐरे queue विफल क्यों होती है](#14-naive-array-queue)
15. [Circular queue (ring buffer)](#15-circular-queue)
16. [Embedded systems में ring buffers](#16-embedded-ring-buffer)
17. [Linked-list queue](#17-linked-list-queue)
18. [Deque](#18-deque)
19. [एक से दूसरा बनाना](#19-queue-from-stacks-and-vice-versa)
20. [Priority queues (पहली नज़र)](#20-priority-queues)
21. [BFS: queue का सबसे दमदार उपयोग](#21-bfs)
22. [सारांश और आम bugs](#22-summary-and-common-bugs)
23. [Phase 7 जाँच-सूची](#23-phase-7-checklist)

---

# भाग A — Stacks

<a id="1-what-is-a-stack"></a>
## 1. Stack क्या है?

📄 उदाहरण: `examples/01_stack_array.c`

> **Stack** एक ऐसी list है जिसमें आप सिर्फ़ **एक सिरे**, यानी **top**, पर जोड़ और हटा सकते हैं।
> अंत में डाली वस्तु पहले निकलती है: **LIFO** (Last In, First Out)।

> 🏠 **असल ज़िंदगी का उदाहरण:** शादी के बुफ़े में प्लेटों का ढेर। साफ़ प्लेटें ऊपर रखी जाती हैं, और मेहमान
> ऊपर से लेते हैं। सबसे नीचे वाली प्लेट पहले रखी गई थी और अंत में ली जाएगी।

| ऑपरेशन | अर्थ | लागत |
|-----------|---------|------|
| `push(x)` | x को ऊपर रखें | O(1) |
| `pop()` | top हटाएँ और लौटाएँ | O(1) |
| `peek()` / `top()` | top को बिना हटाए देखें | O(1) |
| `is_empty()` | क्या stack ख़ाली है? | O(1) |

```mermaid
flowchart LR
    subgraph S["stack (top दाईं ओर)"]
        direction LR
        A["10"] --- B["20"] --- C["30 ← top"]
    end
    P["push(40)"] -- "ऊपर जाता है" --> C
    C -- "pop() 30 लौटाता है" --> Q["30"]
```

---

<a id="2-array-based-stack"></a>
## 2. ऐरे-आधारित stack

```c
typedef struct { int items[CAP]; int top; } Stack;   // top = वस्तुओं की संख्या

push: items[top++] = x;      // सहेजें, फिर top ऊपर ले जाएँ
pop : x = items[--top];      // top नीचे ले जाएँ, फिर पढ़ें
```

```
index:  0    1    2    3
      [ 10 | 20 | 30 |    ]     top = 3 → अगली ख़ाली जगह; top वस्तु items[2] है
```

हमेशा दो error मामले सँभालें:
- **overflow**: जब `top == CAP` हो तब push
- **underflow**: जब `top == 0` हो तब pop या peek

फ़ंक्शन सफलता/विफलता के लिए `1`/`0` लौटाते हैं और मान output पॉइंटर से देते हैं: इस कोर्स में हर जगह यही API शैली है।

---

<a id="3-growable-and-linked-stacks"></a>
## 3. बढ़ने वाले और linked stacks

📄 उदाहरण: `examples/02_stack_dynamic.c`, `examples/03_stack_linked.c`

| Implementation | Push | मेमोरी | टिप्पणी |
|----------------|------|--------|-------|
| निश्चित ऐरे | O(1) | निश्चित | सबसे सरल; overflow हो सकता है; embedded के लिए बेहतरीन |
| dynamic ऐरे (भरने पर दोगुना) | amortised O(1) | बढ़ता है | आम विकल्प; cache-friendly |
| linked list (head = top) | O(1) | हर वस्तु का एक node | कभी भरता नहीं; हर push पर malloc |

---

<a id="4-where-stacks-appear"></a>
## 4. Stacks कहाँ दिखते हैं

| उपयोग | Stack क्यों |
|-----|-------------|
| **function calls** (call stack, Phase 4) | सबसे हाल की call पहले लौटती है |
| bracket matching, HTML/XML tag matching | सबसे हाल का न बंद कोष्ठक पहले बंद होना चाहिए |
| expression conversion और evaluation | operators अपने operands का इंतज़ार करते हैं |
| undo/redo, browser back बटन | सबसे हाल का काम पहले undo होता है |
| DFS (Phase 10), backtracking | गहरे जाएँ, सबसे हाल के मोड़ पर वापस आएँ |
| कुछ भी उलटना | सब push करें, उल्टे क्रम में pop करें |
| "सबसे पास का बड़ा/छोटा" प्रश्न | monotonic stack |

---

<a id="5-balanced-brackets"></a>
## 5. संतुलित कोष्ठक

📄 उदाहरण: `examples/04_balanced_brackets.c`

```mermaid
flowchart TD
    A["अगला अक्षर c पढ़ें"] --> B{"c खुलने वाला कोष्ठक है?"}
    B -- हाँ --> C["c push करें"] --> A
    B -- नहीं --> D{"c बंद होने वाला कोष्ठक है?"}
    D -- नहीं --> A
    D -- हाँ --> E{"stack ख़ाली, या top<br/>c से मेल नहीं खाता?"}
    E -- हाँ --> F["इस स्थान पर ERROR"]
    E -- नहीं --> G["pop"] --> A
    A -- "स्ट्रिंग का अंत" --> H{"stack ख़ाली?"}
    H -- हाँ --> I["संतुलित ✔"]
    H -- नहीं --> J["ERROR: बंद न हुआ कोष्ठक"]
```

> 🏠 **असल ज़िंदगी का उदाहरण:** एक के अंदर एक डिब्बे। बाद में खोला डिब्बा उसे रखने वाले डिब्बे से **पहले** बंद होना चाहिए।
> `{ [ ( ) ] }` ठीक है, पर `( [ ) ]` अंदर वाला खुला रहते हुए बाहर वाला डिब्बा बंद करने की कोशिश करता है।

उदाहरण **पहली error का index** report करता है, जो compiler करता है जब वह कहता है "line 42 पर `}` ग़ायब"।

---

## 6. Infix, prefix, postfix

| Notation | उदाहरण | Operator की जगह | कौन इस्तेमाल करता है |
|----------|---------|-------------------|---------|
| **Infix** | `a + b * c` | operands के बीच | मनुष्य (precedence नियम और कोष्ठक चाहिए) |
| **Prefix** (Polish) | `+ a * b c` | operands से पहले | Lisp |
| **Postfix** (Reverse Polish) | `a b c * +` | operands के बाद | stack machines, पुराने HP calculators, JVM, compilers |

Postfix और prefix को **कभी कोष्ठक या precedence नियम नहीं चाहिए**: tokens का क्रम सब बताता है।
Postfix में `(a + b) * c` बस `a b + c *` है।

**Precedence और associativity** (C में, और इस कोर्स में):

| ऑपरेटर | Precedence | Associativity |
|----------|-----------|---------------|
| `^` (power) | 3 | **right** (`a^b^c = a^(b^c)`) |
| `*` `/` | 2 | left (`a/b/c = (a/b)/c`) |
| `+` `-` | 1 | left |

---

## 7. Shunting-yard

📄 उदाहरण: `examples/05_infix_to_postfix.c`

Dijkstra का एल्गोरिदम **एक operator stack** से infix को postfix में बदलता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** नाम रेलवे के **shunting yard** से आया है। Wagons (operands) सीधे
> जाने वाली ट्रेन में जाते हैं, जबकि इंजन (operators) side track (stack) पर अपनी बारी आने तक इंतज़ार करते हैं।

```mermaid
flowchart TD
    A["अगला token t"] --> B{"t का प्रकार?"}
    B -- "operand" --> C["output में लिखें"]
    B -- "(" --> D["push"]
    B -- ")" --> E["'(' तक operators output में pop करें<br/>'(' फेंक दें"]
    B -- "operator" --> F["जब तक top ज़्यादा precedence वाला operator हो,<br/>या बराबर precedence और t left-associative हो:<br/>उसे output में pop करें"]
    F --> G["t push करें"]
    C --> A
    D --> A
    E --> A
    G --> A
    A -- "इनपुट का अंत" --> H["बचे सभी operators output में pop करें"]
```

**`a + b * c` का trace:**

| Token | कार्य | Stack | Output |
|-------|--------|-------|--------|
| a | output | | a |
| + | push | + | a |
| b | output | + | a b |
| * | `*` `+` को हराता है, इसलिए push | + * | a b |
| c | output | + * | a b c |
| end | सब pop | | a b c * + |

---

<a id="8-evaluating-expressions"></a>
## 8. Expressions evaluate करना

📄 उदाहरण: `examples/06_postfix_prefix_eval.c`, `examples/07_infix_eval_two_stacks.c`

**Postfix: एक number stack के साथ बाएँ से दाएँ स्कैन करें।**

```
"2 3 4 * +"
2 → [2]      3 → [2 3]     4 → [2 3 4]
* → pop 4, pop 3, push 12 → [2 12]
+ → pop 12, pop 2, push 14 → [14]     answer 14
```

> ⚠️ **`-` और `/` के लिए क्रम मायने रखता है:** पहले pop किया गया मान **दायाँ** operand है।
> `7 2 -` का अर्थ 7 − 2: pop b = 2, pop a = 7, a − b निकालें।

**Prefix:** **दाएँ से बाएँ** स्कैन करें। पहले pop किया गया मान अब **बायाँ** operand है।

**सीधा infix:** **दो stacks** इस्तेमाल करें, एक संख्याओं के लिए और एक operators के लिए। Shunting-yard चलाएँ, पर जब भी वह
operator output करता, उसकी बजाय उसे ऊपर की दो संख्याओं पर **लगाएँ**। उदाहरण कई-अंकों की संख्याएँ और **unary minus**
(`-5 + 3`, `2 * (-3 + 10)`) भी सँभालता है, जहाँ operand की उम्मीद हो वहाँ आए `-` को `0 −` मानकर।

**हर evaluator को चाहिए error जाँचें:** operator के लिए बहुत कम operands, अंत में बचे operands, शून्य से भाग, और
बेमेल कोष्ठक।

---

<a id="9-the-monotonic-stack"></a>
## 9. Monotonic stack

📄 उदाहरण: `examples/08_monotonic_stack.c`

**समस्या:** हर तत्व के लिए, उसके दाईं ओर **next greater element** खोजें। Brute force O(n²) है।

**विचार:** उन तत्वों का stack रखें जो अपने उत्तर का **अभी भी इंतज़ार कर रहे** हैं। उनके मान नीचे से ऊपर
**घटते** हैं। जब बड़ा मान आता है, वह हर छोटे इंतज़ार करते तत्व का उत्तर है, इसलिए सबको pop करें।

> 🏠 **असल ज़िंदगी का उदाहरण:** दाईं ओर देखते हुए एक पंक्ति में खड़े लोग, हर कोई अपने से लंबे पहले व्यक्ति को
> देखना चाहता है। जब दाईं ओर से कोई लंबा व्यक्ति आता है, अभी भी इंतज़ार करते सभी छोटे लोगों को आख़िरकार उत्तर मिल जाता है और वे
> इंतज़ार करने वाले समूह से चले जाते हैं।

```mermaid
flowchart TD
    A["हर index i के लिए"] --> B{"stack ख़ाली नहीं और<br/>a[top], a[i] से कम ?"}
    B -- हाँ --> C["answer[top] = a[i]<br/>pop"] --> B
    B -- नहीं --> D["i push करें"]
    D --> A
    A -- "हो गया" --> E["stack में अभी भी जो है:<br/>answer = −1 (कोई नहीं)"]
```

```
a = [4 5 2 25]
i=0 (4):  stack [4]
i=1 (5):  5 > 4 → NGE(4)=5, pop;  stack [5]
i=2 (2):  stack [5 2]
i=3 (25): 25 > 2 → NGE(2)=25; 25 > 5 → NGE(5)=25; stack [25]
end:      NGE(25) = −1
```

हर index एक बार push और अधिकतम एक बार pop होता है → **O(n)**।

| प्रश्न | Stack रखता है | स्कैन दिशा / कब pop |
|----------|-------------|---------------------------|
| दाईं ओर अगला बड़ा | घटते मान | जब तक top < current pop |
| दाईं ओर अगला छोटा | बढ़ते मान | जब तक top > current pop |
| पिछला बड़ा (जैसे **stock span**) | घटता | जब तक top ≤ current pop; उत्तर = नया top |
| पिछला छोटा | बढ़ता | जब तक top ≥ current pop |
| circular ऐरे | — | i को 0..2n−1 पर लूप, a[i % n] इस्तेमाल करके |

**Stock span:** आज तक लगातार कितने दिन कीमत ≤ आज की थी? यह **पिछली बड़ी** कीमत तक की दूरी है।

---

<a id="10-largest-rectangle"></a>
## 10. सबसे बड़ा आयत

📄 उदाहरण: `examples/09_largest_rectangle.c`

ऊँचाइयों `[2 1 5 6 2 3]` की पट्टियाँ: उनके नीचे समाने वाला सबसे बड़ा आयत क्या है? (उत्तर: **10**, पट्टियाँ 5 और 6, चौड़ाई 2।)

हर पट्टी के लिए, **उसकी पूरी ऊँचाई** का सबसे चौड़ा आयत बाएँ और दाएँ तब तक फैलता है जब तक **छोटी** पट्टी न मिले। दोनों
सीमाएँ **बढ़ती** ऊँचाइयों के monotonic stack से आती हैं:

- जब index i पर छोटी पट्टी आए, पट्टी j pop करें: उसकी दाईं सीमा i है
- उसकी बाईं सीमा stack का नया top है
- क्षेत्रफल = h[j] × (i − left − 1)

अंत में ऊँचाई-0 की पट्टी जोड़ें ताकि सब pop हो जाए। O(n)। यह **binary
matrix में maximal rectangle** का भी मूल है (हर पंक्ति को histogram का आधार मानें; प्रश्न 20)।

---

## 11. Min stack

📄 उदाहरण: `examples/10_min_stack.c`

**O(1) में न्यूनतम** लौटाने के लिए, एक दूसरा stack रखें जहाँ `mins[i]` = `items[0..i]` का न्यूनतम।

```
push 5: items [5]        mins [5]
push 3: items [5 3]      mins [5 3]
push 7: items [5 3 7]    mins [5 3 3]
push 2: items [5 3 7 2]  mins [5 3 3 2]   ← get_min = 2
pop   : items [5 3 7]    mins [5 3 3]     ← get_min = 3 फिर से
```

वही "हर वस्तु के साथ अतिरिक्त जानकारी रखें" विचार max-stack देता है, या ऐसा stack जो O(1) में अपना योग या औसत बताता है।

---

## 12. Undo redo

📄 उदाहरण: `examples/19_undo_redo.c`

```mermaid
flowchart LR
    T["नया काम"] -- "push" --> U["UNDO stack"]
    T -. "साफ़ करता है" .-> R["REDO stack"]
    U -- "undo: pop, असर उलटें" --> R
    R -- "redo: pop, फिर लगाएँ" --> U
```

> 🏠 **असल ज़िंदगी का उदाहरण:** किसी भी editor में Ctrl+Z / Ctrl+Y। दो बार undo करके फिर कुछ नया टाइप करने पर, वे दो
> undo किए काम फिर redo नहीं हो सकते, क्योंकि redo stack साफ़ हो गया।

---

# भाग B — Queues

<a id="13-what-is-a-queue"></a>
## 13. Queue क्या है?

> **Queue** **rear** पर जोड़ता है और **front** से हटाता है। पहले आई वस्तु पहले निकलती है: **FIFO** (First In, First Out)।

> 🏠 **असल ज़िंदगी का उदाहरण:** रेलवे टिकट काउंटर की कतार। नए लोग पीछे जुड़ते हैं, और आगे वाले व्यक्ति
> को पहले सेवा मिलती है। कोई कतार नहीं तोड़ सकता।

| ऑपरेशन | अर्थ | लागत |
|-----------|---------|------|
| `enqueue(x)` | rear पर x जोड़ें | O(1) |
| `dequeue()` | front से हटाएँ | O(1) |
| `front()` | front देखें | O(1) |

```mermaid
flowchart LR
    IN["enqueue(40)"] --> R["rear: 30"]
    subgraph Q["queue"]
        direction RL
        R --- M["20"] --- F["front: 10"]
    end
    F --> OUT["dequeue() → 10"]
```

---

<a id="14-naive-array-queue"></a>
## 14. सीधी ऐरे queue

📄 उदाहरण: `examples/11_queue_naive_vs_circular.c`

अगर `front` और `rear` सिर्फ़ दाएँ ही जाते हैं, तो queue ऐरे के अंत की ओर **खिसकती** है:

```
[ _ _ _ _ 7 8 ]    front = 4, rear = 6 = CAP → 4 ख़ाली जगह के साथ "भरी" बताती है!
```

हर dequeue पर हर तत्व बाएँ खिसकाने से यह ठीक होता है, पर dequeue O(n) हो जाता है। असली सुधार है **wrap around** करना।

---

## 15. Circular queue

📄 उदाहरण: `examples/11_queue_naive_vs_circular.c`

ऐरे को एक **ring** मानें: आख़िरी slot के बाद फिर slot 0 आता है (`% CAP`)।

```mermaid
flowchart LR
    S0["slot 0"] --> S1["slot 1"] --> S2["slot 2"] --> S3["slot 3"] --> S4["slot 4"] --> S5["slot 5"] --> S0
```

```c
enqueue: data[(front + count) % CAP] = x;  count++;
dequeue: x = data[front];  front = (front + 1) % CAP;  count--;
full  : count == CAP        empty: count == 0
```

> 🏠 **असल ज़िंदगी का उदाहरण:** 6 सीटों वाला झूला। जब ride सीट 6 के आगे जाती है तो वापस सीट 1 पर आती है। कभी कुछ
> खिसकाने की ज़रूरत नहीं पड़ती।

**भरी और ख़ाली में फ़र्क करना:** सिर्फ़ `front` और `rear` के साथ, दोनों स्थितियाँ `front == rear` जैसी दिखती हैं। एक **count** रखकर
(जैसे यहाँ), एक slot हमेशा ख़ाली छोड़कर, या free-running counters से (अगला खंड) ठीक करें।

---

## 16. Embedded ring buffer

📄 उदाहरण: `examples/12_ring_buffer.c`

Microcontroller पर प्रसिद्ध **UART receive buffer**: एक interrupt (producer) आने वाले bytes लिखता है, और main loop
(consumer) उन्हें पढ़ता है।

```mermaid
sequenceDiagram
    participant ISR as UART interrupt (producer)
    participant RB as ring buffer
    participant MAIN as main loop (consumer)
    ISR->>RB: put(byte) at head, head++
    ISR->>RB: put(byte) at head, head++
    MAIN->>RB: get() at tail, tail++
    Note over RB: count = head − tail<br/>(counters overflow होने के बाद भी काम करता है)
    ISR->>RB: put(byte) — अगर count == SIZE: overrun, byte छोड़ा
```

असली firmware में इस्तेमाल होने वाली तरकीबें:
- **Size = दो की घात**, इसलिए `i % SIZE` बन जाता है `i & (SIZE − 1)`। यह एक AND निर्देश है, बिना भाग के।
- **Free-running unsigned counters** जो कभी reset नहीं होते: `count = head − tail` 2³² wrap-around के बाद भी सही रहता है (unsigned
  अंकगणित modulo 2³² है)। उदाहरण जानबूझकर counters को 2³² के पास शुरू करता है इसे सिद्ध करने के लिए।
- **एक producer और एक consumer** के साथ, हर ओर सिर्फ़ अपना index लिखती है। असली hardware पर, indices को `volatile` भी बनाएँ
  और सही memory barriers इस्तेमाल करें।

---

## 17. Linked-list queue

📄 उदाहरण: `examples/13_queue_linked.c`

`front` और `rear` पॉइंटर रखें (Phase 6, खंड 8): enqueue = rear पर जोड़ें, dequeue = front हटाएँ, दोनों O(1)।
**जब आख़िरी node जाए, `rear = NULL` भी सेट करें।** इसे भूलना प्रसिद्ध bug है।

---

## 18. Deque

📄 उदाहरण: `examples/14_deque_circular.c`

**Double-ended queue** O(1) में **दोनों** सिरों पर insert और remove समर्थन करती है। इसे circular ऐरे से लागू करें
(push_front के लिए `front = (front − 1 + CAP) % CAP`) या doubly linked list से (Phase 6, प्रश्न 35)।

> 🏠 **असल ज़िंदगी का उदाहरण:** दोनों सिरों पर दरवाज़ों वाली ट्रेन। यात्री आगे या पीछे से चढ़ या उतर सकते हैं।

Deque stack *या* queue की तरह काम कर सकती है, और **sliding window maximum** (monotonic deque, Phase 3) और 0-1 BFS (Phase 10) चलाती है।

---

<a id="19-queue-from-stacks-and-vice-versa"></a>
## 19. Stacks से queue, और उल्टा

📄 उदाहरण: `examples/15_queue_two_stacks.c`, `examples/16_stack_using_queue.c`

**दो stacks से queue:** `in` में push करें। Dequeue के लिए, `out` से pop करें। जब `out` ख़ाली हो, `in` का **सब** `out` में डालें,
जो क्रम उलट देता है ताकि सबसे पुरानी वस्तु ऊपर आ जाए।

```mermaid
flowchart LR
    E["enqueue"] --> IN["IN stack<br/>[1 2 3]"]
    IN -- "सिर्फ़ जब OUT ख़ाली हो:<br/>सब डालें (क्रम उल्टा)" --> OUT["OUT stack<br/>[3 2 1]"]
    OUT --> D["dequeue → 1"]
```

हर वस्तु `in` से `out` में **अधिकतम एक बार** जाती है, इसलिए लागत **amortised O(1)** है (Phase 1, खंड 13)। उदाहरण
moves गिनता है: 99,999 वस्तुओं के लिए 99,999 moves।

**एक queue से stack:** x enqueue करने के बाद, पुरानी वस्तुओं को उसके पीछे घुमाएँ (dequeue + enqueue, size − 1 बार)। Push O(n) है, pop O(1)।

---

## 20. Priority queues

📄 उदाहरण: `examples/17_priority_queue_array.c`

**Priority queue** सबसे पुराने की बजाय **सबसे ऊँची priority** वाली वस्तु हटाती है।

> 🏠 **असल ज़िंदगी का उदाहरण:** अस्पताल का emergency room। हार्ट अटैक वाले मरीज़ का इलाज मोच वाले से पहले होता है,
> चाहे मोच वाला पहले आया हो।

| Implementation | Insert | Max हटाएँ |
|----------------|--------|------------|
| unsorted array | O(1) | O(n) |
| sorted array | O(n) | O(1) |
| **binary heap** (Phase 9) | **O(log n)** | **O(log n)** |

Dijkstra के shortest paths, CPU scheduling, Huffman coding, event simulation और top-k प्रश्नों में इस्तेमाल होता है।

---

## 21. BFS

📄 उदाहरण: `examples/18_bfs_grid_queue.c`

**Breadth-first search** queue इस्तेमाल करके ग्रिड या graph को **स्तर दर स्तर** explore करता है। Unweighted ग्रिड या graph में, यह
**shortest paths** (सबसे कम कदम) खोजता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** तालाब में गिरा पत्थर। लहर पहले दूरी 1 के हर बिंदु तक पहुँचती है, फिर
> दूरी 2 के हर बिंदु तक, और आगे। Queue BFS को ठीक इसी क्रम में फैलाती है।

```mermaid
flowchart TD
    A["dist[start] = 0, start enqueue करें"] --> B{"queue ख़ाली?"}
    B -- हाँ --> Z["हो गया: dist[] में सबसे छोटे कदम हैं"]
    B -- नहीं --> C["cell = dequeue()"]
    C --> D["हर खुले पड़ोसी के लिए<br/>जो अभी देखा नहीं"]
    D --> E["dist[nb] = dist[cell] + 1<br/>visited चिह्नित करें, nb enqueue करें"]
    E --> B
```

```
S . . # .        दूरियाँ:     0  1  2  #  8
# # . # .                     #  #  3  #  7
. . . . .                     6  5  4  5  6
. # # # T                     7  #  #  #  7    → T तक सबसे छोटा रास्ता = 7
```

**Cell को enqueue करते समय visited चिह्नित करें, dequeue करते समय नहीं।** वरना वही cell queue में कई बार आता है।
Phase 10 इसे graphs, multi-source BFS और 0-1 BFS के लिए आगे बढ़ाता है।

---

<a id="22-summary-and-common-bugs"></a>
## 22. सारांश और आम bugs

| Structure | Insert | Remove | Peek | आम implementation |
|-----------|--------|--------|------|------------------------|
| Stack | push O(1) | pop O(1) | top O(1) | ऐरे या linked list (head = top) |
| Queue | enqueue O(1) | dequeue O(1) | front O(1) | circular ऐरे या rear पॉइंटर वाली linked list |
| Deque | दोनों सिरे O(1) | दोनों सिरे O(1) | दोनों सिरे O(1) | circular ऐरे या doubly linked list |
| Priority queue | O(log n) | O(log n) | O(1) | binary heap (Phase 9) |

```mermaid
flowchart TD
    Q{"वस्तुएँ किस क्रम में निकलें?"}
    Q -- "सबसे हाल का पहले" --> S["STACK<br/>undo, DFS, brackets, recursion"]
    Q -- "सबसे पुराना पहले" --> QU["QUEUE<br/>BFS, buffers, scheduling"]
    Q -- "कोई भी सिरा" --> D["DEQUE<br/>sliding window, 0-1 BFS"]
    Q -- "सबसे ज़रूरी पहले" --> P["PRIORITY QUEUE<br/>Dijkstra, scheduling, top-k"]
```

| Bug | सुधार |
|-----|-----|
| ख़ाली stack से pop / ख़ाली queue से dequeue | जाँचें और underflow report करें |
| भरे निश्चित-आकार stack या queue में push | जाँचें और overflow report करें (या बढ़ाएँ) |
| postfix में `-` और `/` के लिए ग़लत operand क्रम | पहले pop हुआ मान **दायाँ** operand है |
| circular queue में भरी और ख़ाली एक जैसी दिखती हैं | count रखें, एक slot छोड़ें, या free-running counters इस्तेमाल करें |
| linked queue ख़ाली होने पर `rear` लटकता रह गया | `rear = NULL` सेट करें |
| BFS dequeue पर visited चिह्नित करता है | enqueue करते समय चिह्नित करें |
| monotonic stack जो मानों की तुलना करता है पर कुछ काम का नहीं सहेजता | **indices** सहेजें, ताकि दूरी और चौड़ाई निकाल सकें |

---

<a id="23-phase-7-checklist"></a>
## 23. Phase 7 जाँच-सूची

- [ ] निश्चित ऐरे, बढ़ने वाले ऐरे और linked list से stack लागू करें, overflow/underflow handling के साथ
- [ ] संतुलित कोष्ठक जाँचें और पहली error का स्थान बताएँ
- [ ] Shunting-yard से infix → postfix बदलें, precedence और right-associative `^` समेत
- [ ] Postfix और prefix evaluate करें (सही operand क्रम), और दो stacks से infix, unary minus समेत
- [ ] Monotonic stack से O(n) में next greater element, stock span और largest rectangle हल करें
- [ ] O(1) get_min के साथ min stack बनाएँ
- [ ] समझाएँ सीधी ऐरे queue क्यों खिसकती है, और circular queue बनाएँ
- [ ] Embedded-शैली ring buffer बनाएँ (power-of-two mask, free-running counters)
- [ ] Linked queue और circular deque लागू करें
- [ ] दो stacks से queue बनाएँ और amortised O(1) लागत समझाएँ
- [ ] समझाएँ stack, queue, deque या priority queue कब इस्तेमाल करें
- [ ] ग्रिड पर BFS चलाएँ और समझाएँ यह shortest paths क्यों देता है
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 8 — Hashing।
