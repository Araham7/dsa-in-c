/* Problem 10: 3Sum - a + b + c == 0 wale saare UNIQUE triplets (a <= b <= c).
 *   [-1,0,1,2,-1,-4] -> [-1,-1,2] [-1,0,1]
 * Approach: sort. i fix karo (duplicate triplets se bachne ke liye a[i] ki barabar values chhodo),
 *   phir i+1..n-1 mein a[l] + a[r] == -a[i] ke liye two-pointer search.
 *   Hit ke baad, dono pointers ko barabar values ke paar le jao.
 * O(n^2) time (brute force ke O(n^3) ke mukaable), sorting ke alawa O(1) extra.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int three_sum(int *a, int n, int out[][3])
{
    qsort(a, n, sizeof *a, cmp);
    int k = 0;
    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;      /* same pehli value -> same triplets */
        if (a[i] > 0) break;                          /* sabse chhota positive hai: koi zero jod nahi */
        int l = i + 1, r = n - 1;
        while (l < r) {
            int s = a[i] + a[l] + a[r];
            if (s < 0) l++;
            else if (s > 0) r--;
            else {
                out[k][0] = a[i]; out[k][1] = a[l]; out[k][2] = a[r]; k++;
                while (l < r && a[l] == a[l + 1]) l++;    /* duplicates chhodo */
                while (l < r && a[r] == a[r - 1]) r--;
                l++; r--;
            }
        }
    }
    return k;
}

/* brute force: 0 jod wale alag sorted triplets gino */
int brute(const int *a, int n)
{
    static int seen[64][64][64];
    int c = 0;
    for (int x = 0; x < 64; x++) for (int y = 0; y < 64; y++) for (int z = 0; z < 64; z++) seen[x][y][z] = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++)
        if (a[i] + a[j] + a[k] == 0) {
            int v[3] = {a[i], a[j], a[k]};
            qsort(v, 3, sizeof(int), cmp);
            if (!seen[v[0] + 32][v[1] + 32][v[2] + 32]) { seen[v[0] + 32][v[1] + 32][v[2] + 32] = 1; c++; }
        }
    return c;
}

int main(void)
{
    int a[] = {-1, 0, 1, 2, -1, -4};
    static int out[20000][3];
    int k = three_sum(a, 6, out);
    assert(k == 2 && out[0][0] == -1 && out[0][1] == -1 && out[0][2] == 2 && out[1][1] == 0);

    int r[60];
    for (int t = 0; t < 200; t++) {
        int n = rnd_range(0, 60);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-10, 10);
        int b = brute(r, n);
        k = three_sum(r, n, out);
        assert(k == b);
        for (int i = 0; i < k; i++) assert(out[i][0] + out[i][1] + out[i][2] == 0);
    }
    printf("p10 OK\n");
    return 0;
}
