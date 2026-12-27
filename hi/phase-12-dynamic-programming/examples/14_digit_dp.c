/* उदाहरण 14: DIGIT DP - [0, N] में digit property वाली संख्याएँ गिनें, N 10^18 तक।
 *   (a) कितनी संख्याओं <= N का digit sum ठीक S है?
 *   (b) कितनी संख्याओं <= N में कोई दो बराबर पास के अंक नहीं हैं?
 * N के अंकों पर बाएँ से चलें। STATE: (position, extra जानकारी, "tight")।
 *   tight = 1 जब तक अब तक का हर अंक N के अंक के बराबर है -> अगला अंक अधिकतम
 *           N के अंक तक जा सकता है; एक बार छोटा अंक चुना, हम free हैं (0..9)।
 *   सिर्फ़ non-tight states memoise करें (tight सिर्फ़ एक path पर होता है)।
 * (b) को "started" भी चाहिए (leading zeros असली अंक नहीं हैं: 0 0 7 बस 7 है)।
 * असल ज़िंदगी: एक range में valid IDs / registration numbers गिनना, "A और B के बीच कितनी
 * meter readings का digit sum 10 है", lottery-number पहेलियाँ।
 * N 2 * 10^5 तक सादी गिनती से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static int dig[20], nd;
static long long memoA[20][200];
static long long memoB[20][11][2];

static long long sumS(int pos, int left, int tight)    /* position pos से आगे digit sum 'left' वाली संख्याएँ */
{
    if (left < 0) return 0;
    if (pos == nd) return left == 0;
    if (!tight && memoA[pos][left] >= 0) return memoA[pos][left];
    int lim = tight ? dig[pos] : 9;
    long long r = 0;
    for (int d = 0; d <= lim; d++) r += sumS(pos + 1, left - d, tight && d == lim);
    if (!tight) memoA[pos][left] = r;
    return r;
}

static long long noAdj(int pos, int prev, int started, int tight)   /* prev = 10 मतलब "अभी कोई नहीं" */
{
    if (pos == nd) return 1;                           /* (0 को भी valid संख्या गिनता है) */
    if (!tight && memoB[pos][prev][started] >= 0) return memoB[pos][prev][started];
    int lim = tight ? dig[pos] : 9;
    long long r = 0;
    for (int d = 0; d <= lim; d++) {
        if (started && d == prev) continue;            /* बराबर पड़ोसी अनुमत नहीं */
        int st = started || d != 0;
        r += noAdj(pos + 1, st ? d : 10, st, tight && d == lim);
    }
    if (!tight) memoB[pos][prev][started] = r;
    return r;
}

static void load(long long N) { char s[24]; snprintf(s, sizeof s, "%lld", N); nd = (int)strlen(s); for (int i = 0; i < nd; i++) dig[i] = s[i] - '0'; memset(memoA, -1, sizeof memoA); memset(memoB, -1, sizeof memoB); }
long long count_digit_sum(long long N, int S) { load(N); return sumS(0, S, 1); }
long long count_no_adjacent(long long N) { load(N); return noAdj(0, 10, 0, 1); }

int main(void)
{
    for (int it = 0; it < 300; it++) {
        long long N = rnd(0, 200000);
        int S = rnd(0, 30);
        long long a = 0, b = 0;
        for (long long x = 0; x <= N; x++) {
            int s = 0, ok = 1, prev = -1;
            char buf[24]; snprintf(buf, sizeof buf, "%lld", x);
            for (int i = 0; buf[i]; i++) { s += buf[i] - '0'; if (buf[i] - '0' == prev) ok = 0; prev = buf[i] - '0'; }
            a += s == S; b += ok;
        }
        assert(count_digit_sum(N, S) == a && count_no_adjacent(N) == b);
    }
    printf("numbers <= 10^18 with digit sum 50: %lld\n", count_digit_sum(1000000000000000000LL, 50));
    printf("numbers <= 10^18 with no equal neighbours: %lld\n", count_no_adjacent(1000000000000000000LL));
    printf("digit DP OK\n");
    return 0;
}
