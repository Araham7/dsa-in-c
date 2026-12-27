/* উদাহরণ 17: MAJORITY element (n/2-এর বেশি বার আসে) - তিনটি পদ্ধতি।
 *   (a) divide and conquer: পুরোটার majority অন্তত একটি অর্ধেকের majority
 *       হতে হবে; পুরো পরিসরে দুটি candidate গোনো। O(n log n)।
 *   (b) BOYER-MOORE voting: একটি candidate আর counter রাখো; সমান উপাদানে +1,
 *       আলাদা -1, counter 0 -> নতুন candidate। আলাদা উপাদানের জোড়া
 *       কাটাকাটি হয়, আর majority সম্পূর্ণ কাটা যায় না। O(n), O(1) মেমরি।
 *       তারপর দ্বিতীয় pass দিয়ে যাচাই করো (হয়তো majority নেই)।
 *   (c) hash/sort - সরল উপায়, যাচাইয়ের জন্য।
 * বাস্তব জীবন: একটি tally দিয়ে গোনা নির্বাচন (Boyer-Moore), বা sensor
 * fusion: তিনটি redundant sensor, যে মানে অন্তত দুটি একমত তা নাও।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

static int count(const int *a, int lo, int hi, int x) { int c = 0; for (int i = lo; i <= hi; i++) c += a[i] == x; return c; }

/* a[lo..hi]-এর majority ফেরত দেয় বা না থাকলে -1 (মান >= 0) */
int maj_dc(const int *a, int lo, int hi)
{
    if (lo == hi) return a[lo];
    int mid = (lo + hi) / 2, l = maj_dc(a, lo, mid), r = maj_dc(a, mid + 1, hi);
    int need = (hi - lo + 1) / 2;
    if (l >= 0 && count(a, lo, hi, l) > need) return l;
    if (r >= 0 && count(a, lo, hi, r) > need) return r;
    return -1;
}

int maj_boyer_moore(const int *a, int n)
{
    int cand = -1, c = 0;
    for (int i = 0; i < n; i++) {
        if (c == 0) { cand = a[i]; c = 1; }
        else c += a[i] == cand ? 1 : -1;
    }
    return count(a, 0, n - 1, cand) > n / 2 ? cand : -1;   /* যাচাই করো */
}

int main(void)
{
    int a[] = {2, 2, 1, 1, 1, 2, 2};
    assert(maj_dc(a, 0, 6) == 2 && maj_boyer_moore(a, 7) == 2);
    int x[1000];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 1000), v = rnd(0, 5);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 1) ? v : rnd(0, 5);   /* প্রায়ই majority, মাঝে মাঝে না */
        int want = -1, c[6] = {0};
        for (int i = 0; i < n; i++) c[x[i]]++;
        for (int k = 0; k < 6; k++) if (c[k] > n / 2) want = k;
        assert(maj_dc(x, 0, n - 1) == want && maj_boyer_moore(x, n) == want);
    }
    printf("majority element OK\n");
    return 0;
}
