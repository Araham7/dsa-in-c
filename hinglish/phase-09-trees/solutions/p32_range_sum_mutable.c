/* Problem 32: Range Sum Query - Mutable: update(i, val) a[i] SET karta hai; sum(l, r).
 * Do jawab saath-saath:
 *   (a) Fenwick tree: "set" = add (val - old), 'old' ke liye array ki copy rakho
 *   (b) ITERATIVE bottom-up segment tree (koi recursion nahi, size 2n):
 *       leaves t[n..2n-1] par; parent p = i/2; query l aur r ko upar chalaati hai.
 * Dono brute force se jaanche gaye.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { long long *bit; int *a; int n; } Fen;
Fen fen_new(const int *a, int n)
{
    Fen f = {calloc(n + 1, sizeof(long long)), malloc(n * sizeof(int)), n};
    for (int i = 0; i < n; i++) {
        f.a[i] = a[i];
        for (int j = i + 1; j <= n; j += j & -j) f.bit[j] += a[i];
    }
    return f;
}
void fen_set(Fen *f, int i, int v) { long long d = v - f->a[i]; f->a[i] = v; for (int j = i + 1; j <= f->n; j += j & -j) f->bit[j] += d; }
static long long fen_pre(const Fen *f, int i) { long long s = 0; for (; i > 0; i -= i & -i) s += f->bit[i]; return s; }
long long fen_sum(const Fen *f, int l, int r) { return fen_pre(f, r + 1) - fen_pre(f, l); }

typedef struct { long long *t; int n; } Seg;           /* iterative segment tree */
Seg seg_new(const int *a, int n)
{
    Seg s = {calloc(2 * n, sizeof(long long)), n};
    for (int i = 0; i < n; i++) s.t[n + i] = a[i];
    for (int i = n - 1; i > 0; i--) s.t[i] = s.t[2 * i] + s.t[2 * i + 1];
    return s;
}
void seg_set(Seg *s, int i, int v) { for (s->t[i += s->n] = v; i > 1; i /= 2) s->t[i / 2] = s->t[i] + s->t[i ^ 1]; }
long long seg_sum(const Seg *s, int l, int r)          /* inclusive [l, r] */
{
    long long res = 0;
    for (l += s->n, r += s->n + 1; l < r; l /= 2, r /= 2) {
        if (l & 1) res += s->t[l++];                   /* l right child hai: use lo, right jao */
        if (r & 1) res += s->t[--r];                   /* r exclusive hai: left padosi lo */
    }
    return res;
}

int main(void)
{
    int a[] = {1, 3, 5};
    Fen f = fen_new(a, 3); Seg s = seg_new(a, 3);
    assert(fen_sum(&f, 0, 2) == 9 && seg_sum(&s, 0, 2) == 9);
    fen_set(&f, 1, 2); seg_set(&s, 1, 2);
    assert(fen_sum(&f, 0, 2) == 8 && seg_sum(&s, 0, 2) == 8);
    free(f.bit); free(f.a); free(s.t);
    int b[3000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 3000);
        for (int i = 0; i < n; i++) b[i] = rnd(-1000, 1000);
        f = fen_new(b, n); s = seg_new(b, n);
        for (int q = 0; q < 3000; q++) {
            if (rnd(0, 1)) { int i = rnd(0, n - 1), v = rnd(-1000, 1000); fen_set(&f, i, v); seg_set(&s, i, v); b[i] = v; }
            else {
                int l = rnd(0, n - 1), r = rnd(l, n - 1);
                long long w = 0;
                for (int i = l; i <= r; i++) w += b[i];
                assert(fen_sum(&f, l, r) == w && seg_sum(&s, l, r) == w);
            }
        }
        free(f.bit); free(f.a); free(s.t);
    }
    printf("p32 OK\n");
    return 0;
}
