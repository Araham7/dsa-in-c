/* प्रश्न 17: Height से queue reconstruction। हर व्यक्ति (h, k) है: height h और k =
 *             उनके आगे कितने लोग हैं जो कम से कम उतने लंबे हैं।
 *             Shuffled list से queue दोबारा बनाएँ।
 *   [7,0] [4,4] [7,1] [5,0] [6,1] [5,2] -> [5,0] [7,0] [5,2] [6,1] [4,4] [7,1]
 * Greedy: height DESCENDING से sort करें (बराबरी: k ascending), फिर हर व्यक्ति को
 * index k पर insert करें। लंबे लोग पहले से रखे हैं और बाद में जोड़े छोटे किसी की
 * गिनती नहीं बदलते, इसलिए position k बिल्कुल सही है।  Array inserts के साथ O(n^2)।
 * जाँचा: random क्रम से बनी queues दोबारा बनाएँ और k values compare करें।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int h, k; } Pn;
static int cmp(const void *a, const void *b) { const Pn *x = a, *y = b; return x->h != y->h ? y->h - x->h : x->k - y->k; }

void reconstruct(Pn *p, int n, Pn *out)
{
    qsort(p, n, sizeof(Pn), cmp);
    for (int i = 0; i < n; i++) {
        int k = p[i].k;
        memmove(out + k + 1, out + k, (i - k) * sizeof(Pn));   /* दाएँ खिसकाएँ, k पर insert करें */
        out[k] = p[i];
    }
}

int main(void)
{
    Pn a[] = {{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}}, out[6];
    reconstruct(a, 6, out);
    Pn want[] = {{5, 0}, {7, 0}, {5, 2}, {6, 1}, {4, 4}, {7, 1}};
    for (int i = 0; i < 6; i++) assert(out[i].h == want[i].h && out[i].k == want[i].k);
    Pn q[200], shuffled[200], r[200];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 150);
        for (int i = 0; i < n; i++) q[i].h = rnd(1, 20);
        for (int i = 0; i < n; i++) { q[i].k = 0; for (int j = 0; j < i; j++) q[i].k += q[j].h >= q[i].h; }
        memcpy(shuffled, q, n * sizeof(Pn));
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i); Pn t = shuffled[i]; shuffled[i] = shuffled[j]; shuffled[j] = t; }
        reconstruct(shuffled, n, r);
        for (int i = 0; i < n; i++) {                  /* दोबारा बनी queue को हर k satisfy करना चाहिए */
            int c = 0;
            for (int j = 0; j < i; j++) c += r[j].h >= r[i].h;
            assert(c == r[i].k);
        }
    }
    printf("p17 OK\n");
    return 0;
}
