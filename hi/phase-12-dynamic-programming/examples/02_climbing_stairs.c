/* उदाहरण 02: DP से गिनती - climbing stairs।
 *
 * आप एक बार में 1 या 2 सीढ़ियाँ चढ़ सकते हैं। Step n तक पहुँचने के तरीके?
 *   ways(n) = ways(n-1) + ways(n-2)   (आख़िरी move 1-step था या 2-step)
 * सामान्य संस्करण: allowed step sizes S = {s1, s2, ...}, कुछ steps टूटे:
 *   ways(i) = 0 अगर i टूटा है, वरना S में s के लिए ways(i - s) का sum
 * DP RECIPE जो हम हर प्रश्न के लिए इस्तेमाल करेंगे:
 *   1. STATE      dp[i] का अर्थ क्या है?               "step i पर खड़े होने के तरीके"
 *   2. TRANSITION dp[i] छोटे states को कैसे इस्तेमाल करता है?  "आख़िरी move पर sum"
 *   3. BASE CASE  dp[0] = 1 (नीचे खड़े होने का एक तरीका: कुछ न करें)
 *   4. ORDER      i = 1, 2, ..., n  (हर dependency छोटी है)
 *   5. ANSWER     dp[n]
 * सभी move sequences के brute-force enumeration से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MOD 1000000007LL

long long ways(int n, const int *steps, int k, const char *broken)
{
    long long dp[200] = {0};
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        if (broken[i]) continue;                       /* dp[i] 0 रहता है */
        for (int j = 0; j < k; j++) if (i - steps[j] >= 0) dp[i] = (dp[i] + dp[i - steps[j]]) % MOD;
    }
    return dp[n];
}

static long long brute(int at, int n, const int *steps, int k, const char *broken)
{
    if (at == n) return 1;
    long long c = 0;
    for (int j = 0; j < k; j++) { int nx = at + steps[j]; if (nx <= n && !broken[nx]) c += brute(nx, n, steps, k, broken); }
    return c;
}

int main(void)
{
    int s12[] = {1, 2};
    char none[200] = {0};
    printf("stairs with 1 or 2 steps: n=10 -> %lld ways, n=45 -> %lld ways (mod 1e9+7)\n", ways(10, s12, 2, none), ways(45, s12, 2, none));
    assert(ways(10, s12, 2, none) == 89);
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 18), k = rnd(1, 3), st[3];
        for (int j = 0; j < k; j++) st[j] = rnd(1, 4);
        char br[200] = {0};
        for (int i = 1; i < n; i++) br[i] = rnd(0, 6) == 0;
        assert(ways(n, st, k, br) == brute(0, n, st, k, br));
    }
    printf("counting DP OK\n");
    return 0;
}
