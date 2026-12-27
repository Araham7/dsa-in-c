/* Problem 18: Array of n+1 integers, each in 1..n, exactly one value repeated
 *             (possibly many times). Find it in O(n) time, O(1) space, WITHOUT
 *             modifying the array.
 * View index i as a node whose "next" is a[i]. Starting from index 0 (no value
 * points to 0, since values are 1..n), the path must enter a cycle, and the
 * cycle's entrance is the duplicated value (two indices point to it).
 * -> exactly Floyd's cycle-start algorithm, on an implicit linked list.
 */
#include <assert.h>
#include <stdio.h>
#include "list_util.h"

int find_duplicate(const int *a)
{
    int slow = a[0], fast = a[a[0]];
    while (slow != fast) { slow = a[slow]; fast = a[a[fast]]; }   /* phase 1: meet */
    slow = 0;
    while (slow != fast) { slow = a[slow]; fast = a[fast]; }      /* phase 2: entrance */
    return slow;
}

int main(void)
{
    int a[] = {1, 3, 4, 2, 2}, b[] = {3, 1, 3, 4, 2};
    assert(find_duplicate(a) == 2 && find_duplicate(b) == 3);
    int r[201];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 200), dup = rnd(1, n), k = 0;
        int copies = rnd(2, n + 1);                      /* the duplicate occupies 'copies' slots */
        for (int v = 1; v <= n && k < n + 1 - copies; v++) if (v != dup && rnd(0, 3)) r[k++] = v;
        while (k < n + 1) r[k++] = dup;                  /* fill the rest with the duplicate */
        for (int i = n; i > 0; i--) { int j = rnd(0, i); int x = r[i]; r[i] = r[j]; r[j] = x; }
        assert(find_duplicate(r) == dup);
    }
    printf("p18 OK\n");
    return 0;
}
