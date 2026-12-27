/* Example 15: DP on TREES - every node's answer from its children's answers
 *             (post-order), often with TWO values per node.
 * Maximum weight INDEPENDENT SET (no two chosen nodes adjacent) - "house robber III":
 *   take[v] = w[v] + sum over children of skip[c]
 *   skip[v] = sum over children of max(take[c], skip[c])
 *   answer  = max(take[root], skip[root])
 * Also minimum VERTEX COVER (every edge has a chosen end) on the same tree:
 *   in[v]  = 1 + sum min(in[c], out[c])        out[v] = sum in[c]
 * (Kőnig / complement fact checked: on trees, cover size = n - max independent set
 *  for unit weights.)
 * Real life: inviting employees to a party where nobody comes with their direct
 * boss, maximising total fun (the classic "company party" problem).
 * Iterative post-order via BFS order reversed - no recursion depth problems.
 * Checked against brute force over subsets.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXN 2000
static int parent[MAXN], order[MAXN], head[MAXN], nxt[MAXN];

long long max_independent(int n, const int *w, long long *cover)   /* tree given by parent[], root 0 */
{
    static long long take[MAXN], skip[MAXN], cin[MAXN], cout[MAXN];
    for (int v = 0; v < n; v++) head[v] = -1;
    for (int v = 1; v < n; v++) { nxt[v] = head[parent[v]]; head[parent[v]] = v; }
    int h = 0, t = 0;
    order[t++] = 0;
    while (h < t) { int v = order[h++]; for (int c = head[v]; c != -1; c = nxt[c]) order[t++] = c; }
    for (int i = n - 1; i >= 0; i--) {                 /* reversed BFS order: children before parents */
        int v = order[i];
        take[v] = w[v]; skip[v] = 0; cin[v] = 1; cout[v] = 0;
        for (int c = head[v]; c != -1; c = nxt[c]) {
            take[v] += skip[c];
            skip[v] += take[c] > skip[c] ? take[c] : skip[c];
            cin[v] += cin[c] < cout[c] ? cin[c] : cout[c];
            cout[v] += cin[c];                         /* v not in the cover: every child must be */
        }
    }
    *cover = cin[0] < cout[0] ? cin[0] : cout[0];
    return take[0] > skip[0] ? take[0] : skip[0];
}

int main(void)
{
    int w[MAXN], ones[MAXN];
    long long cover;
    for (int i = 0; i < MAXN; i++) ones[i] = 1;
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 15);
        for (int v = 1; v < n; v++) parent[v] = rnd(0, v - 1);
        for (int v = 0; v < n; v++) w[v] = rnd(0, 20);
        long long best = 0, best1 = 0, minc = n;
        for (int mask = 0; mask < (1 << n); mask++) {
            int indep = 1, isCover = 1;
            long long s = 0;
            for (int v = 1; v < n; v++) {
                int a = mask >> v & 1, b = mask >> parent[v] & 1;
                if (a && b) indep = 0;
                if (!a && !b) isCover = 0;
            }
            for (int v = 0; v < n; v++) if (mask >> v & 1) s += w[v];
            if (indep && s > best) best = s;
            if (indep && __builtin_popcount(mask) > best1) best1 = __builtin_popcount(mask);
            if (isCover && __builtin_popcount(mask) < minc) minc = __builtin_popcount(mask);
        }
        assert(max_independent(n, w, &cover) == best);
        assert(max_independent(n, ones, &cover) == best1 && cover == minc && cover == n - best1);
    }
    printf("tree DP OK\n");
    return 0;
}
