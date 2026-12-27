/* Problem 24: MedianFinder: badhte stream ke liye add_num(x) aur find_median().
 *   neeche ka aadha MAX-heap mein (negated rakha), upar ka aadha MIN-heap mein,
 *   invariant: har lower <= har upper, aur size(lower) = size(upper) ya +1.
 *   add: lower mein push, lower ka max upper mein le jao, aur agar upper bada ho gaya,
 *        upper ka min wapas le jao. (Hamesha sahi, koi case analysis nahi.)
 *   median: lower ka top, ya dono tops ka average.
 * Median ko double ki tarah return karta hai. Sorting se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { Heap lo, hi; } MedianFinder;          /* lo -x rakhta hai (max-heap) */

void add_num(MedianFinder *m, int x)
{
    heap_push(&m->lo, -(long long)x);
    heap_push(&m->hi, -heap_pop(&m->lo));             /* neeche ke aadhe ka sabse bada upar jaata hai */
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
