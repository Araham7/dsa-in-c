/* সমস্যা 14: Calculator II: + - * /-সহ অ-ঋণাত্মক পূর্ণসংখ্যা (integer division
 *             শূন্যের দিকে কাটে), কোনো বন্ধনী নেই।  "3+2*2" = 7, " 3/2 " = 1,
 *             " 3+5 / 2 " = 5
 * পদের একটি stack: আগের operator মনে রাখো।
 *   prev '+' -> push v;  '-' -> push -v;  '*' -> top *= v;  '/' -> top /= v
 * উত্তর = stack-এর যোগফল। (গুণ/ভাগ বেশি শক্তভাবে বাঁধে, তাই তারা
 * শেষ পদে সঙ্গে সঙ্গে কাজ করে।)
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
    for (int t = 0; t < 3000; t++) {                 /* reference: তৈরির সময় পদ সরাসরি বের করো */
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
