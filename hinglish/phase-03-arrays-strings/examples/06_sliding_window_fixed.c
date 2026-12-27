/*
 * 06_sliding_window_fixed.c
 * -------------------------
 * Topic : Fixed-size sliding window: k lagaatar elements ki har window ko
 *         O(n*k) ki jagah kul O(n) mein process karo.
 *
 *   a = [2 1 5 1 3 2], k = 3
 *   window [2 1 5] jod 8
 *   slide: a[3]=1 jodo, a[0]=2 hatao -> [1 5 1] jod 7
 *   slide: 3 jodo, 1 hatao          -> [5 1 3] jod 9   <- max
 *   slide: 2 jodo, 5 hatao          -> [1 3 2] jod 6
 *
 * Template:
 *   pehli window banao (indices 0..k-1)
 *   i = k .. n-1 ke liye:  a[i] jodo, a[i-k] hatao, jawab darj karo
 */

#include <stdio.h>
#include <assert.h>

long long max_window_sum(const int *a, int n, int k)
{
    long long s = 0;
    for (int i = 0; i < k; i++) s += a[i];
    long long best = s;
    for (int i = k; i < n; i++) {
        s += a[i] - a[i - k];            /* right se aao, left se jao */
        if (s > best) best = s;
    }
    return best;
}

/* zyada se zyada 'limit' vowels wali size k ki windows gino (chalti ginti use karta hai) */
int count_windows_vowels(const char *s, int n, int k, int limit)
{
    int v = 0, good = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        v += (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
        if (i >= k) {
            char out = s[i - k];
            v -= (out == 'a' || out == 'e' || out == 'i' || out == 'o' || out == 'u');
        }
        if (i >= k - 1 && v <= limit) good++;
    }
    return good;
}

int main(void)
{
    int a[] = {2, 1, 5, 1, 3, 2};
    printf("max sum of 3 consecutive = %lld\n", max_window_sum(a, 6, 3));
    assert(max_window_sum(a, 6, 3) == 9);

    /* brute force se tulna */
    int b[] = {4, -2, 7, 1, -9, 3, 3, 8, -1};
    for (int k = 1; k <= 9; k++) {
        long long best = -1000000;
        for (int i = 0; i + k <= 9; i++) {
            long long s = 0;
            for (int j = i; j < i + k; j++) s += b[j];
            if (s > best) best = s;
        }
        assert(best == max_window_sum(b, 9, k));
    }

    const char *s = "abciiidef";
    printf("windows of 3 with <= 1 vowel in \"%s\": %d\n", s, count_windows_vowels(s, 9, 3, 1));
    return 0;
}
