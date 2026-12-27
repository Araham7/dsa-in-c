/* Problem 10: Partition equal subset sum: kya array ko BARABAR sums wale do hisson mein
 *             toda ja sakta hai? Ek hissa bhi return karo.
 * Odd total -> nahi. Warna T = total / 2 ke saath subset sum, ek 2-D "reached"
 * table rakhte hue taaki dobara bana sakein ki kaun se numbers aadha banate hain.
 * Brute force se jaancha; dobara bana subset verify kiya jaata hai.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 20
#define MAXT 1000
static char can[MAXN + 1][MAXT + 1];

int partition(const int *a, int n, int *pick)          /* ek aadhe ke liye pick[i] = 1 */
{
    int S = 0;
    for (int i = 0; i < n; i++) S += a[i];
    if (S % 2) return 0;
    int T = S / 2;
    memset(can, 0, sizeof can);
    can[0][0] = 1;
    for (int i = 1; i <= n; i++) for (int s = 0; s <= T; s++)
        can[i][s] = can[i - 1][s] || (s >= a[i - 1] && can[i - 1][s - a[i - 1]]);
    if (!can[n][T]) return 0;
    for (int i = n, s = T; i > 0; i--) {               /* dobara banao */
        if (can[i - 1][s]) pick[i - 1] = 0;
        else { pick[i - 1] = 1; s -= a[i - 1]; }
    }
    return 1;
}

int main(void)
{
    int a[] = {1, 5, 11, 5}, b[] = {1, 2, 3, 5}, pick[MAXN];
    assert(partition(a, 4, pick) && !partition(b, 4, pick));
    int x[MAXN];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 16), S = 0;
        for (int i = 0; i < n; i++) { x[i] = rnd(1, 30); S += x[i]; }
        int want = 0;
        for (int mask = 0; mask < (1 << n) && !want; mask++) { int s = 0; for (int i = 0; i < n; i++) if (mask >> i & 1) s += x[i]; if (2 * s == S) want = 1; }
        int got = partition(x, n, pick);
        assert(got == want);
        if (got) { int s = 0; for (int i = 0; i < n; i++) if (pick[i]) s += x[i]; assert(2 * s == S); }
    }
    printf("p10 OK\n");
    return 0;
}
