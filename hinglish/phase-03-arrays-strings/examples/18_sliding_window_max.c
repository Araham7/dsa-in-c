/*
 * 18_sliding_window_max.c
 * -----------------------
 * Topic : MONOTONIC DEQUE se O(n) mein size k ki har window ka maximum.
 *
 * Deque mein indices aise rakho ki unki VALUES aage se peeche ghatti hon.
 *   - i push karne se pehle, peeche se har woh index pop karo jismein a[back] <= a[i]
 *     (woh kabhi phir maximum nahi ban sakte: i naya HAI AUR kam se kam utna bada)
 *   - aage wala window se nikal gaya ho (index <= i - k) to use pop karo
 *   - aage wala current window ka maximum hai
 * Har index ek baar push aur zyada se zyada ek baar pop hota hai -> O(n).
 *
 *   a = [1 3 -1 -3 5 3 6 7], k = 3  ->  3 3 5 5 6 7
 * (Yahan deque head/tail indices wala saadhaaran array hai; Phase 7 asli deque banata hai.)
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *window_max(const int *a, int n, int k)    /* n-k+1 values return karta hai (caller free karta hai) */
{
    int *dq = malloc(n * sizeof *dq), *res = malloc((n - k + 1) * sizeof *res);
    if (!dq || !res) { free(dq); free(res); return NULL; }
    int head = 0, tail = 0;                     /* deque = dq[head .. tail-1] */
    for (int i = 0; i < n; i++) {
        while (tail > head && a[dq[tail - 1]] <= a[i]) tail--;   /* peeche se chhote hatao */
        dq[tail++] = i;
        if (dq[head] <= i - k) head++;          /* aage wala window se bahar gir gaya */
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

    /* pseudo-random data par brute-force se cross check */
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
