/* sa.h - suffix array (prefix doubling, O(n log^2 n)) and LCP (Kasai, O(n)).
 *   sa_build(s, n, sa);  lcp_build(s, n, sa, lcp);   lcp[i] = LCP(sa[i-1], sa[i]), lcp[0] = 0
 */
#ifndef SA_H
#define SA_H
#include <stdlib.h>
#include <string.h>

static int *sa_rk_, sa_k_, sa_n_;
static inline int sa_cmp_(const void *a, const void *b)
{
    int i = *(const int *)a, j = *(const int *)b;
    if (sa_rk_[i] != sa_rk_[j]) return sa_rk_[i] - sa_rk_[j];
    int ri = i + sa_k_ < sa_n_ ? sa_rk_[i + sa_k_] : -1, rj = j + sa_k_ < sa_n_ ? sa_rk_[j + sa_k_] : -1;
    return ri - rj;
}
static inline void sa_build(const char *s, int n, int *sa)
{
    if (n == 0) return;
    int *tmp = malloc(n * sizeof(int));
    sa_rk_ = malloc(n * sizeof(int)); sa_n_ = n;
    for (int i = 0; i < n; i++) { sa[i] = i; sa_rk_[i] = (unsigned char)s[i]; }
    for (sa_k_ = 1; ; sa_k_ *= 2) {
        qsort(sa, n, sizeof(int), sa_cmp_);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) tmp[sa[i]] = tmp[sa[i - 1]] + (sa_cmp_(&sa[i - 1], &sa[i]) < 0);
        memcpy(sa_rk_, tmp, n * sizeof(int));
        if (sa_rk_[sa[n - 1]] == n - 1) break;
    }
    free(tmp); free(sa_rk_);
}
static inline void lcp_build(const char *s, int n, const int *sa, int *lcp)
{
    if (n == 0) return;
    int *rank = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    lcp[0] = 0;
    for (int i = 0, h = 0; i < n; i++) {
        if (!rank[i]) { h = 0; continue; }
        int j = sa[rank[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[rank[i]] = h;
        if (h) h--;
    }
    free(rank);
}
#endif
