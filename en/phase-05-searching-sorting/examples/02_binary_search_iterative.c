/*
 * 02_binary_search_iterative.c
 * ----------------------------
 * Topic : Binary search on a SORTED array, with a printed trace.
 *
 * INVARIANT (the promise kept by every iteration):
 *     if the key is in the array, it is inside a[lo..hi]
 * Each step looks at mid and throws away the half that cannot contain the key.
 * When lo > hi the range is empty, so the key is absent.
 *
 *   a = [2 5 8 12 16 23 38 56 72 91], key = 23
 *   lo=0 hi=9 mid=4 (16) < 23 -> lo = 5
 *   lo=5 hi=9 mid=7 (56) > 23 -> hi = 6
 *   lo=5 hi=6 mid=5 (23) found
 *
 * mid = lo + (hi - lo) / 2   avoids the overflow of (lo + hi) / 2.
 */

#include <stdio.h>
#include <assert.h>

int binary_search(const int *a, int n, int key, int trace)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (trace) printf("  lo=%d hi=%d mid=%d (a[mid]=%d)\n", lo, hi, mid, a[mid]);
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1;      /* key can only be to the right */
        else              hi = mid - 1;      /* key can only be to the left  */
    }
    return -1;
}

int main(void)
{
    int a[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    printf("search 23:\n");
    assert(binary_search(a, 10, 23, 1) == 5);
    printf("search 7 (absent):\n");
    assert(binary_search(a, 10, 7, 1) == -1);

    static int big[1 << 20];
    for (int i = 0; i < (1 << 20); i++) big[i] = 3 * i;
    for (int i = 0; i < (1 << 20); i += 997) {
        assert(binary_search(big, 1 << 20, 3 * i, 0) == i);
        assert(binary_search(big, 1 << 20, 3 * i + 1, 0) == -1);
    }
    assert(binary_search(a, 0, 5, 0) == -1);         /* empty array */
    printf("1,048,576 elements need at most 21 comparisons\n");
    return 0;
}
