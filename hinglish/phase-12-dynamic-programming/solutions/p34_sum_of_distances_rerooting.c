/* Problem 34: Tree mein distances ka sum: HAR node v ke liye, v se baaki saare nodes tak
 *             distances ka sum.  n 10^5 tak -> O(n), O(n^2) nahi.
 * REROOTING DP (do passes):
 *   pass 1 (root 0 se post-order): size[v] = v ke subtree ke nodes,
 *          down[v] = v se uske subtree ke nodes tak distances ka sum
 *          down[v] = children c par (down[c] + size[c]) ka sum
 *   pass 2 (pre-order): root ko parent p se child c par le jaane par, c ke subtree ke size[c] nodes
 *          1 paas aate hain aur baaki n - size[c] nodes 1 door jaate hain:
 *          ans[c] = ans[p] - size[c] + (n - size[c])
 * Iterative (BFS order) taaki lambi chains stack overflow na karein.
 * Har node se BFS ke khilaaf jaancha gaya.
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
    for (int i = n - 1; i >= 0; i--) {                 /* pass 1: parents se pehle children */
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
        for (int s = 0; s < n; s++) {                  /* s se BFS */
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
