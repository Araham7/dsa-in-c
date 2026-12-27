/* प्रश्न 13: IPO / "capital maximise करें"। आपके पास capital W है और अधिकतम k
 *             projects एक के बाद एक ख़त्म कर सकते हैं। Project i को शुरू करने के लिए capital[i] चाहिए और
 *             ख़त्म होने पर profit[i] जोड़ता है (capital ख़त्म नहीं होता)। अंतिम capital?
 * Greedy: हमेशा वह सबसे मुनाफ़े वाला project करें जो आप अभी afford कर सकते हैं।
 *   - projects को ज़रूरी capital से sort करें
 *   - हर नए afford होने वाले project का profit एक MAX-heap में डालें
 *   - best निकालें, जोड़ें, k बार दोहराएँ
 * पहले छोटा profit करना कभी मदद नहीं करता: capital सिर्फ़ बढ़ता है, इसलिए जो भी
 * अभी afford होता है वह बाद में भी afford रहेगा।
 * सभी ordered choices पर brute force से जाँचा गया (छोटा k, n)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { int cap, profit; } Pr;
static int by_cap(const void *a, const void *b) { return ((const Pr *)a)->cap - ((const Pr *)b)->cap; }

long long max_capital(int k, long long W, Pr *p, int n)
{
    qsort(p, n, sizeof(Pr), by_cap);
    Heap h = {0};                                      /* negation से max-heap */
    int i = 0;
    for (int done = 0; done < k; done++) {
        while (i < n && p[i].cap <= W) heap_push(&h, -(long long)p[i++].profit);
        if (!h.n) break;                               /* कुछ afford नहीं */
        W += -heap_pop(&h);
    }
    heap_free(&h);
    return W;
}

static long long brute(int k, long long W, const Pr *p, int n, int used)
{
    long long best = W;
    if (!k) return W;
    for (int i = 0; i < n; i++) if (!(used >> i & 1) && p[i].cap <= W) {
        long long r = brute(k - 1, W + p[i].profit, p, n, used | 1 << i);
        if (r > best) best = r;
    }
    return best;
}

int main(void)
{
    Pr a[] = {{0, 1}, {1, 2}, {1, 3}};
    assert(max_capital(2, 0, a, 3) == 4);
    Pr x[8], y[8];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 7), k = rnd(0, 4);
        long long W = rnd(0, 5);
        for (int i = 0; i < n; i++) { x[i].cap = rnd(0, 15); x[i].profit = rnd(0, 6); y[i] = x[i]; }
        assert(max_capital(k, W, y, n) == brute(k, W, x, n, 0));
    }
    printf("p13 OK\n");
    return 0;
}
