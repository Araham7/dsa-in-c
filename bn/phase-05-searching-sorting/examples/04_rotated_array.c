/*
 * 04_rotated_array.c
 * ------------------
 * বিষয় : Binary search যখন অ্যারে কোনো pivot-এ ROTATE করা sorted অ্যারে।
 *
 *   [0 1 2 4 5 6 7] rotated -> [4 5 6 7 0 1 2]
 *
 * মূল কথা: rotated অ্যারে mid-এ কাটলে অন্তত একটি অর্ধেক sorted।
 *   - a[lo] <= a[mid] হলে বাম অর্ধেক a[lo..mid] sorted
 *   - নইলে ডান অর্ধেক a[mid..hi] sorted
 * দেখো key sorted অর্ধেকের পরিসরে কিনা; হ্যাঁ হলে সেখানে যাও,
 * নইলে অন্য অর্ধেকে।  O(log n)  (ভিন্ন মান)
 *
 * Rotated অ্যারের ন্যূনতম: a[mid]-কে a[hi]-এর সাথে তুলনা করো।
 *   a[mid] > a[hi] -> পতন (ন্যূনতম) mid-এর ডানে
 *   নইলে          -> ন্যূনতম mid-এ বা তার বাঁয়ে
 */

#include <stdio.h>
#include <assert.h>

int search_rotated(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[lo] <= a[mid]) {                        /* বাম অর্ধেক sorted */
            if (a[lo] <= key && key < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                                      /* ডান অর্ধেক sorted */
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
    return lo;                                        /* = rotation-এর সংখ্যাও */
}

int main(void)
{
    int a[] = {4, 5, 6, 7, 0, 1, 2};
    assert(search_rotated(a, 7, 0) == 4 && search_rotated(a, 7, 3) == -1 && search_rotated(a, 7, 4) == 0);
    assert(find_min_index(a, 7) == 4);
    printf("min of [4 5 6 7 0 1 2] at index %d\n", find_min_index(a, 7));

    int base[50], r[50];
    for (int i = 0; i < 50; i++) base[i] = 2 * i;
    for (int rot = 0; rot < 50; rot++) {             /* প্রতিটি rotation */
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
