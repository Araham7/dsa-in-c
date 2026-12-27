/*
 * 18_sliding_window_max.c
 * -----------------------
 * বিষয় : MONOTONIC DEQUE দিয়ে O(n)-এ আকার k-এর প্রতিটি window-এর সর্বোচ্চ।
 *
 * Deque-এ index এমনভাবে রাখো যাতে তাদের মান সামনে থেকে পেছনে কমে।
 *   - i push করার আগে পেছন থেকে প্রতিটি index pop করো যেখানে a[back] <= a[i]
 *     (সেগুলো আর কখনো সর্বোচ্চ হবে না: i নতুন এবং অন্তত সমান বড়)
 *   - সামনেরটা window ছেড়ে গেলে (index <= i - k) pop করো
 *   - সামনেরটা বর্তমান window-এর সর্বোচ্চ
 * প্রতিটি index একবার push আর সর্বোচ্চ একবার pop হয় -> O(n)।
 *
 *   a = [1 3 -1 -3 5 3 6 7], k = 3  ->  3 3 5 5 6 7
 * (এখানে deque হলো head/tail index-ওয়ালা সাধারণ অ্যারে; Phase 7 আসল deque বানায়।)
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *window_max(const int *a, int n, int k)    /* n-k+1টি মান ফেরত দেয় (কলার মুক্ত করে) */
{
    int *dq = malloc(n * sizeof *dq), *res = malloc((n - k + 1) * sizeof *res);
    if (!dq || !res) { free(dq); free(res); return NULL; }
    int head = 0, tail = 0;                     /* deque = dq[head .. tail-1] */
    for (int i = 0; i < n; i++) {
        while (tail > head && a[dq[tail - 1]] <= a[i]) tail--;   /* পেছন থেকে ছোটগুলো বাদ দাও */
        dq[tail++] = i;
        if (dq[head] <= i - k) head++;          /* সামনেরটা window থেকে বেরিয়ে গেছে */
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

    /* pseudo-random ডেটায় brute-force দিয়ে মিলিয়ে দেখা */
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
