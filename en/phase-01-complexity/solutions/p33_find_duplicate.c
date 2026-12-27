/* Problem 33: An array of n+1 integers, each in 1..n, contains at least one
 *             duplicate. Find one.
 *   (a) brute force pairs                   O(n^2) time, O(1) space
 *   (b) sort then scan neighbours           O(n log n) time
 *   (c) "seen" boolean array                O(n) time, O(n) space
 * Demonstrates the TIME-SPACE TRADE-OFF.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

int dup_brute(const int *a, int len)
{
    for (int i = 0; i < len; i++)
        for (int j = i + 1; j < len; j++)
            if (a[i] == a[j]) return a[i];
    return -1;
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int dup_sort(const int *a, int len)
{
    int *c = malloc(len * sizeof *c);           /* copy: don't destroy the input */
    if (!c) return -1;
    memcpy(c, a, len * sizeof *c);
    qsort(c, len, sizeof *c, cmp);
    int ans = -1;
    for (int i = 1; i < len; i++)
        if (c[i] == c[i - 1]) { ans = c[i]; break; }
    free(c);
    return ans;
}

int dup_seen(const int *a, int len)
{
    int n = len - 1;
    char *seen = calloc(n + 1, 1);              /* seen[v] = 1 once v appears */
    if (!seen) return -1;
    int ans = -1;
    for (int i = 0; i < len; i++) {
        if (seen[a[i]]) { ans = a[i]; break; }
        seen[a[i]] = 1;
    }
    free(seen);
    return ans;
}

int main(void)
{
    int a[] = {3, 1, 4, 2, 5, 4};               /* n = 5, 6 numbers */
    assert(dup_brute(a, 6) == 4 && dup_sort(a, 6) == 4 && dup_seen(a, 6) == 4);

    int n = 5000;
    int *b = malloc((n + 1) * sizeof *b);
    if (!b) return 1;
    for (int i = 0; i < n; i++) b[i] = i + 1;
    b[n] = 1234;                                /* the duplicate, placed last (worst case) */
    assert(dup_brute(b, n + 1) == 1234);
    assert(dup_sort(b, n + 1) == 1234);
    assert(dup_seen(b, n + 1) == 1234);
    free(b);
    printf("p33 OK\n");
    return 0;
}
