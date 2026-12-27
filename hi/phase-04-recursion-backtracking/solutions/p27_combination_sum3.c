/* प्रश्न 27: Combination sum III। 1..9 में से ठीक k अलग अंक चुनें
 *             जिनका योग n हो।  k = 3, n = 9 -> [1,2,6] [1,3,5] [2,3,4]
 * Prunes: रुकें जब अंक बचे योग से ज़्यादा हो, या जब पर्याप्त
 * अंक न बचें। सभी 2^9 masks से मिलान किया।
 */
#include <stdio.h>
#include <assert.h>

static int found;

void cs3(int k, int rem, int start, int size)
{
    if (size == k) { found += (rem == 0); return; }
    for (int d = start; d <= 9 && d <= rem; d++) {
        if (9 - d + 1 < k - size) break;      /* पर्याप्त अंक नहीं बचे */
        cs3(k, rem - d, d + 1, size + 1);
    }
}

int main(void)
{
    cs3(3, 9, 1, 0); assert(found == 3);
    found = 0; cs3(3, 7, 1, 0); assert(found == 1);   /* [1,2,4] */
    for (int k = 1; k <= 9; k++)
        for (int n = 1; n <= 45; n++) {
            int want = 0;
            for (int m = 0; m < 512; m++) {
                if (__builtin_popcount(m) != k) continue;
                int s = 0;
                for (int d = 0; d < 9; d++) if (m >> d & 1) s += d + 1;
                want += (s == n);
            }
            found = 0;
            cs3(k, n, 1, 0);
            assert(found == want);
        }
    printf("p27 OK\n");
    return 0;
}
