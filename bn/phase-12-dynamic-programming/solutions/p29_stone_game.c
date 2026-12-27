/* সমস্যা 29: দুজন খেলোয়াড় পালা করে pile-এর সারির যেকোনো প্রান্ত থেকে একটি pile নেয়;
 *             দুজনই OPTIMALLY খেলে। প্রথম খেলোয়াড় কত ব্যবধানে জেতে (তার মোট
 *             বিয়োগ প্রতিপক্ষের)?
 * dp[i][j] = pile i..j-এর জন্য সেরা (আমার মোট - তোমার মোট) যখন আমার পালা
 *          = max( a[i] - dp[i+1][j],  a[j] - dp[i][j-1] )
 * ("আমি নেওয়ার পর তুমি বাকিটার মুখোমুখি হও আর তার dp পাও - তাই বিয়োগ করো")।
 * এই "score difference" কৌশল দুই-খেলোয়াড় game-কে সাধারণ interval DP-তে বদলায়।
 * পূর্ণ minimax recursion দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long game(const int *a, int n)
{
    long long dp[64][64];
    for (int i = n - 1; i >= 0; i--) {
        dp[i][i] = a[i];
        for (int j = i + 1; j < n; j++) {
            long long left = a[i] - dp[i + 1][j], right = a[j] - dp[i][j - 1];
            dp[i][j] = left > right ? left : right;
        }
    }
    return n ? dp[0][n - 1] : 0;
}

static long long minimax(const int *a, int i, int j, int me, long long my, long long you)   /* চূড়ান্ত আমার - তোমার ফেরত দেয় */
{
    if (i > j) return my - you;
    long long x, y;
    if (me) {
        x = minimax(a, i + 1, j, 0, my + a[i], you);
        y = minimax(a, i, j - 1, 0, my + a[j], you);
        return x > y ? x : y;                          /* আমি maximise করি */
    }
    x = minimax(a, i + 1, j, 1, my, you + a[i]);
    y = minimax(a, i, j - 1, 1, my, you + a[j]);
    return x < y ? x : y;                              /* প্রতিপক্ষ আমার এগিয়ে থাকা minimise করে */
}

int main(void)
{
    int a[] = {5, 3, 4, 5};
    assert(game(a, 4) == 1);
    int x[16];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 13);
        for (int i = 0; i < n; i++) x[i] = rnd(1, 20);
        assert(game(x, n) == minimax(x, 0, n - 1, 1, 0, 0));
    }
    printf("p29 OK\n");
    return 0;
}
