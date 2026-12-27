/* Example 11: SEGMENT TREE - point updates ke saath range queries, dono O(log n).
 *
 * Samasya: array aksar badalta hai, aur hum aksar poochhte hain "a[l..r] ka sum (ya min)".
 *   saada array: update O(1), query O(n)        prefix sums: query O(1), update O(n)
 *   segment tree: DONO O(log n)
 * Har node ek segment ka jawab rakhta hai; children use aadha baant-te hain:
 *                    [0..7] sum=36
 *               /                 \
 *          [0..3]=10             [4..7]=26
 *          /     \               /      \
 *      [0..1]=3 [2..3]=7    [4..5]=11  [6..7]=15
 *       ...  leaves = a[i]
 * Heap ki tarah array mein rakha: node v ke children 2v aur 2v+1 (root = 1),
 * size 4n hamesha kaafi hai.
 * Asli zindagi: cricket scoreboard jise "over 12 aur 35 ke beech runs" turant
 * batane hain jabki nayi balls score badalti rehti hain.
 *
 * Yeh example: ek hi tree mein sum AUR min, brute force se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long *sum; int *mn; int n; } SegTree;

static void build(SegTree *s, const int *a, int v, int lo, int hi)
{
    if (lo == hi) { s->sum[v] = s->mn[v] = a[lo]; return; }
    int mid = (lo + hi) / 2;
    build(s, a, 2 * v, lo, mid);
    build(s, a, 2 * v + 1, mid + 1, hi);
    s->sum[v] = s->sum[2 * v] + s->sum[2 * v + 1];                     /* halves ko combine karo */
    s->mn[v] = s->mn[2 * v] < s->mn[2 * v + 1] ? s->mn[2 * v] : s->mn[2 * v + 1];
}

SegTree st_new(const int *a, int n)
{
    SegTree s = {calloc(4 * n + 4, sizeof(long long)), calloc(4 * n + 4, sizeof(int)), n};
    if (n) build(&s, a, 1, 0, n - 1);
    return s;
}

static void upd(SegTree *s, int v, int lo, int hi, int i, int x)
{
    if (lo == hi) { s->sum[v] = s->mn[v] = x; return; }
    int mid = (lo + hi) / 2;
    if (i <= mid) upd(s, 2 * v, lo, mid, i, x); else upd(s, 2 * v + 1, mid + 1, hi, i, x);
    s->sum[v] = s->sum[2 * v] + s->sum[2 * v + 1];
    s->mn[v] = s->mn[2 * v] < s->mn[2 * v + 1] ? s->mn[2 * v] : s->mn[2 * v + 1];
}
void st_set(SegTree *s, int i, int x) { upd(s, 1, 0, s->n - 1, i, x); }

/* query [l, r]: teen cases - koi overlap nahi, poora overlap, aanshik overlap (recurse) */
static long long qsum(const SegTree *s, int v, int lo, int hi, int l, int r)
{
    if (r < lo || hi < l) return 0;                    /* koi overlap nahi */
    if (l <= lo && hi <= r) return s->sum[v];          /* node poori tarah andar */
    int mid = (lo + hi) / 2;
    return qsum(s, 2 * v, lo, mid, l, r) + qsum(s, 2 * v + 1, mid + 1, hi, l, r);
}
static int qmin(const SegTree *s, int v, int lo, int hi, int l, int r)
{
    if (r < lo || hi < l) return INT_MAX;              /* min ke liye identity */
    if (l <= lo && hi <= r) return s->mn[v];
    int mid = (lo + hi) / 2, a = qmin(s, 2 * v, lo, mid, l, r), b = qmin(s, 2 * v + 1, mid + 1, hi, l, r);
    return a < b ? a : b;
}
long long st_sum(const SegTree *s, int l, int r) { return qsum(s, 1, 0, s->n - 1, l, r); }
int st_min(const SegTree *s, int l, int r) { return qmin(s, 1, 0, s->n - 1, l, r); }
void st_free(SegTree *s) { free(s->sum); free(s->mn); }

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, 6, 7, 8};
    SegTree s = st_new(a, 8);
    assert(st_sum(&s, 0, 7) == 36 && st_sum(&s, 2, 5) == 18 && st_min(&s, 3, 6) == 4);
    st_set(&s, 4, -10);
    assert(st_sum(&s, 0, 7) == 21 && st_min(&s, 3, 6) == -10);
    st_free(&s);

    int b[2000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 2000);
        for (int i = 0; i < n; i++) b[i] = rnd(-1000, 1000);
        s = st_new(b, n);
        for (int q = 0; q < 2000; q++) {
            if (rnd(0, 1)) { int i = rnd(0, n - 1), x = rnd(-1000, 1000); st_set(&s, i, x); b[i] = x; }
            else {
                int l = rnd(0, n - 1), r = rnd(l, n - 1);
                long long sm = 0; int mn = INT_MAX;
                for (int i = l; i <= r; i++) { sm += b[i]; if (b[i] < mn) mn = b[i]; }
                assert(st_sum(&s, l, r) == sm && st_min(&s, l, r) == mn);
            }
        }
        st_free(&s);
    }
    printf("segment tree (sum + min) OK\n");
    return 0;
}
