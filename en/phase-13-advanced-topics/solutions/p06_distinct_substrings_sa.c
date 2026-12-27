/* Problem 06: Number of DISTINCT substrings with a suffix array:
 *     n(n+1)/2 - sum of LCP
 * (every suffix contributes its length in substrings (its prefixes); the LCP with the
 * previous suffix in sorted order counts prefixes already seen).
 * Also: the K-th smallest distinct substring in lexicographic order, by walking the
 * suffixes in SA order (suffix sa[i] contributes the new prefixes of lengths
 * lcp[i]+1 .. n - sa[i]).
 * Checked against storing all substrings and sorting them.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "sa.h"
#include "rnd.h"

long long distinct_substrings(int n, const int *lcp)
{
    long long total = (long long)n * (n + 1) / 2;
    for (int i = 1; i < n; i++) total -= lcp[i];
    return total;
}

void kth_substring(const char *s, int n, const int *sa, const int *lcp, long long k, char *out)   /* 1-based k */
{
    for (int i = 0; i < n; i++) {
        long long fresh = (n - sa[i]) - lcp[i];       /* new substrings from this suffix */
        if (k <= fresh) { int len = lcp[i] + (int)k; memcpy(out, s + sa[i], len); out[len] = '\0'; return; }
        k -= fresh;
    }
    out[0] = '\0';
}

static int cmps(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

int main(void)
{
    int sa[100], lcp[100];
    char s[100], out[100], *subs[5000];
    sa_build("banana", 6, sa); lcp_build("banana", 6, sa, lcp);
    assert(distinct_substrings(6, lcp) == 15);
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 60);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        sa_build(s, n, sa); lcp_build(s, n, sa, lcp);
        int k = 0;
        for (int i = 0; i < n; i++) for (int L = 1; i + L <= n; L++) { subs[k] = malloc(L + 1); memcpy(subs[k], s + i, L); subs[k][L] = '\0'; k++; }
        qsort(subs, k, sizeof(char *), cmps);
        int d = 0;
        for (int i = 0; i < k; i++) if (!d || strcmp(subs[i], subs[d - 1])) subs[d++] = subs[i]; else free(subs[i]);   /* compare with the last KEPT one */
        assert(distinct_substrings(n, lcp) == d);
        for (int q = 0; q < 10; q++) { int kk = rnd(1, d); kth_substring(s, n, sa, lcp, kk, out); assert(!strcmp(out, subs[kk - 1])); }
        for (int i = 0; i < d; i++) free(subs[i]);
    }
    printf("p06 OK\n");
    return 0;
}
