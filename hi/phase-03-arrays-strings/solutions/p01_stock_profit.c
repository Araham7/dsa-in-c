/* प्रश्न 01: स्टॉक ख़रीदने और बेचने का सबसे अच्छा समय (एक लेन-देन)।
 *   prices = [7,1,5,3,6,4] -> 1 पर ख़रीदें, 6 पर बेचें, मुनाफ़ा 5। मुनाफ़ा न हो तो 0।
 * तरीका: बाएँ से दाएँ स्कैन करें, अब तक की न्यूनतम कीमत याद रखें;
 *           आज बेचने पर मुनाफ़ा = price - min_so_far।   O(n), O(1)
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int max_profit(const int *p, int n)
{
    int min_so_far = p[0], best = 0;
    for (int i = 1; i < n; i++) {
        if (p[i] - min_so_far > best) best = p[i] - min_so_far;
        if (p[i] < min_so_far) min_so_far = p[i];
    }
    return best;
}

int brute(const int *p, int n)
{
    int best = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (p[j] - p[i] > best) best = p[j] - p[i];
    return best;
}

int main(void)
{
    int a[] = {7, 1, 5, 3, 6, 4}, b[] = {7, 6, 4, 3, 1};
    assert(max_profit(a, 6) == 5 && max_profit(b, 5) == 0);
    int r[200];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 200);
        for (int i = 0; i < n; i++) r[i] = rnd_range(1, 1000);
        assert(max_profit(r, n) == brute(r, n));
    }
    printf("p01 OK\n");
    return 0;
}
