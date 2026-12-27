/* Problem 05: Output predict karo (pehle kaagaz par code trace karo!).
 *
 *   int a = 5, b = 10;
 *   int *p = &a, *q = &b;
 *   *p = *p + *q;     // a = 15
 *   p = q;            // p ab b ko point karta hai
 *   *p = *p * 2;      // b = 20
 *   q = &a;           // q a ko point karta hai
 *   *q -= 1;          // a = 14
 *   printf("%d %d %d %d\n", a, b, *p, *q);   ->  14 20 20 14
 *
 * Ye program wahi code chalata hai aur jawab check karta hai.
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int a = 5, b = 10;
    int *p = &a, *q = &b;
    *p = *p + *q;        /* a = 5 + 10 = 15                    */
    p = q;               /* p aur q dono b ko point karte hain            */
    *p = *p * 2;         /* b = 10 * 2 = 20                    */
    q = &a;              /* q phir se a ko point karta hai                */
    *q -= 1;             /* a = 15 - 1 = 14                    */
    printf("%d %d %d %d\n", a, b, *p, *q);
    assert(a == 14 && b == 20 && *p == 20 && *q == 14);

    /* Bhaag 2 */
    int arr[] = {1, 2, 3, 4};
    int *r = arr + 1;    /* 2 ko point karta hai                         */
    int x = *r++;        /* x = 2, r -> 3                       */
    int y = ++*r;        /* arr[2] 4 ho jaata hai, y = 4             */
    int z = *(r + 1);    /* arr[3] = 4                          */
    printf("%d %d %d | %d %d %d %d\n", x, y, z, arr[0], arr[1], arr[2], arr[3]);
    assert(x == 2 && y == 4 && z == 4 && arr[2] == 4);
    printf("p05 OK\n");
    return 0;
}
