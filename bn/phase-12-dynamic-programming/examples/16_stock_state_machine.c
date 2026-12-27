/* উদাহরণ 16: STATE-MACHINE DP - নিয়মসহ stock trading।
 *
 * prices[i] = দিন i-এর দাম। প্রতিদিন তুমি একটি STATE-এ থাকো, আর DP প্রতিটি state-এর
 * সেরা profit রাখে:
 *   hold  - তোমার একটি share আছে          free - তোমার কিছু নেই (আর কিনতে পারো)
 *   cool  - আজ বিক্রি করেছ (কাল cooldown দিন: কেনা নয়)
 *   hold' = max(hold, free - price)              (রাখো, বা আজ কেনো)
 *   cool' = hold + price - fee                   (আজ বেচো)
 *   free' = max(free, cool)                      (বিশ্রাম, বা cooldown শেষ)
 * Variant: unlimited trade (cooldown নেই), transaction fee-সহ, cooldown-সহ,
 * সর্বোচ্চ K transaction (state = (ব্যবহৃত trade, holding))।
 * বাস্তব জীবন: যেকোনো "তুমি কয়েকটি mode-এর একটিতে আছ আর খরচ দিয়ে বদলাও" সমস্যা -
 * start-up খরচের ON/OFF machine, charging/discharging battery।
 * সব action sequence-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define NEG (-(1LL << 60))

long long profit(const int *p, int n, int cooldown, int fee)
{
    if (cooldown) {                                    /* তিনটি state: hold, cool (গতকাল বিক্রি... আজ), free */
        long long hold = NEG, cool = NEG, free_ = 0;
        for (int i = 0; i < n; i++) {
            long long nh = hold > free_ - p[i] ? hold : free_ - p[i];   /* রাখো, বা কেনো (শুধু free থেকে) */
            long long nc = hold == NEG ? NEG : hold + p[i] - fee;      /* আজ বেচো */
            long long nf = free_ > cool ? free_ : cool;                 /* বিশ্রাম; গতকালের বিক্রি ঠান্ডা হয় */
            hold = nh; cool = nc; free_ = nf;
        }
        return free_ > cool ? free_ : cool;
    }
    long long hold = NEG, cash = 0;                    /* cooldown নেই: দুটি state যথেষ্ট */
    for (int i = 0; i < n; i++) {
        long long nh = hold > cash - p[i] ? hold : cash - p[i];
        long long nc = (hold != NEG && hold + p[i] - fee > cash) ? hold + p[i] - fee : cash;
        hold = nh; cash = nc;
    }
    return cash;
}

long long profit_k(const int *p, int n, int K)         /* সর্বোচ্চ K-টি buy-sell জোড়া */
{
    long long buy[12], sell[12];
    for (int k = 0; k <= K; k++) { buy[k] = NEG; sell[k] = 0; }
    for (int i = 0; i < n; i++)
        for (int k = 1; k <= K; k++) {
            if (sell[k - 1] - p[i] > buy[k]) buy[k] = sell[k - 1] - p[i];       /* k-তম buy */
            if (buy[k] != NEG && buy[k] + p[i] > sell[k]) sell[k] = buy[k] + p[i];   /* k-তম sell */
        }
    return sell[K];
}

/* brute: প্রতিদিন কিছু না / কেনো / বেচো, নিয়ম মেনে */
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
    assert(profit(a, 5, 1, 0) == 3);                   /* 1 কেনো, 2 বেচো, cooldown, 0 কেনো, 2 বেচো */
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
