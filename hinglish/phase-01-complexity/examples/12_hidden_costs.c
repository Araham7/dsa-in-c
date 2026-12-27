/*
 * 12_hidden_costs.c
 * -----------------
 * Topic : Aisa code jo O(n) DIKHTA hai par O(n^2) hai kyunki loop ke andar ki
 *         library call khud O(n) hai.
 *
 *   for (i = 0; i < strlen(s); i++)   <- strlen HAR BAAR poori string par chalta hai
 *
 * Aur chhupe kharche: loop mein strcat (har baar end tak chalta hai),
 * array ke aage memmove/insert, loop mein structs by value copy karna.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static volatile int sink;

int count_a_slow(const char *s)
{
    int c = 0;
    for (size_t i = 0; i < strlen(s); i++)   /* strlen O(n) hai -> kul O(n^2) */
        if (s[i] == 'a') c++;
    return c;
}

int count_a_fast(const char *s)
{
    int c = 0;
    size_t n = strlen(s);                    /* EK baar nikala */
    for (size_t i = 0; i < n; i++)
        if (s[i] == 'a') c++;
    return c;
}

int main(void)
{
    int n = getenv("QUICK") ? 20000 : 100000;
    char *s = malloc(n + 1);
    if (!s) return 1;
    for (int i = 0; i < n; i++) s[i] = (i % 3 == 0) ? 'a' : 'b';
    s[n] = '\0';

    clock_t t0 = clock();
    sink = count_a_slow(s);
    clock_t t1 = clock();
    sink = count_a_fast(s);
    clock_t t2 = clock();

    printf("n = %d\n", n);
    printf("strlen inside loop : %.4f s   (O(n^2))\n", (double)(t1 - t0) / CLOCKS_PER_SEC);
    printf("strlen once        : %.6f s (O(n))\n",   (double)(t2 - t1) / CLOCKS_PER_SEC);
    printf("(with -O2 gcc may hoist strlen out of the loop for you; compile with -O0 to see the gap)\n");
    free(s);
    return 0;
}
