/*
 * 09_merge_sort.c
 * ---------------
 * विषय : Merge sort - divide and conquer।
 *   1. ऐरे को दो आधों में तोड़ें
 *   2. हर आधा sort करें (recursively)
 *   3. दोनों sorted आधों को MERGE करें (two pointers, Phase 3)
 * T(n) = 2T(n/2) + O(n) = हमेशा O(n log n) (सबसे अच्छा = औसत = सबसे बुरा)।
 * O(n) अस्थायी buffer चाहिए। STABLE (बराबरी पर बाएँ आधे से लें)।
 *
 * दो संस्करण:
 *   top-down  : recursive तोड़ना
 *   bottom-up : आकार 1, 2, 4, 8 ... के runs लूप से merge (बिना recursion)
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void merge(int *a, int lo, int mid, int hi, int *tmp)   /* a[lo..mid] और a[mid+1..hi] merge करें */
{
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   /* <= : stable */
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}

static void msort(int *a, int lo, int hi, int *tmp)
{
    if (lo >= hi) return;                       /* 0 या 1 तत्व: पहले से sorted */
    int mid = lo + (hi - lo) / 2;
    msort(a, lo, mid, tmp);
    msort(a, mid + 1, hi, tmp);
    if (a[mid] <= a[mid + 1]) return;           /* optimisation: आधे पहले से क्रम में */
    merge(a, lo, mid, hi, tmp);
}

void merge_sort(int *a, int n)
{
    if (n < 2) return;
    int *tmp = malloc(n * sizeof *tmp);         /* पूरे sort के लिए एक buffer */
    if (!tmp) return;
    msort(a, 0, n - 1, tmp);
    free(tmp);
}

void merge_sort_bottom_up(int *a, int n)
{
    if (n < 2) return;
    int *tmp = malloc(n * sizeof *tmp);
    if (!tmp) return;
    for (int width = 1; width < n; width *= 2)               /* run लंबाई 1, 2, 4 ... */
        for (int lo = 0; lo < n - width; lo += 2 * width) {
            int mid = lo + width - 1;
            int hi = (lo + 2 * width - 1 < n - 1) ? lo + 2 * width - 1 : n - 1;
            merge(a, lo, mid, hi, tmp);
        }
    free(tmp);
}

int main(void)
{
    int demo[] = {38, 27, 43, 3, 9, 82, 10};
    merge_sort(demo, 7);
    for (int i = 0; i < 7; i++) printf("%d ", demo[i]);
    printf("\n");
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 3000);
        int *a = malloc((n + 1) * sizeof *a), *b = malloc((n + 1) * sizeof *b), *c = malloc((n + 1) * sizeof *c);
        if (!a || !b || !c) return 1;
        for (int i = 0; i < n; i++) a[i] = b[i] = c[i] = sc_rand(-50, 50);
        merge_sort(b, n);
        merge_sort_bottom_up(c, n);
        assert(sc_same_as_qsort(a, b, n) && sc_same_as_qsort(a, c, n));
        free(a); free(b); free(c);
    }
    return 0;
}
