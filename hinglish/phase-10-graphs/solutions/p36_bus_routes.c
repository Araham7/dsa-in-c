/* Problem 36: Bus routes. routes[i] stops ki list hai jahan bus i jaati hai (loop mein).
 *             Stop S se stop T tak lene ke liye sabse kam BUSES (-1 agar asambhav).
 * BFS jahan vertices BUSES hain, stops nahi: do buses jude hain agar
 * woh ek stop share karein. S se guzarne wali saari buses se shuru karo (1 bus), T se guzarne wali
 * kisi bhi bus par khatam. Stop -> buses index use karo taaki buses ki saari jodiyan kabhi compare na hon.
 * Har bus aur har stop ek baar expand hota hai.
 * (stop) states par "kisi bhi bus se uske kisi bhi stop tak jao" wale BFS se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXB 30
#define MAXS 60
#define MAXL 15

int fewest_buses(int nb, int (*route)[MAXL], const int *len, int S, int T)
{
    if (S == T) return 0;
    int at[MAXS][MAXB], nat[MAXS] = {0};               /* stop -> usse guzarne wali buses */
    for (int b = 0; b < nb; b++) for (int i = 0; i < len[b]; i++) {
        int s = route[b][i], dup = 0;
        for (int j = 0; j < nat[s]; j++) dup |= at[s][j] == b;
        if (!dup) at[s][nat[s]++] = b;
    }
    int dist[MAXB], q[MAXB], h = 0, t = 0;
    char stop_done[MAXS] = {0};
    for (int b = 0; b < nb; b++) dist[b] = -1;
    for (int j = 0; j < nat[S]; j++) { dist[at[S][j]] = 1; q[t++] = at[S][j]; }
    stop_done[S] = 1;
    while (h < t) {
        int b = q[h++];
        for (int i = 0; i < len[b]; i++) {
            int s = route[b][i];
            if (s == T) return dist[b];
            if (stop_done[s]) continue;                /* har stop ki bus list ek baar scan hoti hai */
            stop_done[s] = 1;
            for (int j = 0; j < nat[s]; j++) if (dist[at[s][j]] < 0) { dist[at[s][j]] = dist[b] + 1; q[t++] = at[s][j]; }
        }
    }
    return -1;
}

int main(void)
{
    int r1[MAXB][MAXL] = {{1, 2, 7}, {3, 6, 7}}, l1[] = {3, 3};
    assert(fewest_buses(2, r1, l1, 1, 6) == 2);
    int r[MAXB][MAXL], len[MAXB];
    for (int it = 0; it < 2000; it++) {
        int nb = rnd(1, MAXB), ns = rnd(1, MAXS);
        for (int b = 0; b < nb; b++) { len[b] = rnd(1, MAXL); for (int i = 0; i < len[b]; i++) r[b][i] = rnd(0, ns - 1); }
        int S = rnd(0, ns - 1), T = rnd(0, ns - 1);
        /* reference: stops par BFS; ek "move" = current stop par bus pakdo aur uske kisi bhi stop tak jao */
        int d[MAXS], q[MAXS], h = 0, t = 0;
        for (int i = 0; i < ns; i++) d[i] = -1;
        d[S] = 0; q[t++] = S;
        while (h < t) {
            int s = q[h++];
            for (int b = 0; b < nb; b++) {
                int has = 0;
                for (int i = 0; i < len[b]; i++) has |= r[b][i] == s;
                if (!has) continue;
                for (int i = 0; i < len[b]; i++) if (d[r[b][i]] < 0) { d[r[b][i]] = d[s] + 1; q[t++] = r[b][i]; }
            }
        }
        assert(fewest_buses(nb, r, len, S, T) == d[T]);
    }
    printf("p36 OK\n");
    return 0;
}
