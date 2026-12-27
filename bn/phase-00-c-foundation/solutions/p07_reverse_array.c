/* সমস্যা 07: দুটি পয়েন্টার দিয়ে অ্যারে নিজের জায়গায় উল্টাও (একদম [] নয়)।
 * পদ্ধতি : বাঁ পয়েন্টার শুরুতে, ডান শেষে; অদলবদল করে ভেতরে এগোও
 *            যতক্ষণ না মিলিত হয়।
 * সময় O(n), জায়গা O(1)
 *
 *   [1 2 3 4 5]   L=1 R=5 swap -> [5 2 3 4 1]
 *                 L=2 R=4 swap -> [5 4 3 2 1]
 *                 L=R=3 থামো
 */
#include <stdio.h>
#include <assert.h>

void reverse(int *arr, int n)
{
    if (n <= 1) return;
    int *left = arr;
    int *right = arr + n - 1;      /* শেষ এলিমেন্ট */
    while (left < right) {
        int t = *left;
        *left = *right;
        *right = t;
        left++;
        right--;
    }
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    reverse(a, 5);
    int expect[] = {5, 4, 3, 2, 1};
    for (int i = 0; i < 5; i++) assert(a[i] == expect[i]);

    int b[] = {7, 8};               /* জোড় দৈর্ঘ্য */
    reverse(b, 2);
    assert(b[0] == 8 && b[1] == 7);

    int c[] = {42};                 /* একটি এলিমেন্ট */
    reverse(c, 1);
    assert(c[0] == 42);
    printf("p07 OK\n");
    return 0;
}
