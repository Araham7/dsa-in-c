/* प्रश्न 23: Binary matrix में 1s का सबसे बड़ा SQUARE (उसका area लौटाएँ)।
 * sq[r][c] = सबसे बड़े all-1 square की side जिसका BOTTOM-RIGHT कोना (r, c) है
 *          = 0 अगर cell 0 है, वरना 1 + min(sq[r-1][c], sq[r][c-1], sq[r-1][c-1])
 * (square तीन पड़ोसी squares में सबसे छोटे से सीमित है)।
 * 1s के सभी square submatrices भी गिनता है = sq[r][c] का sum (एक cell पर ख़त्म side k के
 * square में वहाँ ख़त्म होने वाले हर side 1..k के squares हैं)।
 * Brute force से जाँचा।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 40
int maximal_square(int R, int C, char g[][MAXC], long long *count)
{
    int sq[MAXC][MAXC], best = 0;
    *count = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (!g[r][c]) { sq[r][c] = 0; continue; }
        if (!r || !c) sq[r][c] = 1;
        else {
            int m = sq[r - 1][c] < sq[r][c - 1] ? sq[r - 1][c] : sq[r][c - 1];
            if (sq[r - 1][c - 1] < m) m = sq[r - 1][c - 1];
            sq[r][c] = m + 1;
        }
        if (sq[r][c] > best) best = sq[r][c];
        *count += sq[r][c];
    }
    return best * best;
}

int main(void)
{
    char g[MAXC][MAXC];
    long long cnt;
    for (int it = 0; it < 1000; it++) {
        int R = rnd(1, 12), C = rnd(1, 12);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = rnd(0, 4) != 0;
        int best = 0; long long total = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
            for (int k = 1; r + k <= R && c + k <= C; k++) {
                int ok = 1;
                for (int i = 0; i < k && ok; i++) for (int j = 0; j < k; j++) if (!g[r + i][c + j]) { ok = 0; break; }
                if (!ok) break;
                total++;
                if (k * k > best) best = k * k;
            }
        assert(maximal_square(R, C, g, &cnt) == best && cnt == total);
    }
    printf("p23 OK\n");
    return 0;
}
