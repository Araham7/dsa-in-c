/* সমস্যা 16: মানুষ বাঁচাতে নৌকা। প্রতিটি নৌকা সর্বোচ্চ 2 জন আর সর্বোচ্চ
 *             'limit' kg বহন করে। ন্যূনতম নৌকা? (প্রত্যেকের ওজন <= limit।)
 * Sorted ওজনে two pointer-সহ greedy: সবচেয়ে ভারী ব্যক্তিকে কোনো
 * নৌকায় যেতেই হবে; ধরলে তাকে সবচেয়ে হালকার সাথে জোড়ো (সবচেয়ে হালকাও যদি
 * না ধরে, তবে কেউই ধরে না), নইলে একা।
 * Brute force দিয়ে যাচাই: ন্যূনতম = n - (ধরে এমন জোড়ার সর্বোচ্চ matching),
 * সব pairing recursively চেষ্টা করে বের করা।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int boats(int *w, int n, int limit)
{
    qsort(w, n, sizeof(int), cmp);
    int i = 0, j = n - 1, b = 0;
    while (i <= j) {
        if (i < j && w[i] + w[j] <= limit) i++;        /* সবচেয়ে হালকা সাথে যায় */
        j--;                                           /* সবচেয়ে ভারী সবসময় যায় */
        b++;
    }
    return b;
}

static int max_pairs(const int *w, int n, int used, int limit)
{
    int i = 0;
    while (i < n && (used >> i & 1)) i++;
    if (i == n) return 0;
    int best = max_pairs(w, n, used | 1 << i, limit);  /* i একা যায় */
    for (int j = i + 1; j < n; j++) if (!(used >> j & 1) && w[i] + w[j] <= limit) {
        int r = 1 + max_pairs(w, n, used | 1 << i | 1 << j, limit);
        if (r > best) best = r;
    }
    return best;
}

int main(void)
{
    int a[] = {3, 2, 2, 1}, b[] = {3, 5, 3, 4};
    assert(boats(a, 4, 3) == 3 && boats(b, 4, 5) == 4);
    int w[12], c[12];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 10), limit = rnd(3, 12);
        for (int i = 0; i < n; i++) w[i] = c[i] = rnd(1, limit);
        assert(boats(w, n, limit) == n - max_pairs(c, n, 0, limit));
    }
    printf("p16 OK\n");
    return 0;
}
