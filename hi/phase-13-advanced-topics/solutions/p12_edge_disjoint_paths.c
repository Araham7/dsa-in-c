/* प्रश्न 12: Directed graph में s से t तक EDGE-DISJOINT paths की अधिकतम संख्या
 *             (depot से city कितने trucks जा सकते हैं अगर कोई सड़क दो बार इस्तेमाल न हो),
 *             और paths ख़ुद print करें।
 * हर edge को capacity 1 दें और max flow चलाएँ (Menger's theorem: उत्तर उन edges की
 * न्यूनतम संख्या है जिन्हें हटाने से t s से कट जाता है)। फिर paths को
 * flow से छीलें: s से, बार-बार flow ले जाते edge पर चलें, उसे ख़त्म करें।
 * जाँचा: हर निकला path valid है और नए edges इस्तेमाल करता है; गिनती सभी vertex subsets पर
 * brute-force minimum edge cut के बराबर है।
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
            flow_add(&f, u, v, 1);                      /* edge i f-edge 2i है, उसका reverse 2i+1 */
        }
        int k = (int)flow_max(&f, s, t);
        int used[40] = {0}, paths = 0;                  /* edge i पर flow = 1 - cap[2i] */
        for (int p = 0; p < k; p++) {
            int u = s, steps = 0;
            while (u != t) {
                int e;
                for (e = 0; e < ne; e++) if (eu[e] == u && f.cap[2 * e] == 0 && !used[e]) break;
                assert(e < ne);                         /* flow conservation एक निकास की गारंटी देता है */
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
