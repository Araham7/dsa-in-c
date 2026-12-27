/* Problem 01: Assign cookies. Bachcha i size >= g[i] ki cookie se khush hai;
 *             har bachche ko zyada se zyada ek cookie. Khush bachche maximise karo.
 * Greedy: dono sort karo; SABSE KAM laalchi bachche ko satisfy karne wali SABSE CHHOTI cookie do
 * (two pointers). Badi cookie chhoti zaroorat par kabhi behtar kharch nahi hoti.
 * Brute force se jaancha: saare assignments try karke maximum bipartite matching
 * (chhota n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int content_children(int *g, int n, int *s, int m)
{
    qsort(g, n, sizeof(int), cmp);
    qsort(s, m, sizeof(int), cmp);
    int i = 0;                                         /* satisfy karne wala agla bachcha */
    for (int j = 0; j < m && i < n; j++) if (s[j] >= g[i]) i++;   /* cookie j bachche i ko khilaati hai, warna cookie baaki kisi ke liye bahut chhoti */
    return i;
}

static int best;
static void brute(const int *g, int n, const int *s, int m, int child, int used, int cnt)
{
    if (cnt > best) best = cnt;
    if (child == n) return;
    brute(g, n, s, m, child + 1, used, cnt);           /* bachche ko kuch nahi milta */
    for (int j = 0; j < m; j++) if (!(used >> j & 1) && s[j] >= g[child]) brute(g, n, s, m, child + 1, used | 1 << j, cnt + 1);
}

int main(void)
{
    int g1[] = {1, 2, 3}, s1[] = {1, 1}, g2[] = {1, 2}, s2[] = {1, 2, 3};
    assert(content_children(g1, 3, s1, 2) == 1 && content_children(g2, 2, s2, 3) == 2);
    int g[8], s[8];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 7), m = rnd(0, 7);
        for (int i = 0; i < n; i++) g[i] = rnd(1, 10);
        for (int j = 0; j < m; j++) s[j] = rnd(1, 10);
        best = 0;
        brute(g, n, s, m, 0, 0, 0);
        assert(content_children(g, n, s, m) == best);
    }
    printf("p01 OK\n");
    return 0;
}
