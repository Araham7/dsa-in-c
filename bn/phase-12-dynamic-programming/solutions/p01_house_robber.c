/* সমস্যা 01: House robber। সারিতে বাড়ি যেখানে টাকা a[i]; পাশাপাশি দুটি বাড়ি
 *             লুট করা যায় না। সর্বোচ্চ লুট?   (II) বাড়িগুলো একটি বৃত্তে।
 * I : dp[i] = max(dp[i-1], dp[i-2] + a[i])   - দুটি variable যথেষ্ট
 * II: প্রথম আর শেষ বাড়ি প্রতিবেশী, তাই I দুবার সমাধান করো:
 *     শেষ বাড়ি ছাড়া, আর প্রথম বাড়ি ছাড়া; ভালোটি নাও।
 * সব non-adjacent subset-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long rob_line(const int *a, int lo, int hi)       /* বাড়ি lo..hi inclusive */
{
    long long prev2 = 0, prev1 = 0;                    /* i-2 পর্যন্ত best, i-1 পর্যন্ত */
    for (int i = lo; i <= hi; i++) {
        long long cur = prev1 > prev2 + a[i] ? prev1 : prev2 + a[i];
        prev2 = prev1; prev1 = cur;
    }
    return prev1;
}

long long rob_circle(const int *a, int n)
{
    if (n == 1) return a[0];
    long long x = rob_line(a, 0, n - 2), y = rob_line(a, 1, n - 1);
    return x > y ? x : y;
}

int main(void)
{
    int a[] = {2, 7, 9, 3, 1}, b[] = {2, 3, 2};
    assert(rob_line(a, 0, 4) == 12 && rob_circle(b, 3) == 3);
    int x[18];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 16);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 50);
        long long bl = 0, bc = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & (mask >> 1)) continue;          /* দুটি পাশাপাশি bit set */
            long long s = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) s += x[i];
            if (s > bl) bl = s;
            if (!(n > 1 && (mask & 1) && (mask >> (n - 1) & 1)) && s > bc) bc = s;   /* প্রথম আর শেষ দুটোই নয় */
        }
        assert(rob_line(x, 0, n - 1) == bl && rob_circle(x, n) == bc);
    }
    printf("p01 OK\n");
    return 0;
}
