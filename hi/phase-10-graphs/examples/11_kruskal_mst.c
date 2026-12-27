/* उदाहरण 11: KRUSKAL के साथ MINIMUM SPANNING TREE।
 *
 * Spanning tree: सभी vertices को जोड़ने वाली V-1 edges, कोई cycles नहीं।
 * MST: सबसे कम कुल weight वाला spanning tree।
 * Kruskal: edges को weight से sort करें; edge लें अगर वह दो अलग
 * components को जोड़े (union-find बताता है), छोड़ें अगर वह cycle बंद करे।
 * O(E log E)। Greedy क्यों काम करता है: CUT property - किसी भी cut को पार करने वाली
 * सबसे हल्की edge लेना सुरक्षित है।
 * असल ज़िंदगी: सबसे कम कुल लंबाई से सभी गाँव जोड़ने के लिए cable / पानी के pipe / सड़कें
 * बिछाना; clustering (आख़िरी k-1 edges से पहले रुकें -> k clusters)।
 * सभी edge subsets पर brute force से जाँचा गया (छोटे graphs)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int u, v, w; } Edge;
static int by_w(const void *a, const void *b) { return ((const Edge *)a)->w - ((const Edge *)b)->w; }
static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

/* कुल weight लौटाता है, या graph disconnected हो तो -1; used[] चुनी edges mark करता है */
long long kruskal(Edge *e, int m, int n, int *chosen_count)
{
    qsort(e, m, sizeof *e, by_w);
    int *p = malloc(n * sizeof(int)), taken = 0;
    for (int i = 0; i < n; i++) p[i] = i;
    long long total = 0;
    for (int i = 0; i < m && taken < n - 1; i++) {
        int a = find(p, e[i].u), b = find(p, e[i].v);
        if (a == b) continue;                          /* cycle बना देगा */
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
    /* गाँव demo */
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
        for (int mask = 0; mask < (1 << m); mask++) {  /* ठीक n-1 edges के subsets जो सब कुछ जोड़ते हैं */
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
