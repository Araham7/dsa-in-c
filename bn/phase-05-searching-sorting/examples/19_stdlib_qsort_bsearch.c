/*
 * 19_stdlib_qsort_bsearch.c
 * -------------------------
 * বিষয় : C library-র qsort আর bsearch-এর সঠিক ব্যবহার।
 *
 *   qsort(base, n, size, cmp)          যেকোনো অ্যারে sort করে (সাধারণত introsort/merge
 *                                      hybrid, stable-এর নিশ্চয়তা নেই)
 *   bsearch(&key, base, n, size, cmp)  একটি মিলে যাওয়া উপাদানের পয়েন্টার বা NULL ফেরত দেয়
 *                                      (ডুপ্লিকেটে: অবশ্যই প্রথমটি নয়)
 * Comparator উপাদানের POINTER পায় আর <0, 0, >0 ফেরত দেয়।
 *   int-এর জন্য সঠিক : (x > y) - (x < y)        x - y নয় (overflow করে!)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>

typedef struct { char code[4]; int pop; } City;

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
/* সাধারণ 32-bit মেশিনে overflow হলে "return x - y;" কী গণনা করে
   (এখানে unsigned গণিতে লেখা, কারণ আসল signed overflow undefined behaviour) */
static int cmp_int_bad(const void *a, const void *b) { return (int)((unsigned)*(const int *)a - (unsigned)*(const int *)b); }
static int cmp_city_code(const void *a, const void *b) { return strcmp(((const City *)a)->code, ((const City *)b)->code); }

int main(void)
{
    int v[] = {INT_MAX, -5, INT_MIN, 0, 42};
    int w[5];
    memcpy(w, v, sizeof v);
    qsort(v, 5, sizeof v[0], cmp_int);
    printf("correct comparator: ");
    for (int i = 0; i < 5; i++) printf("%d ", v[i]);
    printf("\n");
    assert(v[0] == INT_MIN && v[4] == INT_MAX);

    /* বিয়োগকারী comparator: INT_MAX - INT_MIN overflow করে, ভুল চিহ্ন দেয় */
    int bad_sign = (cmp_int_bad(&w[0], &w[2]) < 0);   /* বলে INT_MAX < INT_MIN! */
    printf("x - y comparator says INT_MAX < INT_MIN: %s\n", bad_sign ? "yes (BUG)" : "no");

    City c[] = { {"DEL", 32}, {"BOM", 21}, {"CCU", 15}, {"MAA", 12}, {"BLR", 14} };
    qsort(c, 5, sizeof c[0], cmp_city_code);
    City key = { "CCU", 0 };
    City *found = bsearch(&key, c, 5, sizeof c[0], cmp_city_code);
    assert(found && found->pop == 15);
    printf("bsearch found %s with population %d million\n", found->code, found->pop);
    City miss = { "XYZ", 0 };
    assert(bsearch(&miss, c, 5, sizeof c[0], cmp_city_code) == NULL);
    return 0;
}
