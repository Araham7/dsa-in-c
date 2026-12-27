/*
 * 10_subsets_pick_not_pick.c
 * --------------------------
 * বিষয় : PICK / NOT-PICK pattern। {a[0..n-1]}-এর প্রতিটি উপসেট বানাও।
 *
 * Index i-তে আমরা একটি সিদ্ধান্ত নিই: a[i] রাখব কি না। তারপর i + 1-এ যাই।
 * যখন i == n, সিদ্ধান্তগুলো একটি পূর্ণ উপসেট বোঝায় -> প্রিন্ট করো।
 *
 *                      {}
 *              1 নাও /  \ 1 বাদ
 *                {1}        {}
 *         pick 2 / \     / \
 *           {1,2} {1}  {2}  {}
 *          ...           (2^n পাতা)
 *
 * সময় O(2^n * n): 2^n উপসেট, প্রতিটি প্রিন্টে n পর্যন্ত।
 * 'chosen' অ্যারে stack-এর মতো কাজ করে: recurse-এর আগে push, পরে pop
 * (সেই "pop"-ই BACKTRACKING ধাপ)।
 */

#include <stdio.h>
#include <assert.h>

static int count;

void subsets(const int *a, int n, int i, int *chosen, int k)
{
    if (i == n) {                                 /* সব সিদ্ধান্ত নেওয়া হয়েছে */
        printf("{");
        for (int j = 0; j < k; j++) printf(j ? ",%d" : "%d", chosen[j]);
        printf("} ");
        count++;
        return;
    }
    chosen[k] = a[i];                             /* a[i] নাও */
    subsets(a, n, i + 1, chosen, k + 1);
    subsets(a, n, i + 1, chosen, k);              /* a[i] নিও না (k অপরিবর্তিত = ফেরানো) */
}

/* একই tree, তবে শুধু সেই উপসেট গোনো যার যোগফল target-এর সমান */
int count_sum(const int *a, int n, int i, int target)
{
    if (i == n) return target == 0;
    return count_sum(a, n, i + 1, target - a[i])  /* নাও */
         + count_sum(a, n, i + 1, target);        /* নিও না */
}

int main(void)
{
    int a[] = {1, 2, 3}, chosen[3];
    subsets(a, 3, 0, chosen, 0);
    printf("\n%d subsets\n", count);
    assert(count == 8);

    int b[] = {2, 3, 5, 6, 8, 10};
    printf("subsets of {2,3,5,6,8,10} with sum 10: %d\n", count_sum(b, 6, 0, 10));
    assert(count_sum(b, 6, 0, 10) == 3);          /* {2,8} {10} {2,3,5} */
    return 0;
}
