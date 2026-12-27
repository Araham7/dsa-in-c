/* प्रश्न 11: n दोस्त; हर एक अकेला रहता है या ठीक एक दूसरे के साथ जोड़ी बनाता है।
 *             व्यवस्थाएँ गिनें।
 *   दोस्त n या तो अकेला रहता है           -> f(n - 1)
 *   या n-1 दूसरों में से एक के साथ जोड़ी  -> (n - 1) * f(n - 2)
 *   f(n) = f(n-1) + (n-1) f(n-2), f(0) = f(1) = 1     (1, 1, 2, 4, 10, 26, 76 ...)
 * असल में जोड़ियाँ बनाने वाले brute-force backtracking से जाँचा।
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
    long long total = brute(n);                     /* i अकेला रहता है */
    for (int j = i + 1; j < n; j++)
        if (!used[j]) { used[j] = 1; total += brute(n); used[j] = 0; }   /* i, j के साथ जोड़ी */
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
