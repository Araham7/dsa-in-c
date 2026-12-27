/* उदाहरण 12: KARATSUBA - बड़ी संख्याओं का गुणा 4 नहीं, 3 half-size products से।
 *
 * x = a*B + b, y = c*B + d तोड़ें (B = 10^m)। Schoolbook को ac, ad, bc, bd (4) चाहिए।
 * Karatsuba:  ac,  bd,  and  (a+b)(c+d) - ac - bd = ad + bc        -> 3 products
 * T(n) = 3T(n/2) + O(n) = O(n^log2(3)) = O(n^1.585)   vs  O(n^2).
 * संख्याएँ decimal अंकों के ऐरे हैं, सबसे कम significant पहले, int में रखे।
 * एक cutoff (32 अंक) के नीचे हम schoolbook इस्तेमाल करते हैं - recursion overhead का फ़ायदा नहीं।
 * असल ज़िंदगी: big-integer libraries (GMP, Python ints), 2048-bit keys के साथ
 * cryptography।  Schoolbook multiplication से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* r[0 .. 2n) = x[0..n) * y[0..n), carry-normalised नहीं (अंक 9 से ज़्यादा हो सकते हैं) */
static void school(const long long *x, const long long *y, int n, long long *r)
{
    for (int i = 0; i < 2 * n; i++) r[i] = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) r[i + j] += x[i] * y[j];
}

static void kara(const long long *x, const long long *y, int n, long long *r)
{
    if (n <= 32) { school(x, y, n, r); return; }
    int h = n / 2, k = n - h;                          /* low part h अंक, high part k अंक */
    long long *s1 = calloc(k, sizeof(long long)), *s2 = calloc(k, sizeof(long long));
    long long *z0 = calloc(2 * h, sizeof(long long)), *z2 = calloc(2 * k, sizeof(long long)), *z1 = calloc(2 * k, sizeof(long long));
    kara(x, y, h, z0);                                 /* b*d   (low parts)  */
    kara(x + h, y + h, k, z2);                         /* a*c   (high parts) */
    for (int i = 0; i < k; i++) { s1[i] = x[h + i] + (i < h ? x[i] : 0); s2[i] = y[h + i] + (i < h ? y[i] : 0); }
    kara(s1, s2, k, z1);                               /* (a+b)(c+d) */
    for (int i = 0; i < 2 * h; i++) z1[i] -= z0[i];
    for (int i = 0; i < 2 * k; i++) z1[i] -= z2[i];    /* z1 = ad + bc */
    for (int i = 0; i < 2 * n; i++) r[i] = 0;
    for (int i = 0; i < 2 * h; i++) r[i] += z0[i];
    for (int i = 0; i < 2 * k; i++) r[i + h] += z1[i];
    for (int i = 0; i < 2 * k; i++) r[i + 2 * h] += z2[i];
    free(s1); free(s2); free(z0); free(z1); free(z2);
}

static int normalise(long long *r, int len)            /* carry, अंकों की संख्या लौटाएँ */
{
    long long carry = 0;
    for (int i = 0; i < len; i++) { r[i] += carry; carry = r[i] / 10; r[i] %= 10; }
    while (len > 1 && r[len - 1] == 0) len--;
    return len;
}

void multiply(const char *a, const char *b, char *out)   /* decimal स्ट्रिंग */
{
    int la = (int)strlen(a), lb = (int)strlen(b), n = la > lb ? la : lb;
    long long *x = calloc(n, sizeof(long long)), *y = calloc(n, sizeof(long long)), *r = calloc(2 * n, sizeof(long long));
    for (int i = 0; i < la; i++) x[i] = a[la - 1 - i] - '0';
    for (int i = 0; i < lb; i++) y[i] = b[lb - 1 - i] - '0';
    kara(x, y, n, r);
    int len = normalise(r, 2 * n);
    for (int i = 0; i < len; i++) out[i] = (char)('0' + r[len - 1 - i]);
    out[len] = '\0';
    free(x); free(y); free(r);
}

int main(void)
{
    char out[5000];
    multiply("1234", "5678", out); assert(!strcmp(out, "7006652"));
    multiply("0", "987654321", out); assert(!strcmp(out, "0"));
    static char a[1201], b[1201];
    static long long x[1200], y[1200], r[2400];
    for (int it = 0; it < 60; it++) {
        int la = rnd(1, 1200), lb = rnd(1, 1200);
        for (int i = 0; i < la; i++) a[i] = (char)('0' + rnd(i == 0, 9));
        for (int i = 0; i < lb; i++) b[i] = (char)('0' + rnd(i == 0, 9));
        a[la] = b[lb] = '\0';
        multiply(a, b, out);
        int n = la > lb ? la : lb;                     /* schoolbook reference */
        memset(x, 0, sizeof x); memset(y, 0, sizeof y);
        for (int i = 0; i < la; i++) x[i] = a[la - 1 - i] - '0';
        for (int i = 0; i < lb; i++) y[i] = b[lb - 1 - i] - '0';
        school(x, y, n, r);
        int len = normalise(r, 2 * n);
        char want[2401];
        for (int i = 0; i < len; i++) want[i] = (char)('0' + r[len - 1 - i]);
        want[len] = '\0';
        assert(!strcmp(out, want));
    }
    printf("Karatsuba OK\n");
    return 0;
}
