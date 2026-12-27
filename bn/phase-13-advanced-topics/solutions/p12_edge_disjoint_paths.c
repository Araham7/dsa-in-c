/* সমস্যা 12: Directed graph-এ s থেকে t পর্যন্ত EDGE-DISJOINT path-এর সর্বোচ্চ সংখ্যা
 *             (কোনো রাস্তা দুবার ব্যবহার না করলে depot থেকে শহরে কতগুলো truck যেতে পারে),
 *             আর path-গুলো print করো।
 * প্রতিটি edge-কে capacity 1 দিয়ে max flow চালাও (Menger's theorem: উত্তর সেই edge-এর
 * ন্যূনতম সংখ্যা যা সরালে t s থেকে বিচ্ছিন্ন হয়)। তারপর path-গুলো
 * flow থেকে ছাড়াও: s থেকে বারবার flow-বাহী edge ধরে চলো, তা ব্যবহার করে ফেলো।
 * যাচাই: প্রতিটি বের করা path বৈধ আর নতুন edge ব্যবহার করে; সংখ্যা সব vertex subset-এর
 * brute-force minimum edge cut-এর সমান।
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
            flow_add(&f, u, v, 1);                      /* edge i হলো f-edge 2i, তার reverse 2i+1 */
        }
        int k = (int)flow_max(&f, s, t);
        int used[40] = {0}, paths = 0;                  /* edge i-তে flow = 1 - cap[2i] */
        for (int p = 0; p < k; p++) {
            int u = s, steps = 0;
            while (u != t) {
                int e;
                for (e = 0; e < ne; e++) if (eu[e] == u && f.cap[2 * e] == 0 && !used[e]) break;
                assert(e < ne);                         /* flow conservation একটি বের হওয়ার পথ নিশ্চিত করে */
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
