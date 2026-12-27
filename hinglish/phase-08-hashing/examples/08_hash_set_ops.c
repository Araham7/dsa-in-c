/* Example 08: Ints ka HASH SET (sirf keys, values nahi) aur set operations.
 *
 *   contains/add/remove average O(1) mein
 *   do arrays ka union, intersection, difference O(n*m) ki jagah O(n + m) mein
 *   "kram rakhte hue duplicates hatao"
 * Asli zindagi: shaadi ke gate par guest list - "kya yeh naam list mein hai?"
 * ka jawab turant milta hai, list chahe kitni bhi lambi ho.
 *
 * Implementation: alag 'used' flag array ke saath linear probing (yahan deletes ki
 * zaroorat nahi, isliye tombstones nahi). Capacity = 2 * expected se >= agli power of two.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int *key; unsigned char *used; int cap, n; } Set;

static uint32_t mix(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }

Set *set_new(int expected)
{
    int cap = 8;
    while (cap < 2 * expected) cap *= 2;
    Set *s = malloc(sizeof *s);
    s->cap = cap; s->n = 0;
    s->key = malloc(cap * sizeof(int)); s->used = calloc(cap, 1);
    return s;
}
void set_free(Set *s) { free(s->key); free(s->used); free(s); }

int set_contains(const Set *s, int x)
{
    for (uint32_t i = mix((uint32_t)x) & (s->cap - 1); s->used[i]; i = (i + 1) & (s->cap - 1))
        if (s->key[i] == x) return 1;
    return 0;
}
int set_add(Set *s, int x)                          /* naya joda to 1, pehle se hai to 0 */
{
    uint32_t i = mix((uint32_t)x) & (s->cap - 1);
    for (; s->used[i]; i = (i + 1) & (s->cap - 1)) if (s->key[i] == x) return 0;
    s->used[i] = 1; s->key[i] = x; s->n++;
    return 1;
}

/* arrays par operations; results out[] mein likhe, count return karta hai */
int intersection(const int *a, int n, const int *b, int m, int *out)
{
    Set *sa = set_new(n), *done = set_new(m);
    for (int i = 0; i < n; i++) set_add(sa, a[i]);
    int k = 0;
    for (int j = 0; j < m; j++) if (set_contains(sa, b[j]) && set_add(done, b[j])) out[k++] = b[j];
    set_free(sa); set_free(done);
    return k;
}
int union_of(const int *a, int n, const int *b, int m, int *out)
{
    Set *s = set_new(n + m);
    int k = 0;
    for (int i = 0; i < n; i++) if (set_add(s, a[i])) out[k++] = a[i];
    for (int j = 0; j < m; j++) if (set_add(s, b[j])) out[k++] = b[j];
    set_free(s);
    return k;
}
int difference(const int *a, int n, const int *b, int m, int *out)     /* a - b */
{
    Set *sb = set_new(m), *done = set_new(n);
    for (int j = 0; j < m; j++) set_add(sb, b[j]);
    int k = 0;
    for (int i = 0; i < n; i++) if (!set_contains(sb, a[i]) && set_add(done, a[i])) out[k++] = a[i];
    set_free(sb); set_free(done);
    return k;
}

static int in(const int *a, int n, int x) { for (int i = 0; i < n; i++) if (a[i] == x) return 1; return 0; }

int main(void)
{
    int a[] = {1, 2, 2, 3, 4}, b[] = {3, 4, 4, 5}, out[16];
    int k = intersection(a, 5, b, 4, out); assert(k == 2 && out[0] == 3 && out[1] == 4);
    k = union_of(a, 5, b, 4, out);         assert(k == 5);
    k = difference(a, 5, b, 4, out);       assert(k == 2 && out[0] == 1 && out[1] == 2);

    int x[400], y[400], r[800];
    for (int t = 0; t < 200; t++) {                 /* brute-force check: O(n*m) membership scans */
        int n = rnd(0, 400), m = rnd(0, 400);
        for (int i = 0; i < n; i++) x[i] = rnd(-100, 100);
        for (int i = 0; i < m; i++) y[i] = rnd(-100, 100);
        k = intersection(x, n, y, m, r);
        for (int v = -100; v <= 100; v++) assert(in(r, k, v) == (in(x, n, v) && in(y, m, v)));
        k = union_of(x, n, y, m, r);
        for (int v = -100; v <= 100; v++) assert(in(r, k, v) == (in(x, n, v) || in(y, m, v)));
        k = difference(x, n, y, m, r);
        for (int v = -100; v <= 100; v++) assert(in(r, k, v) == (in(x, n, v) && !in(y, m, v)));
    }
    printf("hash set operations OK\n");
    return 0;
}
