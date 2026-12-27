/* Problem 13: Basic calculator: integers, + aur -, parentheses, spaces, aur
 *             unary minus.   "1 + 1" = 2,  " 2-1 + 2 " = 3,  "(1+(4+5+2)-3)+(6+8)" = 23,
 *             "-(2 + 3)" = -5
 * (ab-tak-ka-result, sign) jodiyon ka ek stack:
 *   result = is bracket level par chalta jod, sign = agle number ka sign
 *   '('  -> (result, sign) push karo; result 0, sign +1 ke saath naya level shuru
 *   ')'  -> khatam level ki value v; (r, s) pop karo; result = r + s * v
 * '-' sign PALAT-ta hai (to "3 - -(2)" = 5) aur har number ke baad sign +1 par reset
 * hota hai, isliye lagaatar minus signs maths ki tarah kaam karte hain.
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
            sign = 1;                                   /* sign istemaal ho gaya */
        } else if (*s == '+') { /* sign nahi badla */ }
        else if (*s == '-') sign = -sign;
        else if (*s == '(') { st_res[top] = result; st_sign[top] = sign; top++; result = 0; sign = 1; }
        else if (*s == ')') { top--; result = st_res[top] + st_sign[top] * result; sign = 1; }
    }
    return result;
}

/* reference: random expression aur uski value saath banao */
static long long gen(char *s, int depth)
{
    if (depth == 0 || rnd(0, 2) == 0) { int v = rnd(0, 50); char n[8]; snprintf(n, sizeof n, "%d", v); strcat(s, n); return v; }
    long long total;
    if (rnd(0, 3) == 0) { strcat(s, "-("); total = -gen(s, depth - 1); strcat(s, ")"); }
    else { strcat(s, "("); total = gen(s, depth - 1); strcat(s, ")"); }
    int k = rnd(0, 3);
    for (int i = 0; i < k; i++) {
        /* har operand ko ( ) mein lapeto taaki "a - (x + y)" sach mein poora operand ghataye */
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
