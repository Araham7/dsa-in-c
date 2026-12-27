/* प्रश्न 27: (a) छोटे अक्षरों की स्ट्रिंग के अक्षर counting sort से sort करें।
 *             (b) छोटी key (परीक्षा grade 0..10) से records का stable counting sort,
 *                 बराबर grades के लिए मूल क्रम रखते हुए।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "sort_check.h"

void sort_chars(char *s)
{
    int count[26] = {0};
    for (char *p = s; *p; p++) count[*p - 'a']++;
    char *w = s;
    for (int c = 0; c < 26; c++) while (count[c]--) *w++ = (char)('a' + c);
}

typedef struct { int grade; int roll; } Rec;

void sort_by_grade(Rec *a, int n, Rec *out)
{
    int count[12] = {0};
    for (int i = 0; i < n; i++) count[a[i].grade + 1]++;
    for (int g = 0; g < 11; g++) count[g + 1] += count[g];   /* count[g] = grade g की पहली जगह */
    for (int i = 0; i < n; i++) out[count[a[i].grade]++] = a[i];   /* बाएँ से दाएँ: stable */
}

int main(void)
{
    char s[] = "counting";
    sort_chars(s);
    assert(strcmp(s, "cginnotu") == 0);

    Rec a[500], out[500];
    for (int t = 0; t < 100; t++) {
        int n = sc_rand(0, 500);
        for (int i = 0; i < n; i++) { a[i].grade = sc_rand(0, 10); a[i].roll = i; }
        sort_by_grade(a, n, out);
        for (int i = 1; i < n; i++) {
            assert(out[i - 1].grade <= out[i].grade);
            if (out[i - 1].grade == out[i].grade) assert(out[i - 1].roll < out[i].roll);
        }
    }
    printf("p27 OK\n");
    return 0;
}
