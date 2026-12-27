/* সমস্যা 24: MedianFinder: বাড়ন্ত stream-এর জন্য add_num(x) আর find_median()।
 *   নিচের অর্ধেক MAX-heap-এ (negated রাখা), ওপরের অর্ধেক MIN-heap-এ,
 *   invariant: প্রতিটি lower <= প্রতিটি upper, আর size(lower) = size(upper) বা +1।
 *   add: lower-এ push, lower-এর max upper-এ নাও, আর upper বড় হলে
 *        upper-এর min ফেরত নাও। (সবসময় সঠিক, case analysis লাগে না।)
 *   median: lower-এর top, বা দুই top-এর গড়।
 * Median double হিসেবে ফেরত দেয়। Sorting দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { Heap lo, hi; } MedianFinder;          /* lo -x রাখে (max-heap) */

void add_num(MedianFinder *m, int x)
{
    heap_push(&m->lo, -(long long)x);
    heap_push(&m->hi, -heap_pop(&m->lo));             /* নিচের অর্ধেকের বৃহত্তম ওপরে যায় */
    if (m->hi.n > m->lo.n) heap_push(&m->lo, -heap_pop(&m->hi));
}
double find_median(const MedianFinder *m)
{
    if (m->lo.n > m->hi.n) return (double)-heap_top(&m->lo);
    return (-heap_top(&m->lo) + heap_top(&m->hi)) / 2.0;
}

static int cmp(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }

int main(void)
{
    MedianFinder m = {{0}, {0}};
    add_num(&m, 1); add_num(&m, 2); assert(find_median(&m) == 1.5);
    add_num(&m, 3); assert(find_median(&m) == 2.0);
    heap_free(&m.lo); heap_free(&m.hi);
    int a[2000], b[2000];
    for (int it = 0; it < 20; it++) {
        MedianFinder f = {{0}, {0}};
        for (int i = 0; i < 2000; i++) {
            a[i] = rnd(-100000, 100000);
            add_num(&f, a[i]);
            if (i % 61 == 0) {
                for (int j = 0; j <= i; j++) b[j] = a[j];
                qsort(b, i + 1, sizeof(int), cmp);
                double want = (i + 1) % 2 ? b[i / 2] : (b[i / 2] + (double)b[i / 2 + 1]) / 2;
                assert(find_median(&f) == want);
            }
        }
        heap_free(&f.lo); heap_free(&f.hi);
    }
    printf("p24 OK\n");
    return 0;
}
