/* Problem 01: Pointers se do integers swap karo.
 * Approach : addresses bhejo; ek value rakhne ke liye temporary use karo.
 * Time O(1), Space O(1)
 */
#include <stdio.h>
#include <assert.h>

void swap(int *a, int *b)
{
    int temp = *a;   /* a par rakhi value save karo        */
    *a = *b;         /* b ki value a mein copy karo */
    *b = temp;       /* save ki gayi value b mein daalo */
}

/* Bonus: XOR se BINA temporary ke swap (sirf tab chalta hai jab a aur b
 * alag variables hon - agar dono ek hi int ko point karein to wo 0 ho jaata hai!) */
void swap_xor(int *a, int *b)
{
    if (a == b) return;      /* aliasing se bachav */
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

    swap_xor(&x, &x);        /* same variable: bachav hua, value nahi badli */
    assert(x == 3);
    printf("p01 OK\n");
    return 0;
}
