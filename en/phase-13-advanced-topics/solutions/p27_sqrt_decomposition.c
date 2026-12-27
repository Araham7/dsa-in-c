/* Problem 27: An array with
 *   add(l, r, x)        - add x to every a[i], l <= i <= r
 *   count_ge(l, r, x)   - how many a[i] >= x in [l, r]
 * Segment trees can't do count_ge easily; SQRT DECOMPOSITION can:
 * cut the array into blocks of size ~sqrt(n); every block keeps a SORTED copy and a
 * lazy "added to the whole block" value.
 *   - full blocks: add -> lazy += x;  count -> binary search in the sorted copy
 *   - partial blocks (the two ends): update elements directly, re-sort that block
 * O(sqrt(n) log n) per operation. Checked against the plain array.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 4000
static long long a[MAXN], srt[MAXN], lazy[MAXN];
static int n, B;

static int cmpl(const void *x, const void *y) { long long p = *(const long long *)x, q = *(const long long *)y; return (p > q) - (p < q); }
static void rebuild(int b)
{
    int lo = b * B, hi = lo + B < n ? lo + B : n;
    memcpy(srt + lo, a + lo, (hi - lo) * sizeof(long long));
    qsort(srt + lo, hi - lo, sizeof(long long), cmpl);
}
void add(int l, int r, long long x)
{
    int bl = l / B, br = r / B;
    if (bl == br) { for (int i = l; i <= r; i++) a[i] += x; rebuild(bl); return; }
    for (int i = l; i < (bl + 1) * B; i++) a[i] += x;
    rebuild(bl);
    for (int b = bl + 1; b < br; b++) lazy[b] += x;
    for (int i = br * B; i <= r; i++) a[i] += x;
    rebuild(br);
}
static int block_ge(int b, long long x)                /* in the whole block: elements with a + lazy >= x */
{
    int lo = b * B, hi = lo + B < n ? lo + B : n, L = lo, R = hi;
    long long need = x - lazy[b];
    while (L < R) { int m = (L + R) / 2; if (srt[m] >= need) R = m; else L = m + 1; }
    return hi - L;
}
int count_ge(int l, int r, long long x)
{
    int bl = l / B, br = r / B, c = 0;
    if (bl == br) { for (int i = l; i <= r; i++) c += a[i] + lazy[bl] >= x; return c; }
    for (int i = l; i < (bl + 1) * B; i++) c += a[i] + lazy[bl] >= x;
    for (int b = bl + 1; b < br; b++) c += block_ge(b, x);
    for (int i = br * B; i <= r; i++) c += a[i] + lazy[br] >= x;
    return c;
}

int main(void)
{
    static long long ref[MAXN];
    for (int it = 0; it < 20; it++) {
        n = rnd(1, MAXN); B = (int)sqrt((double)n) + 1;
        for (int i = 0; i < n; i++) ref[i] = a[i] = rnd(-1000, 1000);
        memset(lazy, 0, sizeof lazy);
        for (int b = 0; b * B < n; b++) rebuild(b);
        for (int op = 0; op < 3000; op++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) { long long x = rnd(-50, 50); add(l, r, x); for (int i = l; i <= r; i++) ref[i] += x; }
            else { long long x = rnd(-1200, 1200); int c = 0; for (int i = l; i <= r; i++) c += ref[i] >= x; assert(count_ge(l, r, x) == c); }
        }
    }
    printf("p27 OK\n");
    return 0;
}
