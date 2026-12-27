/* प्रश्न 04: Int ऐरे के k सबसे ज़्यादा आने वाले मान O(n) में (पूरा sort नहीं):
 *   1. hash map से गिनें                         O(n)
 *   2. count से BUCKET करें: bucket[c] = c बार देखे मान (c <= n)   O(n)
 *   3. buckets को n से 1 तक चलें, मान लें जब तक k न हो जाएँ  O(n)
 * बराबरी छोटे मान पहले से टूटी (ताकि उत्तर unique और जाँचने लायक हो)।
 * इसके विरुद्ध जाँचा: brute force से गिनें, sort (count desc, value asc), k लें।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }

int top_k(const int *a, int n, int k, int *out)
{
    HMap *m = hm_new(n);
    for (int i = 0; i < n; i++) (*hm_ref(m, a[i], 0))++;
    /* count से bucket sort: start[c] .. start[c+1]-1 गिनती c वाले मान रखते हैं */
    int *start = calloc(n + 2, sizeof(int)), *vals = malloc((m->used + 1) * sizeof(int));
    for (int i = 0; i < m->cap; i++) if (m->st[i] == HM_FULL) start[m->val[i] + 1]++;
    for (int c = 1; c <= n + 1; c++) start[c] += start[c - 1];
    int *pos = malloc((n + 2) * sizeof(int));
    for (int c = 0; c <= n + 1; c++) pos[c] = start[c];
    for (int i = 0; i < m->cap; i++) if (m->st[i] == HM_FULL) vals[pos[m->val[i]]++] = (int)m->key[i];
    int got = 0;
    for (int c = n; c >= 1 && got < k; c--) {
        int lo = start[c], hi = start[c + 1];
        qsort(vals + lo, hi - lo, sizeof(int), cmp_int);   /* मान से tie-break: सिर्फ़ एक bucket के अंदर */
        for (int i = lo; i < hi && got < k; i++) out[got++] = vals[i];
    }
    free(start); free(vals); free(pos); hm_free(m);
    return got;
}

typedef struct { int v, c; } VC;
static int cmp_vc(const void *a, const void *b)
{
    const VC *x = a, *y = b;
    if (x->c != y->c) return y->c - x->c;
    return (x->v > y->v) - (x->v < y->v);
}

int main(void)
{
    int a[] = {1, 1, 1, 2, 2, 3}, o[3];
    assert(top_k(a, 6, 2, o) == 2 && o[0] == 1 && o[1] == 2);
    int b[600], r[600];
    VC vc[600];
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 600), k = rnd(1, 20);
        for (int i = 0; i < n; i++) b[i] = rnd(-30, 30);
        int d = 0;
        for (int i = 0; i < n; i++) {
            int j = 0;
            while (j < d && vc[j].v != b[i]) j++;
            if (j == d) { vc[d].v = b[i]; vc[d].c = 0; d++; }
            vc[j].c++;
        }
        qsort(vc, d, sizeof(VC), cmp_vc);
        int got = top_k(b, n, k, r);
        assert(got == (k < d ? k : d));
        for (int i = 0; i < got; i++) assert(r[i] == vc[i].v);
    }
    printf("p04 OK\n");
    return 0;
}
