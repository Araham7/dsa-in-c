/* Problem 14: Do sorted arrays ko NAYE malloc kiye sorted array mein merge karo.
 *             a = [1 4 7], b = [2 3 8 9]  ->  [1 2 3 4 7 8 9]
 *
 * Approach: teen indices i (a), j (b), k (result). a[i] aur b[j] mein se chhota lo;
 *           jab ek array khatam ho to doosre ka baaki copy karo.
 *           Ye Merge Sort (Phase 5) ka dil hai.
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
        if (a[i] <= b[j]) res[k++] = a[i++];   /* <= ise stable rakhta hai */
        else              res[k++] = b[j++];
    }
    while (i < n) res[k++] = a[i++];           /* a ke bache hue */
    while (j < m) res[k++] = b[j++];           /* b ke bache hue */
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
