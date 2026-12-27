/* प्रश्न 31: अगर कोई cell 0 है, तो उसकी पूरी पंक्ति और स्तंभ 0 करें। O(1) अतिरिक्त स्थान इस्तेमाल करें।
 * पहली पंक्ति और पहले स्तंभ को चिह्न ऐरे की तरह इस्तेमाल करें:
 *   m[i][0] = 0 का अर्थ "पंक्ति i शून्य करनी है", m[0][j] = 0 का अर्थ "स्तंभ j"।
 *   क्योंकि m[0][0] दोनों का काम करता, स्तंभ 0 के लिए अलग flag रखें।
 * पहले अंदर के cells process करें, फिर पहली पंक्ति/स्तंभ सबसे आख़िर में।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

void set_zeroes(int R, int C, int m[R][C])
{
    int col0 = 0;
    for (int i = 0; i < R; i++) {
        if (m[i][0] == 0) col0 = 1;
        for (int j = 1; j < C; j++)
            if (m[i][j] == 0) { m[i][0] = 0; m[0][j] = 0; }
    }
    for (int i = R - 1; i >= 0; i--) {            /* नीचे से ऊपर ताकि पंक्ति 0 के चिह्न overwrite होने से पहले पढ़े जाएँ */
        for (int j = C - 1; j >= 1; j--)
            if (m[i][0] == 0 || m[0][j] == 0) m[i][j] = 0;
        if (col0) m[i][0] = 0;
    }
}

int main(void)
{
    for (int t = 0; t < 500; t++) {
        int R = rnd_range(1, 8), C = rnd_range(1, 8);
        int a[R][C], orig[8][8];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) a[i][j] = orig[i][j] = (rnd_range(0, 6) == 0) ? 0 : rnd_range(1, 9);
        set_zeroes(R, C, a);
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
            int zero = 0;
            for (int k = 0; k < C; k++) zero |= (orig[i][k] == 0);
            for (int k = 0; k < R; k++) zero |= (orig[k][j] == 0);
            assert(a[i][j] == (zero ? 0 : orig[i][j]));
        }
    }
    printf("p31 OK\n");
    return 0;
}
