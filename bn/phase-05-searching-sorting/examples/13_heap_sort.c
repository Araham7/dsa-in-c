/*
 * 13_heap_sort.c
 * --------------
 * বিষয় : Heap sort। (Heap বিস্তারিত Phase 9-এ।)
 *
 * MAX-HEAP হলো complete binary tree হিসেবে দেখা অ্যারে যেখানে প্রতিটি parent
 * সন্তানদের চেয়ে >=: i-এর সন্তান 2i+1 আর 2i+2। সর্বোচ্চ a[0]-এ।
 *   1. অ্যারে থেকে max-heap বানাও (শেষ parent থেকে ওপরে sift down)  O(n)
 *   2. বারবার: a[0] (max)-কে শেষ উপাদানের সাথে অদলবদল, heap ছোট করো,
 *      নতুন root sift down                                             প্রতিটি O(log n)
 * মোট O(n log n) সবসময়, in place, O(1) অতিরিক্ত মেমরি, stable নয়।
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void sift_down(int *a, int n, int i)
{
    for (;;) {
        int largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) return;                 /* heap ধর্ম ঠিক আছে */
        int t = a[i]; a[i] = a[largest]; a[largest] = t;
        i = largest;                              /* নিচে চালিয়ে যাও */
    }
}

void heap_sort(int *a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, n, i);    /* heap বানাও */
    for (int end = n - 1; end > 0; end--) {
        int t = a[0]; a[0] = a[end]; a[end] = t;               /* max শেষে যায় */
        sift_down(a, end, 0);                                   /* ছোট heap ঠিক করো */
    }
}

int main(void)
{
    int demo[] = {4, 10, 3, 5, 1};
    heap_sort(demo, 5);
    for (int i = 0; i < 5; i++) printf("%d ", demo[i]);
    printf("\n");
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 2000), a[2000], b[2000];
        for (int i = 0; i < n; i++) a[i] = b[i] = sc_rand(-1000, 1000);
        heap_sort(b, n);
        assert(sc_same_as_qsort(a, b, n));
    }
    return 0;
}
