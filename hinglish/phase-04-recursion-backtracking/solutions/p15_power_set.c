/* Problem 15: Alag integers ka power set (saare subsets) heap memory mein
 *             store subsets ki list ki tarah return karo. Check karo ki woh 2^n hain,
 *             sab alag.
 * Subset darj karne ka matlab current buffer ki COPY karna hai - shared buffer ka
 * pointer store karne se har saved subset ek jaisa ho jaata (classic bug).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct { int **sets; int *sizes; int count; } SetList;

void gen(const int *a, int n, int i, int *cur, int k, SetList *out)
{
    if (i == n) {
        int *copy = malloc((k ? k : 1) * sizeof *copy);       /* current subset ki COPY karo */
        if (!copy) exit(1);
        memcpy(copy, cur, k * sizeof *copy);
        out->sets[out->count] = copy;
        out->sizes[out->count++] = k;
        return;
    }
    cur[k] = a[i];
    gen(a, n, i + 1, cur, k + 1, out);                         /* lo */
    gen(a, n, i + 1, cur, k, out);                             /* mat lo */
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, cur[10], n = 10;
    SetList L = { malloc((1 << n) * sizeof(int *)), malloc((1 << n) * sizeof(int)), 0 };
    if (!L.sets || !L.sizes) return 1;
    gen(a, n, 0, cur, 0, &L);
    assert(L.count == 1 << n);

    char *seen = calloc(1 << n, 1);                            /* har subset ko mask ki tarah encode karo */
    if (!seen) return 1;
    for (int s = 0; s < L.count; s++) {
        int mask = 0;
        for (int j = 0; j < L.sizes[s]; j++) mask |= 1 << (L.sets[s][j] - 1);
        assert(!seen[mask]);
        seen[mask] = 1;
        free(L.sets[s]);
    }
    free(seen); free(L.sets); free(L.sizes);
    printf("p15 OK\n");
    return 0;
}
