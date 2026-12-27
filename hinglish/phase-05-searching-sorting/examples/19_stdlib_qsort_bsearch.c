/*
 * 19_stdlib_qsort_bsearch.c
 * -------------------------
 * Topic : C library ke qsort aur bsearch ka sahi use.
 *
 *   qsort(base, n, size, cmp)          koi bhi array sort karta hai (aam taur par introsort/merge
 *                                      hybrid, stable ki guarantee NAHI)
 *   bsearch(&key, base, n, size, cmp)  EK matching element ka pointer ya NULL return karta hai
 *                                      (duplicates ke saath: zaroori nahi pehla)
 * Comparator ko elements ke POINTERS milte hain aur woh <0, 0, >0 return karta hai.
 *   ints ke liye sahi : (x > y) - (x < y)        x - y NAHI (overflow hota hai!)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>

typedef struct { char code[4]; int pop; } City;

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
/* Normal 32-bit machine par overflow hone par "return x - y;" kya nikaalta hai
   (yahan unsigned maths se likha, kyunki asli signed overflow undefined behaviour hai) */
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

    /* ghataane wala comparator: INT_MAX - INT_MIN overflow hota hai, galat sign deta hai */
    int bad_sign = (cmp_int_bad(&w[0], &w[2]) < 0);   /* kehta hai INT_MAX < INT_MIN! */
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
