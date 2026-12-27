/* সমস্যা 14:
 *   for (i = 1; i <= n; i++)
 *       for (j = i; j <= n; j += i)    // i-এর গুণিতকগুলোতে যায়
 *           work();
 * ভেতরে চলে floor(n/i) বার। মোট = n/1 + n/2 + ... + n/n = n * H(n) ~ n ln n
 *   -> O(n log n)
 * (এই লুপ কাঠামো, যেমন, n পর্যন্ত প্রতিটি সংখ্যার ভাজকের সংখ্যা
 *  এক সুইপেই বের করে।)
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

long long count(int n)
{
    long long c = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i) c++;
    return c;
}

int main(void)
{
    for (int n = 10; n <= 1000000; n *= 10) {
        long long c = count(n);
        double ratio = c / (n * log(n));
        printf("n=%8d count=%10lld  count/(n ln n)=%.3f\n", n, c, ratio);
        assert(ratio > 0.9 && ratio < 1.6);    /* একটা ধ্রুবকের কাছে থাকে -> Theta(n log n) */
    }
    printf("p14 OK\n");
    return 0;
}
