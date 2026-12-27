/*
 * 07_tower_of_hanoi.c
 * -------------------
 * বিষয় : সবচেয়ে বিখ্যাত recursion। B ব্যবহার করে n-টি ডিস্ক দণ্ড A থেকে দণ্ড C-তে নাও,
 *         কখনো বড় ডিস্ক ছোটর ওপর না রেখে।
 *
 *   hanoi(n, A -> C via B):
 *     1. hanoi(n-1, A -> B via C)    ওপরের n-1 পথ থেকে সরাও
 *     2. ডিস্ক n A -> C-তে নাও      বৃহত্তম ডিস্ক চূড়ান্ত জায়গায় যায়
 *     3. hanoi(n-1, B -> C via A)    n-1 ডিস্ক আবার তার ওপর রাখো
 *   চাল: T(n) = 2T(n-1) + 1 = 2^n - 1
 *
 * আমরা দণ্ডগুলো stack হিসেবে অনুকরণও করি আর assert করি যে কোনো নিয়ম কখনো ভাঙেনি।
 */

#include <stdio.h>
#include <assert.h>

#define MAXD 20
static int rod[3][MAXD], height[3];   /* rod[r][0..height-1], নিচ থেকে ওপরে */
static long long moves;

static void move_disk(int from, int to, int print)
{
    assert(height[from] > 0);
    int disk = rod[from][--height[from]];
    if (height[to] > 0) assert(rod[to][height[to] - 1] > disk);   /* নিয়ম যাচাই */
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
    for (int d = n; d >= 1; d--) rod[0][height[0]++] = d;   /* বৃহত্তম নিচে */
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
