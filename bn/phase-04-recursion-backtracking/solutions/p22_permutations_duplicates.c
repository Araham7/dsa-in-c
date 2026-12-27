/* সমস্যা 22: ইনপুটে ডুপ্লিকেট থাকলে অনন্য বিন্যাস।
 *   [1,1,2] -> [1,1,2] [1,2,1] [2,1,1]
 * Sort করো। used[] পদ্ধতিতে a[i] বাদ দাও যদি a[i] == a[i-1] আর a[i-1] এখন
 * ব্যবহৃত না হয়: মানে a[i-1] এই অবস্থানে আগেই চেষ্টা হয়েছে, আর
 * এখানে তার যমজ ব্যবহার একই শাখা পুনরাবৃত্তি করবে।
 * গণনা যাচাই: multiplicity m-এর জন্য n! / (m1! m2! ...)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

static long long count;
static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void perm(const int *a, int n, int pos, int *used)
{
    if (pos == n) { count++; return; }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        if (i > 0 && a[i] == a[i - 1] && !used[i - 1]) continue;   /* ডুপ্লিকেট শাখা */
        used[i] = 1;
        perm(a, n, pos + 1, used);
        used[i] = 0;
    }
}

int main(void)
{
    int a[] = {1, 1, 2}, used[10] = {0};
    perm(a, 3, 0, used);
    assert(count == 3);
    int r[9];
    for (int t = 0; t < 100; t++) {
        int n = rnd_range(1, 9), mult[4] = {0};
        for (int i = 0; i < n; i++) { r[i] = rnd_range(0, 3); mult[r[i]]++; }
        qsort(r, n, sizeof(int), cmp);
        long long want = 1;
        for (int i = 2; i <= n; i++) want *= i;
        for (int v = 0; v < 4; v++) for (int i = 2; i <= mult[v]; i++) want /= i;
        count = 0;
        int u[10] = {0};
        perm(r, n, 0, u);
        assert(count == want);
    }
    printf("p22 OK\n");
    return 0;
}
