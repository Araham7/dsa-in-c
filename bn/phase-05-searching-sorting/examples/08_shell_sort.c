/*
 * 08_shell_sort.c
 * ---------------
 * বিষয় : Shell sort - 'gap' দূরের উপাদানে insertion sort, ক্রমশ ছোট
 *         gap-সহ। দূরের উপাদান আগে বড় লাফে দ্রুত সরে;
 *         শেষ gap-1 পাস প্রায়-sorted ডেটায় সাধারণ insertion sort।
 *
 * এখানে gap sequence: Knuth-এর 1, 4, 13, 40, 121 ... (h = 3h + 1)
 * এই sequence-এ প্রায় O(n^1.5)। In place, stable নয়।
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

void shell_sort(int *a, int n)
{
    int gap = 1;
    while (gap < n / 3) gap = 3 * gap + 1;        /* n/3-এর নিচে বৃহত্তম Knuth gap */
    for (; gap >= 1; gap /= 3) {
        for (int i = gap; i < n; i++) {           /* gapped insertion sort */
            int key = a[i], j = i;
            while (j >= gap && a[j - gap] > key) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = key;
        }
    }
}

int main(void)
{
    for (int t = 0; t < 200; t++) {
        int n = sc_rand(0, 2000), a[2000], b[2000];
        for (int i = 0; i < n; i++) a[i] = b[i] = sc_rand(-1000, 1000);
        shell_sort(b, n);
        assert(sc_same_as_qsort(a, b, n));
    }
    int demo[] = {35, 33, 42, 10, 14, 19, 27, 44};
    shell_sort(demo, 8);
    for (int i = 0; i < 8; i++) printf("%d ", demo[i]);
    printf("\n");
    return 0;
}
