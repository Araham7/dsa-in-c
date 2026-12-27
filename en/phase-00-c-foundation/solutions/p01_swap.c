/* Problem 01: Swap two integers using pointers.
 * Approach : pass addresses; use a temporary to hold one value.
 * Time O(1), Space O(1)
 */
#include <stdio.h>
#include <assert.h>

void swap(int *a, int *b)
{
    int temp = *a;   /* save value at a        */
    *a = *b;         /* copy value of b into a */
    *b = temp;       /* put saved value into b */
}

/* Bonus: swap WITHOUT a temporary using XOR (works only if a and b are
 * different variables - if both point to the same int it becomes 0!) */
void swap_xor(int *a, int *b)
{
    if (a == b) return;      /* guard against aliasing */
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

int main(void)
{
    int x = 3, y = 8;
    swap(&x, &y);
    assert(x == 8 && y == 3);
    printf("after swap: x=%d y=%d\n", x, y);

    swap_xor(&x, &y);
    assert(x == 3 && y == 8);
    printf("after swap_xor: x=%d y=%d\n", x, y);

    swap_xor(&x, &x);        /* same variable: guarded, value unchanged */
    assert(x == 3);
    printf("p01 OK\n");
    return 0;
}
