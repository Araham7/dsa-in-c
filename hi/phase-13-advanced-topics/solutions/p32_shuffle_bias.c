/* प्रश्न 32: "Obvious" shuffle ग़लत क्यों है।
 *   सही (Fisher-Yates): i = n-1 से 1 तक: swap(a[i], a[rnd(0, i)])
 *   biased  (naive):        i = 0 .. n-1 के लिए:      swap(a[i], a[rnd(0, n-1)])
 * Naive n^n बराबर संभव swap sequences बनाता है, जो n! permutations में बराबर नहीं बँट सकते
 * जब n! n^n को divide नहीं करता (n = 3: 27 sequences, 6 permutations)।
 * n = 3 के लिए हर एक 60000 shuffles का experiment:
 *   Fisher-Yates: हर permutation ~10000 बार (5 sd के अंदर)
 *   naive:        सटीक theory कहती है counts 4/27, 5/27 ... हैं; हम जाँचते हैं कि सबसे
 *                 आम permutation सबसे कम वाले से साफ़ तौर पर ज़्यादा आता है।
 * साथ ही: सभी 27 naive sequences का सटीक enumeration counts 4,5,5,5,4,4 दिखाता है।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

static int perm_id(const int *a) { return a[0] * 9 + a[1] * 3 + a[2]; }   /* base-3 code */

void fisher_yates(int *a, int n) { for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = a[i]; a[i] = a[j]; a[j] = t; } }
void naive(int *a, int n)        { for (int i = 0; i < n; i++)      { int j = rnd(0, n - 1), t = a[i]; a[i] = a[j]; a[j] = t; } }

int main(void)
{
    int cf[27] = {0}, cn[27] = {0}, T = 60000;
    for (int t = 0; t < T; t++) {
        int a[3] = {0, 1, 2}, b[3] = {0, 1, 2};
        fisher_yates(a, 3); naive(b, 3);
        cf[perm_id(a)]++; cn[perm_id(b)]++;
    }
    double mean = T / 6.0, sd = sqrt(T * (1.0 / 6) * (5.0 / 6));
    int nperm = 0;
    for (int i = 0; i < 27; i++) if (cf[i]) { nperm++; assert(fabs(cf[i] - mean) < 5 * sd); }
    assert(nperm == 6);
    int mx = 0, mn = T;
    for (int i = 0; i < 27; i++) if (cn[i]) { if (cn[i] > mx) mx = cn[i]; if (cn[i] < mn) mn = cn[i]; }
    assert(mx - mn > 10 * sd);                         /* साफ़ तौर पर biased */
    /* सटीक: naive एल्गोरिदम के 27 swap choices enumerate करें */
    int exact[27] = {0}, ways4 = 0, ways5 = 0;
    for (int j0 = 0; j0 < 3; j0++) for (int j1 = 0; j1 < 3; j1++) for (int j2 = 0; j2 < 3; j2++) {
        int a[3] = {0, 1, 2}, js[3] = {j0, j1, j2};
        for (int i = 0; i < 3; i++) { int t = a[i]; a[i] = a[js[i]]; a[js[i]] = t; }
        exact[perm_id(a)]++;
    }
    for (int i = 0; i < 27; i++) { ways4 += exact[i] == 4; ways5 += exact[i] == 5; }
    assert(ways4 == 3 && ways5 == 3);                  /* 3 perms 4/27 आते हैं, 3 आते हैं 5/27 */
    printf("p32 OK\n");
    return 0;
}
