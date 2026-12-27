/* प्रश्न 07: Balloons horizontal CLOSED intervals [xstart, xend] हैं। x पर सीधा ऊपर
 *             चलाया arrow हर उस balloon को फोड़ता है जहाँ xstart <= x <= xend।
 *             सब फोड़ने के लिए न्यूनतम arrows?
 *   [[10,16],[2,8],[1,6],[7,12]] -> 2   (x = 6 and x = 12)
 * END से sort करें; पहले न फूटे balloon के end पर चलाएँ; यह उस बिंदु से <= शुरू होने वाले
 * हर balloon को फोड़ता है। (Stabbing points = max disjoint set।)
 * ध्यान दें: coordinates INT_MIN/INT_MAX के पास हो सकते हैं - compare करें, घटाएँ नहीं।
 * Brute force से जाँचा: arrows सिर्फ़ balloon END points पर आज़माएँ (optimal
 * arrow हमेशा दाईं ओर किसी end point पर खिसकाया जा सकता है)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int s, e; } B;
static int by_end(const void *a, const void *b) { int x = ((const B *)a)->e, y = ((const B *)b)->e; return (x > y) - (x < y); }   /* कोई overflow नहीं */

int min_arrows(B *b, int n)
{
    if (!n) return 0;
    qsort(b, n, sizeof(B), by_end);
    int arrows = 1, x = b[0].e;
    for (int i = 1; i < n; i++) if (b[i].s > x) { arrows++; x = b[i].e; }
    return arrows;
}

int main(void)
{
    B a[] = {{10, 16}, {2, 8}, {1, 6}, {7, 12}}, c[] = {{INT_MIN, INT_MAX}, {INT_MAX, INT_MAX}, {INT_MIN, INT_MIN}};
    assert(min_arrows(a, 4) == 2 && min_arrows(c, 3) == 2);
    B x[10];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 9);
        for (int i = 0; i < n; i++) { x[i].s = rnd(0, 20); x[i].e = x[i].s + rnd(0, 6); }
        int want = n;                                  /* end points का हर subset arrows की तरह आज़माएँ */
        for (int mask = 0; mask < (1 << n); mask++) {
            int cnt = __builtin_popcount(mask);
            if (cnt >= want) continue;
            int ok = 1;
            for (int i = 0; i < n && ok; i++) {
                int hit = 0;
                for (int j = 0; j < n && !hit; j++) if ((mask >> j & 1) && x[i].s <= x[j].e && x[j].e <= x[i].e) hit = 1;
                ok = hit;
            }
            if (ok) want = cnt;
        }
        assert(min_arrows(x, n) == want);
    }
    printf("p07 OK\n");
    return 0;
}
