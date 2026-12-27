/*
 * 15_memory_bugs.c
 * ----------------
 * Topic : C ke sabse aam memory bugs, aur unse kaise BACHEIN.
 *
 * Ye file SAFELY chalti hai. Har bug comment kiye "BAD" version ki tarah dikhaya gaya hai
 * jiske baad "GOOD" version hai jo sach mein chalta hai.
 * Ek BAD line ka comment hatao aur valgrind ke under chalao:
 *     gcc -g 15_memory_bugs.c -o bugs && valgrind --leak-check=full ./bugs
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* BUG 1: LOCAL variable ka address return karna (function return hote hi wo mar jaata hai) */
/*
int *bad_make_number(void) {
    int x = 42;
    return &x;              // dangling pointer: x ab exist nahi karta
}
*/
int *good_make_number(void)
{
    int *x = malloc(sizeof *x);   /* heap memory return ke baad bhi bachi rehti hai */
    if (x) *x = 42;
    return x;                     /* caller ko ise free karna hoga */
}

int main(void)
{
    /* BUG 1 theek */
    int *num = good_make_number();
    if (num) { printf("1. number from heap = %d\n", *num); free(num); }

    /* BUG 2: MEMORY LEAK - block ka ikloota pointer kho dena
       BAD:  int *p = malloc(100); p = malloc(200);   // pehle 100 bytes hamesha ke liye gaye */
    int *p = malloc(100);
    free(p);                      /* GOOD: pointer dobara use karne se pehle free karo */
    p = malloc(200);
    free(p);
    printf("2. no leak: freed before re-assigning\n");

    /* BUG 3: USE AFTER FREE
       BAD:  free(q); printf("%d", *q);
       GOOD: free ke baad NULL set karo aur use se pehle check karo */
    int *q = malloc(sizeof *q);
    if (q) *q = 7;
    free(q);
    q = NULL;
    if (q != NULL) printf("%d\n", *q);
    printf("3. q set to NULL after free, so it is never used by mistake\n");

    /* BUG 4: DOUBLE FREE
       BAD:  free(r); free(r);   // crash / heap kharab
       GOOD: free(r); r = NULL; free(r);   // free(NULL) nuksaan nahi karta */
    int *r = malloc(sizeof *r);
    free(r);
    r = NULL;
    free(r);
    printf("4. second free was on NULL -> harmless\n");

    /* BUG 5: BUFFER OVERFLOW (end ke aage likhna)
       BAD:  char s[5]; strcpy(s, "Hello");   // 6 bytes chahiye ('\0')!
       GOOD: length + 1 allocate karo */
    const char *word = "Hello";
    char *s = malloc(strlen(word) + 1);
    if (s) { strcpy(s, word); printf("5. copied safely: %s\n", s); free(s); }

    /* BUG 6: loops mein OFF-BY-ONE
       BAD:  for (i = 0; i <= n; i++) a[i] = 0;   // a[n] ko chhoo leta hai
       GOOD: i < n */
    int a[5];
    for (int i = 0; i < 5; i++) a[i] = i;
    printf("6. last valid index is n-1 = %d\n", a[4]);

    /* BUG 7: BINA INITIALISE memory (malloc kachra deta hai)
       GOOD: calloc use karo ya values khud set karo */
    int *z = calloc(3, sizeof *z);
    if (z) { printf("7. calloc gave %d %d %d\n", z[0], z[1], z[2]); free(z); }

    /* BUG 8: NULL ko dereference karna (jab malloc fail ho ya list khaali ho)
       GOOD: hamesha check karo   if (ptr != NULL) ...  */
    printf("8. always check pointers against NULL before using them\n");
    return 0;
}
