/* Problem 30: Kam se kam railway platforms. Train i arr[i] par aati hai aur
 *             dep[i] (HHMM) par jaati hai. Platform [arr, dep] SAMET busy hai, isliye
 *             jis minute doosri jaati hai usi minute aane wali train ko naya platform chahiye.
 *   arr [900, 940, 950, 1100, 1500, 1800], dep [910, 1200, 1120, 1130, 1900, 2000] -> 3
 * Dono lists sort karo; ghoomo: agar agla aagman <= agla prasthaan -> platforms++.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int platforms(int *arr, int *dep, int n)
{
    qsort(arr, n, sizeof *arr, sc_cmp);
    qsort(dep, n, sizeof *dep, sc_cmp);
    int i = 0, j = 0, cur = 0, best = 0;
    while (i < n) {
        if (arr[i] <= dep[j]) { cur++; i++; if (cur > best) best = cur; }   /* samet: <= */
        else { cur--; j++; }
    }
    return best;
}

int main(void)
{
    int a[] = {900, 940, 950, 1100, 1500, 1800}, d[] = {910, 1200, 1120, 1130, 1900, 2000};
    assert(platforms(a, d, 6) == 3);
    int ar[100], dp[100], A[100], D[100];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 100);
        for (int i = 0; i < n; i++) { A[i] = ar[i] = sc_rand(0, 200); D[i] = dp[i] = ar[i] + sc_rand(0, 30); }
        int best = 0;
        for (int time = 0; time <= 240; time++) {
            int c = 0;
            for (int i = 0; i < n; i++) c += A[i] <= time && time <= D[i];
            if (c > best) best = c;
        }
        assert(platforms(ar, dp, n) == best);
    }
    printf("p30 OK\n");
    return 0;
}
