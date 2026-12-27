/*
 * 04_rotated_array.c
 * ------------------
 * Topic : Binary search when the array is a sorted array ROTATED at some pivot.
 *
 *   [0 1 2 4 5 6 7] rotated -> [4 5 6 7 0 1 2]
 *
 * Key fact: if you cut a rotated array at mid, AT LEAST ONE half is sorted.
 *   - if a[lo] <= a[mid], the LEFT half a[lo..mid] is sorted
 *   - otherwise the RIGHT half a[mid..hi] is sorted
 * Check whether the key lies inside the sorted half's range; if yes go there,
 * else go to the other half.  O(log n)  (distinct values)
 *
 * Minimum of a rotated array: compare a[mid] with a[hi].
 *   a[mid] > a[hi] -> the drop (minimum) is to the RIGHT of mid
 *   else           -> the minimum is at mid or to its left
 */

#include <stdio.h>
#include <assert.h>

int search_rotated(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[lo] <= a[mid]) {                        /* left half sorted */
            if (a[lo] <= key && key < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                                      /* right half sorted */
            if (a[mid] < key && key <= a[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

int find_min_index(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else hi = mid;
    }
    return lo;                                        /* also = number of rotations */
}

int main(void)
{
    int a[] = {4, 5, 6, 7, 0, 1, 2};
    assert(search_rotated(a, 7, 0) == 4 && search_rotated(a, 7, 3) == -1 && search_rotated(a, 7, 4) == 0);
    assert(find_min_index(a, 7) == 4);
    printf("min of [4 5 6 7 0 1 2] at index %d\n", find_min_index(a, 7));

    int base[50], r[50];
    for (int i = 0; i < 50; i++) base[i] = 2 * i;
    for (int rot = 0; rot < 50; rot++) {             /* every rotation */
        for (int i = 0; i < 50; i++) r[i] = base[(i + rot) % 50];
        assert(find_min_index(r, 50) == (50 - rot) % 50);
        for (int key = -1; key <= 100; key++) {
            int idx = search_rotated(r, 50, key);
            if (key % 2 == 0 && key >= 0 && key < 100) assert(idx >= 0 && r[idx] == key);
            else assert(idx == -1);
        }
    }
    return 0;
}
