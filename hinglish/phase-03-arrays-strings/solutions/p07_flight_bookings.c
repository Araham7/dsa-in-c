/* Problem 07: 1..n numbered n flights. bookings[i] = {first, last, seats} har
 *             flight first..last par 'seats' seats reserve karta hai. Har flight ki kul seats return karo.
 *   bookings = [[1,2,10],[2,3,20],[2,5,25]], n = 5  ->  [10,55,45,25,25]
 * Saath hi: overlap karti meetings ki maximum sankhya (har meeting [s, e) +1 jodti hai).
 * Approach: difference array. O(n + bookings ki sankhya).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

void flights(int n, int bk[][3], int m, long long *ans)
{
    long long *D = calloc(n + 2, sizeof *D);
    if (!D) return;
    for (int i = 0; i < m; i++) {
        D[bk[i][0]]     += bk[i][2];      /* 'first' par jodna shuru karo */
        D[bk[i][1] + 1] -= bk[i][2];      /* 'last' ke baad ruko       */
    }
    long long run = 0;
    for (int f = 1; f <= n; f++) { run += D[f]; ans[f - 1] = run; }
    free(D);
}

/* 0..T-1 samay wali meetings [s, e) -> ek saath maximum meetings */
int max_overlap(int T, int mt[][2], int m)
{
    int *D = calloc(T + 1, sizeof *D), best = 0, run = 0;
    if (!D) return -1;
    for (int i = 0; i < m; i++) { D[mt[i][0]]++; D[mt[i][1]]--; }
    for (int t = 0; t < T; t++) { run += D[t]; if (run > best) best = run; }
    free(D);
    return best;
}

int main(void)
{
    int bk[][3] = { {1, 2, 10}, {2, 3, 20}, {2, 5, 25} };
    long long ans[5];
    flights(5, bk, 3, ans);
    long long e[] = {10, 55, 45, 25, 25};
    for (int i = 0; i < 5; i++) assert(ans[i] == e[i]);

    int mt[][2] = { {0, 30}, {5, 10}, {15, 20}, {8, 18} };
    assert(max_overlap(31, mt, 4) == 3);   /* samay 8-9 par: [0,30),[5,10),[8,18) */

    static int rb[200][3];
    long long got[100], want[100];
    for (int t = 0; t < 200; t++) {
        int n = rnd_range(1, 100), m = rnd_range(0, 200);
        memset(want, 0, sizeof want);
        for (int i = 0; i < m; i++) {
            rb[i][0] = rnd_range(1, n); rb[i][1] = rnd_range(rb[i][0], n); rb[i][2] = rnd_range(1, 100);
            for (int f = rb[i][0]; f <= rb[i][1]; f++) want[f - 1] += rb[i][2];
        }
        flights(n, rb, m, got);
        for (int f = 0; f < n; f++) assert(got[f] == want[f]);
    }
    printf("p07 OK\n");
    return 0;
}
