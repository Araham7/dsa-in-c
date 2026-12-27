/* Problem 16: Logon ko bachaane ke liye boats. Har boat zyada se zyada 2 log aur zyada se zyada
 *             'limit' kg le jaati hai. Minimum boats? (Har vyakti ka wazan <= limit.)
 * Sorted weights par two pointers ke saath greedy: SABSE BHAARI vyakti ko kisi
 * boat mein jaana hi hai; fit ho to use SABSE HALKE ke saath jodo (agar sabse halka bhi
 * fit nahi hota, to koi nahi hota), warna akela.
 * Brute force se jaancha: minimum = n - (fit hone wali jodiyon ki maximum matching),
 * saari pairings recursively try karke nikaala.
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
        if (i < j && w[i] + w[j] <= limit) i++;        /* sabse halka saath jaata hai */
        j--;                                           /* sabse bhaari hamesha jaata hai */
        b++;
    }
    return b;
}

static int max_pairs(const int *w, int n, int used, int limit)
{
    int i = 0;
    while (i < n && (used >> i & 1)) i++;
    if (i == n) return 0;
    int best = max_pairs(w, n, used | 1 << i, limit);  /* i akela jaata hai */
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
