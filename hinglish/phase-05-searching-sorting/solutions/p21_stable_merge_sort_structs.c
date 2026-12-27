/* Problem 21: Kisi bhi element type ke liye generic STABLE merge sort (qsort jaisi
 *             signature), phir stability se records ko kai keys se sort karo:
 *   naam se sort, phir (stable) shehar se -> shehar ke hisaab se group, naam kram mein.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "sort_check.h"

static void msort(char *a, char *tmp, size_t lo, size_t hi, size_t sz, int (*cmp)(const void *, const void *))
{
    if (hi - lo < 2) return;                          /* range [lo, hi) */
    size_t mid = lo + (hi - lo) / 2;
    msort(a, tmp, lo, mid, sz, cmp);
    msort(a, tmp, mid, hi, sz, cmp);
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (cmp(a + j * sz, a + i * sz) < 0) memcpy(tmp + (k++) * sz, a + (j++) * sz, sz);   /* right sirf tab jab SAKHTI se chhota */
        else                                  memcpy(tmp + (k++) * sz, a + (i++) * sz, sz);
    }
    while (i < mid) memcpy(tmp + (k++) * sz, a + (i++) * sz, sz);
    while (j < hi)  memcpy(tmp + (k++) * sz, a + (j++) * sz, sz);
    memcpy(a + lo * sz, tmp + lo * sz, (hi - lo) * sz);
}

void stable_sort(void *base, size_t n, size_t sz, int (*cmp)(const void *, const void *))
{
    char *tmp = malloc(n * sz + 1);
    if (!tmp) return;
    msort(base, tmp, 0, n, sz, cmp);
    free(tmp);
}

typedef struct { char name[8]; char city[4]; int id; } Person;
static int by_name(const void *x, const void *y) { return strcmp(((const Person *)x)->name, ((const Person *)y)->name); }
static int by_city(const void *x, const void *y) { return strcmp(((const Person *)x)->city, ((const Person *)y)->city); }
typedef struct { int key, order; } Pair;
static int by_key(const void *x, const void *y) { int a = ((const Pair *)x)->key, b = ((const Pair *)y)->key; return (a > b) - (a < b); }

int main(void)
{
    Person p[] = { {"Ravi", "DEL", 1}, {"Anu", "CCU", 2}, {"Om", "DEL", 3}, {"Bela", "CCU", 4}, {"Kiran", "BOM", 5} };
    stable_sort(p, 5, sizeof p[0], by_name);
    stable_sort(p, 5, sizeof p[0], by_city);
    for (int i = 0; i < 5; i++) printf("%s:%s ", p[i].city, p[i].name);
    printf("\n");
    assert(!strcmp(p[0].name, "Kiran") && !strcmp(p[1].name, "Anu") && !strcmp(p[2].name, "Bela") && !strcmp(p[3].name, "Om"));

    Pair q[1000];
    for (int t = 0; t < 100; t++) {
        int n = sc_rand(0, 1000);
        for (int i = 0; i < n; i++) { q[i].key = sc_rand(0, 9); q[i].order = i; }
        stable_sort(q, n, sizeof q[0], by_key);
        for (int i = 1; i < n; i++) {
            assert(q[i - 1].key <= q[i].key);
            if (q[i - 1].key == q[i].key) assert(q[i - 1].order < q[i].order);   /* stability */
        }
    }
    printf("p21 OK\n");
    return 0;
}
