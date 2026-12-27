/* সমস্যা 22: পরের lexicographic বিন্যাস, in place। অ্যারে যদি সবচেয়ে
 *             বড় বিন্যাস হয়, তবে ক্ষুদ্রতমে ফিরে যাও (ঊর্ধ্বক্রমে sorted)।
 *   [1,2,3] -> [1,3,2],  [3,2,1] -> [1,2,3],  [1,1,5] -> [1,5,1]
 * অ্যালগরিদম:
 *   1. a[i] < a[i+1] এমন বৃহত্তম i খোঁজো   ("pivot"); না থাকলে সব উল্টাও
 *   2. a[j] > a[i] এমন বৃহত্তম j > i খোঁজো; a[i], a[j] অদলবদল করো
 *   3. a[i+1 .. end] উল্টাও  (এটা কমছিল, এখন বাড়ন্ত হয়)
 *   [1,3,5,4,2]: pivot 3 (i=1), 4-এর সাথে অদলবদল -> [1,4,5,3,2], লেজ উল্টাও -> [1,4,2,3,5]
 */
#include <stdio.h>
#include <assert.h>

static void reverse(int *a, int l, int r) { while (l < r) { int t = a[l]; a[l++] = a[r]; a[r--] = t; } }

int next_permutation(int *a, int n)        /* ফিরে গেলে 0 ফেরত দেয় */
{
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;
    if (i < 0) { reverse(a, 0, n - 1); return 0; }
    int j = n - 1;
    while (a[j] <= a[i]) j--;
    int t = a[i]; a[i] = a[j]; a[j] = t;
    reverse(a, i + 1, n - 1);
    return 1;
}

int main(void)
{
    int a[] = {1, 3, 5, 4, 2};
    next_permutation(a, 5);
    int e[] = {1, 4, 2, 3, 5};
    for (int i = 0; i < 5; i++) assert(a[i] == e[i]);

    int b[] = {3, 2, 1};
    assert(!next_permutation(b, 3) && b[0] == 1 && b[2] == 3);

    /* sorted থেকে শুরু করে ঠিক n!-টি বিন্যাস ঘুরতে হবে (5! = 120) */
    int p[] = {1, 2, 3, 4, 5}, count = 1;
    while (next_permutation(p, 5)) count++;
    assert(count == 120);
    int q[] = {1, 1, 2, 2}, c2 = 1;           /* ডুপ্লিকেটসহ: 4!/(2!2!) = 6 */
    while (next_permutation(q, 4)) c2++;
    assert(c2 == 6);
    printf("p22 OK\n");
    return 0;
}
