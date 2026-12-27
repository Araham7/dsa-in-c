/* उदाहरण 16: STATE-MACHINE DP - नियमों के साथ stock trading।
 *
 * prices[i] = दिन i की price। हर दिन आप एक STATE में होते हैं, और DP हर state के लिए
 * best profit रखता है:
 *   hold  - आपके पास एक share है          free - आपके पास कुछ नहीं (और ख़रीद सकते हैं)
 *   cool  - आपने आज बेचा (कल cooldown दिन है: कोई ख़रीद नहीं)
 *   hold' = max(hold, free - price)              (रखें, या आज ख़रीदें)
 *   cool' = hold + price - fee                   (आज बेचें)
 *   free' = max(free, cool)                      (आराम, या cooldown ख़त्म)
 * Variants: unlimited trades (कोई cooldown नहीं), transaction fee के साथ, cooldown के साथ,
 * अधिकतम K transactions (state = (इस्तेमाल हुए trades, holding))।
 * असल ज़िंदगी: कोई भी "आप कुछ modes में से एक में हैं और cost के साथ बदलते हैं" प्रश्न -
 * start-up cost वाली ON/OFF machine, charging/discharging battery।
 * सभी action sequences पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define NEG (-(1LL << 60))

long long profit(const int *p, int n, int cooldown, int fee)
{
    if (cooldown) {                                    /* तीन states: hold, cool (कल बेचा... आज), free */
        long long hold = NEG, cool = NEG, free_ = 0;
        for (int i = 0; i < n; i++) {
            long long nh = hold > free_ - p[i] ? hold : free_ - p[i];   /* रखें, या ख़रीदें (सिर्फ़ free से) */
            long long nc = hold == NEG ? NEG : hold + p[i] - fee;      /* आज बेचें */
            long long nf = free_ > cool ? free_ : cool;                 /* आराम; कल की बिक्री ठंडी होती है */
            hold = nh; cool = nc; free_ = nf;
        }
        return free_ > cool ? free_ : cool;
    }
    long long hold = NEG, cash = 0;                    /* कोई cooldown नहीं: दो states काफ़ी हैं */
    for (int i = 0; i < n; i++) {
        long long nh = hold > cash - p[i] ? hold : cash - p[i];
        long long nc = (hold != NEG && hold + p[i] - fee > cash) ? hold + p[i] - fee : cash;
        hold = nh; cash = nc;
    }
    return cash;
}

long long profit_k(const int *p, int n, int K)         /* अधिकतम K buy-sell जोड़ियाँ */
{
    long long buy[12], sell[12];
    for (int k = 0; k <= K; k++) { buy[k] = NEG; sell[k] = 0; }
    for (int i = 0; i < n; i++)
        for (int k = 1; k <= K; k++) {
            if (sell[k - 1] - p[i] > buy[k]) buy[k] = sell[k - 1] - p[i];       /* k-वाँ buy */
            if (buy[k] != NEG && buy[k] + p[i] > sell[k]) sell[k] = buy[k] + p[i];   /* k-वाँ sell */
        }
    return sell[K];
}

/* brute: हर दिन कुछ नहीं / ख़रीदें / बेचें, नियमों का पालन करते हुए */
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
    assert(profit(a, 5, 1, 0) == 3);                   /* 1 ख़रीदें, 2 बेचें, cooldown, 0 ख़रीदें, 2 बेचें */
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
