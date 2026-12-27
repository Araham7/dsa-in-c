/*
 * 12_matrix_ops.c
 * ---------------
 * বিষয় : সাধারণ ম্যাট্রিক্স (2D অ্যারে) পরিবর্তন।
 *
 *   transpose: j > i-এ m[i][j]-কে m[j][i]-এর সাথে অদলবদল     (বর্গ ম্যাট্রিক্স, in place)
 *   90 ডিগ্রি ঘড়ির কাঁটার দিকে ঘোরাও = transpose, তারপর প্রতিটি সারি উল্টাও
 *       1 2 3      1 4 7      7 4 1
 *       4 5 6  ->  2 5 8  ->  8 5 2
 *       7 8 9      3 6 9      9 6 3
 *   spiral ক্রম: সীমানায় top -> right -> bottom -> left চলো, ছোট করো, আবার করো
 */

#include <stdio.h>
#include <assert.h>

#define N 4

void print(int m[N][N], const char *title)
{
    printf("%s\n", title);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) printf("%4d", m[i][j]);
        printf("\n");
    }
}

void transpose(int m[N][N])
{
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {       /* শুধু কর্ণের ওপরে */
            int t = m[i][j]; m[i][j] = m[j][i]; m[j][i] = t;
        }
}

void rotate_clockwise(int m[N][N])
{
    transpose(m);
    for (int i = 0; i < N; i++)
        for (int l = 0, r = N - 1; l < r; l++, r--) {
            int t = m[i][l]; m[i][l] = m[i][r]; m[i][r] = t;
        }
}

int spiral(int rows, int cols, int m[rows][cols], int *out)   /* VLA প্যারামিটার */
{
    int top = 0, bottom = rows - 1, left = 0, right = cols - 1, k = 0;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) out[k++] = m[top][j];       /* -> */
        top++;
        for (int i = top; i <= bottom; i++) out[k++] = m[i][right];     /* নিচে */
        right--;
        if (top <= bottom) {
            for (int j = right; j >= left; j--) out[k++] = m[bottom][j];/* <- */
            bottom--;
        }
        if (left <= right) {
            for (int i = bottom; i >= top; i--) out[k++] = m[i][left];  /* ওপরে */
            left++;
        }
    }
    return k;
}

int main(void)
{
    int m[N][N];
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) m[i][j] = i * N + j + 1;
    print(m, "original:");
    rotate_clockwise(m);
    print(m, "rotated 90 clockwise:");
    assert(m[0][0] == 13 && m[0][3] == 1 && m[3][3] == 4);

    int g[3][4] = { {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12} };
    int out[12];
    int k = spiral(3, 4, g, out);
    printf("spiral of 3x4: ");
    for (int i = 0; i < k; i++) printf("%d ", out[i]);
    printf("\n");
    int e[] = {1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7};
    for (int i = 0; i < 12; i++) assert(out[i] == e[i]);
    return 0;
}
