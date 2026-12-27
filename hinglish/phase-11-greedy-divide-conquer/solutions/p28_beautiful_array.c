/* Problem 28: "Beautiful array" 1..n ka aisa permutation hai ki har
 *             i < k < j ke liye, a[k] * 2 != a[i] + a[j] (koi element apne dono taraf ke do
 *             elements ka average nahi hai).
 * D&C construction: saare ODD numbers left par aur saare EVEN numbers
 * right par rakho - odd + even odd hai, isliye koi average beech ko paar nahi kar sakta. Har taraf ek
 * scaled beautiful array hai: odds = 2*B(ceil(n/2)) - 1, evens = 2*B(floor(n/2)).
 * (Affine maps x -> 2x - 1 aur x -> 2x property bachaaye rakhte hain.)  O(n log n).
 * Jaancha: permutation + n 120 tak ke liye O(n^3) definition.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void beautiful(int n, int *out)
{
    if (n == 1) { out[0] = 1; return; }
    int no = (n + 1) / 2, ne = n / 2;
    int *a = malloc(no * sizeof(int)), *b = malloc((ne > 0 ? ne : 1) * sizeof(int));
    beautiful(no, a);
    if (ne) beautiful(ne, b);
    for (int i = 0; i < no; i++) out[i] = 2 * a[i] - 1;          /* odds */
    for (int i = 0; i < ne; i++) out[no + i] = 2 * b[i];         /* evens */
    free(a); free(b);
}

int main(void)
{
    int a[200];
    for (int n = 1; n <= 120; n++) {
        beautiful(n, a);
        char seen[201] = {0};
        for (int i = 0; i < n; i++) { assert(a[i] >= 1 && a[i] <= n && !seen[a[i]]); seen[a[i]] = 1; }
        for (int i = 0; i < n; i++) for (int k = i + 1; k < n; k++) for (int j = k + 1; j < n; j++) assert(2 * a[k] != a[i] + a[j]);
    }
    printf("p28 OK\n");
    return 0;
}
