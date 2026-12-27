/* प्रश्न 30: ऐसा मैट्रिक्स खोजें जिसमें हर पंक्ति और हर स्तंभ बढ़ते क्रम में sorted हो।
 *   ऊपर-दाएँ कोने से शुरू करें:
 *     value == target -> मिल गया
 *     value >  target -> इस स्तंभ में नीचे सब बड़ा है: बाएँ जाएँ
 *     value <  target -> इस पंक्ति में बाएँ का सब छोटा है:    नीचे जाएँ
 *   हर चरण एक पंक्ति या स्तंभ छोड़ता है -> O(R + C)।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int search(int R, int C, int m[R][C], int target, int *row, int *col)
{
    int r = 0, c = C - 1;
    while (r < R && c >= 0) {
        if (m[r][c] == target) { *row = r; *col = c; return 1; }
        if (m[r][c] > target) c--;
        else r++;
    }
    return 0;
}

int main(void)
{
    int m[5][5] = { {1, 4, 7, 11, 15}, {2, 5, 8, 12, 19}, {3, 6, 9, 16, 22},
                    {10, 13, 14, 17, 24}, {18, 21, 23, 26, 30} };
    int r, c;
    assert(search(5, 5, m, 5, &r, &c) && r == 1 && c == 1);
    assert(!search(5, 5, m, 20, &r, &c));

    for (int t = 0; t < 200; t++) {             /* random sorted मैट्रिक्स: a[i][j] = i*k + j*k + छोटा */
        int R = rnd_range(1, 12), C = rnd_range(1, 12), g[12][12];
        int a[R][C];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
            int up = i ? a[i - 1][j] : 0, left = j ? a[i][j - 1] : 0;
            a[i][j] = (up > left ? up : left) + rnd_range(0, 3);
            g[i][j] = a[i][j];
        }
        for (int target = -1; target < 80; target++) {
            int present = 0;
            for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) present |= (g[i][j] == target);
            int found = search(R, C, a, target, &r, &c);
            assert(found == present);
            if (found) assert(a[r][c] == target);
        }
    }
    printf("p30 OK\n");
    return 0;
}
