/* Problem 06: Teen variables rotate karo: a ko b ki value, b ko c ki, c ko a ki.
 *             (a,b,c) = (1,2,3) -> (2,3,1)
 */
#include <stdio.h>
#include <assert.h>

void rotate3(int *a, int *b, int *c)
{
    int first = *a;   /* sirf ek value save karni hai */
    *a = *b;
    *b = *c;
    *c = first;
}

int main(void)
{
    int a = 1, b = 2, c = 3;
    rotate3(&a, &b, &c);
    assert(a == 2 && b == 3 && c == 1);
    rotate3(&a, &b, &c);
    assert(a == 3 && b == 1 && c == 2);
    rotate3(&a, &b, &c);           /* teen rotations -> shuru par wapas */
    assert(a == 1 && b == 2 && c == 3);
    printf("p06 OK\n");
    return 0;
}
