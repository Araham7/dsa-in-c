/* Example 18: PROBABILITY and EXPECTED VALUE with DP.
 *   (a) throw n dice: probability of each total. dp[i][s] = ways to get sum s with i dice
 *       (counts, then divide by 6^n at the end - integers stay exact).
 *   (b) a random walk on a line 0..N with a "drunk" step +1 / -1 (p = 1/2 each); expected
 *       number of steps to reach either end starting from x.
 *       E[0] = E[N] = 0,  E[x] = 1 + (E[x-1] + E[x+1]) / 2
 *       This is a SYSTEM of equations (not a DAG!) - solve it with the "linear
 *       expectation" trick: E[x] = x (N - x), which we verify by simulation.
 *   (c) expected number of rolls of a fair die until a 6: E = 1 + (5/6) E -> E = 6.
 * Real life: board game odds, reliability of a system with failure probabilities,
 * expected time to complete a retrying network request.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "../solutions/rnd.h"

void dice_sums(int n, long long *ways)                 /* ways[s] for s = 0..6n */
{
    long long cur[61] = {0}, nxt[61];
    cur[0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s <= 6 * n; s++) nxt[s] = 0;
        for (int s = 0; s <= 6 * (i - 1); s++) if (cur[s]) for (int f = 1; f <= 6; f++) nxt[s + f] += cur[s];
        for (int s = 0; s <= 6 * n; s++) cur[s] = nxt[s];
    }
    for (int s = 0; s <= 6 * n; s++) ways[s] = cur[s];
}

int main(void)
{
    long long w[61];
    dice_sums(2, w);
    printf("two dice: P(sum = 7) = %lld/36\n", w[7]);
    assert(w[7] == 6 && w[2] == 1 && w[12] == 1);
    for (int n = 1; n <= 6; n++) {                     /* brute: enumerate all 6^n outcomes */
        long long b[61] = {0}, total = 1;
        dice_sums(n, w);
        for (int i = 0; i < n; i++) total *= 6;
        for (long long code = 0; code < total; code++) { long long c = code; int s = 0; for (int i = 0; i < n; i++) { s += c % 6 + 1; c /= 6; } b[s]++; }
        for (int s = 0; s <= 6 * n; s++) assert(w[s] == b[s]);
    }

    int N = 10;                                        /* (b) solve E[x] = 1 + (E[x-1]+E[x+1])/2 by iteration, compare with x(N-x) */
    double E[11] = {0};
    for (int iter = 0; iter < 20000; iter++) for (int x = 1; x < N; x++) E[x] = 1 + (E[x - 1] + E[x + 1]) / 2;
    for (int x = 0; x <= N; x++) assert(fabs(E[x] - x * (N - x)) < 1e-6);
    long long steps = 0; int trials = 20000;           /* simulation agrees (roughly) */
    for (int t = 0; t < trials; t++) { int x = 5; while (x > 0 && x < N) { x += rnd(0, 1) ? 1 : -1; steps++; } }
    printf("random walk 0..10 from 5: formula %d steps, simulation %.2f\n", 5 * 5, (double)steps / trials);
    assert(fabs((double)steps / trials - 25) < 1.5);

    long long rolls = 0;                               /* (c) */
    for (int t = 0; t < trials; t++) { do rolls++; while (rnd(1, 6) != 6); }
    printf("rolls until a 6: expected 6, simulated %.2f\n", (double)rolls / trials);
    assert(fabs((double)rolls / trials - 6) < 0.3);
    printf("probability DP OK\n");
    return 0;
}
