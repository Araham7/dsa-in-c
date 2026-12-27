/*
 * 06_sliding_window_fixed.c
 * -------------------------
 * विषय : निश्चित-आकार sliding window: k लगातार तत्वों की हर window को
 *         O(n*k) की बजाय कुल O(n) में process करें।
 *
 *   a = [2 1 5 1 3 2], k = 3
 *   window [2 1 5] योग 8
 *   slide: a[3]=1 जोड़ें, a[0]=2 हटाएँ -> [1 5 1] योग 7
 *   slide: 3 जोड़ें, 1 हटाएँ        -> [5 1 3] योग 9   <- max
 *   slide: 2 जोड़ें, 5 हटाएँ        -> [1 3 2] योग 6
 *
 * Template:
 *   पहली window बनाएँ (indices 0..k-1)
 *   i = k .. n-1 के लिए:  a[i] जोड़ें, a[i-k] हटाएँ, उत्तर दर्ज करें
 */

#include <stdio.h>
#include <assert.h>

long long max_window_sum(const int *a, int n, int k)
{
    long long s = 0;
    for (int i = 0; i < k; i++) s += a[i];
    long long best = s;
    for (int i = k; i < n; i++) {
        s += a[i] - a[i - k];            /* दाएँ से आए, बाएँ से जाए */
        if (s > best) best = s;
    }
    return best;
}

/* अधिकतम 'limit' स्वरों वाली आकार k की windows गिनें (चलती गिनती इस्तेमाल करता है) */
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

    /* brute force से तुलना */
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
