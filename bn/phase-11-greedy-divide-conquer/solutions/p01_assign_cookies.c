/* সমস্যা 01: Assign cookies। শিশু i আকার >= g[i]-এর cookie-তে খুশি;
 *             প্রতিটি শিশু সর্বোচ্চ একটি cookie পায়। খুশি শিশু maximise করো।
 * Greedy: দুটোই sort করো; সবচেয়ে কম লোভী শিশুকে সন্তুষ্ট করা ক্ষুদ্রতম cookie দাও
 * (two pointers)। বড় cookie ছোট চাহিদায় কখনো ভালো খরচ হয় না।
 * Brute force দিয়ে যাচাই: সব বরাদ্দ চেষ্টা করে maximum bipartite matching
 * (ছোট n)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int content_children(int *g, int n, int *s, int m)
{
    qsort(g, n, sizeof(int), cmp);
    qsort(s, m, sizeof(int), cmp);
    int i = 0;                                         /* সন্তুষ্ট করার পরের শিশু */
    for (int j = 0; j < m && i < n; j++) if (s[j] >= g[i]) i++;   /* cookie j শিশু i-কে খাওয়ায়, নইলে বাকি কারো জন্য cookie খুব ছোট */
    return i;
}

static int best;
static void brute(const int *g, int n, const int *s, int m, int child, int used, int cnt)
{
    if (cnt > best) best = cnt;
    if (child == n) return;
    brute(g, n, s, m, child + 1, used, cnt);           /* শিশু কিছু পায় না */
    for (int j = 0; j < m; j++) if (!(used >> j & 1) && s[j] >= g[child]) brute(g, n, s, m, child + 1, used | 1 << j, cnt + 1);
}

int main(void)
{
    int g1[] = {1, 2, 3}, s1[] = {1, 1}, g2[] = {1, 2}, s2[] = {1, 2, 3};
    assert(content_children(g1, 3, s1, 2) == 1 && content_children(g2, 2, s2, 3) == 2);
    int g[8], s[8];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 7), m = rnd(0, 7);
        for (int i = 0; i < n; i++) g[i] = rnd(1, 10);
        for (int j = 0; j < m; j++) s[j] = rnd(1, 10);
        best = 0;
        brute(g, n, s, m, 0, 0, 0);
        assert(content_children(g, n, s, m) == best);
    }
    printf("p01 OK\n");
    return 0;
}
