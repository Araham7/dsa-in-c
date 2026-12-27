/* उदाहरण 02: ACTIVITY SELECTION - किताबी greedy।
 *
 * [start, end) वाली n activities। Overlap न करने वाली अधिकतम संख्या चुनें।
 * Greedy: END time से sort करें; activity लें अगर वह पिछली ली गई के end पर
 * या उसके बाद शुरू हो।
 * यह सही क्यों है (exchange argument): जो activity पहले ख़त्म होती है वह बाकी के लिए
 * सबसे ज़्यादा जगह छोड़ती है। कोई भी optimal उत्तर अपनी पहली activity को
 * सबसे पहले ख़त्म होने वाली से कुछ खोए बिना SWAP कर सकता है।
 * ग़लत greedy नियम (इन्हें आज़माएँ!): सबसे पहला START, सबसे छोटी duration, सबसे कम overlaps।
 * असल ज़िंदगी: एक seminar hall में अधिकतम talks book करना।
 * सभी subsets पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int s, e; } Act;
static int by_end(const void *a, const void *b) { return ((const Act *)a)->e - ((const Act *)b)->e; }
static int by_start(const void *a, const void *b) { return ((const Act *)a)->s - ((const Act *)b)->s; }
static int by_len(const void *a, const void *b) { const Act *x = a, *y = b; return (x->e - x->s) - (y->e - y->s); }

/* असली एल्गोरिदम: end से sort, एक pass */
static int select_by_end(Act *a, int n)
{
    qsort(a, n, sizeof(Act), by_end);
    int count = 0, last_end = -1;
    for (int i = 0; i < n; i++) if (a[i].s >= last_end) { count++; last_end = a[i].e; }
    return count;
}

/* तुलना के लिए एक GENERAL greedy: activities को दिए गए क्रम में देखें, एक लें
 * अगर वह अब तक लिए किसी से overlap न करे। सिर्फ़ "end से" क्रम गारंटीकृत optimal है। */
static int greedy(Act *a, int n, int (*cmp)(const void *, const void *))
{
    qsort(a, n, sizeof(Act), cmp);
    Act taken[16];
    int k = 0;
    for (int i = 0; i < n; i++) {
        int ok = 1;
        for (int j = 0; j < k; j++) if (a[i].s < taken[j].e && taken[j].s < a[i].e) { ok = 0; break; }
        if (ok) taken[k++] = a[i];
    }
    return k;
}

static int brute(const Act *a, int n)
{
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int ok = 1, cnt = 0;
        for (int i = 0; i < n && ok; i++) if (mask >> i & 1) {
            cnt++;
            for (int j = i + 1; j < n; j++) if ((mask >> j & 1) && a[i].s < a[j].e && a[j].s < a[i].e) { ok = 0; break; }
        }
        if (ok && cnt > best) best = cnt;
    }
    return best;
}

int main(void)
{
    Act talks[] = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}};
    printf("max talks in one hall: %d\n", select_by_end(talks, 11));
    assert(select_by_end(talks, 11) == 4);

    Act a[14], b[14];
    int start_fails = 0, len_fails = 0;
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 13);
        for (int i = 0; i < n; i++) { a[i].s = rnd(0, 20); a[i].e = a[i].s + rnd(1, 8); }
        int want = brute(a, n);
        for (int i = 0; i < n; i++) b[i] = a[i];
        assert(select_by_end(b, n) == want);
        for (int i = 0; i < n; i++) b[i] = a[i];
        assert(greedy(b, n, by_end) == want);
        for (int i = 0; i < n; i++) b[i] = a[i];
        start_fails += greedy(b, n, by_start) != want;
        for (int i = 0; i < n; i++) b[i] = a[i];
        len_fails += greedy(b, n, by_len) != want;
    }
    printf("earliest-END greedy: always optimal. earliest-START wrong in %d cases, shortest-FIRST wrong in %d cases (of 2000)\n", start_fails, len_fails);
    return 0;
}
