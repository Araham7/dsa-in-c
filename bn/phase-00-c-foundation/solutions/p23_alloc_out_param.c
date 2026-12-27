/* সমস্যা 23: int make_range(int n, int **out) n-টি int-এর অ্যারে বরাদ্দ করে
 *             যা 1..n দিয়ে ভরা আর 'out'-এর মাধ্যমে কলারকে দেয়।
 *             সফল হলে 1, ব্যর্থ হলে 0 ফেরত দাও (আর *out = NULL করো)।
 * int** কেন? ফাংশনকে কলারের পয়েন্টার বদলাতে হবে।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int make_range(int n, int **out)
{
    *out = NULL;
    if (n <= 0) return 0;
    int *arr = malloc(n * sizeof *arr);
    if (arr == NULL) return 0;
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;
    *out = arr;                 /* কলারের পয়েন্টার এখন আমাদের ব্লক নির্দেশ করে */
    return 1;
}

int main(void)
{
    int *nums = NULL;
    assert(make_range(5, &nums));
    for (int i = 0; i < 5; i++) assert(nums[i] == i + 1);
    free(nums);                 /* মালিকানা main-কে দেওয়া হলো */

    int *none = (int *)1;       /* যেকোনো মান: ফাংশনকে এটা NULL করতে হবে */
    assert(!make_range(0, &none) && none == NULL);
    printf("p23 OK\n");
    return 0;
}
