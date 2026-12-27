/* Problem 33: Multiply two non-negative integers given as STRINGS (no big-int library).
 *   "123" * "456" = "56088"
 * Schoolbook in one pass: digit i of a times digit j of b lands at position
 * i + j + 1 of the result (positions counted from the left, length la + lb);
 * add into an int array, then carry once from the right.  O(la * lb).
 * (Example 12 shows Karatsuba for very long numbers.)
 * Checked against unsigned 64-bit multiplication for numbers that fit, and on
 * 200-digit numbers against a*b == b*a and the expected result length.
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
    while (k < la + lb - 1 && r[k] == 0) k++;          /* skip leading zeros (keep one digit) */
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
    for (int it = 0; it < 200; it++) {                 /* long numbers: commutativity check */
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
