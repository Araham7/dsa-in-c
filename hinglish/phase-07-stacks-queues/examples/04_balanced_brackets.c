/*
 * 04_balanced_brackets.c
 * ----------------------
 * Topic : Classic stack upyog - kya brackets balanced hain?
 *   "{[()()]}" -> haan      "([)]" -> nahi      "((" -> nahi      "())" -> nahi
 *
 * Har OPENING bracket push hota hai. Har CLOSING bracket ko sabse haal ke
 * bina match opening se match karna chahiye - theek stack ka top.
 *   - closing bracket aur stack khaali      -> unbalanced
 *   - closing bracket top se match nahi     -> unbalanced
 *   - string ka aakhir aur stack khaali nahi -> unbalanced
 * Users ko theek karne mein madad ke liye pehli error ka index (ya balanced ho to -1) return karta hai.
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
            if (top == 0 || stack[top - 1] != want) return i;   /* anapekshit closer */
            top--;
        }                                                       /* doosre characters nazarandaaz */
    }
    return top == 0 ? -1 : pos[top - 1];                        /* band na hua opener */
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
