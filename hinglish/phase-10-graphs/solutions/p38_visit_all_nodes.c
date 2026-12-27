/* Problem 38: Connected undirected graph ke HAR NODE ko visit karne wala shortest path
 *             (kahin se bhi shuru, nodes aur edges dobara use ho sakte hain). Original problem mein
 *             n <= 12; yeh file MAXN = 10 tak allow karti hai.
 * STATE-SPACE BFS: state = (current node, ab tak visit hue nodes ka BITMASK).
 * n * 2^n states (12 * 4096 = 49152). Multi-source start: saare i ke liye (i, 1 << i).
 * Pehla state jiska mask sab ones ho jawab deta hai.
 * (Yeh Travelling Salesman Problem ka unweighted rishtedaar hai;
 *  bitmask-state idea Phase 12 mein "bitmask DP" ki tarah lautta hai.)
 * Brute force se jaancha: iterative deepening ke saath walks par DFS.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 10

int shortest_all(int n, int adj[][MAXN])
{
    if (n == 1) return 0;
    int full = (1 << n) - 1, S = n << n;
    int *dist = malloc(S * sizeof(int)), *q = malloc(S * sizeof(int)), h = 0, t = 0;
    for (int i = 0; i < S; i++) dist[i] = -1;
    for (int i = 0; i < n; i++) { int s = (i << n) | (1 << i); dist[s] = 0; q[t++] = s; }   /* state id = node * 2^n + mask */
    int ans = -1;
    while (h < t && ans < 0) {
        int s = q[h++], u = s >> n, mask = s & full;
        for (int v = 0; v < n; v++) {
            if (!adj[u][v]) continue;
            int ns = (v << n) | mask | (1 << v);
            if (dist[ns] >= 0) continue;
            dist[ns] = dist[s] + 1;
            if ((ns & full) == full) { ans = dist[ns]; break; }
            q[t++] = ns;
        }
    }
    free(dist); free(q);
    return ans;
}

static int N, A[MAXN][MAXN];
static int dfs(int u, int mask, int steps_left)        /* kya hum steps_left moves mein sab cover kar sakte hain? */
{
    if (mask == (1 << N) - 1) return 1;
    if (!steps_left) return 0;
    for (int v = 0; v < N; v++) if (A[u][v] && dfs(v, mask | 1 << v, steps_left - 1)) return 1;
    return 0;
}

int main(void)
{
    int star[MAXN][MAXN] = {{0, 1, 1, 1}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}};
    assert(shortest_all(4, star) == 4);                /* 1-0-2-0-3 */
    for (int it = 0; it < 300; it++) {
        N = rnd(1, 6);
        for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) A[i][j] = 0;
        for (int v = 1; v < N; v++) { int u = rnd(0, v - 1); A[u][v] = A[v][u] = 1; }   /* spanning tree ise connected rakhta hai */
        for (int k = rnd(0, 5); k > 0; k--) { int u = rnd(0, N - 1), v = rnd(0, N - 1); if (u != v) A[u][v] = A[v][u] = 1; }
        int want = 0;
        for (;; want++) { int ok = 0; for (int s = 0; s < N && !ok; s++) ok = dfs(s, 1 << s, want); if (ok) break; }
        assert(shortest_all(N, A) == want);
    }
    printf("p38 OK\n");
    return 0;
}
