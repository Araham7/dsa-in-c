/* Problem 24: n shehar, weighted undirected sadkein, ek distance threshold T. Woh
 *             shehar return karo jahan se doori T ke andar SABSE KAM doosre shehar pahunch mein hon
 *             (barabari -> SABSE BADE number wala shehar).
 * FLOYD-WARSHALL se all-pairs distances (n <= 100), phir har row gino.
 * Har shehar se Dijkstra (O(V^2) array version) chalakar jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 60
#define BIG (1LL << 50)
static long long d[MAXN][MAXN];

int find_city(int n, int (*e)[3], int m, long long T)
{
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = i == j ? 0 : BIG;
    for (int i = 0; i < m; i++) {
        int a = e[i][0], b = e[i][1], w = e[i][2];
        if (w < d[a][b]) d[a][b] = d[b][a] = w;
    }
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
        if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];   /* BIG + BIG ab bhi long long mein fit hota hai */
    int best = -1, best_cnt = 1 << 30;
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int j = 0; j < n; j++) cnt += i != j && d[i][j] <= T;
        if (cnt <= best_cnt) { best_cnt = cnt; best = i; }   /* <= : baad wala (bada) shehar barabari jeetta hai */
    }
    return best;
}

int main(void)
{
    int e[][3] = {{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}};
    assert(find_city(4, e, 4, 4) == 3);
    int r[300][3];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, MAXN), m = rnd(0, 300);
        for (int i = 0; i < m; i++) { r[i][0] = rnd(0, n - 1); r[i][1] = rnd(0, n - 1); r[i][2] = rnd(1, 30); }
        long long T = rnd(0, 60);
        int want = -1, wc = 1 << 30;
        for (int s = 0; s < n; s++) {                  /* s se Dijkstra */
            long long dist[MAXN]; char done[MAXN] = {0};
            for (int i = 0; i < n; i++) dist[i] = BIG;
            dist[s] = 0;
            for (int k = 0; k < n; k++) {
                int u = -1;
                for (int i = 0; i < n; i++) if (!done[i] && (u < 0 || dist[i] < dist[u])) u = i;
                done[u] = 1;
                for (int i = 0; i < m; i++) for (int dir = 0; dir < 2; dir++) {
                    int a = r[i][dir], b = r[i][1 - dir];
                    if (a == u && dist[u] + r[i][2] < dist[b]) dist[b] = dist[u] + r[i][2];
                }
            }
            int cnt = 0;
            for (int j = 0; j < n; j++) cnt += j != s && dist[j] <= T;
            if (cnt <= wc) { wc = cnt; want = s; }
        }
        assert(find_city(n, r, m, T) == want);
    }
    printf("p24 OK\n");
    return 0;
}
