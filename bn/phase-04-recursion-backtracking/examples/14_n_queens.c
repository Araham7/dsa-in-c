/*
 * 14_n_queens.c
 * -------------
 * বিষয় : N-Queens - N x N বোর্ডে N-টি রানি এমনভাবে রাখো যাতে কোনো দুটি পরস্পরকে
 *         আক্রমণ না করে (একই সারি, কলাম বা কর্ণ)।
 *
 * প্রতি সারিতে একটি রানি, সারি ধরে ধরে। সারি r-এ প্রতিটি কলাম c চেষ্টা করো যা
 * আক্রান্ত নয়; বসাও, সারি r + 1-এ recurse করো, সরাও (backtrack)।
 *
 * তিনটি boolean অ্যারে দিয়ে O(1) নিরাপত্তা যাচাই:
 *   col[c]            কলাম c দখল
 *   diag1[r + c]      "/" কর্ণে r + c ধ্রুব   (0 .. 2N-2)
 *   diag2[r - c + N-1] "\" কর্ণে r - c ধ্রুব  (>= 0 করতে সরানো)
 *
 * N = 1..10-এর সমাধান: 1 0 0 2 10 4 40 92 352 724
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
    if (r == N) {                                  /* সব সারি ভরা */
        solutions++;
        if (!printed) { print_board(); printed = 1; }
        return;
    }
    for (int c = 0; c < N; c++) {
        if (col[c] || d1[r + c] || d2[r - c + N - 1]) continue;   /* আক্রান্ত */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 1;               /* বসাও */
        pos[r] = c;
        solve(r + 1);                                            /* explore */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 0;               /* সরাও */
    }
}

int main(void)
{
    long long expect[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (N = 1; N <= 10; N++) {
        memset(col, 0, sizeof col); memset(d1, 0, sizeof d1); memset(d2, 0, sizeof d2);
        solutions = 0;
        printed = (N != 8);                        /* শুধু N = 8-এ একটি বোর্ড প্রিন্ট করো */
        if (N == 8) printf("One solution for 8 queens:\n");
        solve(0);
        printf("N=%2d: %lld solutions\n", N, solutions);
        assert(solutions == expect[N]);
    }
    return 0;
}
