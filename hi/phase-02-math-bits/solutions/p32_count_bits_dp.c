/* प्रश्न 32: 0..n के हर i के लिए popcount(i) कुल O(n) में लौटाएँ।
 *   bits[i] = bits[i >> 1] + (i & 1)     (आख़िरी बिट के बिना i, और वह बिट)
 *   या      = bits[i & (i - 1)] + 1      (सबसे निचले सेट बिट के बिना i, और 1)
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
