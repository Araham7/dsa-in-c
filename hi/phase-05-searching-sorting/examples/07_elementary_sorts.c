/*
 * 07_elementary_sorts.c
 * ---------------------
 * विषय : तीन O(n^2) sorts, तुलना और स्वैप काउंटर के साथ।
 *
 * BUBBLE SORT    : पास के ग़लत-क्रम जोड़ों को बार-बार स्वैप करें; पास k के बाद
 *                  k सबसे बड़े जगह पर हैं। किसी पास में स्वैप न हो तो जल्दी रुकें।
 * SELECTION SORT : unsorted हिस्से का न्यूनतम खोजें, उसे आगे स्वैप करें।
 *                  हमेशा n(n-1)/2 तुलनाएँ, पर अधिकतम n-1 स्वैप।
 * INSERTION SORT : अगला तत्व लें और उसे sorted हिस्से में बाएँ खिसकाएँ
 *                  (हाथ में ताश sort करने जैसा)। लगभग sorted हो तो O(n)।
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long cmps, swaps;
static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; swaps++; }

void bubble_sort(int *a, int n)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - pass; j++) {     /* आख़िरी 'pass' वस्तुएँ पहले से जगह पर */
            cmps++;
            if (a[j] > a[j + 1]) { swap(&a[j], &a[j + 1]); swapped = 1; }
        }
        if (!swapped) break;                          /* पहले से sorted: जल्दी रुकें */
    }
}

void selection_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) { cmps++; if (a[j] < a[min]) min = j; }
        if (min != i) swap(&a[i], &a[min]);
    }
}

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            cmps++;
            if (a[j] <= key) break;          /* <= बराबर तत्वों को क्रम में रखता है (stable) */
            a[j + 1] = a[j];                 /* दाएँ खिसकाएँ (एक "move", स्वैप गिना जाता है) */
            swaps++;
            j--;
        }
        a[j + 1] = key;
    }
}

typedef void (*SortFn)(int *, int);

void report(const char *name, SortFn f, const int *src, int n)
{
    int a[1000];
    memcpy(a, src, n * sizeof(int));
    cmps = swaps = 0;
    f(a, n);
    assert(sc_same_as_qsort(src, a, n));
    printf("  %-10s comparisons=%7lld  swaps/moves=%7lld\n", name, cmps, swaps);
}

int main(void)
{
    int n = 1000, randm[1000], sorted[1000], rev[1000];
    for (int i = 0; i < n; i++) { randm[i] = sc_rand(0, 9999); sorted[i] = i; rev[i] = n - i; }
    const char *labels[] = {"random", "already sorted", "reverse sorted"};
    int *inputs[] = {randm, sorted, rev};
    for (int k = 0; k < 3; k++) {
        printf("%s input (n = %d):\n", labels[k], n);
        report("bubble", bubble_sort, inputs[k], n);
        report("selection", selection_sort, inputs[k], n);
        report("insertion", insertion_sort, inputs[k], n);
    }
    return 0;
}
