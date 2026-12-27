/* উদাহরণ 11: KRUSKAL দিয়ে MINIMUM SPANNING TREE।
 *
 * Spanning tree: সব vertex জোড়া V-1টি edge, cycle নেই।
 * MST: ন্যূনতম মোট weight-এর spanning tree।
 * Kruskal: edge weight অনুযায়ী sort করো; edge নাও যদি তা দুটি আলাদা
 * component জোড়ে (union-find বলে), বাদ দাও যদি cycle বন্ধ করে।
 * O(E log E)। Greedy কেন কাজ করে: CUT property - যেকোনো cut পার হওয়া
 * সবচেয়ে হালকা edge নেওয়া নিরাপদ।
 * বাস্তব জীবন: সবচেয়ে কম মোট দৈর্ঘ্যে সব গ্রাম জুড়তে cable / জলের পাইপ / রাস্তা
 * বসানো; clustering (শেষ k-1টি edge-এর আগে থামো -> k-টি cluster)।
 * সব edge subset-এ brute force দিয়ে যাচাই (ছোট graph)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int u, v, w; } Edge;
static int by_w(const void *a, const void *b) { return ((const Edge *)a)->w - ((const Edge *)b)->w; }
static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

/* মোট weight ফেরত দেয়, বা graph বিচ্ছিন্ন হলে -1; used[] বাছা edge চিহ্নিত করে */
long long kruskal(Edge *e, int m, int n, int *chosen_count)
{
    qsort(e, m, sizeof *e, by_w);
    int *p = malloc(n * sizeof(int)), taken = 0;
    for (int i = 0; i < n; i++) p[i] = i;
    long long total = 0;
    for (int i = 0; i < m && taken < n - 1; i++) {
        int a = find(p, e[i].u), b = find(p, e[i].v);
        if (a == b) continue;                          /* cycle বানাবে */
        p[a] = b;
        total += e[i].w;
        taken++;
    }
    free(p);
    *chosen_count = taken;
    return taken == n - 1 ? total : -1;
}

int main(void)
{
    /* গ্রাম demo */
    Edge v[] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 1}, {1, 3, 2}, {2, 3, 4}, {3, 4, 2}, {4, 5, 6}, {3, 5, 7}};
    int c;
    long long t = kruskal(v, 8, 6, &c);
    printf("cheapest cable to connect 6 villages: %lld (using %d links)\n", t, c);
    assert(t == 14 && c == 5);                         /* 1 + 2 + 2 + 3 + 6 */

    Edge e[12];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 7), m = rnd(0, 11);
        for (int i = 0; i < m; i++) { e[i].u = rnd(0, n - 1); e[i].v = rnd(0, n - 1); e[i].w = rnd(1, 9); }
        long long best = -1;
        for (int mask = 0; mask < (1 << m); mask++) {  /* ঠিক n-1টি edge-এর subset যা সবকিছু জোড়ে */
            if (__builtin_popcount(mask) != n - 1) continue;
            int p[7];
            for (int i = 0; i < n; i++) p[i] = i;
            int ok = 1; long long s = 0;
            for (int i = 0; i < m && ok; i++) if (mask >> i & 1) { int a = find(p, e[i].u), b = find(p, e[i].v); if (a == b) ok = 0; else { p[a] = b; s += e[i].w; } }
            if (ok && (best < 0 || s < best)) best = s;
        }
        if (n == 1) best = 0;
        Edge copy[12];
        for (int i = 0; i < m; i++) copy[i] = e[i];
        assert(kruskal(copy, m, n, &c) == best);
    }
    printf("Kruskal OK\n");
    return 0;
}
