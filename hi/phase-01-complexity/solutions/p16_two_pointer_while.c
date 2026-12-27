/* प्रश्न 16:
 *   int l = 0, r = n - 1;
 *   while (l < r) {
 *       if (a[l] + a[r] < target) l++;
 *       else r--;
 *   }
 * हर iteration (r - l) को ठीक 1 से घटाता है। यह n-1 से शुरू होता है और लूप
 * 0 पर रुकता है -> अधिकतम n-1 iterations -> O(n), डेटा कुछ भी हो।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

long long count(const int *a, int n, int target)
{
    long long c = 0;
    int l = 0, r = n - 1;
    while (l < r) {
        c++;
        if (a[l] + a[r] < target) l++;
        else r--;
    }
    return c;
}

int main(void)
{
    enum { N = 10000 };
    static int a[N];
    srand(7);
    for (int i = 0; i < N; i++) a[i] = i * 3 + rand() % 3;   /* क्रमबद्ध */
    int targets[] = {-5, 0, 15000, 30000, 100000};
    for (int t = 0; t < 5; t++)
        assert(count(a, N, targets[t]) == N - 1);           /* हमेशा ठीक n-1 */
    printf("p16 OK\n");
    return 0;
}
