/*
 * 04_two_pointers.c
 * -----------------
 * Topic : Ek doosre ki TARAF chalne wale two pointers (ulte sire).
 *
 * Tab kaam karta hai jab data SORTED (ya symmetric) ho aur har step safely
 * ek sira chhod sake:
 *   sorted array mein pair sum:  jod bahut chhota -> left++ ; bahut bada -> right--
 *   reverse / palindrome      :  a[l], a[r] swap / compare, dono hilao
 * Har step ek pointer hilata hai, isliye zyada se zyada n steps: O(n) time, O(1) space.
 *
 *   target 9, a = [1 2 4 5 7 11]
 *   l=1 r=11 sum 12 > 9 -> r--
 *   l=1 r=7  sum 8  < 9 -> l++
 *   l=2 r=7  sum 9  mil gaya
 */

#include <stdio.h>
#include <assert.h>

int pair_sum(const int *a, int n, int target, int *i_out, int *j_out)
{
    int l = 0, r = n - 1;
    while (l < r) {
        int s = a[l] + a[r];
        if (s == target) { *i_out = l; *j_out = r; return 1; }
        if (s < target) l++;     /* bada jod chahiye: sirf l ko right hilane se madad milegi */
        else            r--;     /* chhota jod chahiye */
    }
    return 0;
}

/* Do sorted arrays merge karo: "do arrays par two pointers" pattern */
int merge(const int *a, int n, const int *b, int m, int *out)
{
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) out[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < n) out[k++] = a[i++];
    while (j < m) out[k++] = b[j++];
    return k;
}

/* Sorted array mein sum < target wali jodiyan gino, O(n):
   agar a[l] + a[r] < target, to a[l] HAR index l+1..r ke saath jodi banata hai */
long long count_pairs_less(const int *a, int n, int target)
{
    long long c = 0;
    int l = 0, r = n - 1;
    while (l < r) {
        if (a[l] + a[r] < target) { c += r - l; l++; }
        else r--;
    }
    return c;
}

int main(void)
{
    int a[] = {1, 2, 4, 5, 7, 11};
    int i, j;
    if (pair_sum(a, 6, 9, &i, &j)) printf("pair for 9: a[%d]=%d + a[%d]=%d\n", i, a[i], j, a[j]);
    assert(pair_sum(a, 6, 9, &i, &j) && a[i] + a[j] == 9);
    assert(!pair_sum(a, 6, 100, &i, &j));

    int b[] = {3, 6, 8};
    int out[9];
    int k = merge(a, 6, b, 3, out);
    printf("merged: ");
    for (int t = 0; t < k; t++) printf("%d ", out[t]);
    printf("\n");

    long long brute = 0;
    for (int x = 0; x < 6; x++) for (int y = x + 1; y < 6; y++) brute += (a[x] + a[y] < 10);
    assert(count_pairs_less(a, 6, 10) == brute);
    printf("pairs with sum < 10: %lld\n", brute);
    return 0;
}
