/* Problem 12: Directed graph mein s se t tak EDGE-DISJOINT paths ki maximum sankhya
 *             (depot se city kitne trucks ja sakte hain agar koi sadak do baar use na ho),
 *             aur paths khud print karo.
 * Har edge ko capacity 1 do aur max flow chalao (Menger's theorem: jawab un edges ki
 * minimum sankhya hai jinhe hataane se t s se kat jaata hai). Phir paths ko
 * flow se chheelo: s se, baar-baar flow le jaate edge par chalo, use khatam karo.
 * Jaancha: har nikala path valid hai aur naye edges use karta hai; ginti saare vertex subsets par
 * brute-force minimum edge cut ke barabar hai.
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
            flow_add(&f, u, v, 1);                      /* edge i f-edge 2i hai, uska reverse 2i+1 */
        }
        int k = (int)flow_max(&f, s, t);
        int used[40] = {0}, paths = 0;                  /* edge i par flow = 1 - cap[2i] */
        for (int p = 0; p < k; p++) {
            int u = s, steps = 0;
            while (u != t) {
                int e;
                for (e = 0; e < ne; e++) if (eu[e] == u && f.cap[2 * e] == 0 && !used[e]) break;
                assert(e < ne);                         /* flow conservation ek nikaas ki guarantee deta hai */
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
