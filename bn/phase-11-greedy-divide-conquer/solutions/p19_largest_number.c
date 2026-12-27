/* সমস্যা 19: Non-negative integer এমনভাবে সাজাও যাতে বৃহত্তম সংখ্যা হয় (স্ট্রিং হিসেবে)।
 *   [3, 30, 34, 5, 9] -> "9534330";   [0, 0] -> "0"
 * CUSTOM COMPARATOR-সহ greedy: a, b-এর আগে আসে যদি স্ট্রিং হিসেবে  a+b > b+a
 * (যেমন "3"+"30" = "330" > "303")। এই ক্রম transitive, তাই sorting চলে।
 * Edge case: সব শূন্য -> "0", "000" নয়।
 * প্রতিটি permutation চেষ্টা করে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

typedef char Num[12];
static int cmp(const void *a, const void *b)
{
    char ab[24], ba[24];
    snprintf(ab, sizeof ab, "%s%s", (const char *)a, (const char *)b);
    snprintf(ba, sizeof ba, "%s%s", (const char *)b, (const char *)a);
    return strcmp(ba, ab);                             /* বড় concatenation আগে */
}

void largest_number(const int *a, int n, char *out)
{
    Num *s = malloc(n * sizeof(Num));
    for (int i = 0; i < n; i++) snprintf(s[i], sizeof(Num), "%d", a[i]);
    qsort(s, n, sizeof(Num), cmp);
    out[0] = '\0';
    for (int i = 0; i < n; i++) strcat(out, s[i]);
    if (out[0] == '0') strcpy(out, "0");               /* সব শূন্য */
    free(s);
}

static char best[128];
static void perm(int *a, int k, int n)
{
    if (k == n) {
        char t[128] = "";
        for (int i = 0; i < n; i++) sprintf(t + strlen(t), "%d", a[i]);
        if (t[0] == '0') strcpy(t, "0");
        if (strlen(t) > strlen(best) || (strlen(t) == strlen(best) && strcmp(t, best) > 0)) strcpy(best, t);
        return;
    }
    for (int i = k; i < n; i++) { int x = a[k]; a[k] = a[i]; a[i] = x; perm(a, k + 1, n); x = a[k]; a[k] = a[i]; a[i] = x; }
}

int main(void)
{
    char out[128];
    int a[] = {3, 30, 34, 5, 9}, z[] = {0, 0};
    largest_number(a, 5, out); assert(!strcmp(out, "9534330"));
    largest_number(z, 2, out); assert(!strcmp(out, "0"));
    int x[7];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 6);
        for (int i = 0; i < n; i++) { int r = rnd(0, 3); x[i] = r == 0 ? rnd(0, 9) : r == 1 ? rnd(0, 99) : r == 2 ? rnd(0, 999) : 10 * rnd(0, 9); }
        largest_number(x, n, out);
        best[0] = '\0';
        perm(x, 0, n);
        assert(!strcmp(out, best));
    }
    printf("p19 OK\n");
    return 0;
}
