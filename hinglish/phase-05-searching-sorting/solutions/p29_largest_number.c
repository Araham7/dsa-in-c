/* Problem 29: Non-negative integers ko aise jamao ki SABSE BADA number bane.
 *   [3,30,34,5,9] -> "9534330",  [0,0] -> "0"
 * Custom kram: x ko y se pehle rakho agar string xy > yx  ("3" vs "30": "330" > "303").
 * Ye comparison transitive hai, isliye isse sort karna valid hai.
 * Chhote arrays ke liye saare permutations try karke verify kiya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "sort_check.h"

static int cmp_concat(const void *a, const void *b)
{
    char ab[24], ba[24];
    snprintf(ab, sizeof ab, "%d%d", *(const int *)a, *(const int *)b);
    snprintf(ba, sizeof ba, "%d%d", *(const int *)b, *(const int *)a);
    return strcmp(ba, ab);           /* ab bada -> a pehle (negative) */
}

void largest(int *a, int n, char *out)
{
    qsort(a, n, sizeof *a, cmp_concat);
    out[0] = '\0';
    if (n && a[0] == 0) { strcpy(out, "0"); return; }      /* sab zero */
    for (int i = 0; i < n; i++) sprintf(out + strlen(out), "%d", a[i]);
}

static char best[64];
static void brute(int *a, int n, int k)
{
    if (k == n) {
        char s[64] = "";
        for (int i = 0; i < n; i++) sprintf(s + strlen(s), "%d", a[i]);
        const char *p = s; while (*p == '0' && p[1]) p++;   /* "00" -> "0" */
        if (strlen(p) > strlen(best) || (strlen(p) == strlen(best) && strcmp(p, best) > 0)) strcpy(best, p);
        return;
    }
    for (int i = k; i < n; i++) { int t = a[k]; a[k] = a[i]; a[i] = t; brute(a, n, k + 1); t = a[k]; a[k] = a[i]; a[i] = t; }
}

int main(void)
{
    char out[64];
    int a[] = {3, 30, 34, 5, 9}, z[] = {0, 0};
    largest(a, 5, out); assert(strcmp(out, "9534330") == 0);
    largest(z, 2, out); assert(strcmp(out, "0") == 0);
    int r[7], c[7];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 6);
        for (int i = 0; i < n; i++) c[i] = r[i] = sc_rand(0, 3) ? sc_rand(0, 120) : 0;
        best[0] = '\0';
        brute(c, n, 0);
        largest(r, n, out);
        assert(strcmp(out, best) == 0);
    }
    printf("p29 OK\n");
    return 0;
}
