/* Problem 33: Har i ke liye, uske RIGHT mein kitne elements a[i] se chhote hain?
 *   [5, 2, 6, 1] -> [2, 1, 1, 0]
 * VALUE ranks par counts ke Fenwick tree ke saath RIGHT se scan karo:
 *   answer[i] = (pehle se daali values jinka rank < rank(a[i])).
 * Values bahut badi ya negative ho sakti hain, isliye pehle COORDINATE-COMPRESS: distinct
 * values sort karo aur har value ko uski position (1..m) se badlo.  O(n log n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmp(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }

void count_smaller(const int *a, int n, int *out)
{
    int *s = malloc((n + 1) * sizeof(int)), m = 0;
    for (int i = 0; i < n; i++) s[i] = a[i];
    qsort(s, n, sizeof(int), cmp);
    for (int i = 0; i < n; i++) if (i == 0 || s[i] != s[i - 1]) s[m++] = s[i];   /* distinct sorted values */
    int *bit = calloc(m + 1, sizeof(int));
    for (int i = n - 1; i >= 0; i--) {
        int lo = 0, hi = m - 1;                        /* binary search se rank, 1-based */
        while (lo < hi) { int mid = (lo + hi) / 2; if (s[mid] < a[i]) lo = mid + 1; else hi = mid; }
        int r = lo + 1, c = 0;
        for (int j = r - 1; j > 0; j -= j & -j) c += bit[j];       /* ranks < r gino */
        out[i] = c;
        for (int j = r; j <= m; j += j & -j) bit[j]++;             /* a[i] insert karo */
    }
    free(s); free(bit);
}

int main(void)
{
    int a[] = {5, 2, 6, 1}, o[4];
    count_smaller(a, 4, o);
    assert(o[0] == 2 && o[1] == 1 && o[2] == 1 && o[3] == 0);
    int b[2000], r[2000];
    for (int it = 0; it < 100; it++) {
        int n = rnd(0, 2000);
        for (int i = 0; i < n; i++) b[i] = rnd(0, 1) ? rnd(-5, 5) : rnd(-2000000000, 2000000000);
        count_smaller(b, n, r);
        for (int i = 0; i < n; i++) { int w = 0; for (int j = i + 1; j < n; j++) w += b[j] < b[i]; assert(r[i] == w); }
    }
    printf("p33 OK\n");
    return 0;
}
