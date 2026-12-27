/* प्रश्न 36: Bus routes। routes[i] stops की list है जहाँ bus i जाती है (loop में)।
 *             Stop S से stop T तक लेने के लिए सबसे कम BUSES (-1 अगर असंभव)।
 * BFS जहाँ vertices BUSES हैं, stops नहीं: दो buses जुड़े हैं अगर
 * वे एक stop साझा करें। S से गुज़रने वाली सभी buses से शुरू करें (1 bus), T से गुज़रने वाली
 * किसी भी bus पर ख़त्म। Stop -> buses index इस्तेमाल करें ताकि buses की सभी जोड़ियाँ कभी compare न हों।
 * हर bus और हर stop एक बार expand होता है।
 * (stop) states पर "किसी भी bus से उसके किसी भी stop तक जाएँ" वाले BFS से जाँचा गया।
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
    int at[MAXS][MAXB], nat[MAXS] = {0};               /* stop -> उससे गुज़रने वाली buses */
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
            if (stop_done[s]) continue;                /* हर stop की bus list एक बार scan होती है */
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
        /* reference: stops पर BFS; एक "move" = current stop पर bus पकड़ें और उसके किसी भी stop तक जाएँ */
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
