/*
 * 01_counting_operations.c
 * ------------------------
 * বিষয় : সেকেন্ডের বদলে মৌলিক অপারেশন গুনে অ্যালগরিদম মাপা।
 *
 * সেকেন্ড নির্ভর করে মেশিন, কম্পাইলার আর আর কী চলছে তার ওপর।
 * মৌলিক ধাপের সংখ্যা শুধু অ্যালগরিদম আর ইনপুট আকার n-এর ওপর নির্ভর করে।
 * আমরা একটি গ্লোবাল কাউন্টার 'ops' রাখি আর প্রতিটি মৌলিক ধাপে এক বাড়াই।
 */

#include <stdio.h>

static long long ops = 0;   /* গ্লোবাল ধাপ কাউন্টার */

/* অ্যারের যোগফল: প্রতি এলিমেন্টে একটি যোগ -> n ধাপ -> O(n) */
long long sum_array(const int *a, int n)
{
    long long s = 0;
    for (int i = 0; i < n; i++) {
        s += a[i];
        ops++;              /* মৌলিক অপারেশন গোনো */
    }
    return s;
}

/* জোড়া (i, j), i < j গোনো যেখানে a[i] + a[j] == target।
   ভেতরের লুপ চলে (n-1) + (n-2) + ... + 1 = n(n-1)/2 বার -> O(n^2) */
int count_pairs(const int *a, int n, int target)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ops++;
            if (a[i] + a[j] == target) c++;
        }
    return c;
}

/* n যা-ই হোক, কাজ ধ্রুবক -> O(1) */
int first_plus_last(const int *a, int n)
{
    ops++;
    return a[0] + a[n - 1];
}

int main(void)
{
    static int a[4000];
    for (int i = 0; i < 4000; i++) a[i] = i % 10;

    printf("%8s %14s %14s %14s\n", "n", "O(1) ops", "O(n) ops", "O(n^2) ops");
    for (int n = 500; n <= 4000; n *= 2) {
        long long o1, on, on2;
        ops = 0; first_plus_last(a, n); o1 = ops;
        ops = 0; sum_array(a, n);       on = ops;
        ops = 0; count_pairs(a, n, 9);  on2 = ops;
        printf("%8d %14lld %14lld %14lld\n", n, o1, on, on2);
    }
    printf("\nObserve: doubling n -> O(1) same, O(n) doubles, O(n^2) becomes 4x.\n");
    return 0;
}
