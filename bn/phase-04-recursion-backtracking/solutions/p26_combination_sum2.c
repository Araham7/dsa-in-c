/* সমস্যা 26: Combination sum II। প্রার্থীতে ডুপ্লিকেট থাকতে পারে; প্রতিটি উপাদান
 *             সর্বোচ্চ একবার ব্যবহার করা যায়; কোনো ডুপ্লিকেট সমাবেশ নয়।
 *   [10,1,2,7,6,1,5], 8 -> [1,1,6] [1,2,5] [1,7] [2,6]
 * পরের start i + 1 (পুনর্ব্যবহার নয়) আর সমান sibling বাদ দাও (i > start && c[i]==c[i-1])।
 * Bitmask brute force + sorted signature দিয়ে de-duplication-সহ মিলিয়ে দেখা।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static int found;
static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void cs2(const int *c, int n, int start, int rem)
{
    if (rem == 0) { found++; return; }
    for (int i = start; i < n; i++) {
        if (i > start && c[i] == c[i - 1]) continue;   /* ডুপ্লিকেট sibling */
        if (c[i] > rem) break;
        cs2(c, n, i + 1, rem - c[i]);
    }
}

int main(void)
{
    int a[] = {10, 1, 2, 7, 6, 1, 5};
    qsort(a, 7, sizeof(int), cmp);
    cs2(a, 7, 0, 8);
    assert(found == 4);

    static long long sig[1 << 14];
    for (int t = 0; t < 200; t++) {
        int n = rnd_range(1, 14), c[14], target = rnd_range(1, 20), m = 0;
        for (int i = 0; i < n; i++) c[i] = rnd_range(1, 6);
        qsort(c, n, sizeof(int), cmp);
        for (int mask = 0; mask < (1 << n); mask++) {    /* brute force: signature = প্রতিটি মানের গণনা */
            int s = 0; long long g = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { s += c[i]; g += 1LL << (4 * (c[i] - 1)); }
            if (s != target) continue;
            int dup = 0;
            for (int j = 0; j < m; j++) if (sig[j] == g) dup = 1;
            if (!dup) sig[m++] = g;
        }
        found = 0;
        cs2(c, n, 0, target);
        assert(found == m);
    }
    printf("p26 OK\n");
    return 0;
}
