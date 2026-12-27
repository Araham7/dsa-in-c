/*
 * 08_modular_arithmetic.c
 * -----------------------
 * विषय : "mod m" अंकगणित - शेषफल लेकर संख्याएँ छोटी रखना।
 *
 * क्यों: "कितने तरीके" जैसे उत्तर बहुत बड़े हो जाते हैं, इसलिए प्रश्न
 * उत्तर 1e9+7 जैसे अभाज्य के modulo में माँगते हैं। ये नियम हमें हर चरण पर घटाने देते हैं:
 *   (a + b) % m = ((a % m) + (b % m)) % m
 *   (a - b) % m = ((a % m) - (b % m) + m) % m      <- +m ऋणात्मक ठीक करता है
 *   (a * b) % m = ((a % m) * (b % m)) % m
 *   (a / b) % m (a % m) / (b % m) नहीं है  -> मॉड्यूलर व्युत्क्रम चाहिए (अगला उदाहरण)
 *
 * C में % ऋणात्मक परिणाम दे सकता है: -7 % 3 == -1 (चिह्न भाज्य का होता है)।
 */

#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL

long long mod_norm(long long a, long long m)    /* हमेशा [0, m) में */
{
    long long r = a % m;
    return r < 0 ? r + m : r;
}

long long add_mod(long long a, long long b) { return (a % MOD + b % MOD) % MOD; }
long long sub_mod(long long a, long long b) { return ((a % MOD - b % MOD) % MOD + MOD) % MOD; }
long long mul_mod(long long a, long long b) { return (a % MOD) * (b % MOD) % MOD; }
/* mul_mod सुरक्षित है क्योंकि दोनों गुणनखंड < 1e9+7 हैं, गुणनफल < ~1e18 < 9.2e18 */

int main(void)
{
    printf("-7 %% 3 in C          = %lld\n", -7LL % 3);
    printf("mod_norm(-7, 3)      = %lld\n", mod_norm(-7, 3));

    /* 100 का क्रमगुणित mod 1e9+7: हर गुणा के बाद घटाएँ */
    long long f = 1;
    for (int i = 1; i <= 100; i++) f = mul_mod(f, i);
    printf("100! mod 1e9+7       = %lld\n", f);
    assert(f == 437918130);

    /* बार-बार दोगुना करके 2^100 mod 1e9+7 */
    long long p = 1;
    for (int i = 0; i < 100; i++) p = add_mod(p, p);
    printf("2^100 mod 1e9+7      = %lld\n", p);

    printf("sub_mod(3, 10)       = %lld (not negative)\n", sub_mod(3, 10));
    assert(sub_mod(3, 10) == MOD - 7);

    /* घड़ी की उपमा: घंटे mod 12 हैं */
    int now = 10, add = 5;
    printf("10 o'clock + 5 hours = %d o'clock\n", (now + add) % 12);

    /* 1..n का योग mod MOD जहाँ n बहुत बड़ा है: सूत्र इस्तेमाल करें, भाग में सावधानी */
    long long n = 1000000000000LL;               /* 10^12 */
    long long a = n % MOD, b = (n + 1) % MOD;
    /* n(n+1)/2: n, n+1 में से एक सम है -> घटाने से पहले उसी को भाग दें */
    long long s = (n % 2 == 0) ? mul_mod((n / 2) % MOD, b) : mul_mod(a, ((n + 1) / 2) % MOD);
    printf("1+2+...+10^12 mod p  = %lld\n", s);
    return 0;
}
