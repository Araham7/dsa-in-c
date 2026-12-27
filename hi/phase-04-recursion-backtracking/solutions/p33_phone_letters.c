/* प्रश्न 33: फ़ोन नंबर के अक्षर संयोजन (2=abc 3=def ... 9=wxyz)।
 *   "23" -> ad ae af bd be bf cd ce cf
 * हर अंक के लिए एक recursion स्तर; विकल्प उस अंक के अक्षर हैं।
 * गिनती जाँच: हर अंक के अक्षरों की संख्या का गुणनफल।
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
        if (pos == 0) return;                    /* ख़ाली इनपुट -> कोई संयोजन नहीं */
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
