/*
 * 18_sliding_window_max.c
 * -----------------------
 * विषय : MONOTONIC DEQUE से O(n) में आकार k की हर window का अधिकतम।
 *
 * Deque में indices ऐसे रखें कि उनके मान आगे से पीछे घटते हों।
 *   - i push करने से पहले, पीछे से हर वह index pop करें जिसमें a[back] <= a[i]
 *     (वे कभी फिर अधिकतम नहीं बन सकते: i नया है और कम से कम उतना बड़ा)
 *   - आगे वाला window से निकल गया हो (index <= i - k) तो उसे pop करें
 *   - आगे वाला वर्तमान window का अधिकतम है
 * हर index एक बार push और अधिकतम एक बार pop होता है -> O(n)।
 *
 *   a = [1 3 -1 -3 5 3 6 7], k = 3  ->  3 3 5 5 6 7
 * (यहाँ deque head/tail indices वाला साधारण ऐरे है; Phase 7 असली deque बनाता है।)
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *window_max(const int *a, int n, int k)    /* n-k+1 मान लौटाता है (कॉलर मुक्त करता है) */
{
    int *dq = malloc(n * sizeof *dq), *res = malloc((n - k + 1) * sizeof *res);
    if (!dq || !res) { free(dq); free(res); return NULL; }
    int head = 0, tail = 0;                     /* deque = dq[head .. tail-1] */
    for (int i = 0; i < n; i++) {
        while (tail > head && a[dq[tail - 1]] <= a[i]) tail--;   /* पीछे से छोटे हटाएँ */
        dq[tail++] = i;
        if (dq[head] <= i - k) head++;          /* आगे वाला window से बाहर गिर गया */
        if (i >= k - 1) res[i - k + 1] = a[dq[head]];
    }
    free(dq);
    return res;
}

int main(void)
{
    int a[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int *r = window_max(a, 8, 3);
    if (!r) return 1;
    printf("window maxima: ");
    for (int i = 0; i < 6; i++) printf("%d ", r[i]);
    printf("\n");
    int e[] = {3, 3, 5, 5, 6, 7};
    for (int i = 0; i < 6; i++) assert(r[i] == e[i]);
    free(r);

    /* pseudo-random डेटा पर brute-force से मिलान */
    int b[200];
    unsigned s = 12345;
    for (int i = 0; i < 200; i++) { s = s * 1103515245u + 12345u; b[i] = (int)(s >> 16) % 1000; }
    for (int k = 1; k <= 30; k++) {
        int *w = window_max(b, 200, k);
        if (!w) return 1;
        for (int i = 0; i + k <= 200; i++) {
            int mx = b[i];
            for (int j = i; j < i + k; j++) if (b[j] > mx) mx = b[j];
            assert(w[i] == mx);
        }
        free(w);
    }
    return 0;
}
