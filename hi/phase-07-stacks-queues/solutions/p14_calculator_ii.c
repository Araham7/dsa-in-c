/* प्रश्न 14: Calculator II: + - * / के साथ ऋणेतर पूर्णांक (integer division
 *             शून्य की ओर काटता है), कोई कोष्ठक नहीं।  "3+2*2" = 7, " 3/2 " = 1,
 *             " 3+5 / 2 " = 5
 * पदों का एक stack: पिछला operator याद रखें।
 *   prev '+' -> push v;  '-' -> push -v;  '*' -> top *= v;  '/' -> top /= v
 * उत्तर = stack का योग। (गुणा/भाग ज़्यादा कसकर बँधते हैं, इसलिए वे
 * आख़िरी पद पर तुरंत काम करते हैं।)
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include "rnd.h"

long long calc2(const char *s)
{
    long long st[512]; int top = 0;
    char prev = '+';
    long long v = 0;
    for (const char *p = s; ; p++) {
        if (isdigit((unsigned char)*p)) v = v * 10 + (*p - '0');
        if ((!isdigit((unsigned char)*p) && *p != ' ') || *p == '\0') {
            if (prev == '+') st[top++] = v;
            else if (prev == '-') st[top++] = -v;
            else if (prev == '*') st[top - 1] *= v;
            else st[top - 1] /= v;
            prev = *p;
            v = 0;
        }
        if (*p == '\0') break;
    }
    long long sum = 0;
    while (top) sum += st[--top];
    return sum;
}

int main(void)
{
    assert(calc2("3+2*2") == 7 && calc2(" 3/2 ") == 1 && calc2(" 3+5 / 2 ") == 5 && calc2("14-3/2") == 13);
    char s[512];
    for (int t = 0; t < 3000; t++) {                 /* reference: बनाते समय पद सीधे निकालें */
        int n = rnd(1, 8);
        long long sum = 0, term = rnd(0, 30);
        char sign = '+';
        snprintf(s, sizeof s, "%lld", term);
        for (int i = 1; i < n; i++) {
            char op = "+-*/"[rnd(0, 3)];
            int v = rnd(1, 30);
            char piece[16]; snprintf(piece, sizeof piece, " %c %d", op, v); strcat(s, piece);
            if (op == '*') term *= v;
            else if (op == '/') term /= v;
            else { sum += sign == '+' ? term : -term; sign = op; term = v; }
        }
        sum += sign == '+' ? term : -term;
        assert(calc2(s) == sum);
    }
    printf("p14 OK\n");
    return 0;
}
