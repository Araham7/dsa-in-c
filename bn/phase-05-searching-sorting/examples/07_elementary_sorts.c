/*
 * 07_elementary_sorts.c
 * ---------------------
 * বিষয় : তিনটি O(n^2) sort, তুলনা আর অদলবদল কাউন্টারসহ।
 *
 * BUBBLE SORT    : পাশাপাশি ভুল-ক্রম জোড়া বারবার অদলবদল করো; পাস k-এর পর
 *                  k-টি বৃহত্তম জায়গায়। কোনো পাসে অদলবদল না হলে আগেই থামো।
 * SELECTION SORT : unsorted অংশের ন্যূনতম খুঁজে সামনে অদলবদল করো।
 *                  সবসময় n(n-1)/2টি তুলনা, কিন্তু সর্বোচ্চ n-1টি অদলবদল।
 * INSERTION SORT : পরের উপাদান নিয়ে sorted অংশে বাঁয়ে সরাও
 *                  (হাতে তাস সাজানোর মতো)। প্রায় sorted হলে O(n)।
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
        for (int j = 0; j < n - 1 - pass; j++) {     /* শেষ 'pass'-টি বস্তু আগেই জায়গায় */
            cmps++;
            if (a[j] > a[j + 1]) { swap(&a[j], &a[j + 1]); swapped = 1; }
        }
        if (!swapped) break;                          /* আগেই sorted: আগে থামো */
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
            if (a[j] <= key) break;          /* <= সমান উপাদান ক্রমে রাখে (stable) */
            a[j + 1] = a[j];                 /* ডানে সরাও (একটি "move", অদলবদল হিসেবে গোনা) */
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
