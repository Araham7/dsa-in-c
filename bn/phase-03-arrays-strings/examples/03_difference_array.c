/*
 * 03_difference_array.c
 * ---------------------
 * বিষয় : Difference array - অনেক "a[l..r]-এ v যোগ" আপডেট প্রতিটি O(1)-এ প্রয়োগ করো,
 *         তারপর অ্যারে একবার O(n)-এ পুনর্গঠন করো। (Prefix sums-এর উল্টো।)
 *
 *   D[l] += v;  D[r+1] -= v;          চিহ্নিত করো বৃদ্ধি কোথায় শুরু আর কোথায় থামে
 *   a[i] = D[0] + D[1] + ... + D[i]   D-এর prefix sum মান পুনর্গঠন করে
 *
 *   n = 6, আপডেট: [1,3]-এ +2, [2,5]-এ +5
 *   D = [0, 2, 5, 0, -2, 0, -5]      (আকার n+1 যাতে r+1 কখনো overflow না হয়)
 *   a = [0, 2, 7, 7, 5, 5]
 */

#include <stdio.h>
#include <assert.h>

int main(void)
{
    enum { N = 6 };
    long long D[N + 1] = {0};

    int ups[][3] = { {1, 3, 2}, {2, 5, 5} };       /* {l, r, v} */
    for (int k = 0; k < 2; k++) {
        D[ups[k][0]]     += ups[k][2];
        D[ups[k][1] + 1] -= ups[k][2];
    }

    long long a[N], run = 0;
    for (int i = 0; i < N; i++) { run += D[i]; a[i] = run; }
    printf("result: ");
    for (int i = 0; i < N; i++) printf("%lld ", a[i]);
    printf("\n");

    long long expect[N] = {0, 2, 7, 7, 5, 5};
    for (int i = 0; i < N; i++) assert(a[i] == expect[i]);

    /* সাধারণ ব্যবহার: "প্রতি স্টপে বাসে কতজন আছে?",
       "প্রতি মিনিটে কতগুলো মিটিং overlap করে?" */
    return 0;
}
