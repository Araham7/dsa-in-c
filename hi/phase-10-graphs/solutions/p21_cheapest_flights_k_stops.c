/* प्रश्न 21: src से dst तक अधिकतम k stops (k+1 flights) वाली सबसे सस्ती flight।
 * सादा Dijkstra stop सीमा अनदेखी करता है। BELLMAN-FORD, पर सिर्फ़ k+1 rounds, और
 * हर round को पिछले round की कीमतों की COPY से पढ़ना चाहिए - वरना
 * एक round कई flights जोड़कर सीमा तोड़ सकता है।
 * <= k+1 flights वाले सभी routes पर DFS से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 12
typedef struct { int u, v, w; } Flight;

long long cheapest(int n, const Flight *f, int m, int src, int dst, int k)
{
    long long cur[MAXN], prev[MAXN];
    for (int i = 0; i < n; i++) cur[i] = (1LL << 60);
    cur[src] = 0;
    for (int round = 0; round <= k; round++) {
        memcpy(prev, cur, sizeof cur);                 /* यह round सिर्फ़ पिछले round के मान इस्तेमाल करता है */
        for (int i = 0; i < m; i++)
            if (prev[f[i].u] < (1LL << 60) && prev[f[i].u] + f[i].w < cur[f[i].v]) cur[f[i].v] = prev[f[i].u] + f[i].w;
    }
    return cur[dst] < (1LL << 60) ? cur[dst] : -1;
}

static long long best;
static void dfs(int u, int dst, int flights_left, long long cost, const Flight *f, int m)
{
    if (u == dst && (best < 0 || cost < best)) best = cost;
    if (!flights_left) return;
    for (int i = 0; i < m; i++) if (f[i].u == u) dfs(f[i].v, dst, flights_left - 1, cost + f[i].w, f, m);
}

int main(void)
{
    Flight f[] = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
    assert(cheapest(4, f, 5, 0, 3, 1) == 700 && cheapest(4, f, 5, 0, 3, 2) == 400);
    Flight r[20];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(2, 7), m = rnd(0, 14), k = rnd(0, 4);
        for (int i = 0; i < m; i++) { r[i].u = rnd(0, n - 1); r[i].v = rnd(0, n - 1); r[i].w = rnd(1, 50); }
        int s = rnd(0, n - 1), d = rnd(0, n - 1);
        best = -1;
        dfs(s, d, k + 1, 0, r, m);
        assert(cheapest(n, r, m, s, d, k) == best);
    }
    printf("p21 OK\n");
    return 0;
}
