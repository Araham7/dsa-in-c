/* Problem 12: Maximum number of EDGE-DISJOINT paths from s to t in a directed graph
 *             (how many trucks can go from depot to city if no road may be used twice),
 *             and print the paths themselves.
 * Give every edge capacity 1 and run max flow (Menger's theorem: the answer equals the
 * minimum number of edges whose removal disconnects t from s). Then peel the paths
 * off the flow: from s, repeatedly follow an edge carrying flow, consume it.
 * Checked: each extracted path is valid and uses fresh edges; the count equals the
 * brute-force minimum edge cut over all vertex subsets.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "flow.h"
#include "rnd.h"

int main(void)
{
    for (int it = 0; it < 2000; it++) {
        int n = rnd(2, 9), s = 0, t = n - 1, E = rnd(0, 3 * n), eu[40], ev[40], ne = 0;
        Flow f;
        flow_init(&f, n, 40);
        for (int i = 0; i < E; i++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            if (u == v) continue;
            eu[ne] = u; ev[ne] = v; ne++;
            flow_add(&f, u, v, 1);                      /* edge i is f-edge 2i, its reverse 2i+1 */
        }
        int k = (int)flow_max(&f, s, t);
        int used[40] = {0}, paths = 0;                  /* flow on edge i = 1 - cap[2i] */
        for (int p = 0; p < k; p++) {
            int u = s, steps = 0;
            while (u != t) {
                int e;
                for (e = 0; e < ne; e++) if (eu[e] == u && f.cap[2 * e] == 0 && !used[e]) break;
                assert(e < ne);                         /* flow conservation guarantees an exit */
                used[e] = 1; u = ev[e];
                assert(++steps <= ne);
            }
            paths++;
        }
        assert(paths == k);
        int best = 1 << 30;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!(mask & 1) || (mask >> t & 1)) continue;
            int cut = 0;
            for (int e = 0; e < ne; e++) cut += (mask >> eu[e] & 1) && !(mask >> ev[e] & 1);
            if (cut < best) best = cut;
        }
        assert(best == k);
        flow_free(&f);
    }
    printf("p12 OK\n");
    return 0;
}
