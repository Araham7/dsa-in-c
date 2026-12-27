/* সমস্যা 05: ডুপ্লিকেট থাকতে পারে এমন rotated sorted অ্যারের ন্যূনতম।
 *   [2,2,2,0,1] -> 0,  [1,3,3] -> 1,  [3,1,3,3,3] -> 1
 * a[mid]-কে a[hi]-এর সাথে তুলনা করো:
 *   a[mid] > a[hi] -> ন্যূনতম mid-এর ডানে
 *   a[mid] < a[hi] -> ন্যূনতম mid-এ বা তার বাঁয়ে
 *   সমান           -> কোন দিক বলা যায় না; hi নিরাপদে বাদ দাও (hi--), কারণ
 *                     a[mid]-এর একই মান আর তা এখনো পরিসরে।
 * গড় O(log n); সবচেয়ে খারাপ O(n) (যেমন সব সমান) - ডুপ্লিকেটে অনিবার্য।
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
