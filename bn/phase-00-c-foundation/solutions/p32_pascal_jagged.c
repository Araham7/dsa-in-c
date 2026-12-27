/* সমস্যা 32: n সারির প্যাসকেলের ত্রিভুজ অসমান অ্যারে হিসেবে বানাও
 *             (সারি i-তে i+1টি এলিমেন্ট), প্রিন্ট করো, মুক্ত করো।
 *
 *        1
 *       1 1
 *      1 2 1
 *     1 3 3 1
 *   row[i][j] = row[i-1][j-1] + row[i-1][j], প্রান্তগুলো 1।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int **pascal(int n)
{
    int **t = malloc(n * sizeof *t);
    if (!t) return NULL;
    for (int i = 0; i < n; i++) {
        t[i] = malloc((i + 1) * sizeof **t);   /* সারি i-তে i+1টি সংখ্যা */
        if (!t[i]) { while (i-- > 0) free(t[i]); free(t); return NULL; }
        t[i][0] = t[i][i] = 1;                 /* প্রান্ত */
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
        printf("%*s", (n - i - 1) * 2, "");    /* ইনডেন্টেশন */
        for (int j = 0; j <= i; j++) printf("%4d", t[i][j]);
        printf("\n");
    }
    assert(t[4][2] == 6 && t[5][2] == 10);
    for (int i = 0; i < n; i++) free(t[i]);
    free(t);
    printf("p32 OK\n");
    return 0;
}
