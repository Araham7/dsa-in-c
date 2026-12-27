/* Problem 17: Queue reconstruction by height. Each person is (h, k): height h and k =
 *             number of people in FRONT of them who are at least as tall.
 *             Rebuild the queue from a shuffled list.
 *   [7,0] [4,4] [7,1] [5,0] [6,1] [5,2] -> [5,0] [7,0] [5,2] [6,1] [4,4] [7,1]
 * Greedy: sort by height DESCENDING (ties: k ascending), then insert each person at
 * index k. Taller people are already placed and shorter ones added later don't
 * change anyone's count, so position k is exactly right.  O(n^2) with array inserts.
 * Checked: rebuild queues generated from a random order and compare the k values.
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
        memmove(out + k + 1, out + k, (i - k) * sizeof(Pn));   /* shift right, insert at k */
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
        for (int i = 0; i < n; i++) {                  /* the rebuilt queue must satisfy every k */
            int c = 0;
            for (int j = 0; j < i; j++) c += r[j].h >= r[i].h;
            assert(c == r[i].k);
        }
    }
    printf("p17 OK\n");
    return 0;
}
