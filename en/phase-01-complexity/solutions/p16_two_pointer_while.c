/* Problem 16:
 *   int l = 0, r = n - 1;
 *   while (l < r) {
 *       if (a[l] + a[r] < target) l++;
 *       else r--;
 *   }
 * Every iteration reduces (r - l) by exactly 1. It starts at n-1 and the loop
 * stops at 0 -> at most n-1 iterations -> O(n), regardless of the data.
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
    for (int i = 0; i < N; i++) a[i] = i * 3 + rand() % 3;   /* sorted */
    int targets[] = {-5, 0, 15000, 30000, 100000};
    for (int t = 0; t < 5; t++)
        assert(count(a, N, targets[t]) == N - 1);           /* always exactly n-1 */
    printf("p16 OK\n");
    return 0;
}
