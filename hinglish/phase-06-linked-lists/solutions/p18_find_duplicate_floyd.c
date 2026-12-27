/* Problem 18: n+1 integers ka array, har ek 1..n mein, theek ek value dohraayi
 *             (shayad kai baar). Use O(n) time, O(1) space mein dhoondho, array
 *             BADLE BINA.
 * Index i ko aisa node maano jiska "next" a[i] hai. Index 0 se shuru karke (koi value
 * 0 ki taraf point nahi karti, kyunki values 1..n hain), raasta cycle mein jaana hi hai, aur
 * cycle ka pravesh dohraayi value hai (do indices uski taraf point karte hain).
 * -> ek implicit linked list par theek Floyd ka cycle-start algorithm.
 */
#include <assert.h>
#include <stdio.h>
#include "list_util.h"

int find_duplicate(const int *a)
{
    int slow = a[0], fast = a[a[0]];
    while (slow != fast) { slow = a[slow]; fast = a[a[fast]]; }   /* charan 1: milo */
    slow = 0;
    while (slow != fast) { slow = a[slow]; fast = a[fast]; }      /* charan 2: pravesh */
    return slow;
}

int main(void)
{
    int a[] = {1, 3, 4, 2, 2}, b[] = {3, 1, 3, 4, 2};
    assert(find_duplicate(a) == 2 && find_duplicate(b) == 3);
    int r[201];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 200), dup = rnd(1, n), k = 0;
        int copies = rnd(2, n + 1);                      /* duplicate 'copies' slots gherta hai */
        for (int v = 1; v <= n && k < n + 1 - copies; v++) if (v != dup && rnd(0, 3)) r[k++] = v;
        while (k < n + 1) r[k++] = dup;                  /* baaki ko duplicate se bharo */
        for (int i = n; i > 0; i--) { int j = rnd(0, i); int x = r[i]; r[i] = r[j]; r[j] = x; }
        assert(find_duplicate(r) == dup);
    }
    printf("p18 OK\n");
    return 0;
}
