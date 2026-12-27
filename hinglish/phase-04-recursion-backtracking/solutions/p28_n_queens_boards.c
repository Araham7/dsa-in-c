/* Problem 28: N-Queens.
 *   (a) N = 4 ke saare boards print karo (2 hain)
 *   (b) BITMASKS se N = 1..12 ke solutions gino:
 *       cols, d1, d2 CURRENT row mein hamle wale columns ke bitmasks hain.
 *       free = ~(cols | d1 | d2) & full
 *       sabse neeche ka free bit p = free & -free lo, phir recurse karo
 *         cols | p,  (d1 | p) << 1,  (d2 | p) >> 1
 *       (diagonals har row mein ek column khiskte hain)
 * Jaani-maani ginti: 1 0 0 2 10 4 40 92 352 724 2680 14200
 */
#include <stdio.h>
#include <assert.h>

static int N, pos[16];
static int printed;

int safe(int r, int c)
{
    for (int i = 0; i < r; i++)
        if (pos[i] == c || pos[i] - c == i - r || pos[i] - c == r - i) return 0;
    return 1;
}

void boards(int r)
{
    if (r == N) {
        printed++;
        for (int i = 0; i < N; i++) { for (int j = 0; j < N; j++) printf(pos[i] == j ? "Q " : ". "); printf("\n"); }
        printf("\n");
        return;
    }
    for (int c = 0; c < N; c++) if (safe(r, c)) { pos[r] = c; boards(r + 1); }
}

long long count_bits(int full, unsigned cols, unsigned d1, unsigned d2)
{
    if (cols == (unsigned)full) return 1;               /* har column use hua: N queens rakhi gayi */
    long long total = 0;
    unsigned free_ = ~(cols | d1 | d2) & full;
    while (free_) {
        unsigned p = free_ & (~free_ + 1);             /* sabse neeche ka free column */
        free_ ^= p;
        total += count_bits(full, cols | p, ((d1 | p) << 1) & full, (d2 | p) >> 1);
    }
    return total;
}

int main(void)
{
    N = 4;
    boards(0);
    assert(printed == 2);
    long long expect[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};
    for (int n = 1; n <= 12; n++) {
        long long c = count_bits((1 << n) - 1, 0, 0, 0);
        assert(c == expect[n]);
    }
    printf("counts 1..12 verified\np28 OK\n");
    return 0;
}
