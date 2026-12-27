/* प्रश्न 01: पूर्णांक के अंक गिनें (0 और ऋणात्मक समेत)
 *             (a) लूप से, (b) log10 से, और समझाएँ (b) जोखिम भरा क्यों है।
 * लूप: O(अंकों की संख्या) = O(log n)।
 * log10: n > 0 के लिए अंक = floor(log10(n)) + 1। फ़्लोटिंग पॉइंट 10 की
 *        घातों के पास के मानों पर ग़लत हो सकता है जब n बहुत बड़ा हो (> 2^53), इसलिए लूप ज़्यादा सुरक्षित है।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int digits_loop(long long n)
{
    if (n == 0) return 1;
    int c = 0;
    while (n != 0) { n /= 10; c++; }   /* ऋणात्मक के लिए भी चलता है (0 की ओर काटता है) */
    return c;
}

int digits_log(long long n)
{
    if (n == 0) return 1;
    if (n < 0) n = -n;
    return (int)floor(log10((double)n)) + 1;
}

int main(void)
{
    long long t[] = {0, 7, -45, 1000, 999999, 123456789012LL};
    int e[] = {1, 1, 2, 4, 6, 12};
    for (int i = 0; i < 6; i++) {
        assert(digits_loop(t[i]) == e[i]);
        assert(digits_log(t[i]) == e[i]);
    }
    printf("p01 OK\n");
    return 0;
}
