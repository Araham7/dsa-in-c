/* Example 08: ARRAY mein rakha binary HEAP (koi pointers nahi).
 *
 * Ek complete binary tree, level dar level, left se right bhara, a[0..n-1] mein rakha:
 *     parent(i) = (i-1)/2     left(i) = 2i+1     right(i) = 2i+2
 * MIN-heap niyam: har parent <= uske children, isliye minimum a[0] hai.
 *
 *   push(x): x ko aakhir mein rakho, SIFT UP (chhota ho tab tak parent se swap)    O(log n)
 *   pop()  : a[0] lo, aakhri element ko root par le jao, SIFT DOWN       O(log n)
 *   heapify(array): aakhri parent se root tak sift down             O(n) (!)
 *   heapsort: MAX-heap banao, baar-baar max ko aakhir mein swap karo         O(n log n), in place
 * Asli zindagi: hospital emergency queue - sabse urgent mareez hamesha
 * agla dekha jaata hai, chahe woh kabhi bhi aaya ho.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int *a; int n, cap; } Heap;

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

static void sift_up(int *a, int i)
{
    while (i > 0 && a[(i - 1) / 2] > a[i]) { swap(&a[(i - 1) / 2], &a[i]); i = (i - 1) / 2; }
}
static void sift_down(int *a, int n, int i)
{
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < n && a[l] < a[m]) m = l;
        if (r < n && a[r] < a[m]) m = r;
        if (m == i) return;
        swap(&a[i], &a[m]);
        i = m;
    }
}

void heap_push(Heap *h, int x)
{
    if (h->n == h->cap) { h->cap = h->cap ? 2 * h->cap : 16; h->a = realloc(h->a, h->cap * sizeof(int)); }
    h->a[h->n] = x;
    sift_up(h->a, h->n++);
}
int heap_pop(Heap *h)                                  /* caller h->n > 0 check karta hai */
{
    int top = h->a[0];
    h->a[0] = h->a[--h->n];
    sift_down(h->a, h->n, 0);
    return top;
}
void heapify(int *a, int n) { for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, n, i); }

/* MAX-heap ke saath badhte kram mein heapsort (< ki jagah > ke saath sift down) */
static void sift_down_max(int *a, int n, int i)
{
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < n && a[l] > a[m]) m = l;
        if (r < n && a[r] > a[m]) m = r;
        if (m == i) return;
        swap(&a[i], &a[m]);
        i = m;
    }
}
void heapsort(int *a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--) sift_down_max(a, n, i);
    for (int end = n - 1; end > 0; end--) { swap(&a[0], &a[end]); sift_down_max(a, end, 0); }
}

static int is_min_heap(const int *a, int n) { for (int i = 1; i < n; i++) if (a[(i - 1) / 2] > a[i]) return 0; return 1; }
static int cmp(const void *x, const void *y) { return (*(const int *)x > *(const int *)y) - (*(const int *)x < *(const int *)y); }

int main(void)
{
    Heap h = {NULL, 0, 0};
    int xs[] = {5, 3, 8, 1, 9, 2};
    for (int i = 0; i < 6; i++) heap_push(&h, xs[i]);
    printf("array after pushes:");
    for (int i = 0; i < h.n; i++) printf(" %d", h.a[i]);
    printf("\npops:");
    while (h.n) printf(" %d", heap_pop(&h));
    printf("\n");

    int ref[5000], nref = 0;                           /* random push/pop vs sorted reference */
    for (int it = 0; it < 50000; it++) {
        if (rnd(0, 2) || !h.n) { int x = rnd(-1000, 1000); heap_push(&h, x); ref[nref++] = x; }
        else {
            int mi = 0;
            for (int i = 1; i < nref; i++) if (ref[i] < ref[mi]) mi = i;
            assert(heap_pop(&h) == ref[mi]);
            ref[mi] = ref[--nref];
        }
        if (nref >= 4999) { while (h.n) heap_pop(&h); nref = 0; }
    }
    free(h.a);

    int a[3000], b[3000];
    for (int it = 0; it < 200; it++) {
        int n = rnd(0, 3000);
        for (int i = 0; i < n; i++) b[i] = a[i] = rnd(-500, 500);
        heapify(a, n); assert(is_min_heap(a, n));
        for (int i = 0; i < n; i++) a[i] = b[i];
        heapsort(a, n);
        qsort(b, n, sizeof(int), cmp);
        for (int i = 0; i < n; i++) assert(a[i] == b[i]);
    }
    printf("heap, heapify and heapsort OK\n");
    return 0;
}
