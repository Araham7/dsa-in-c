/*
 * 01_linear_search.c
 * ------------------
 * विषय : Linear search - हर तत्व जाँचें। O(n)। किसी भी ऐरे पर काम करता है
 *         (sorted हो या नहीं)। Unsorted डेटा या linked lists के लिए एकमात्र विकल्प।
 *
 * Sentinel तरकीब: key को अंत में रखें ताकि लूप को हर चरण पर सिर्फ़ एक तुलना चाहिए
 * (कोई "i < n" जाँच नहीं)। Tight लूप में काम बचाता है।
 */

#include <stdio.h>
#include <assert.h>

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

/* a में index n पर एक अतिरिक्त तत्व की जगह होनी चाहिए */
int sentinel_search(int *a, int n, int key)
{
    int last = a[n];             /* spare जगह में जो भी है उसे बचाएँ */
    a[n] = key;                  /* sentinel पक्का करता है कि लूप रुकेगा */
    int i = 0;
    while (a[i] != key) i++;     /* कोई bounds जाँच नहीं चाहिए */
    a[n] = last;                 /* वापस करें */
    return i < n ? i : -1;
}

/* दोनों सिरों से एक साथ खोज: फिर भी O(n), लगभग आधी iterations */
int two_ended_search(const int *a, int n, int key)
{
    for (int l = 0, r = n - 1; l <= r; l++, r--) {
        if (a[l] == key) return l;
        if (a[r] == key) return r;
    }
    return -1;
}

int main(void)
{
    int a[11] = {7, 3, 9, 1, 4, 8, 2, 6, 5, 0};      /* 10 मान + 1 spare जगह */
    for (int k = -1; k <= 10; k++) {
        int x = linear_search(a, 10, k);
        assert(sentinel_search(a, 10, k) == x);
        int y = two_ended_search(a, 10, k);
        assert((x == -1 && y == -1) || (y >= 0 && a[y] == k));
    }
    printf("index of 4 = %d, index of 42 = %d\n", linear_search(a, 10, 4), linear_search(a, 10, 42));
    return 0;
}
