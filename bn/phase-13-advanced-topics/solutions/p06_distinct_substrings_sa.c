/* সমস্যা 06: Suffix array দিয়ে আলাদা substring-এর সংখ্যা:
 *     n(n+1)/2 - sum of LCP
 * (প্রতিটি suffix substring-এ তার দৈর্ঘ্য যোগ করে (তার prefix); sorted ক্রমে আগের
 * suffix-এর সাথে LCP আগে দেখা prefix গোনে)।
 * আরও: lexicographic ক্রমে K-তম ক্ষুদ্রতম আলাদা substring, SA ক্রমে
 * suffix ধরে চলে (suffix sa[i] দৈর্ঘ্য lcp[i]+1 .. n - sa[i]-এর নতুন prefix
 * যোগ করে)।
 * সব substring store করে sort করে যাচাই।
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
        long long fresh = (n - sa[i]) - lcp[i];       /* এই suffix থেকে নতুন substring */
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
        for (int i = 0; i < k; i++) if (!d || strcmp(subs[i], subs[d - 1])) subs[d++] = subs[i]; else free(subs[i]);   /* শেষ রাখাটির সাথে তুলনা করো */
        assert(distinct_substrings(n, lcp) == d);
        for (int q = 0; q < 10; q++) { int kk = rnd(1, d); kth_substring(s, n, sa, lcp, kk, out); assert(!strcmp(out, subs[kk - 1])); }
        for (int i = 0; i < d; i++) free(subs[i]);
    }
    printf("p06 OK\n");
    return 0;
}
