/* সমস্যা 13: N পর্যন্ত সব পূর্ণ সংখ্যা খোঁজো (প্রকৃত ভাজকের যোগফল == n)।
 *   6 = 1+2+3, 28, 496, 8128
 * সব সংখ্যার জন্য একসাথে দক্ষ: একটি "ভাজক-যোগফল sieve"।
 *   1..N-এ d-এর জন্য: d-এর প্রতিটি গুণিতক m (m > d)-এ: sum[m] += d
 * হারমোনিক লুপ -> O(N log N)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(void)
{
    int N = 100000;
    long long *sum = calloc(N + 1, sizeof *sum);   /* প্রকৃত ভাজকের যোগফল */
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

    /* বোনাস: বন্ধু জোড়া (220, 284): sum[220] = 284 আর sum[284] = 220 */
    assert(sum[220] == 284 && sum[284] == 220);
    free(sum);
    printf("p13 OK\n");
    return 0;
}
