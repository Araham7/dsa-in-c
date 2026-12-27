/* Problem 33: STRINGS ki tarah diye do non-negative integers ka guna karo (koi big-int library nahi).
 *   "123" * "456" = "56088"
 * Ek pass mein schoolbook: a ka digit i guna b ka digit j result ke position
 * i + j + 1 par aata hai (positions left se gine, lambai la + lb);
 * int array mein jodo, phir right se ek baar carry karo.  O(la * lb).
 * (Example 12 bahut lambe numbers ke liye Karatsuba dikhata hai.)
 * Fit hone wale numbers ke liye unsigned 64-bit multiplication se jaancha, aur
 * 200-digit numbers par a*b == b*a aur expected result lambai ke khilaaf.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void multiply(const char *a, const char *b, char *out)
{
    int la = (int)strlen(a), lb = (int)strlen(b);
    int *r = calloc(la + lb, sizeof(int));
    for (int i = la - 1; i >= 0; i--)
        for (int j = lb - 1; j >= 0; j--) r[i + j + 1] += (a[i] - '0') * (b[j] - '0');
    for (int k = la + lb - 1; k > 0; k--) { r[k - 1] += r[k] / 10; r[k] %= 10; }   /* carry */
    int k = 0;
    while (k < la + lb - 1 && r[k] == 0) k++;          /* leading zeros chhodo (ek digit rakho) */
    int o = 0;
    for (; k < la + lb; k++) out[o++] = (char)('0' + r[k]);
    out[o] = '\0';
    free(r);
}

int main(void)
{
    char out[512], x[40], y[40], ab[512], ba[512];
    multiply("123", "456", out); assert(!strcmp(out, "56088"));
    multiply("0", "9999", out);  assert(!strcmp(out, "0"));
    for (int it = 0; it < 100000; it++) {
        unsigned long long a = (unsigned long long)rnd(0, 1 << 30) * (rnd(0, 1) ? 1 : rnd(0, 3)), b = (unsigned long long)rnd(0, 1 << 30);
        snprintf(x, sizeof x, "%llu", a); snprintf(y, sizeof y, "%llu", b);
        multiply(x, y, out);
        char want[64];
        snprintf(want, sizeof want, "%llu", a * b);
        assert(!strcmp(out, want));
    }
    static char big1[201], big2[201];
    for (int it = 0; it < 200; it++) {                 /* lambe numbers: commutativity check */
        int l1 = rnd(1, 200), l2 = rnd(1, 200);
        for (int i = 0; i < l1; i++) big1[i] = (char)('0' + rnd(i == 0, 9));
        for (int i = 0; i < l2; i++) big2[i] = (char)('0' + rnd(i == 0, 9));
        big1[l1] = big2[l2] = '\0';
        multiply(big1, big2, ab); multiply(big2, big1, ba);
        assert(!strcmp(ab, ba) && (int)strlen(ab) >= l1 + l2 - 1);
    }
    printf("p33 OK\n");
    return 0;
}
