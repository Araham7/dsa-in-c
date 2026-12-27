/* Problem 14: 0s aur 1s ki BARABAR sankhya wala sabse lamba lagaataar subarray.
 *   [0,1,0] -> 2;   [0,0,1,0,0,0,1,1] -> 6
 * 0 ko -1 maano: "barabar counts" ban jaata hai "sum 0" -> first-index prefix map.
 * Balance [-n, n] mein hai, isliye size 2n+1 ka saada array map ka kaam karta hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

int longest_balanced(const int *a, int n)
{
    int *first = malloc((2 * n + 1) * sizeof(int));      /* first[bal + n] = is balance wala pehla prefix index */
    for (int i = 0; i <= 2 * n; i++) first[i] = -2;      /* -2 = nahi dekha */
    first[n] = -1;
    int bal = 0, best = 0;
    for (int i = 0; i < n; i++) {
        bal += a[i] ? 1 : -1;
        if (first[bal + n] == -2) first[bal + n] = i;
        else if (i - first[bal + n] > best) best = i - first[bal + n];
    }
    free(first);
    return best;
}

int main(void)
{
    int a[] = {0, 1, 0}, b[] = {0, 0, 1, 0, 0, 0, 1, 1};
    assert(longest_balanced(a, 3) == 2 && longest_balanced(b, 8) == 6);
    int c[500];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 500);
        for (int i = 0; i < n; i++) c[i] = rnd(0, 1);
        int want = 0;
        for (int l = 0; l < n; l++) { int z = 0, o = 0; for (int r = l; r < n; r++) { if (c[r]) o++; else z++; if (z == o && r - l + 1 > want) want = r - l + 1; } }
        assert(longest_balanced(c, n) == want);
    }
    printf("p14 OK\n");
    return 0;
}
