/* प्रश्न 35: n संख्याओं का ऐरे और q प्रश्न "a[l..r] का योग" दिए हैं।
 *   (a) हर प्रश्न के लिए लूप          O(n * q)
 *   (b) prefix sums: P[i] = a[0]+...+a[i-1], उत्तर = P[r+1] - P[l]
 *       बनाना O(n), हर प्रश्न O(1)    -> O(n + q)
 * n = q = 10^5 के साथ: (a) ~10^10 चरण (बहुत धीमा), (b) ~2*10^5 चरण।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

long long range_loop(const int *a, int l, int r)
{
    long long s = 0;
    for (int i = l; i <= r; i++) s += a[i];
    return s;
}

int main(void)
{
    int n = 20000, q = 2000;
    int *a = malloc(n * sizeof *a);
    long long *P = malloc((n + 1) * sizeof *P);
    if (!a || !P) return 1;
    srand(5);
    for (int i = 0; i < n; i++) a[i] = rand() % 1000 - 500;

    P[0] = 0;                                   /* prefix sums, O(n) */
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];

    for (int k = 0; k < q; k++) {
        int l = rand() % n, r = rand() % n;
        if (l > r) { int t = l; l = r; r = t; }
        assert(range_loop(a, l, r) == P[r + 1] - P[l]);   /* O(1) उत्तर */
    }
    printf("%d queries answered both ways, all equal\np35 OK\n", q);
    free(a);
    free(P);
    return 0;
}
