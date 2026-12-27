/*
 * 19_stdlib_qsort_bsearch.c
 * -------------------------
 * विषय : C library के qsort और bsearch का सही उपयोग।
 *
 *   qsort(base, n, size, cmp)          कोई भी ऐरे sort करता है (आमतौर पर introsort/merge
 *                                      hybrid, stable की गारंटी नहीं)
 *   bsearch(&key, base, n, size, cmp)  एक मेल खाते तत्व का पॉइंटर या NULL लौटाता है
 *                                      (डुप्लिकेट के साथ: ज़रूरी नहीं पहला)
 * Comparator को तत्वों के POINTERS मिलते हैं और वह <0, 0, >0 लौटाता है।
 *   ints के लिए सही : (x > y) - (x < y)        x - y नहीं (overflow होता है!)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>

typedef struct { char code[4]; int pop; } City;

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
/* सामान्य 32-bit मशीन पर overflow होने पर "return x - y;" क्या निकालता है
   (यहाँ unsigned गणित से लिखा, क्योंकि असली signed overflow undefined behaviour है) */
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

    /* घटाने वाला comparator: INT_MAX - INT_MIN overflow होता है, ग़लत चिह्न देता है */
    int bad_sign = (cmp_int_bad(&w[0], &w[2]) < 0);   /* कहता है INT_MAX < INT_MIN! */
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
