/* Problem 37: Round-robin CPU scheduling. Processes (sab time 0 par aate hain)
 *             ke burst times hain; CPU har ek ko zyada se zyada q time units deta hai,
 *             phir adhoora ho to use ready queue ke PEECHE daal deta hai.
 *             Har process ka completion time, waiting time
 *             (= completion - burst) aur average waiting time nikaalo.
 *   bursts {10, 4, 5, 3}, q = 3:  completion {22, 16, 18, 12}  (trace dekho)
 * 1-tick-ek-baar simulation se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXP 64
void round_robin(const int *burst, int n, int q, int *finish)
{
    int rem[MAXP], queue[MAXP * 1000], h = 0, t = 0, time = 0;
    for (int i = 0; i < n; i++) { rem[i] = burst[i]; queue[t++] = i; }
    while (h < t) {
        int p = queue[h++];
        int run = rem[p] < q ? rem[p] : q;
        time += run;
        rem[p] -= run;
        if (rem[p]) queue[t++] = p;                 /* khatam nahi: line ke peeche */
        else finish[p] = time;
    }
}

static void tick_sim(const int *burst, int n, int q, int *finish)   /* reference */
{
    int rem[MAXP], queue[MAXP], h = 0, cnt = n, time = 0;
    for (int i = 0; i < n; i++) { rem[i] = burst[i]; queue[i] = i; }
    while (cnt) {
        int p = queue[h];
        for (int used = 0; used < q && rem[p]; used++) { rem[p]--; time++; }
        h = (h + 1) % MAXP; cnt--;
        if (rem[p]) { queue[(h + cnt) % MAXP] = p; cnt++; }
        else finish[p] = time;
    }
}

int main(void)
{
    int b[] = {10, 4, 5, 3}, f[4];
    round_robin(b, 4, 3, f);
    /* trace: P0 0-3, P1 3-6, P2 6-9, P3 9-12 done, P0 12-15, P1 15-16 done,
              P2 16-18 done, P0 18-21, P0 21-22 done */
    assert(f[0] == 22 && f[1] == 16 && f[2] == 18 && f[3] == 12);
    double avg = 0;
    for (int i = 0; i < 4; i++) avg += f[i] - b[i];
    printf("average waiting time = %.2f\n", avg / 4);      /* (12+12+13+9)/4 = 11.50 */
    int bb[MAXP], f1[MAXP], f2[MAXP];
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 20), q = rnd(1, 8);
        for (int i = 0; i < n; i++) bb[i] = rnd(1, 30);
        round_robin(bb, n, q, f1);
        tick_sim(bb, n, q, f2);
        for (int i = 0; i < n; i++) assert(f1[i] == f2[i]);
    }
    printf("p37 OK\n");
    return 0;
}
