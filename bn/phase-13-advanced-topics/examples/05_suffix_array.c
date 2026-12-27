/* উদাহরণ 05: SUFFIX ARRAY + LCP array।
 *
 * SA = সব suffix-এর শুরুর অবস্থান, বর্ণানুক্রমে sorted।
 *   s = "banana":  a(5) ana(3) anana(1) banana(0) na(4) nana(2)  -> SA = 5 3 1 0 4 2
 * PREFIX DOUBLING দিয়ে বানাও: suffix-গুলো তাদের প্রথম 1, 2, 4, 8, ... অক্ষর অনুযায়ী sort করো;
 * rank pair (rank[i], rank[i + k]) প্রথম 2k অক্ষরকে ক্রম দেয়। qsort-এ O(n log^2 n)
 * (radix sort-এ O(n log n))।
 * LCP[i] = suffix SA[i-1] আর SA[i]-এর longest common prefix, KASAI-এর
 * অ্যালগরিদমে O(n)-এ (text ক্রমে suffix ধরে চললে LCP সর্বোচ্চ 1 কমে)।
 * ব্যবহার: SA-তে binary search দিয়ে substring খোঁজা, আলাদা substring-এর সংখ্যা
 * = n(n+1)/2 - sum(LCP), দীর্ঘতম পুনরাবৃত্ত substring = max(LCP)।
 * বাস্তব জীবন: full-text index, genome analysis, data compression (bzip2-এর BWT)।
 * strcmp দিয়ে সব suffix sort করে যাচাই।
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
        if (n == 0 || rk[sa[n - 1]] == n - 1) break;   /* সব rank আলাদা: শেষ */
    }
    free(tmp); free(rk);
}

void lcp_kasai(const char *s, int n, const int *sa, int *lcp)   /* i >= 1-এর জন্য lcp[i] */
{
    int *rank = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    if (n) lcp[0] = 0;
    for (int i = 0, h = 0; i < n; i++) {
        if (rank[i] == 0) { h = 0; continue; }
        int j = sa[rank[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[rank[i]] = h;
        if (h) h--;                                    /* পরের suffix অন্তত h-1 share করে */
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
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, it % 3 ? 2 : 0));   /* কিছু all-'a' স্ট্রিং */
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
