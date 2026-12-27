/* সমস্যা 31: কোনো ঘর 0 হলে তার পুরো সারি আর কলাম 0 করো। O(1) অতিরিক্ত জায়গা ব্যবহার করো।
 * প্রথম সারি আর প্রথম কলামকে চিহ্ন-অ্যারে হিসেবে ব্যবহার করো:
 *   m[i][0] = 0 মানে "সারি i শূন্য করতে হবে", m[0][j] = 0 মানে "কলাম j"।
 *   যেহেতু m[0][0] দুটোর কাজ করত, কলাম 0-এর জন্য আলাদা flag রাখো।
 * আগে ভেতরের ঘর process করো, তারপর প্রথম সারি/কলাম সবশেষে।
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
    for (int i = R - 1; i >= 0; i--) {            /* নিচ থেকে ওপরে যাতে সারি 0-এর চিহ্ন overwrite হওয়ার আগে পড়া হয় */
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
