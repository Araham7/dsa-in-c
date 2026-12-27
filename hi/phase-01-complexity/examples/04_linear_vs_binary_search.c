/*
 * 04_linear_vs_binary_search.c
 * ----------------------------
 * विषय : O(n) बनाम O(log n)। हम सबसे बुरी स्थिति की तुलनाएँ गिनते हैं
 *         (ऐसी key खोजना जो मौजूद नहीं)।
 *
 * Binary search (सिर्फ़ क्रमबद्ध ऐरे): बीच में देखें; वह आधा फेंक दें
 * जिसमें key नहीं हो सकती। आकार n -> n/2 -> n/4 -> ... -> 1 होता है, तो लगभग
 * log2(n) + 1 चरण। फ़ेज़ 5 इसे पूरे विस्तार से समझाता है।
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static long long cmp_count;

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) {
        cmp_count++;
        if (a[i] == key) return i;
    }
    return -1;
}

int binary_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;   /* (lo + hi) ओवरफ़्लो से बचाता है */
        cmp_count++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; /* key दाएँ आधे में है */
        else              hi = mid - 1; /* key बाएँ आधे में है  */
    }
    return -1;
}

int main(void)
{
    int max_n = 1 << 20;                       /* लगभग दस लाख */
    int *a = malloc(max_n * sizeof *a);
    if (!a) return 1;
    for (int i = 0; i < max_n; i++) a[i] = 2 * i;   /* क्रमबद्ध, सम संख्याएँ */

    printf("%10s %16s %16s %10s\n", "n", "linear cmps", "binary cmps", "log2(n)");
    for (int n = 16; n <= max_n; n *= 4) {
        long long lin, bin;
        cmp_count = 0; linear_search(a, n, -1); lin = cmp_count;   /* -1 अनुपस्थित है */
        cmp_count = 0; binary_search(a, n, -1); bin = cmp_count;
        printf("%10d %16lld %16lld %10.0f\n", n, lin, bin, log2(n));
    }
    free(a);
    return 0;
}
