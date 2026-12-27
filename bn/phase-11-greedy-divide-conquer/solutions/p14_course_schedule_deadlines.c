/* সমস্যা 14: Course schedule III। Course i d[i] দিন নেয় আর day last[i]-এর মধ্যে
 *             শেষ হতে হবে। Course একে একে চলে, day 1 থেকে শুরু।
 *             সর্বোচ্চ কতগুলো course নিতে পারো?
 * Regret heap-সহ greedy:
 *   - course deadline অনুযায়ী process করো (EDF ক্রম)
 *   - প্রতিটি নাও (time += d, d-কে MAX-heap-এ রাখো)
 *   - এখন time > deadline হলে, এখন পর্যন্ত নেওয়া দীর্ঘতম course বাদ দাও
 *     (দীর্ঘতমটি বাদ দিলে সবচেয়ে বেশি সময় বাঁচে; গণনা এই course-এর আগের মতোই
 *      থাকে, কিন্তু কম সময় লাগে - কখনো খারাপ নয়)।
 * Subset-এ brute force দিয়ে যাচাই (একটি subset feasible যদি deadline
 * ক্রমে প্রতিটি prefix সময়মতো শেষ হয়)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { int d, last; } C;
static int by_last(const void *a, const void *b) { return ((const C *)a)->last - ((const C *)b)->last; }

int schedule_courses(C *c, int n)
{
    qsort(c, n, sizeof(C), by_last);
    Heap h = {0};
    long long time = 0;
    for (int i = 0; i < n; i++) {
        time += c[i].d;
        heap_push(&h, -(long long)c[i].d);
        if (time > c[i].last) time -= -heap_pop(&h);   /* এখন পর্যন্ত দীর্ঘতম বাদ দাও */
    }
    int r = h.n;
    heap_free(&h);
    return r;
}

int main(void)
{
    C a[] = {{100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200}};
    assert(schedule_courses(a, 4) == 3);
    C x[14], y[14];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 12);
        for (int i = 0; i < n; i++) { x[i].d = rnd(1, 10); x[i].last = rnd(1, 30); }
        for (int i = 0; i < n; i++) y[i] = x[i];
        qsort(x, n, sizeof(C), by_last);
        int best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            long long t = 0; int ok = 1;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { t += x[i].d; if (t > x[i].last) ok = 0; }
            if (ok && __builtin_popcount(mask) > best) best = __builtin_popcount(mask);
        }
        assert(schedule_courses(y, n) == best);
    }
    printf("p14 OK\n");
    return 0;
}
