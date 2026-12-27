/* प्रश्न 13: Basic calculator: पूर्णांक, + और -, कोष्ठक, spaces, और
 *             unary minus।   "1 + 1" = 2,  " 2-1 + 2 " = 3,  "(1+(4+5+2)-3)+(6+8)" = 23,
 *             "-(2 + 3)" = -5
 * (अब-तक-का-परिणाम, sign) जोड़ियों का एक stack:
 *   result = इस कोष्ठक स्तर पर चलता योग, sign = अगली संख्या का चिह्न
 *   '('  -> (result, sign) push करें; result 0, sign +1 के साथ नया स्तर शुरू
 *   ')'  -> ख़त्म स्तर का मान v; (r, s) pop करें; result = r + s * v
 * '-' चिह्न पलटता है (तो "3 - -(2)" = 5) और हर संख्या के बाद चिह्न +1 पर reset
 * होता है, इसलिए लगातार minus चिह्न गणित की तरह काम करते हैं।
 */
#include <stdio.h>
#include <ctype.h>
#include <assert.h>
#include "rnd.h"
#include <string.h>

long long calc(const char *s)
{
    long long st_res[256]; int st_sign[256], top = 0;
    long long result = 0;
    int sign = 1;
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) {
            long long v = 0;
            while (isdigit((unsigned char)*s)) v = v * 10 + (*s++ - '0');
            s--;
            result += sign * v;
            sign = 1;                                   /* चिह्न इस्तेमाल हो गया */
        } else if (*s == '+') { /* चिह्न नहीं बदला */ }
        else if (*s == '-') sign = -sign;
        else if (*s == '(') { st_res[top] = result; st_sign[top] = sign; top++; result = 0; sign = 1; }
        else if (*s == ')') { top--; result = st_res[top] + st_sign[top] * result; sign = 1; }
    }
    return result;
}

/* reference: random expression और उसका मान साथ बनाएँ */
static long long gen(char *s, int depth)
{
    if (depth == 0 || rnd(0, 2) == 0) { int v = rnd(0, 50); char n[8]; snprintf(n, sizeof n, "%d", v); strcat(s, n); return v; }
    long long total;
    if (rnd(0, 3) == 0) { strcat(s, "-("); total = -gen(s, depth - 1); strcat(s, ")"); }
    else { strcat(s, "("); total = gen(s, depth - 1); strcat(s, ")"); }
    int k = rnd(0, 3);
    for (int i = 0; i < k; i++) {
        /* हर operand को ( ) में लपेटें ताकि "a - (x + y)" सच में पूरा operand घटाए */
        if (rnd(0, 1)) { strcat(s, " + ("); total += gen(s, depth - 1); strcat(s, ")"); }
        else { strcat(s, " - ("); total -= gen(s, depth - 1); strcat(s, ")"); }
    }
    return total;
}

int main(void)
{
    assert(calc("3 - -(2)") == 5 && calc("1 - (-2)") == 3);
    assert(calc("1 + 1") == 2 && calc(" 2-1 + 2 ") == 3 && calc("(1+(4+5+2)-3)+(6+8)") == 23 && calc("-(2 + 3)") == -5);
    char s[4096];
    for (int t = 0; t < 2000; t++) {
        s[0] = '\0';
        long long want = gen(s, 4);
        assert(calc(s) == want);
    }
    printf("p13 OK\n");
    return 0;
}
