/* সমস্যা 36: Brick wall। প্রতিটি সারি ইটের প্রস্থের list (প্রতিটি সারির
 *             মোট প্রস্থ সমান)। ওপর থেকে নিচে একটি খাড়া রেখা টানো যা
 *             সবচেয়ে কম ইট কাটে (joint দিয়ে গেলে ইট কাটে না; দুই
 *             বাইরের প্রান্ত অনুমোদিত নয়)।
 *   rows: [1,2,2,1] [3,1,2] [1,3,2] [2,4] [3,1,2] [1,3,1,1] -> 2
 * গোনো প্রতিটি x অবস্থানে কতগুলো সারিতে joint আছে (সারির prefix sum,
 * শেষটি বাদে)। উত্তর = সারি - (সবচেয়ে সাধারণ joint অবস্থান)।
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
        for (int i = 0; i + 1 < len[r]; i++) {           /* ডান প্রান্ত বাদ দাও */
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
        for (int r = 0; r < rows; r++) {                 /* নির্ভুল মোটের random সারি */
            int x = 0; L[r] = 0;
            while (x < total) { int b = rnd(1, total - x < 5 ? total - x : 5); W[r][L[r]++] = b; x += b; }
        }
        int want = rows;
        for (int pos = 1; pos < total; pos++) {          /* brute: প্রতিটি রেখার অবস্থান চেষ্টা করো */
            int crossed = 0;
            for (int r = 0; r < rows; r++) { int x = 0, joint = 0; for (int i = 0; i < L[r]; i++) { x += W[r][i]; if (x == pos) joint = 1; } crossed += !joint; }
            if (crossed < want) want = crossed;
        }
        assert(least_bricks(rows, L, (const int (*)[16])W) == want);
    }
    printf("p36 OK\n");
    return 0;
}
