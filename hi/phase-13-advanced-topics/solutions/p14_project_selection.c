/* प्रश्न 14: PROJECT SELECTION। हर project का एक profit p[i] है (ऋणात्मक = एक cost,
 *             जैसे machine ख़रीदना)। कुछ projects को दूसरे चाहिए (i needs j: अगर आप
 *             i करते हैं तो j भी करना होगा)। कुल profit maximise करने वाला set चुनें।
 * Classic min-cut model:
 *   - S -> i capacity p[i] के साथ अगर p[i] > 0      (इसे काटना = वह profit छोड़ना)
 *   - i -> T capacity -p[i] के साथ अगर p[i] < 0     (इसे काटना = वह cost चुकाना)
 *   - "i needs j" के लिए i -> j capacity INF के साथ   (कभी काटा नहीं जा सकता)
 *   उत्तर = (positive profits का sum) - min cut; चुना set = cut की S side।
 * Requirements का पालन करने वाले सभी subsets पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "flow.h"
#include "rnd.h"

#define INF (1LL << 40)

int main(void)
{
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 12), p[12], need[12] = {0}, nd = rnd(0, 2 * n);
        for (int i = 0; i < n; i++) p[i] = rnd(-15, 15);
        Flow f;
        flow_init(&f, n + 2, 3 * n + nd);
        int S = n, T = n + 1;
        long long pos = 0;
        for (int i = 0; i < n; i++) {
            if (p[i] > 0) { flow_add(&f, S, i, p[i]); pos += p[i]; }
            if (p[i] < 0) flow_add(&f, i, T, -p[i]);
        }
        for (int e = 0; e < nd; e++) { int i = rnd(0, n - 1), j = rnd(0, n - 1); if (i != j) { need[i] |= 1 << j; flow_add(&f, i, j, INF); } }
        long long best = pos - flow_max(&f, S, T);
        long long chosen = 0;                          /* cut की S side एक valid, optimal choice होनी चाहिए */
        for (int i = 0; i < n; i++) if (f.reach[i]) { chosen += p[i]; for (int j = 0; j < n; j++) if (need[i] >> j & 1) assert(f.reach[j]); }
        assert(chosen == best);
        long long want = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1;
            long long s = 0;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { if ((need[i] & mask) != need[i]) ok = 0; s += p[i]; }
            if (ok && s > want) want = s;
        }
        assert(best == want);
        flow_free(&f);
    }
    printf("p14 OK\n");
    return 0;
}
