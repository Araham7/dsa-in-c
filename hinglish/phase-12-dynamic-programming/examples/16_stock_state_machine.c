/* Example 16: STATE-MACHINE DP - niyamon ke saath stock trading.
 *
 * prices[i] = din i ki price. Har din tum ek STATE mein hote ho, aur DP har state ke liye
 * best profit rakhta hai:
 *   hold  - tumhare paas ek share hai          free - tumhare paas kuch nahi (aur khareed sakte ho)
 *   cool  - tumne aaj becha (kal cooldown din hai: koi khareed nahi)
 *   hold' = max(hold, free - price)              (rakho, ya aaj khareedo)
 *   cool' = hold + price - fee                   (aaj becho)
 *   free' = max(free, cool)                      (aaram, ya cooldown khatam)
 * Variants: unlimited trades (koi cooldown nahi), transaction fee ke saath, cooldown ke saath,
 * zyada se zyada K transactions (state = (use hue trades, holding)).
 * Asli zindagi: koi bhi "tum kuch modes mein se ek mein ho aur cost ke saath badalte ho" problem -
 * start-up cost wali ON/OFF machine, charging/discharging battery.
 * Saare action sequences par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define NEG (-(1LL << 60))

long long profit(const int *p, int n, int cooldown, int fee)
{
    if (cooldown) {                                    /* teen states: hold, cool (kal becha... aaj), free */
        long long hold = NEG, cool = NEG, free_ = 0;
        for (int i = 0; i < n; i++) {
            long long nh = hold > free_ - p[i] ? hold : free_ - p[i];   /* rakho, ya khareedo (sirf free se) */
            long long nc = hold == NEG ? NEG : hold + p[i] - fee;      /* aaj becho */
            long long nf = free_ > cool ? free_ : cool;                 /* aaram; kal ki bikri thandi hoti hai */
            hold = nh; cool = nc; free_ = nf;
        }
        return free_ > cool ? free_ : cool;
    }
    long long hold = NEG, cash = 0;                    /* koi cooldown nahi: do states kaafi hain */
    for (int i = 0; i < n; i++) {
        long long nh = hold > cash - p[i] ? hold : cash - p[i];
        long long nc = (hold != NEG && hold + p[i] - fee > cash) ? hold + p[i] - fee : cash;
        hold = nh; cash = nc;
    }
    return cash;
}

long long profit_k(const int *p, int n, int K)         /* zyada se zyada K buy-sell jodiyan */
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

/* brute: har din kuch nahi / khareedo / becho, niyamon ka paalan karte hue */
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
    assert(profit(a, 5, 1, 0) == 3);                   /* 1 khareedo, 2 becho, cooldown, 0 khareedo, 2 becho */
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
