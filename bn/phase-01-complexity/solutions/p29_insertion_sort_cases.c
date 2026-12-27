/* সমস্যা 29: আকার n-এর সেরা, সবচেয়ে খারাপ আর একটি এলোমেলো ইনপুটে insertion sort-এর
 *             তুলনা গোনো।
 *   best  (আগে থেকেই সাজানো) : n - 1 তুলনা              -> O(n)
 *   worst (উল্টো সাজানো)     : n(n-1)/2 তুলনা           -> O(n^2)
 *   random                 : প্রায় n^2/4             -> গড়ে O(n^2)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static long long cmps;

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            cmps++;                          /* একটি তুলনা a[j] > key */
            if (a[j] <= key) break;
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int main(void)
{
    enum { N = 2000 };
    static int a[N];

    for (int i = 0; i < N; i++) a[i] = i;              /* সাজানো */
    cmps = 0; insertion_sort(a, N);
    assert(cmps == N - 1);
    printf("best    : %lld\n", cmps);

    for (int i = 0; i < N; i++) a[i] = N - i;          /* উল্টো */
    cmps = 0; insertion_sort(a, N);
    assert(cmps == (long long)N * (N - 1) / 2);
    printf("worst   : %lld\n", cmps);

    srand(1);
    for (int i = 0; i < N; i++) a[i] = rand();
    cmps = 0; insertion_sort(a, N);
    double ratio = cmps / ((double)N * N / 4);
    printf("random  : %lld  (%.3f x n^2/4)\n", cmps, ratio);
    assert(ratio > 0.9 && ratio < 1.1);
    for (int i = 1; i < N; i++) assert(a[i - 1] <= a[i]);
    printf("p29 OK\n");
    return 0;
}
