/*
 * 05_best_avg_worst.c
 * -------------------
 * विषय : लीनियर सर्च की सबसे अच्छी, औसत और सबसे बुरी स्थिति, मापी हुई।
 *
 *   best    : key इंडेक्स 0 पर           -> 1 तुलना             -> O(1)
 *   worst   : key आख़िरी या अनुपस्थित      -> n तुलनाएँ            -> O(n)
 *   average : key कहीं भी बराबर संभावित-> (1+2+...+n)/n = (n+1)/2 -> O(n)
 */

#include <stdio.h>

static long long cmps;

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) {
        cmps++;
        if (a[i] == key) return i;
    }
    return -1;
}

int main(void)
{
    enum { N = 1000 };
    int a[N];
    for (int i = 0; i < N; i++) a[i] = i;

    cmps = 0; linear_search(a, N, 0);       printf("best    (key at front) : %lld comparisons\n", cmps);
    cmps = 0; linear_search(a, N, N - 1);   printf("worst   (key at end)   : %lld comparisons\n", cmps);
    cmps = 0; linear_search(a, N, -5);      printf("worst   (key missing)  : %lld comparisons\n", cmps);

    /* हर संभव मौजूद key पर औसत */
    long long total = 0;
    for (int key = 0; key < N; key++) {
        cmps = 0;
        linear_search(a, N, key);
        total += cmps;
    }
    printf("average (all keys)     : %.1f comparisons (formula (n+1)/2 = %.1f)\n",
           (double)total / N, (N + 1) / 2.0);
    return 0;
}
