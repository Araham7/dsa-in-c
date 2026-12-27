/* Example 13: SQRT DECOMPOSITION aur MO's ALGORITHM (offline range queries).
 *
 * (a) Sqrt decomposition: array ko ~sqrt(n) size ke blocks mein todo, har
 *     block ka sum rakho. Range query = partial blocks + poore blocks: O(sqrt n);
 *     point update: O(1). Saral, lachila, kai problems ke liye kaafi.
 * (b) Mo's algorithm: kisi "merge karne mein mushkil" par EK element se
 *     update karne mein aasaan cheez ki kai queries [l, r] ka jawab do (yahan: ALAG values ki sankhya).
 *     Queries ko (l ka block, phir r) se sort karo; queries ke beech do pointers l, r khiskao,
 *     ek baar mein ek element jodte/hataate hue. Kul pointer movement O((n + q) sqrt n).
 * Asli zindagi: logs par offline analytics ("positions l aur r ke beech kitne
 * alag users?") jab saare sawaal pehle mil jaayein.
 * Brute force se check kiya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* (a) */
typedef struct { int *a, *blk, n, B; } Sqrt;
Sqrt sq_new(const int *a, int n)
{
    Sqrt s; s.n = n; s.B = (int)sqrt((double)n) + 1;
    s.a = malloc(n * sizeof(int)); s.blk = calloc(n / s.B + 1, sizeof(int));
    for (int i = 0; i < n; i++) { s.a[i] = a[i]; s.blk[i / s.B] += a[i]; }
    return s;
}
void sq_set(Sqrt *s, int i, int v) { s->blk[i / s->B] += v - s->a[i]; s->a[i] = v; }
long long sq_sum(const Sqrt *s, int l, int r)
{
    long long t = 0;
    while (l <= r && l % s->B) t += s->a[l++];         /* left partial block */
    while (l + s->B - 1 <= r) { t += s->blk[l / s->B]; l += s->B; }   /* poore blocks */
    while (l <= r) t += s->a[l++];                     /* right partial block */
    return t;
}

/* (b) */
typedef struct { int l, r, id; } Q;
static int BS;
static int cmpq(const void *x, const void *y)
{
    const Q *a = x, *b = y;
    if (a->l / BS != b->l / BS) return a->l / BS - b->l / BS;
    return (a->l / BS) % 2 ? b->r - a->r : a->r - b->r;   /* alternate blocks mein r zig-zag: kam moves */
}
void mo_distinct(const int *a, int n, Q *q, int nq, int *ans, int maxv)
{
    BS = (int)sqrt((double)n) + 1;
    qsort(q, nq, sizeof(Q), cmpq);
    int *cnt = calloc(maxv + 1, sizeof(int)), cl = 0, cr = -1, distinct = 0;
    for (int i = 0; i < nq; i++) {
        while (cr < q[i].r) if (cnt[a[++cr]]++ == 0) distinct++;
        while (cr > q[i].r) if (--cnt[a[cr--]] == 0) distinct--;
        while (cl < q[i].l) if (--cnt[a[cl++]] == 0) distinct--;
        while (cl > q[i].l) if (cnt[a[--cl]]++ == 0) distinct++;
        ans[q[i].id] = distinct;
    }
    free(cnt);
}

int main(void)
{
    int a[3000], ans[2000];
    Q q[2000];
    for (int it = 0; it < 20; it++) {
        int n = rnd(1, 3000);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 100);
        Sqrt s = sq_new(a, n);
        for (int t = 0; t < 2000; t++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) { int i = rnd(0, n - 1), v = rnd(0, 100); sq_set(&s, i, v); a[i] = v; }
            else { long long w = 0; for (int i = l; i <= r; i++) w += a[i]; assert(sq_sum(&s, l, r) == w); }
        }
        free(s.a); free(s.blk);
        int nq = rnd(1, 2000);
        for (int i = 0; i < nq; i++) { q[i].l = rnd(0, n - 1); q[i].r = rnd(q[i].l, n - 1); q[i].id = i; }
        Q copy[2000];
        for (int i = 0; i < nq; i++) copy[i] = q[i];
        mo_distinct(a, n, q, nq, ans, 100);
        for (int i = 0; i < nq; i++) {
            char seen[101] = {0}; int d = 0;
            for (int k = copy[i].l; k <= copy[i].r; k++) if (!seen[a[k]]++) d++;
            assert(ans[i] == d);
        }
    }
    printf("sqrt decomposition and Mo's algorithm OK\n");
    return 0;
}
