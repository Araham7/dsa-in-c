/* Problem 34: Sum of distances in a tree: for EVERY node v, the sum of distances
 *             from v to all other nodes.  n up to 10^5 -> O(n), not O(n^2).
 * REROOTING DP (two passes):
 *   pass 1 (post-order from root 0): size[v] = nodes in v's subtree,
 *          down[v] = sum of distances from v to nodes in its subtree
 *          down[v] = sum over children c of (down[c] + size[c])
 *   pass 2 (pre-order): moving the root from parent p to child c, the size[c] nodes
 *          of c's subtree get 1 closer and the other n - size[c] nodes get 1 farther:
 *          ans[c] = ans[p] - size[c] + (n - size[c])
 * Iterative (BFS order) so long chains don't overflow the stack.
 * Checked against BFS from every node.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

void sum_distances(int n, const int (*e)[2], long long *ans)
{
    int *head = malloc(n * sizeof(int)), *nxt = malloc(2 * n * sizeof(int)), *to = malloc(2 * n * sizeof(int));
    int *order = malloc(n * sizeof(int)), *par = malloc(n * sizeof(int)), m = 0;
    long long *size = malloc(n * sizeof(long long)), *down = malloc(n * sizeof(long long));
    for (int i = 0; i < n; i++) head[i] = -1;
    for (int i = 0; i < n - 1; i++) for (int s = 0; s < 2; s++) { to[m] = e[i][1 - s]; nxt[m] = head[e[i][s]]; head[e[i][s]] = m++; }
    int h = 0, t = 0;
    order[t++] = 0; par[0] = -1;
    while (h < t) { int v = order[h++]; for (int x = head[v]; x != -1; x = nxt[x]) if (to[x] != par[v]) { par[to[x]] = v; order[t++] = to[x]; } }
    for (int i = n - 1; i >= 0; i--) {                 /* pass 1: children before parents */
        int v = order[i];
        size[v] = 1; down[v] = 0;
        for (int x = head[v]; x != -1; x = nxt[x]) if (to[x] != par[v]) { size[v] += size[to[x]]; down[v] += down[to[x]] + size[to[x]]; }
    }
    ans[0] = down[0];
    for (int i = 1; i < n; i++) { int c = order[i]; ans[c] = ans[par[c]] - size[c] + (n - size[c]); }   /* pass 2 */
    free(head); free(nxt); free(to); free(order); free(par); free(size); free(down);
}

int main(void)
{
    int e[300][2];
    long long ans[300];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 200);
        for (int v = 1; v < n; v++) { e[v - 1][0] = rnd(0, v - 1); e[v - 1][1] = v; }
        sum_distances(n, e, ans);
        for (int s = 0; s < n; s++) {                  /* BFS from s */
            int d[300], q[300], h = 0, t = 0;
            for (int i = 0; i < n; i++) d[i] = -1;
            d[s] = 0; q[t++] = s;
            long long tot = 0;
            while (h < t) { int u = q[h++]; tot += d[u]; for (int i = 0; i < n - 1; i++) for (int k = 0; k < 2; k++) if (e[i][k] == u && d[e[i][1 - k]] < 0) { d[e[i][1 - k]] = d[u] + 1; q[t++] = e[i][1 - k]; } }
            assert(ans[s] == tot);
        }
    }
    printf("p34 OK\n");
    return 0;
}
