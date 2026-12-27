/* সমস্যা 36: Bus route। routes[i] হলো bus i যেসব stop-এ যায় তার list (loop-এ)।
 *             Stop S থেকে stop T পর্যন্ত সবচেয়ে কম BUS (-1 যদি অসম্ভব)।
 * BFS যেখানে vertex হলো BUS, stop নয়: দুটি bus যুক্ত যদি
 * তারা একটি stop ভাগ করে। S দিয়ে যাওয়া সব bus দিয়ে শুরু (1 bus), T দিয়ে যাওয়া
 * যেকোনো bus-এ শেষ। Stop -> bus index ব্যবহার করো যাতে সব bus-জোড়া কখনো তুলনা না হয়।
 * প্রতিটি bus আর stop একবার expand হয়।
 * (stop) state-এ "যেকোনো bus-এ তার যেকোনো stop-এ যাও" BFS দিয়ে যাচাই।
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
    int at[MAXS][MAXB], nat[MAXS] = {0};               /* stop -> তা দিয়ে যাওয়া bus */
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
            if (stop_done[s]) continue;                /* প্রতিটি stop-এর bus list একবার scan হয় */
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
        /* reference: stop-এ BFS; একটি "move" = বর্তমান stop-এ bus ধরে তার যেকোনো stop-এ যাও */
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
