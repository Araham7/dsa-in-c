/* Problem 06: Na badalne wali 2D range-sum queries.
 *   S ek baar banao (O(R*C)), sum(r1,c1,r2,c2) ka jawab inclusion-exclusion se O(1) mein do.
 * Random matrices aur queries par brute-force jod se check kiya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

typedef struct { int R, C; long long *S; } Sum2D;   /* S (R+1) x (C+1) hai, flat */
#define AT(s, i, j) ((s)->S[(i) * ((s)->C + 1) + (j)])

int build(Sum2D *s, int R, int C, int g[R][C])
{
    s->R = R; s->C = C;
    s->S = calloc((size_t)(R + 1) * (C + 1), sizeof *s->S);
    if (!s->S) return 0;
    for (int i = 1; i <= R; i++)
        for (int j = 1; j <= C; j++)
            AT(s, i, j) = g[i - 1][j - 1] + AT(s, i - 1, j) + AT(s, i, j - 1) - AT(s, i - 1, j - 1);
    return 1;
}

long long query(const Sum2D *s, int r1, int c1, int r2, int c2)
{
    return AT(s, r2 + 1, c2 + 1) - AT(s, r1, c2 + 1) - AT(s, r2 + 1, c1) + AT(s, r1, c1);
}

int main(void)
{
    enum { R = 20, C = 25 };
    int g[R][C];
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) g[i][j] = rnd_range(-50, 50);
    Sum2D s;
    if (!build(&s, R, C, g)) return 1;
    for (int t = 0; t < 3000; t++) {
        int r1 = rnd_range(0, R - 1), r2 = rnd_range(r1, R - 1);
        int c1 = rnd_range(0, C - 1), c2 = rnd_range(c1, C - 1);
        long long b = 0;
        for (int i = r1; i <= r2; i++) for (int j = c1; j <= c2; j++) b += g[i][j];
        assert(query(&s, r1, c1, r2, c2) == b);
    }
    free(s.S);
    printf("p06 OK\n");
    return 0;
}
