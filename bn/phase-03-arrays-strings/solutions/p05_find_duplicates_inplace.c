/* সমস্যা 05: n-টি পূর্ণসংখ্যার অ্যারে, প্রতিটি 1..n-এ; কিছু দুবার আসে, বাকি একবার।
 *             O(1) অতিরিক্ত জায়গায় দুবার আসা সব মান খোঁজো।
 *   [4,3,2,7,8,2,3,1] -> 2 3
 * পদ্ধতি (index চিহ্নিতকরণ): মান v হলো index v-1-এর "মালিক"। প্রতিটি মান v-তে যাও আর
 *   a[v-1] ঋণাত্মক করো। আগে থেকেই ঋণাত্মক হলে v আগে দেখা গেছে।
 *   abs() ব্যবহার করো কারণ ঘরটি আগে উল্টানো হতে পারে।
 *   শেষে চিহ্ন ফিরিয়ে দাও যাতে কলারের অ্যারে না বদলায়।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int find_duplicates(int *a, int n, int *out)
{
    int k = 0;
    for (int i = 0; i < n; i++) {
        int v = abs(a[i]);
        if (a[v - 1] < 0) out[k++] = v;      /* দ্বিতীয় বার */
        else a[v - 1] = -a[v - 1];           /* দেখা হিসেবে চিহ্নিত করো */
    }
    for (int i = 0; i < n; i++) a[i] = abs(a[i]);   /* ফিরিয়ে দাও */
    return k;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int a[] = {4, 3, 2, 7, 8, 2, 3, 1}, out[100];
    int k = find_duplicates(a, 8, out);
    qsort(out, k, sizeof(int), cmp);
    assert(k == 2 && out[0] == 2 && out[1] == 3);
    assert(a[0] == 4 && a[7] == 1);           /* ইনপুট ফিরে এসেছে */

    int r[100], cnt[101];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 100);
        for (int v = 1; v <= n; v++) cnt[v] = 0;
        for (int i = 0; i < n; i++) {        /* ইনপুট বানাও: প্রতিটি মান সর্বোচ্চ দুবার */
            int v;
            do v = rnd_range(1, n); while (cnt[v] == 2);
            cnt[v]++; r[i] = v;
        }
        k = find_duplicates(r, n, out);
        int expect = 0;
        for (int v = 1; v <= n; v++) expect += (cnt[v] == 2);
        assert(k == expect);
        for (int i = 0; i < k; i++) assert(cnt[out[i]] == 2);
    }
    printf("p05 OK\n");
    return 0;
}
