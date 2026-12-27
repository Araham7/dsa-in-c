/* Problem 32: 0..n ke har i ke liye popcount(i) kul O(n) mein return karo.
 *   bits[i] = bits[i >> 1] + (i & 1)     (aakhri bit ke bina i, plus woh bit)
 *   ya      = bits[i & (i - 1)] + 1      (sabse neeche set bit ke bina i, plus 1)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *count_bits(int n)
{
    int *b = malloc((n + 1) * sizeof *b);
    if (!b) return NULL;
    b[0] = 0;
    for (int i = 1; i <= n; i++) b[i] = b[i >> 1] + (i & 1);
    return b;
}

int main(void)
{
    int n = 1 << 20;
    int *b = count_bits(n);
    if (!b) return 1;
    for (int i = 0; i <= n; i++) {
        assert(b[i] == __builtin_popcount(i));
        if (i) assert(b[i] == b[i & (i - 1)] + 1);
    }
    printf("bits for 0..5: %d %d %d %d %d %d\n", b[0], b[1], b[2], b[3], b[4], b[5]);
    free(b);
    printf("p32 OK\n");
    return 0;
}
