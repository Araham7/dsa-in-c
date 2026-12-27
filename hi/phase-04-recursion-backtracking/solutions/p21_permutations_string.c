/* प्रश्न 21: अलग अक्षरों वाली स्ट्रिंग के सभी क्रमचय,
 *             lexicographic क्रम में। "abc" -> abc acb bac bca cab cba
 * पहले अक्षर sort करें, फिर used[] तरीका स्वाभाविक रूप से
 * lexicographic क्रम देता है (वह हर स्थान पर छोटे अक्षर पहले आज़माता है)।
 * जाँचा: n! परिणाम, सख़्ती से बढ़ते हुए।
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

static char prev[16];
static int count;

void perm(const char *s, int n, char *cur, int pos, int *used)
{
    if (pos == n) {
        cur[n] = '\0';
        if (count) assert(strcmp(prev, cur) < 0);   /* सख़्ती से बढ़ता */
        strcpy(prev, cur);
        count++;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = 1; cur[pos] = s[i];
        perm(s, n, cur, pos + 1, used);
        used[i] = 0;
    }
}

static int cmpc(const void *x, const void *y) { return *(const char *)x - *(const char *)y; }

int main(void)
{
    char s[] = "dbac", cur[16];
    int used[16] = {0};
    qsort(s, 4, 1, cmpc);
    perm(s, 4, cur, 0, used);
    assert(count == 24 && strcmp(prev, "dcba") == 0);
    char t[] = "gfedcba";
    qsort(t, 7, 1, cmpc);
    count = 0;
    perm(t, 7, cur, 0, used);
    assert(count == 5040);
    printf("p21 OK\n");
    return 0;
}
