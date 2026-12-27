/* प्रश्न 20: क्या ऐरे को बराबर योग वाले k समूहों में बाँटा जा सकता है?
 *   [4,3,2,3,5,2,1], k = 4 -> हाँ  (5) (1,4) (2,3) (2,3)
 * Backtracking: हर संख्या (सबसे बड़ी पहले) को k buckets में से ऐसी एक में रखें जो
 * <= target रहे। Prunes:
 *   - total % k != 0, या सबसे बड़ी संख्या > target -> असंभव
 *   - अगर bucket ख़ाली है और संख्या वहाँ रखना विफल हुआ, तो दूसरी
 *     ख़ाली buckets आज़माना वही स्थिति है -> break (symmetry pruning)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

static int desc(const void *x, const void *y) { return *(const int *)y - *(const int *)x; }

static int place(const int *a, int n, int i, int *bucket, int k, int target)
{
    if (i == n) return 1;                        /* हर संख्या रखी गई; सभी buckets == target */
    for (int b = 0; b < k; b++) {
        if (bucket[b] + a[i] > target) continue;
        bucket[b] += a[i];
        if (place(a, n, i + 1, bucket, k, target)) return 1;
        bucket[b] -= a[i];
        if (bucket[b] == 0) break;               /* symmetry: दूसरी ख़ाली buckets समतुल्य हैं */
    }
    return 0;
}

int can_partition(int *a, int n, int k)
{
    int total = 0;
    for (int i = 0; i < n; i++) total += a[i];
    if (k <= 0 || total % k) return 0;
    int target = total / k;
    qsort(a, n, sizeof *a, desc);
    if (n && a[0] > target) return 0;
    int bucket[16] = {0};
    return place(a, n, 0, bucket, k, target);
}

/* brute force: हर तत्व को आधार k में समूह संख्या दें */
int brute(const int *a, int n, int k)
{
    long long ways = 1;
    for (int i = 0; i < n; i++) ways *= k;
    for (long long code = 0; code < ways; code++) {
        int sums[16] = {0};
        long long c = code;
        for (int i = 0; i < n; i++) { sums[c % k] += a[i]; c /= k; }
        int ok = 1;
        for (int b = 1; b < k; b++) if (sums[b] != sums[0]) ok = 0;
        if (ok) return 1;
    }
    return 0;
}

int main(void)
{
    int a[] = {4, 3, 2, 3, 5, 2, 1};
    assert(can_partition(a, 7, 4));
    int b[] = {1, 2, 3, 4};
    assert(!can_partition(b, 4, 3));
    int r[9], copy[9];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 9), k = rnd_range(1, 3);
        for (int i = 0; i < n; i++) copy[i] = r[i] = rnd_range(1, 6);
        assert(can_partition(r, n, k) == brute(copy, n, k));
    }
    printf("p20 OK\n");
    return 0;
}
