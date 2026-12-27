/* प्रश्न 13: N तक की सभी पूर्ण संख्याएँ खोजें (उचित भाजकों का योग == n)।
 *   6 = 1+2+3, 28, 496, 8128
 * सभी संख्याओं के लिए एक साथ कुशल: एक "भाजक-योग sieve"।
 *   1..N में d के लिए: d के हर गुणज m (m > d) के लिए: sum[m] += d
 * हार्मोनिक लूप -> O(N log N)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(void)
{
    int N = 100000;
    long long *sum = calloc(N + 1, sizeof *sum);   /* उचित भाजकों का योग */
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

    /* बोनस: मित्र जोड़ी (220, 284): sum[220] = 284 और sum[284] = 220 */
    assert(sum[220] == 284 && sum[284] == 220);
    free(sum);
    printf("p13 OK\n");
    return 0;
}
