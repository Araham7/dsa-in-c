/*
 * 04_balanced_brackets.c
 * ----------------------
 * বিষয় : চিরাচরিত stack প্রয়োগ - বন্ধনী কি সুষম?
 *   "{[()()]}" -> হ্যাঁ      "([)]" -> না      "((" -> না      "())" -> না
 *
 * প্রতিটি খোলা বন্ধনী push হয়। প্রতিটি বন্ধ বন্ধনী সাম্প্রতিকতম
 * অমিল খোলা বন্ধনীর সাথে মিলতে হবে - ঠিক stack-এর top।
 *   - বন্ধ বন্ধনী আর stack ফাঁকা          -> অসম
 *   - বন্ধ বন্ধনী top-এর সাথে মেলে না      -> অসম
 *   - স্ট্রিংয়ের শেষ আর stack ফাঁকা নয়   -> অসম
 * ব্যবহারকারীকে ঠিক করতে সাহায্যে প্রথম error-এর index (সুষম হলে -1) ফেরত দেয়।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

int first_error(const char *s)
{
    char stack[256];
    int pos[256], top = 0;
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[top] = c; pos[top] = i; top++;
        } else if (c == ')' || c == ']' || c == '}') {
            char want = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (top == 0 || stack[top - 1] != want) return i;   /* অপ্রত্যাশিত বন্ধ বন্ধনী */
            top--;
        }                                                       /* অন্য অক্ষর উপেক্ষিত */
    }
    return top == 0 ? -1 : pos[top - 1];                        /* বন্ধ না হওয়া খোলা বন্ধনী */
}

int main(void)
{
    const char *tests[] = {"{[()()]}", "([)]", "((", "())", "", "a*(b+c)-{d/[e]}", "}"};
    int expect[] = {-1, 2, 1, 2, -1, -1, 0};
    for (int i = 0; i < 7; i++) {
        int e = first_error(tests[i]);
        printf("%-18s %s", tests[i], e < 0 ? "balanced\n" : "ERROR at index ");
        if (e >= 0) printf("%d\n", e);
        assert(e == expect[i]);
    }
    return 0;
}
