/* Example 07: Maximum BIPARTITE MATCHING.
 *
 * Left set L (workers), right set R (jobs), edges = "kar sakta hai". Jitni ho sake utni jodiyan match karo,
 * har vertex zyada se zyada ek baar use.
 *   (a) KUHN ka algorithm: har left vertex ke liye, DFS se AUGMENTING PATH dhoondho:
 *       free job lo, ya abhi job pakde worker ko doosri job par jaane ko
 *       "kaho" (recursively). O(V E).
 *   (b) MAX FLOW ki tarah: source -> har worker (cap 1), worker -> job (cap 1),
 *       har job -> sink (cap 1). Max flow = max matching.
 * Asli zindagi: students ko projects, riders ko taxis, interns ko mentors,
 * machines ko tasks assign karna (har machine ek samay mein ek task).
 * Jaancha: Kuhn == flow == edge subsets par brute force.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/flow.h"
#include "../solutions/rnd.h"

#define MAXS 12
static int adj[MAXS][MAXS], nl, nr, match_r[MAXS];    /* match_r[j] = job j pakde worker, ya -1 */
static char seen[MAXS];

static int try_kuhn(int u)
{
    for (int v = 0; v < nr; v++) {
        if (!adj[u][v] || seen[v]) continue;
        seen[v] = 1;
        if (match_r[v] < 0 || try_kuhn(match_r[v])) { match_r[v] = u; return 1; }   /* free, ya uska maalik khisak sakta hai */
    }
    return 0;
}
int kuhn(void)
{
    int cnt = 0;
    memset(match_r, -1, sizeof match_r);
    for (int u = 0; u < nl; u++) { memset(seen, 0, sizeof seen); cnt += try_kuhn(u); }
    return cnt;
}

int by_flow(void)
{
    Flow f;
    int S = nl + nr, T = S + 1;
    flow_init(&f, nl + nr + 2, nl + nr + nl * nr);
    for (int u = 0; u < nl; u++) flow_add(&f, S, u, 1);
    for (int v = 0; v < nr; v++) flow_add(&f, nl + v, T, 1);
    for (int u = 0; u < nl; u++) for (int v = 0; v < nr; v++) if (adj[u][v]) flow_add(&f, u, nl + v, 1);
    int r = (int)flow_max(&f, S, T);
    flow_free(&f);
    return r;
}

int main(void)
{
    for (int it = 0; it < 2000; it++) {
        nl = rnd(1, 6); nr = rnd(1, 6);
        int eu[40], ev[40], m = 0;
        for (int u = 0; u < nl; u++) for (int v = 0; v < nr; v++) { adj[u][v] = rnd(0, 2) == 0; if (adj[u][v]) { eu[m] = u; ev[m] = v; m++; } }
        int best = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            int ul = 0, ur = 0, ok = 1;
            for (int i = 0; i < m && ok; i++) if (mask >> i & 1) { if ((ul >> eu[i] & 1) || (ur >> ev[i] & 1)) ok = 0; ul |= 1 << eu[i]; ur |= 1 << ev[i]; }
            if (ok && __builtin_popcount(mask) > best) best = __builtin_popcount(mask);
        }
        int k = kuhn();
        assert(k == best && by_flow() == best);
        for (int v = 0; v < nr; v++) if (match_r[v] >= 0) assert(adj[match_r[v]][v]);   /* matching asli hai */
    }
    printf("bipartite matching OK\n");
    return 0;
}
