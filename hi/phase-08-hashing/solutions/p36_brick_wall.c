/* प्रश्न 36: Brick wall। हर पंक्ति ईंट की चौड़ाइयों की list है (हर पंक्ति की
 *             कुल चौड़ाई समान है)। ऊपर से नीचे एक खड़ी रेखा खींचें जो
 *             सबसे कम ईंटों को काटे (joint से गुज़रना ईंट नहीं काटता; दोनों
 *             बाहरी किनारे अनुमत नहीं)।
 *   rows: [1,2,2,1] [3,1,2] [1,3,2] [2,4] [3,1,2] [1,3,1,1] -> 2
 * गिनें हर x स्थान पर कितनी पंक्तियों में joint है (पंक्ति के prefix sums,
 * आख़िरी छोड़कर)। उत्तर = पंक्तियाँ - (सबसे आम joint स्थान)।
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int least_bricks(int rows, const int *len, const int (*w)[16])
{
    HMap *m = hm_new(64);
    long long best = 0;
    for (int r = 0; r < rows; r++) {
        long long x = 0;
        for (int i = 0; i + 1 < len[r]; i++) {           /* right edge छोड़ें */
            x += w[r][i];
            long long c = ++*hm_ref(m, x, 0);
            if (c > best) best = c;
        }
    }
    hm_free(m);
    return rows - (int)best;
}

int main(void)
{
    int len[] = {4, 3, 3, 2, 3, 4};
    int w[][16] = {{1, 2, 2, 1}, {3, 1, 2}, {1, 3, 2}, {2, 4}, {3, 1, 2}, {1, 3, 1, 1}};
    assert(least_bricks(6, len, (const int (*)[16])w) == 2);
    int L[40], W[40][16];
    for (int t = 0; t < 500; t++) {
        int rows = rnd(1, 40), total = rnd(2, 20);
        for (int r = 0; r < rows; r++) {                 /* सटीक योग वाली random पंक्ति */
            int x = 0; L[r] = 0;
            while (x < total) { int b = rnd(1, total - x < 5 ? total - x : 5); W[r][L[r]++] = b; x += b; }
        }
        int want = rows;
        for (int pos = 1; pos < total; pos++) {          /* brute: हर रेखा स्थान आज़माएँ */
            int crossed = 0;
            for (int r = 0; r < rows; r++) { int x = 0, joint = 0; for (int i = 0; i < L[r]; i++) { x += W[r][i]; if (x == pos) joint = 1; } crossed += !joint; }
            if (crossed < want) want = crossed;
        }
        assert(least_bricks(rows, L, (const int (*)[16])W) == want);
    }
    printf("p36 OK\n");
    return 0;
}
