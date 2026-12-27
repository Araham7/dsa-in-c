/* प्रश्न 26: Offline queries "a[l..r] में कितने अलग मान?" और
 *             "a[l..r] में कितने मान ठीक दो बार आते हैं?" Mo's algorithm से।
 * Queries को (l का block, फिर r - speed के लिए हर block में बदलती दिशा) से sort करें,
 * window [curL, curR] खिसकाएँ, cnt[value] और दोनों उत्तर हर add/remove पर O(1) में
 * updated रखें। कुल O((n + q) sqrt n)।
 * हर query पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int l, r, id; } Q;
static int B;
static int cmpq(const void *x, const void *y)
{
    const Q *a = x, *b = y;
    int ba = a->l / B, bb = b->l / B;
    if (ba != bb) return ba - bb;
    return (ba & 1) ? b->r - a->r : a->r - b->r;       /* विषम blocks: r descending */
}

static int cnt[1001], distinct, twice;
static void add(int v) { if (cnt[v] == 2) twice--; if (cnt[v] == 0) distinct++; cnt[v]++; if (cnt[v] == 2) twice++; }
static void rem(int v) { if (cnt[v] == 2) twice--; cnt[v]--; if (cnt[v] == 0) distinct--; if (cnt[v] == 2) twice++; }

int main(void)
{
    static int a[5000], ansD[3000], ansT[3000];
    static Q q[3000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 5000), nq = rnd(1, 3000), V = rnd(1, 1000);
        for (int i = 0; i < n; i++) a[i] = rnd(0, V);
        for (int i = 0; i < nq; i++) { q[i].l = rnd(0, n - 1); q[i].r = rnd(q[i].l, n - 1); q[i].id = i; }
        B = (int)sqrt((double)n) + 1;
        qsort(q, nq, sizeof(Q), cmpq);
        memset(cnt, 0, sizeof cnt); distinct = twice = 0;
        int cl = 0, cr = -1;
        for (int i = 0; i < nq; i++) {
            while (cr < q[i].r) add(a[++cr]);
            while (cl > q[i].l) add(a[--cl]);
            while (cr > q[i].r) rem(a[cr--]);
            while (cl < q[i].l) rem(a[cl++]);
            ansD[q[i].id] = distinct; ansT[q[i].id] = twice;
        }
        for (int i = 0; i < nq; i++) {
            static int c[1001];
            memset(c, 0, sizeof c);
            int d = 0, t = 0;
            for (int j = q[i].l; j <= q[i].r; j++) c[a[j]]++;
            for (int v = 0; v <= V; v++) { d += c[v] > 0; t += c[v] == 2; }
            assert(ansD[q[i].id] == d && ansT[q[i].id] == t);
        }
    }
    printf("p26 OK\n");
    return 0;
}
