/* Problem 36: Brick wall. Har row eent ki chaudaaiyon ki list hai (har row ki
 *             kul chaudaai same hai). Upar se neeche ek khadi line kheencho jo
 *             SABSE KAM eenton ko kaate (joint se guzarna eent nahi kaatta; dono
 *             bahari kinaare allowed nahi).
 *   rows: [1,2,2,1] [3,1,2] [1,3,2] [2,4] [3,1,2] [1,3,1,1] -> 2
 * Gino har x position par kitni rows mein joint hai (row ke prefix sums,
 * aakhri chhodkar). Jawab = rows - (sabse aam joint position).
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
        for (int i = 0; i + 1 < len[r]; i++) {           /* right edge chhodo */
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
        for (int r = 0; r < rows; r++) {                 /* exact total wali random row */
            int x = 0; L[r] = 0;
            while (x < total) { int b = rnd(1, total - x < 5 ? total - x : 5); W[r][L[r]++] = b; x += b; }
        }
        int want = rows;
        for (int pos = 1; pos < total; pos++) {          /* brute: har line position try karo */
            int crossed = 0;
            for (int r = 0; r < rows; r++) { int x = 0, joint = 0; for (int i = 0; i < L[r]; i++) { x += W[r][i]; if (x == pos) joint = 1; } crossed += !joint; }
            if (crossed < want) want = crossed;
        }
        assert(least_bricks(rows, L, (const int (*)[16])W) == want);
    }
    printf("p36 OK\n");
    return 0;
}
