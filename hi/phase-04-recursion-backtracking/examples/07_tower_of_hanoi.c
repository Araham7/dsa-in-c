/*
 * 07_tower_of_hanoi.c
 * -------------------
 * विषय : सबसे प्रसिद्ध recursion। B इस्तेमाल करके n डिस्क छड़ A से छड़ C पर ले जाएँ,
 *         कभी बड़ी डिस्क छोटी पर नहीं रखते हुए।
 *
 *   hanoi(n, A -> C via B):
 *     1. hanoi(n-1, A -> B via C)    ऊपर की n-1 को रास्ते से हटाएँ
 *     2. डिस्क n को A -> C ले जाएँ   सबसे बड़ी डिस्क अपनी अंतिम जगह जाती है
 *     3. hanoi(n-1, B -> C via A)    n-1 डिस्क वापस उसके ऊपर रखें
 *   चालें: T(n) = 2T(n-1) + 1 = 2^n - 1
 *
 * हम छड़ों को stacks की तरह SIMULATE भी करते हैं और assert करते हैं कि कोई नियम कभी नहीं टूटा।
 */

#include <stdio.h>
#include <assert.h>

#define MAXD 20
static int rod[3][MAXD], height[3];   /* rod[r][0..height-1], नीचे से ऊपर */
static long long moves;

static void move_disk(int from, int to, int print)
{
    assert(height[from] > 0);
    int disk = rod[from][--height[from]];
    if (height[to] > 0) assert(rod[to][height[to] - 1] > disk);   /* नियम जाँच */
    rod[to][height[to]++] = disk;
    moves++;
    if (print) printf("  move disk %d: %c -> %c\n", disk, 'A' + from, 'A' + to);
}

void hanoi(int n, int from, int to, int via, int print)
{
    if (n == 0) return;
    hanoi(n - 1, from, via, to, print);
    move_disk(from, to, print);
    hanoi(n - 1, via, to, from, print);
}

void setup(int n)
{
    height[0] = height[1] = height[2] = 0;
    for (int d = n; d >= 1; d--) rod[0][height[0]++] = d;   /* सबसे बड़ा नीचे */
    moves = 0;
}

int main(void)
{
    setup(3);
    printf("3 disks:\n");
    hanoi(3, 0, 2, 1, 1);
    assert(moves == 7 && height[2] == 3);

    for (int n = 1; n <= 16; n++) {
        setup(n);
        hanoi(n, 0, 2, 1, 0);
        assert(moves == (1LL << n) - 1 && height[2] == n);
    }
    printf("all sizes 1..16 solved legally with 2^n - 1 moves\n");
    return 0;
}
