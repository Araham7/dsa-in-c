/* Problem 14: Merge two sorted arrays into a NEW malloc'ed sorted array.
 *             a = [1 4 7], b = [2 3 8 9]  ->  [1 2 3 4 7 8 9]
 *
 * Approach: three indices i (a), j (b), k (result). Take the smaller of
 *           a[i] and b[j]; when one array ends copy the rest of the other.
 *           This is the heart of Merge Sort (Phase 5).
 * Time O(n + m), Space O(n + m)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *merge(const int *a, int n, const int *b, int m)
{
    int *res = malloc((n + m) * sizeof *res);
    if (res == NULL) return NULL;
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j]) res[k++] = a[i++];   /* <= keeps it stable */
        else              res[k++] = b[j++];
    }
    while (i < n) res[k++] = a[i++];           /* leftovers of a */
    while (j < m) res[k++] = b[j++];           /* leftovers of b */
    return res;
}

int main(void)
{
    int a[] = {1, 4, 7}, b[] = {2, 3, 8, 9};
    int *r = merge(a, 3, b, 4);
    assert(r != NULL);
    int e[] = {1, 2, 3, 4, 7, 8, 9};
    for (int i = 0; i < 7; i++) {
        assert(r[i] == e[i]);
        printf("%d ", r[i]);
    }
    printf("\n");
    free(r);
    printf("p14 OK\n");
    return 0;
}
