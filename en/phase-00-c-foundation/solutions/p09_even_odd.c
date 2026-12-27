/* Problem 09: Count even and odd numbers using a pointer walk
 *             (pointer from start to end, no index variable).
 * Note: for negative numbers, -3 % 2 == -1 in C, so test "!= 0" for odd,
 *       not "== 1".
 */
#include <stdio.h>
#include <assert.h>

void count_even_odd(const int *begin, const int *end, int *evens, int *odds)
{
    *evens = *odds = 0;
    for (const int *p = begin; p != end; p++) {
        if (*p % 2 == 0) (*evens)++;   /* parentheses needed: (*evens)++ */
        else             (*odds)++;
    }
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, -3, -4, 0};
    int e, o;
    count_even_odd(a, a + 8, &e, &o);
    printf("evens=%d odds=%d\n", e, o);
    assert(e == 4 && o == 4);
    printf("p09 OK\n");
    return 0;
}
