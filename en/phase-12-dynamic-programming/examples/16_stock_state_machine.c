/* Example 16: STATE-MACHINE DP - stock trading with rules.
 *
 * prices[i] = price on day i. Each day you are in a STATE, and the DP keeps the best
 * profit for each state:
 *   hold  - you own one share          free - you own nothing (and may buy)
 *   cool  - you sold today (tomorrow is a cooldown day: no buying)
 *   hold' = max(hold, free - price)              (keep, or buy today)
 *   cool' = hold + price - fee                   (sell today)
 *   free' = max(free, cool)                      (rest, or cooldown ended)
 * Variants: unlimited trades (no cooldown), with a transaction fee, with cooldown,
 * at most K transactions (state = (trades used, holding)).
 * Real life: any "you are in one of a few modes and switch with costs" problem -
 * a machine that is ON/OFF with start-up cost, a battery charging/discharging.
 * Checked against brute force over all action sequences.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define NEG (-(1LL << 60))

long long profit(const int *p, int n, int cooldown, int fee)
{
    if (cooldown) {                                    /* three states: hold, cool (sold yesterday... today), free */
        long long hold = NEG, cool = NEG, free_ = 0;
        for (int i = 0; i < n; i++) {
            long long nh = hold > free_ - p[i] ? hold : free_ - p[i];   /* keep, or buy (only from free) */
            long long nc = hold == NEG ? NEG : hold + p[i] - fee;      /* sell today */
            long long nf = free_ > cool ? free_ : cool;                 /* rest; yesterday's sale cools down */
            hold = nh; cool = nc; free_ = nf;
        }
        return free_ > cool ? free_ : cool;
    }
    long long hold = NEG, cash = 0;                    /* no cooldown: two states are enough */
    for (int i = 0; i < n; i++) {
        long long nh = hold > cash - p[i] ? hold : cash - p[i];
        long long nc = (hold != NEG && hold + p[i] - fee > cash) ? hold + p[i] - fee : cash;
        hold = nh; cash = nc;
    }
    return cash;
}

long long profit_k(const int *p, int n, int K)         /* at most K buy-sell pairs */
{
    long long buy[12], sell[12];
    for (int k = 0; k <= K; k++) { buy[k] = NEG; sell[k] = 0; }
    for (int i = 0; i < n; i++)
        for (int k = 1; k <= K; k++) {
            if (sell[k - 1] - p[i] > buy[k]) buy[k] = sell[k - 1] - p[i];       /* k-th buy */
            if (buy[k] != NEG && buy[k] + p[i] > sell[k]) sell[k] = buy[k] + p[i];   /* k-th sell */
        }
    return sell[K];
}

/* brute: each day do nothing / buy / sell, respecting the rules */
static long long brute(const int *p, int n, int i, int holding, int blocked, int cooldown, int fee, int trades_left)
{
    if (i == n) return 0;
    long long best = brute(p, n, i + 1, holding, 0, cooldown, fee, trades_left);
    if (!holding && !blocked && trades_left) { long long r = -p[i] + brute(p, n, i + 1, 1, 0, cooldown, fee, trades_left - 1); if (r > best) best = r; }
    if (holding) { long long r = p[i] - fee + brute(p, n, i + 1, 0, cooldown, cooldown, fee, trades_left); if (r > best) best = r; }
    return best;
}

int main(void)
{
    int a[] = {1, 2, 3, 0, 2};
    assert(profit(a, 5, 1, 0) == 3);                   /* buy 1, sell 2, cooldown, buy 0, sell 2 */
    int x[14];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 12), fee = rnd(0, 3), K = rnd(0, 4);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 10);
        assert(profit(x, n, 0, fee) == brute(x, n, 0, 0, 0, 0, fee, 99));
        assert(profit(x, n, 1, fee) == brute(x, n, 0, 0, 0, 1, fee, 99));
        assert(profit_k(x, n, K) == brute(x, n, 0, 0, 0, 0, 0, K));
    }
    printf("stock state-machine DP OK\n");
    return 0;
}
