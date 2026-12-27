/* সমস্যা 16:
 *   int l = 0, r = n - 1;
 *   while (l < r) {
 *       if (a[l] + a[r] < target) l++;
 *       else r--;
 *   }
 * প্রতিটি iteration (r - l) ঠিক 1 কমায়। এটা শুরু হয় n-1 থেকে আর লুপ
 * থামে 0-তে -> সর্বোচ্চ n-1 iteration -> O(n), ডেটা যা-ই হোক।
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
    for (int i = 0; i < N; i++) a[i] = i * 3 + rand() % 3;   /* সাজানো */
    int targets[] = {-5, 0, 15000, 30000, 100000};
    for (int t = 0; t < 5; t++)
        assert(count(a, N, targets[t]) == N - 1);           /* সবসময় ঠিক n-1 */
    printf("p16 OK\n");
    return 0;
}
