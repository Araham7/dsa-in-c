/* प्रश्न 05: ऐसे rotated sorted ऐरे का न्यूनतम जिसमें डुप्लिकेट हो सकते हैं।
 *   [2,2,2,0,1] -> 0,  [1,3,3] -> 1,  [3,1,3,3,3] -> 1
 * a[mid] की a[hi] से तुलना करें:
 *   a[mid] > a[hi] -> न्यूनतम mid के दाईं ओर
 *   a[mid] < a[hi] -> न्यूनतम mid पर या उसके बाईं ओर
 *   बराबर         -> नहीं बता सकते कौन-सी ओर; hi को सुरक्षित छोड़ें (hi--), क्योंकि
 *                     a[mid] का वही मान है और वह अब भी रेंज में है।
 * औसत O(log n); सबसे बुरा मामला O(n) (जैसे सब बराबर) - डुप्लिकेट के साथ अपरिहार्य।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int find_min(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else if (a[mid] < a[hi]) hi = mid;
        else hi--;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {2, 2, 2, 0, 1}, b[] = {1, 3, 3}, c[] = {3, 1, 3, 3, 3};
    assert(find_min(a, 5) == 0 && find_min(b, 3) == 1 && find_min(c, 5) == 1);
    int base[50], r[50];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 50);
        for (int i = 0; i < n; i++) base[i] = sc_rand(0, 5);
        qsort(base, n, sizeof(int), sc_cmp);
        int rot = sc_rand(0, n - 1);
        for (int i = 0; i < n; i++) r[i] = base[(i + rot) % n];
        assert(find_min(r, n) == base[0]);
    }
    printf("p05 OK\n");
    return 0;
}
