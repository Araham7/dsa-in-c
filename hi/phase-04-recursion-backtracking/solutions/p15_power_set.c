/* प्रश्न 15: अलग पूर्णांकों का power set (सभी उपसमुच्चय) heap मेमोरी में
 *             सहेजे उपसमुच्चयों की सूची की तरह लौटाएँ। जाँचें कि वे 2^n हैं,
 *             सब अलग।
 * उपसमुच्चय दर्ज करने का अर्थ वर्तमान buffer की प्रति बनाना है - साझा buffer का
 * पॉइंटर सहेजने से हर सहेजा उपसमुच्चय एक जैसा हो जाता (प्रसिद्ध bug)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct { int **sets; int *sizes; int count; } SetList;

void gen(const int *a, int n, int i, int *cur, int k, SetList *out)
{
    if (i == n) {
        int *copy = malloc((k ? k : 1) * sizeof *copy);       /* वर्तमान उपसमुच्चय की प्रति बनाएँ */
        if (!copy) exit(1);
        memcpy(copy, cur, k * sizeof *copy);
        out->sets[out->count] = copy;
        out->sizes[out->count++] = k;
        return;
    }
    cur[k] = a[i];
    gen(a, n, i + 1, cur, k + 1, out);                         /* लें */
    gen(a, n, i + 1, cur, k, out);                             /* मत लें */
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, cur[10], n = 10;
    SetList L = { malloc((1 << n) * sizeof(int *)), malloc((1 << n) * sizeof(int)), 0 };
    if (!L.sets || !L.sizes) return 1;
    gen(a, n, 0, cur, 0, &L);
    assert(L.count == 1 << n);

    char *seen = calloc(1 << n, 1);                            /* हर उपसमुच्चय को mask की तरह encode करें */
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
