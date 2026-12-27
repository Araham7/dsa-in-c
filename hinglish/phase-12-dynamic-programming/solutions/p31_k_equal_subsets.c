/* Problem 31: Kya array ko BARABAR sums wale k groups mein toda ja sakta hai? (n <= 16)
 *   [4, 3, 2, 3, 5, 2, 1], k = 4 -> haan (5, 1+4, 2+3, 2+3)
 * USE hue numbers ke set par bitmask DP: groups ek ke baad ek bharo.
 *   rem[mask] = mask ke numbers use karne ke baad CURRENT group kitna bhara hai
 *               (-1 agar yeh mask validly nahi pahuncha ja sakta)
 *   number i ko mask mein jodo agar rem[mask] + a[i] <= target; group target par band hota hai.
 * O(2^n * n). Backtracking se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

int can_partition_k(const int *a, int n, int k)
{
    int sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    if (k <= 0 || sum % k) return 0;
    int target = sum / k;
    int *rem = malloc((1 << n) * sizeof(int));
    for (int m = 0; m < (1 << n); m++) rem[m] = -1;
    rem[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (rem[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1 || rem[mask] + a[i] > target) continue;
            rem[mask | 1 << i] = (rem[mask] + a[i]) % target;   /* % poora group band karta hai: wapas 0 par */
        }
    }
    int ok = rem[(1 << n) - 1] == 0;
    free(rem);
    return ok;
}

static int back(const int *a, int n, int *bucket, int k, int target, int i)
{
    if (i == n) { for (int b = 0; b < k; b++) if (bucket[b] != target) return 0; return 1; }
    for (int b = 0; b < k; b++) {
        if (bucket[b] + a[i] > target) continue;
        bucket[b] += a[i];
        if (back(a, n, bucket, k, target, i + 1)) { bucket[b] -= a[i]; return 1; }
        bucket[b] -= a[i];
        if (bucket[b] == 0) break;                     /* khaali buckets aapas mein badle ja sakte hain */
    }
    return 0;
}

int main(void)
{
    int a[] = {4, 3, 2, 3, 5, 2, 1};
    assert(can_partition_k(a, 7, 4) && !can_partition_k(a, 7, 3));
    int x[14], bucket[8];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 12), k = rnd(1, 5), sum = 0;
        for (int i = 0; i < n; i++) { x[i] = rnd(1, 9); sum += x[i]; }
        int want = 0;
        if (sum % k == 0) { for (int b = 0; b < k; b++) bucket[b] = 0; want = back(x, n, bucket, k, sum / k, 0); }
        assert(can_partition_k(x, n, k) == want);
    }
    printf("p31 OK\n");
    return 0;
}
