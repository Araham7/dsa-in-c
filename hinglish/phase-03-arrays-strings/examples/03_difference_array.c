/*
 * 03_difference_array.c
 * ---------------------
 * Topic : Difference array - BAHUT SAARE "a[l..r] mein v jodo" updates har ek O(1) mein lagao,
 *         phir array ko ek baar O(n) mein dobara banao. (Prefix sums ka ulta.)
 *
 *   D[l] += v;  D[r+1] -= v;          mark karo badhot kahan shuru aur kahan rukti hai
 *   a[i] = D[0] + D[1] + ... + D[i]   D ka prefix sum values dobara banata hai
 *
 *   n = 6, updates: [1,3] par +2, [2,5] par +5
 *   D = [0, 2, 5, 0, -2, 0, -5]      (size n+1 taaki r+1 kabhi overflow na ho)
 *   a = [0, 2, 7, 7, 5, 5]
 */

#include <stdio.h>
#include <assert.h>

int main(void)
{
    enum { N = 6 };
    long long D[N + 1] = {0};

    int ups[][3] = { {1, 3, 2}, {2, 5, 5} };       /* {l, r, v} */
    for (int k = 0; k < 2; k++) {
        D[ups[k][0]]     += ups[k][2];
        D[ups[k][1] + 1] -= ups[k][2];
    }

    long long a[N], run = 0;
    for (int i = 0; i < N; i++) { run += D[i]; a[i] = run; }
    printf("result: ");
    for (int i = 0; i < N; i++) printf("%lld ", a[i]);
    printf("\n");

    long long expect[N] = {0, 2, 7, 7, 5, 5};
    for (int i = 0; i < N; i++) assert(a[i] == expect[i]);

    /* Aam upyog: "har stop par bus mein kitne log hain?",
       "har minute kitni meetings overlap karti hain?" */
    return 0;
}
