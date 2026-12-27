/* प्रश्न 32: n पंक्तियों वाला पास्कल त्रिभुज असमान ऐरे के रूप में बनाएँ
 *             (पंक्ति i में i+1 एलिमेंट), प्रिंट करें, मुक्त करें।
 *
 *        1
 *       1 1
 *      1 2 1
 *     1 3 3 1
 *   row[i][j] = row[i-1][j-1] + row[i-1][j], किनारे 1 हैं।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int **pascal(int n)
{
    int **t = malloc(n * sizeof *t);
    if (!t) return NULL;
    for (int i = 0; i < n; i++) {
        t[i] = malloc((i + 1) * sizeof **t);   /* पंक्ति i में i+1 संख्याएँ हैं */
        if (!t[i]) { while (i-- > 0) free(t[i]); free(t); return NULL; }
        t[i][0] = t[i][i] = 1;                 /* किनारे */
        for (int j = 1; j < i; j++)
            t[i][j] = t[i - 1][j - 1] + t[i - 1][j];
    }
    return t;
}

int main(void)
{
    int n = 6;
    int **t = pascal(n);
    assert(t);
    for (int i = 0; i < n; i++) {
        printf("%*s", (n - i - 1) * 2, "");    /* इंडेंटेशन */
        for (int j = 0; j <= i; j++) printf("%4d", t[i][j]);
        printf("\n");
    }
    assert(t[4][2] == 6 && t[5][2] == 10);
    for (int i = 0; i < n; i++) free(t[i]);
    free(t);
    printf("p32 OK\n");
    return 0;
}
