/* সমস্যা 19: ধনাত্মক সংখ্যার কোনো উপসেটের যোগফল কি ঠিক target?
 *             একটি পেলেই থামো।
 * Pruning ভাবনা:
 *   - অবরোহী ক্রমে sort করো যাতে বড় সংখ্যা আগে চেষ্টা হয় (target-এ দ্রুত পৌঁছাও)
 *   - remaining < 0 হলে -> মৃত শাখা
 *   - remaining > এখনো-না-দেখা সব সংখ্যার যোগফল হলে -> পৌঁছানো অসম্ভব -> মৃত
 * যোগফলের ওপর DP দিয়ে মিলিয়ে দেখা।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static long long suffix[64];
static long long nodes;

int can(const int *a, int n, int i, long long rem)
{
    nodes++;
    if (rem == 0) return 1;
    if (i == n || rem < 0 || rem > suffix[i]) return 0;     /* prune */
    return can(a, n, i + 1, rem - a[i]) || can(a, n, i + 1, rem);   /* || প্রথম সাফল্যে থামে */
}

static int desc(const void *x, const void *y) { return *(const int *)y - *(const int *)x; }

int subset_sum(int *a, int n, long long target)
{
    qsort(a, n, sizeof *a, desc);
    suffix[n] = 0;
    for (int i = n - 1; i >= 0; i--) suffix[i] = suffix[i + 1] + a[i];
    return can(a, n, 0, target);
}

int main(void)
{
    int a[] = {3, 34, 4, 12, 5, 2};
    assert(subset_sum(a, 6, 9) && !subset_sum(a, 6, 30));
    int r[30];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 30), target = rnd_range(1, 400);
        for (int i = 0; i < n; i++) r[i] = rnd_range(1, 40);
        char dp[2001];
        memset(dp, 0, sizeof dp);
        dp[0] = 1;
        for (int i = 0; i < n; i++) for (int s = 2000; s >= r[i]; s--) if (dp[s - r[i]]) dp[s] = 1;
        assert(subset_sum(r, n, target) == dp[target]);
    }
    printf("p19 OK\n");
    return 0;
}
