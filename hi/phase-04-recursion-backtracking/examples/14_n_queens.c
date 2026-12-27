/*
 * 14_n_queens.c
 * -------------
 * विषय : N-Queens - N x N बोर्ड पर N रानियाँ ऐसे रखें कि कोई दो एक-दूसरे पर
 *         हमला न करें (समान पंक्ति, स्तंभ या विकर्ण)।
 *
 * हर पंक्ति में एक रानी रखें, पंक्ति दर पंक्ति। पंक्ति r के लिए, हर वह स्तंभ c आज़माएँ जिस पर
 * हमला नहीं; रखें, पंक्ति r + 1 पर recurse करें, हटाएँ (backtrack)।
 *
 * तीन boolean ऐरे से O(1) सुरक्षा जाँच:
 *   col[c]            स्तंभ c भरा है
 *   diag1[r + c]      "/" विकर्णों में r + c स्थिर है   (0 .. 2N-2)
 *   diag2[r - c + N-1] "\" विकर्णों में r - c स्थिर है  (>= 0 करने के लिए खिसकाया)
 *
 * N = 1..10 के समाधान: 1 0 0 2 10 4 40 92 352 724
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAXN 12
static int N, col[MAXN], d1[2 * MAXN], d2[2 * MAXN], pos[MAXN];
static long long solutions;
static int printed;

static void print_board(void)
{
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) printf("%s", pos[r] == c ? " Q" : " .");
        printf("\n");
    }
}

void solve(int r)
{
    if (r == N) {                                  /* सभी पंक्तियाँ भर गईं */
        solutions++;
        if (!printed) { print_board(); printed = 1; }
        return;
    }
    for (int c = 0; c < N; c++) {
        if (col[c] || d1[r + c] || d2[r - c + N - 1]) continue;   /* हमला है */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 1;               /* रखें */
        pos[r] = c;
        solve(r + 1);                                            /* explore */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 0;               /* हटाएँ */
    }
}

int main(void)
{
    long long expect[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (N = 1; N <= 10; N++) {
        memset(col, 0, sizeof col); memset(d1, 0, sizeof d1); memset(d2, 0, sizeof d2);
        solutions = 0;
        printed = (N != 8);                        /* सिर्फ़ N = 8 के लिए एक बोर्ड प्रिंट करें */
        if (N == 8) printf("One solution for 8 queens:\n");
        solve(0);
        printf("N=%2d: %lld solutions\n", N, solutions);
        assert(solutions == expect[N]);
    }
    return 0;
}
