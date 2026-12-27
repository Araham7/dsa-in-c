/* प्रश्न 34: एक सीधी रेखा पर पड़ने वाले बिंदुओं की अधिकतम संख्या।
 *   (1,1) (3,2) (5,3) (4,1) (2,3) (1,4) -> 4
 * हर anchor बिंदु i के लिए, बाकी बिंदुओं को दिशा i -> j से group करें।
 * कभी floating-point slope इस्तेमाल न करें (0.1 + 0.2 != 0.3)। Reduced
 * fraction (dy/g, dx/g) इस्तेमाल करें जहाँ g = gcd(|dx|, |dy|) और fixed चिह्न (dx > 0, या
 * dx == 0 और dy > 0), फिर उसे एक 64-bit key में pack करें। Duplicate बिंदु anchor से
 * गुज़रने वाली हर रेखा के लिए गिने जाते हैं। O(n^2)।
 * O(n^3) cross-product परीक्षण से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

int max_points(const int (*p)[2], int n)
{
    if (n <= 2) return n;
    int best = 0;
    HMap *m = hm_new(n);
    for (int i = 0; i < n; i++) {
        int dup = 1, local = 0;                          /* dup anchor को भी गिनता है */
        for (int j = i + 1; j < n; j++) {
            int dx = p[j][0] - p[i][0], dy = p[j][1] - p[i][1];
            if (dx == 0 && dy == 0) { dup++; continue; }
            int g = gcd(abs(dx), abs(dy));
            dx /= g; dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }   /* दोनों दिशाओं के लिए एक चिह्न */
            long long key = ((long long)dx << 32) ^ (unsigned)dy;
            long long c = ++*hm_ref(m, key, 0);
            if (c > local) local = (int)c;
        }
        if (local + dup > best) best = local + dup;
        hm_free(m);
        m = hm_new(n);                                   /* अगले anchor के लिए नया map */
    }
    hm_free(m);
    return best;
}

int main(void)
{
    int a[][2] = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
    assert(max_points(a, 6) == 4);
    int b[][2] = {{1, 1}, {1, 1}, {2, 2}, {2, 2}};
    assert(max_points(b, 4) == 4);
    static int p[150][2];
    for (int t = 0; t < 100; t++) {
        int n = rnd(0, 120);
        for (int i = 0; i < n; i++) { p[i][0] = rnd(-6, 6); p[i][1] = rnd(-6, 6); }
        int want = n < 2 ? n : 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            int c = 0;
            int same = p[i][0] == p[j][0] && p[i][1] == p[j][1];
            for (int k = 0; k < n; k++) {
                long long cross = (long long)(p[j][0] - p[i][0]) * (p[k][1] - p[i][1]) - (long long)(p[j][1] - p[i][1]) * (p[k][0] - p[i][0]);
                if (same ? (p[k][0] == p[i][0] && p[k][1] == p[i][1]) : cross == 0) c++;
            }
            if (c > want) want = c;
        }
        assert(max_points((const int (*)[2])p, n) == want);
    }
    printf("p34 OK\n");
    return 0;
}
