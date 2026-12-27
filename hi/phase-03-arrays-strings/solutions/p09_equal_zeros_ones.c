/* प्रश्न 09: बराबर 0 और 1 वाला सबसे लंबा लगातार subarray।
 *   [0,1,0,0,1,1,0] -> 6  ([1,0,0,1,1,0] या [0,1,0,0,1,1])
 * तरीका: 0 को -1 मानें। बराबर गिनती <=> subarray योग 0 <=> दो बराबर prefix sums।
 *   Prefix sum हमेशा [-n, n] में है, इसलिए hash map की बजाय ऐरे इस्तेमाल करें
 *   first[sum + n] = पहला index जहाँ वह prefix sum दिखा।
 *   लंबाई = i - first[sum]। O(n) समय, O(n) स्थान।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int longest_balanced(const int *a, int n)
{
    int *first = malloc((2 * n + 1) * sizeof *first);
    if (!first) return -1;
    for (int i = 0; i <= 2 * n; i++) first[i] = -2;     /* -2 = नहीं देखा */
    first[n] = -1;                                       /* prefix sum 0 "index -1 पर" */
    int sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i] ? 1 : -1;
        if (first[sum + n] == -2) first[sum + n] = i;    /* सबसे पहला रखें */
        else if (i - first[sum + n] > best) best = i - first[sum + n];
    }
    free(first);
    return best;
}

int main(void)
{
    int a[] = {0, 1, 0, 0, 1, 1, 0};
    assert(longest_balanced(a, 7) == 6);
    int r[200];
    for (int t = 0; t < 400; t++) {
        int n = rnd_range(1, 200), best = 0;
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1);
        for (int l = 0; l < n; l++) { int s = 0; for (int k = l; k < n; k++) { s += r[k] ? 1 : -1; if (!s && k - l + 1 > best) best = k - l + 1; } }
        assert(longest_balanced(r, n) == best);
    }
    printf("p09 OK\n");
    return 0;
}
