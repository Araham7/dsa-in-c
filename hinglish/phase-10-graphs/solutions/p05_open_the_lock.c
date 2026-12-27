/* Problem 05: 4 wheels (0-9) wala lock "0000" se shuru hota hai. Ek move ek wheel ko
 *             ek kadam upar ya neeche ghumata hai (9 <-> 0 wrap). Kuch combinations DEADENDS hain
 *             (lock atak jaata hai). Target tak sabse kam moves, ya -1.
 *   deadends 0201 0101 0102 1212 2002, target 0202 -> 6
 * STATE-SPACE BFS: 10^4 combinations vertices hain, har ek ke 8 padosi.
 * "d0d1d2d3" ko number d0*1000 + d1*100 + d2*10 + d3 ki tarah encode karo -> saade arrays.
 * Saath mein: BIDIRECTIONAL BFS (dono siron se badho, hamesha chhoti frontier
 * expand karo) - same jawab, kahin kam states visit hote hain.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static const int P[4] = {1000, 100, 10, 1};
static int neighbours(int s, int *out)
{
    int k = 0;
    for (int i = 0; i < 4; i++) {
        int d = s / P[i] % 10;
        out[k++] = s + ((d + 1) % 10 - d) * P[i];      /* upar ghumao */
        out[k++] = s + ((d + 9) % 10 - d) * P[i];      /* neeche ghumao */
    }
    return k;
}

int open_lock(const char *dead, int target, int *visited_count)
{
    static int dist[10000], q[10000];
    for (int i = 0; i < 10000; i++) dist[i] = -1;
    for (int i = 0; i < 10000; i++) if (dead[i]) dist[i] = -2;   /* band */
    *visited_count = 0;
    if (dist[0] == -2) return -1;
    int h = 0, t = 0, nb[8];
    dist[0] = 0; q[t++] = 0;
    while (h < t) {
        int u = q[h++];
        (*visited_count)++;
        if (u == target) return dist[u];
        for (int k = neighbours(u, nb); k-- > 0; ) if (dist[nb[k]] == -1) { dist[nb[k]] = dist[u] + 1; q[t++] = nb[k]; }
    }
    return -1;
}

int open_lock_bidir(const char *dead, int target, int *visited_count)
{
    static signed char side[10000];                    /* 0 nahi dekha, 1 start se, 2 target se */
    static int dist[10000], fr[2][10000], nxt[10000];
    if (dead[0] || dead[target]) return -1;
    if (target == 0) return 0;
    memset(side, 0, sizeof side);
    int fn[2] = {1, 1};
    fr[0][0] = 0; fr[1][0] = target;
    side[0] = 1; side[target] = 2; dist[0] = dist[target] = 0;
    *visited_count = 2;
    while (fn[0] && fn[1]) {
        int s = fn[0] <= fn[1] ? 0 : 1, nn = 0, nb[8];  /* CHHOTI frontier expand karo */
        for (int i = 0; i < fn[s]; i++) {
            int u = fr[s][i];
            for (int k = neighbours(u, nb); k-- > 0; ) {
                int v = nb[k];
                if (dead[v]) continue;
                if (side[v] == 2 - s) return dist[u] + 1 + dist[v];   /* dono searches mil gaye */
                if (side[v]) continue;
                side[v] = (signed char)(s + 1); dist[v] = dist[u] + 1;
                nxt[nn++] = v; (*visited_count)++;
            }
        }
        memcpy(fr[s], nxt, nn * sizeof(int));
        fn[s] = nn;
    }
    return -1;
}

int main(void)
{
    static char dead[10000];
    int v1, v2;
    int ds[] = {201, 101, 102, 1212, 2002};
    for (int i = 0; i < 5; i++) dead[ds[i]] = 1;
    assert(open_lock(dead, 202, &v1) == 6 && open_lock_bidir(dead, 202, &v2) == 6);
    printf("target 0202: BFS visited %d states, bidirectional %d\n", v1, v2);
    for (int it = 0; it < 200; it++) {
        memset(dead, 0, sizeof dead);
        int nd = rnd(0, 3000);
        for (int i = 0; i < nd; i++) dead[rnd(0, 9999)] = 1;
        int target = rnd(0, 9999);
        assert(open_lock(dead, target, &v1) == open_lock_bidir(dead, target, &v2));
    }
    printf("p05 OK\n");
    return 0;
}
