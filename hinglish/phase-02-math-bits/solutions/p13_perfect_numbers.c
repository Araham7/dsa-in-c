/* Problem 13: N tak ke saare perfect numbers dhoondho (proper divisors ka jod == n).
 *   6 = 1+2+3, 28, 496, 8128
 * SAARE numbers ke liye ek saath kushal: ek "divisor-sum sieve".
 *   1..N mein d ke liye: d ke har multiple m (m > d) ke liye: sum[m] += d
 * Harmonic loop -> O(N log N).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(void)
{
    int N = 100000;
    long long *sum = calloc(N + 1, sizeof *sum);   /* PROPER divisors ka jod */
    if (!sum) return 1;
    for (int d = 1; d <= N / 2; d++)
        for (int m = 2 * d; m <= N; m += d)
            sum[m] += d;

    int found[8], k = 0;
    for (int n = 2; n <= N; n++)
        if (sum[n] == n) found[k++] = n;
    for (int i = 0; i < k; i++) printf("%d ", found[i]);
    printf("\n");
    assert(k == 4 && found[0] == 6 && found[1] == 28 && found[2] == 496 && found[3] == 8128);

    /* bonus: amicable jodi (220, 284): sum[220] = 284 aur sum[284] = 220 */
    assert(sum[220] == 284 && sum[284] == 220);
    free(sum);
    printf("p13 OK\n");
    return 0;
}
