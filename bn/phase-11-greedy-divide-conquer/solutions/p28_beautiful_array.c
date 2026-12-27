/* সমস্যা 28: "Beautiful array" হলো 1..n-এর এমন permutation যাতে প্রতিটি
 *             i < k < j-এর জন্য a[k] * 2 != a[i] + a[j] (কোনো উপাদান তার দুই পাশের দুটি
 *             উপাদানের গড় নয়)।
 * D&C গঠন: সব বিজোড় সংখ্যা বাঁয়ে আর সব জোড় সংখ্যা
 * ডানে রাখো - বিজোড় + জোড় বিজোড়, তাই কোনো গড় মাঝখান পেরোতে পারে না। প্রতিটি দিক একটি
 * scaled beautiful array: odds = 2*B(ceil(n/2)) - 1, evens = 2*B(floor(n/2))।
 * (Affine map x -> 2x - 1 আর x -> 2x গুণটি বজায় রাখে।)  O(n log n)।
 * যাচাই: permutation + n 120 পর্যন্ত O(n^3) সংজ্ঞা।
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
    for (int i = 0; i < no; i++) out[i] = 2 * a[i] - 1;          /* বিজোড় */
    for (int i = 0; i < ne; i++) out[no + i] = 2 * b[i];         /* জোড় */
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
