/*
 * 14_hanoi_exponential.c
 * ----------------------
 * विषय : ऐसा एल्गोरिदम जो स्वभाव से घातांकीय है: Tower of Hanoi।
 *
 * n डिस्क A -> C ले जाने के लिए:
 *   1. n-1 डिस्क A -> B ले जाएँ
 *   2. सबसे बड़ी डिस्क A -> C ले जाएँ
 *   3. n-1 डिस्क B -> C ले जाएँ
 * T(n) = 2T(n-1) + 1, T(0) = 0  ->  T(n) = 2^n - 1   -> O(2^n)
 *
 * खोलना:  T(n) = 2T(n-1)+1 = 4T(n-2)+2+1 = 8T(n-3)+4+2+1 = ...
 *           = 2^n T(0) + (2^(n-1) + ... + 2 + 1) = 2^n - 1
 */

#include <stdio.h>
#include <assert.h>

static long long moves;

void hanoi(int n, char from, char via, char to, int print)
{
    if (n == 0) return;
    hanoi(n - 1, from, to, via, print);
    moves++;
    if (print) printf("  move disk %d: %c -> %c\n", n, from, to);
    hanoi(n - 1, via, from, to, print);
}

int main(void)
{
    printf("Moves for 3 disks:\n");
    moves = 0;
    hanoi(3, 'A', 'B', 'C', 1);
    assert(moves == 7);

    printf("\n%4s %12s %12s\n", "n", "moves", "2^n - 1");
    for (int n = 1; n <= 25; n += 4) {
        moves = 0;
        hanoi(n, 'A', 'B', 'C', 0);
        assert(moves == (1LL << n) - 1);
        printf("%4d %12lld %12lld\n", n, moves, (1LL << n) - 1);
    }
    printf("\n64 disks would need 2^64 - 1 ~ 1.8e19 moves: ~585 billion years at 1 move/s.\n");
    return 0;
}
