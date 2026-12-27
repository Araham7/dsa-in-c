/* Example 05: SUFFIX ARRAY + LCP array.
 *
 * SA = the starting positions of all suffixes, sorted alphabetically.
 *   s = "banana":  a(5) ana(3) anana(1) banana(0) na(4) nana(2)  -> SA = 5 3 1 0 4 2
 * Build by PREFIX DOUBLING: sort suffixes by their first 1, 2, 4, 8, ... characters;
 * the rank pair (rank[i], rank[i + k]) orders the first 2k characters. O(n log^2 n)
 * with qsort (O(n log n) with radix sort).
 * LCP[i] = longest common prefix of suffixes SA[i-1] and SA[i], in O(n) by KASAI's
 * algorithm (going through suffixes in text order, the LCP drops by at most 1).
 * Uses: substring search by binary search on SA, number of distinct substrings
 * = n(n+1)/2 - sum(LCP), longest repeated substring = max(LCP).
 * Real life: full-text indexes, genome analysis, data compression (bzip2's BWT).
 * Checked against sorting all suffixes with strcmp.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static int *rk, K, N;
static int cmp_pair(const void *a, const void *b)
{
    int i = *(const int *)a, j = *(const int *)b;
    if (rk[i] != rk[j]) return rk[i] - rk[j];
    int ri = i + K < N ? rk[i + K] : -1, rj = j + K < N ? rk[j + K] : -1;
    return ri - rj;
}

void suffix_array(const char *s, int n, int *sa)
{
    int *tmp = malloc(n * sizeof(int));
    rk = malloc(n * sizeof(int)); N = n;
    for (int i = 0; i < n; i++) { sa[i] = i; rk[i] = (unsigned char)s[i]; }
    for (K = 1; ; K *= 2) {
        qsort(sa, n, sizeof(int), cmp_pair);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) tmp[sa[i]] = tmp[sa[i - 1]] + (cmp_pair(&sa[i - 1], &sa[i]) < 0);
        memcpy(rk, tmp, n * sizeof(int));
        if (n == 0 || rk[sa[n - 1]] == n - 1) break;   /* all ranks distinct: done */
    }
    free(tmp); free(rk);
}

void lcp_kasai(const char *s, int n, const int *sa, int *lcp)   /* lcp[i] for i >= 1 */
{
    int *rank = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    if (n) lcp[0] = 0;
    for (int i = 0, h = 0; i < n; i++) {
        if (rank[i] == 0) { h = 0; continue; }
        int j = sa[rank[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[rank[i]] = h;
        if (h) h--;                                    /* the next suffix shares at least h-1 */
    }
    free(rank);
}

static const char *S;
static int cmp_suffix(const void *a, const void *b) { return strcmp(S + *(const int *)a, S + *(const int *)b); }

int main(void)
{
    int sa[2000], lcp[2000], ref[2000];
    suffix_array("banana", 6, sa);
    int want[] = {5, 3, 1, 0, 4, 2};
    for (int i = 0; i < 6; i++) assert(sa[i] == want[i]);
    lcp_kasai("banana", 6, sa, lcp);
    assert(lcp[1] == 1 && lcp[2] == 3 && lcp[3] == 0 && lcp[4] == 0 && lcp[5] == 2);
    char s[2001];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 1500);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, it % 3 ? 2 : 0));   /* some all-'a' strings */
        s[n] = '\0';
        suffix_array(s, n, sa);
        for (int i = 0; i < n; i++) ref[i] = i;
        S = s;
        qsort(ref, n, sizeof(int), cmp_suffix);
        for (int i = 0; i < n; i++) assert(sa[i] == ref[i]);
        lcp_kasai(s, n, sa, lcp);
        for (int i = 1; i < n; i++) { int h = 0; while (s[sa[i] + h] && s[sa[i] + h] == s[sa[i - 1] + h]) h++; assert(lcp[i] == h); }
    }
    printf("suffix array + LCP OK\n");
    return 0;
}
