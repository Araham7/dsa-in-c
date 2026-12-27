/*
 * 01_linear_search.c
 * ------------------
 * Topic : Linear search - check every element. O(n). Works on ANY array
 *         (sorted or not). The only option for unsorted data or linked lists.
 *
 * Sentinel trick: put the key at the end so the loop needs only ONE comparison
 * per step (no "i < n" check). Saves work in tight loops.
 */

#include <stdio.h>
#include <assert.h>

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

/* a must have room for one extra element at index n */
int sentinel_search(int *a, int n, int key)
{
    int last = a[n];             /* save whatever is in the spare slot */
    a[n] = key;                  /* sentinel guarantees the loop stops */
    int i = 0;
    while (a[i] != key) i++;     /* no bounds check needed */
    a[n] = last;                 /* restore */
    return i < n ? i : -1;
}

/* search from both ends at once: still O(n), about half the iterations */
int two_ended_search(const int *a, int n, int key)
{
    for (int l = 0, r = n - 1; l <= r; l++, r--) {
        if (a[l] == key) return l;
        if (a[r] == key) return r;
    }
    return -1;
}

int main(void)
{
    int a[11] = {7, 3, 9, 1, 4, 8, 2, 6, 5, 0};      /* 10 values + 1 spare slot */
    for (int k = -1; k <= 10; k++) {
        int x = linear_search(a, 10, k);
        assert(sentinel_search(a, 10, k) == x);
        int y = two_ended_search(a, 10, k);
        assert((x == -1 && y == -1) || (y >= 0 && a[y] == k));
    }
    printf("index of 4 = %d, index of 42 = %d\n", linear_search(a, 10, 4), linear_search(a, 10, 42));
    return 0;
}
