/*
 * 07_max_subarray_three_ways.c
 * ----------------------------
 * বিষয় : একই সমস্যা, তিনটি অ্যালগরিদম: O(n^3), O(n^2), O(n)।
 *         সমস্যা: পাশাপাশি সাবঅ্যারের সর্বোচ্চ যোগফল।
 *         [-2, 1, -3, 4, -1, 2, 1, -5, 4] -> 6  (subarray 4, -1, 2, 1)
 *
 * এটাই সবচেয়ে স্পষ্ট প্রমাণ যে মেশিনের চেয়ে অ্যালগরিদম বেশি গুরুত্বপূর্ণ।
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

/* O(n^3): প্রতিটি (i, j) চেষ্টা করো আর a[i..j]-এর যোগফল শুরু থেকে বের করো */
long long max_sub_cubic(const int *a, int n)
{
    long long best = a[0];
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            long long s = 0;
            for (int k = i; k <= j; k++) s += a[k];   /* যোগফল আবার হিসাব করে */
            if (s > best) best = s;
        }
    return best;
}

/* O(n^2): j বাড়লে যোগফল বাড়িয়ে চলো, তৃতীয় লুপ নেই */
long long max_sub_quadratic(const int *a, int n)
{
    long long best = a[0];
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) {
            s += a[j];                                /* আগের যোগফল আবার ব্যবহার করো */
            if (s > best) best = s;
        }
    }
    return best;
}

/* O(n): Kadane-এর অ্যালগরিদম। 'cur' = i-তে শেষ হওয়া সাবঅ্যারের সেরা যোগফল।
   হয় আগেরটা বাড়াও, নয়তো a[i] থেকে নতুন শুরু করো। */
long long max_sub_linear(const int *a, int n)
{
    long long best = a[0], cur = a[0];
    for (int i = 1; i < n; i++) {
        cur = (cur + a[i] > a[i]) ? cur + a[i] : a[i];
        if (cur > best) best = cur;
    }
    return best;
}

double seconds(long long (*f)(const int *, int), const int *a, int n, long long *out)
{
    clock_t s = clock();
    *out = f(a, n);
    return (double)(clock() - s) / CLOCKS_PER_SEC;
}

int main(void)
{
    int demo[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    assert(max_sub_cubic(demo, 9) == 6);
    assert(max_sub_quadratic(demo, 9) == 6);
    assert(max_sub_linear(demo, 9) == 6);
    printf("all three agree on the demo: 6\n");

    int n = getenv("QUICK") ? 300 : 1500;
    int *a = malloc(n * sizeof *a);
    if (!a) return 1;
    srand(42);                                     /* নির্দিষ্ট seed: প্রতিবার একই ডেটা */
    for (int i = 0; i < n; i++) a[i] = rand() % 201 - 100;   /* -100..100 */

    long long r1, r2, r3;
    double t1 = seconds(max_sub_cubic, a, n, &r1);
    double t2 = seconds(max_sub_quadratic, a, n, &r2);
    double t3 = seconds(max_sub_linear, a, n, &r3);
    assert(r1 == r2 && r2 == r3);
    printf("n = %d, answer = %lld\n", n, r1);
    printf("O(n^3) : %.4f s\nO(n^2) : %.4f s\nO(n)   : %.6f s\n", t1, t2, t3);
    free(a);
    return 0;
}
