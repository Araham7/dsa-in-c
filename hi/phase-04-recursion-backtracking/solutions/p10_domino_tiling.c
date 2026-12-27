/* प्रश्न 10: 2 x n बोर्ड को 1 x 2 डोमिनो से ढकने के तरीकों की संख्या।
 *   सबसे बाएँ स्तंभ को देखें:
 *     एक खड़ा डोमिनो उसे ढकता है               -> T(n - 1)
 *     दो लेटे डोमिनो cols 1-2 ढकते हैं          -> T(n - 2)
 *   T(n) = T(n-1) + T(n-2), T(0) = 1, T(1) = 1   (फिर से Fibonacci!)
 * छोटे n के लिए brute-force cell-दर-cell tiler से जाँचा।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static long long memo[92];
long long tilings(int n)
{
    if (n <= 1) return 1;
    if (memo[n]) return memo[n];
    return memo[n] = tilings(n - 1) + tilings(n - 2);
}

/* brute force: 2 x n ग्रिड का पहला ख़ाली cell हर संभव तरीके से भरें */
static int grid[2][20], W;
long long brute(void)
{
    int r = -1, c = -1;
    for (int j = 0; j < W && r < 0; j++) for (int i = 0; i < 2; i++) if (!grid[i][j]) { r = i; c = j; break; }
    if (r < 0) return 1;                                    /* पूरा ढका हुआ */
    long long total = 0;
    if (r == 0 && !grid[1][c]) {                            /* खड़ा डोमिनो */
        grid[0][c] = grid[1][c] = 1; total += brute(); grid[0][c] = grid[1][c] = 0;
    }
    if (c + 1 < W && !grid[r][c + 1]) {                     /* लेटा डोमिनो */
        grid[r][c] = grid[r][c + 1] = 1; total += brute(); grid[r][c] = grid[r][c + 1] = 0;
    }
    return total;
}

int main(void)
{
    for (W = 0; W <= 16; W++) { memset(grid, 0, sizeof grid); assert(brute() == tilings(W)); }
    printf("2 x 50 board: %lld tilings\np10 OK\n", tilings(50));
    return 0;
}
