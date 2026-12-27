/* Problem 37: STATIC array par har query O(1) mein range MINIMUM queries.
 * SPARSE TABLE: sp[j][i] = min of a[i .. i + 2^j - 1].
 *   build: sp[j][i] = min(sp[j-1][i], sp[j-1][i + 2^(j-1)])        O(n log n)
 *   query [l, r]: k = floor(log2(r - l + 1));
 *                 min(sp[k][l], sp[k][r - 2^k + 1])                O(1)
 * Lambai 2^k ke do blocks OVERLAP karte hain, jo min/max/gcd ke liye theek hai
 * ("idempotent": min(x, x) = x) par sums ke liye NAHI.
 * Segment tree (har query O(log n)) aur brute force se tulna ki gayi.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 5000
#define LOG 13
static int sp[LOG][MAXN], lg[MAXN + 1];

void build(const int *a, int n)
{
    lg[1] = 0;
    for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    for (int i = 0; i < n; i++) sp[0][i] = a[i];
    for (int j = 1; (1 << j) <= n; j++)
        for (int i = 0; i + (1 << j) <= n; i++) {
            int x = sp[j - 1][i], y = sp[j - 1][i + (1 << (j - 1))];
            sp[j][i] = x < y ? x : y;
        }
}
int rmq(int l, int r)
{
    int k = lg[r - l + 1], x = sp[k][l], y = sp[k][r - (1 << k) + 1];
    return x < y ? x : y;
}

int main(void)
{
    int a[MAXN];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, MAXN);
        for (int i = 0; i < n; i++) a[i] = rnd(-100000, 100000);
        build(a, n);
        for (int q = 0; q < 3000; q++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1 < l + 200 ? n - 1 : l + 200);
            int m = a[l];
            for (int i = l; i <= r; i++) if (a[i] < m) m = a[i];
            assert(rmq(l, r) == m);
        }
    }
    printf("p37 OK\n");
    return 0;
}
