/* Problem 33: Letter combinations of a phone number (2=abc 3=def ... 9=wxyz).
 *   "23" -> ad ae af bd be bf cd ce cf
 * One recursion level per digit; the choices are that digit's letters.
 * Count check: product of the number of letters of each digit.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static const char *keys[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
static int count;
static char first[16], lastw[16];

void letters(const char *digits, int pos, char *cur)
{
    if (digits[pos] == '\0') {
        cur[pos] = 0;
        if (pos == 0) return;                    /* empty input -> no combinations */
        if (!count) strcpy(first, cur);
        strcpy(lastw, cur);
        count++;
        return;
    }
    for (const char *p = keys[digits[pos] - '0']; *p; p++) {
        cur[pos] = *p;
        letters(digits, pos + 1, cur);
    }
}

int main(void)
{
    char cur[16];
    letters("23", 0, cur);
    assert(count == 9 && strcmp(first, "ad") == 0 && strcmp(lastw, "cf") == 0);
    count = 0; letters("79", 0, cur); assert(count == 16);
    count = 0; letters("", 0, cur);   assert(count == 0);
    count = 0; letters("234", 0, cur); assert(count == 27);
    printf("p33 OK\n");
    return 0;
}
