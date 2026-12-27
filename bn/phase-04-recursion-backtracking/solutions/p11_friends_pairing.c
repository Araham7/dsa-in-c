/* সমস্যা 11: n বন্ধু; প্রত্যেকে একা থাকে বা ঠিক আরেকজনের সাথে জোড়া বাঁধে।
 *             বিন্যাস গোনো।
 *   বন্ধু n হয় একা থাকে                  -> f(n - 1)
 *   নয়তো n-1 জনের একজনের সাথে জোড়া      -> (n - 1) * f(n - 2)
 *   f(n) = f(n-1) + (n-1) f(n-2), f(0) = f(1) = 1     (1, 1, 2, 4, 10, 26, 76 ...)
 * আসলেই জোড়া বানানো brute-force backtracking দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>

long long f(int n) { return n <= 1 ? 1 : f(n - 1) + (n - 1) * f(n - 2); }

static int used[16];
long long brute(int n)
{
    int i = 0;
    while (i < n && used[i]) i++;
    if (i == n) return 1;
    used[i] = 1;
    long long total = brute(n);                     /* i একা থাকে */
    for (int j = i + 1; j < n; j++)
        if (!used[j]) { used[j] = 1; total += brute(n); used[j] = 0; }   /* i, j-এর সাথে জোড়া */
    used[i] = 0;
    return total;
}

int main(void)
{
    for (int n = 0; n <= 12; n++) assert(f(n) == brute(n));
    assert(f(4) == 10);
    printf("p11 OK\n");
    return 0;
}
