/*
 * 04_rotated_array.c
 * ------------------
 * विषय : Binary search जब ऐरे किसी pivot पर ROTATE किया sorted ऐरे हो।
 *
 *   [0 1 2 4 5 6 7] rotated -> [4 5 6 7 0 1 2]
 *
 * मुख्य बात: rotated ऐरे को mid पर काटने से कम से कम एक आधा sorted होता है।
 *   - अगर a[lo] <= a[mid], तो बायाँ आधा a[lo..mid] sorted है
 *   - वरना दायाँ आधा a[mid..hi] sorted है
 * जाँचें key sorted आधे की रेंज के अंदर है या नहीं; हाँ तो वहाँ जाएँ,
 * वरना दूसरे आधे में।  O(log n)  (अलग मान)
 *
 * Rotated ऐरे का न्यूनतम: a[mid] की a[hi] से तुलना करें।
 *   a[mid] > a[hi] -> गिरावट (न्यूनतम) mid के दाईं ओर है
 *   वरना          -> न्यूनतम mid पर या उसके बाईं ओर है
 */

#include <stdio.h>
#include <assert.h>

int search_rotated(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[lo] <= a[mid]) {                        /* बायाँ आधा sorted */
            if (a[lo] <= key && key < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                                      /* दायाँ आधा sorted */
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
    return lo;                                        /* = rotations की संख्या भी */
}

int main(void)
{
    int a[] = {4, 5, 6, 7, 0, 1, 2};
    assert(search_rotated(a, 7, 0) == 4 && search_rotated(a, 7, 3) == -1 && search_rotated(a, 7, 4) == 0);
    assert(find_min_index(a, 7) == 4);
    printf("min of [4 5 6 7 0 1 2] at index %d\n", find_min_index(a, 7));

    int base[50], r[50];
    for (int i = 0; i < 50; i++) base[i] = 2 * i;
    for (int rot = 0; rot < 50; rot++) {             /* हर rotation */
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
