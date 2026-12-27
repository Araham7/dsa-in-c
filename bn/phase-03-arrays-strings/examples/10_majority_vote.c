/*
 * 10_majority_vote.c
 * ------------------
 * বিষয় : Boyer-Moore সংখ্যাগরিষ্ঠ ভোট - n/2-এর বেশি বার আসা উপাদান
 *         O(n) সময় আর O(1) জায়গায় খোঁজো।
 *
 * একে যুদ্ধ ভাবো: সংখ্যাগরিষ্ঠের প্রতিটি উপাদান অন্য একটি উপাদানকে "বাতিল" করে।
 * সংখ্যাগরিষ্ঠ অর্ধেকের বেশি বলে টিকে যায়।
 *   candidate, count = none, 0
 *   for x: if count == 0 -> candidate = x
 *          count += (x == candidate) ? 1 : -1
 * টিকে থাকাটাই একমাত্র সম্ভাব্য সংখ্যাগরিষ্ঠ; দ্বিতীয় পাস তা নিশ্চিত করে
 * (দরকার যখন সংখ্যাগরিষ্ঠ না-ও থাকতে পারে)।
 *
 *   [2 2 1 1 1 2 2]
 *   2:c=1  2:c=2  1:c=1  1:c=0  1:cand=1 c=1  2:c=0  2:cand=2 c=1  -> 2 (4/7 বার আসে)
 */

#include <stdio.h>
#include <assert.h>

int majority(const int *a, int n, int *out)
{
    int cand = 0, count = 0;
    for (int i = 0; i < n; i++) {
        if (count == 0) cand = a[i];
        count += (a[i] == cand) ? 1 : -1;
    }
    int freq = 0;                         /* যাচাই পাস */
    for (int i = 0; i < n; i++) freq += (a[i] == cand);
    if (freq * 2 > n) { *out = cand; return 1; }
    return 0;
}

int main(void)
{
    int m;
    int a[] = {2, 2, 1, 1, 1, 2, 2};
    assert(majority(a, 7, &m) && m == 2);
    printf("majority of [2 2 1 1 1 2 2] = %d\n", m);

    int b[] = {1, 2, 3, 1, 2};
    assert(!majority(b, 5, &m));
    printf("[1 2 3 1 2] has no majority\n");
    return 0;
}
