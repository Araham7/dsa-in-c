/* Problem 13: SORTED array se duplicates in place hatao.
 *             Nayi length return karo; pehle 'len' elements unique hain.
 *             [1 1 2 2 2 3]  ->  [1 2 3], len = 3
 *
 * Approach (do pointers / "slow-fast"):
 *   'write' batata hai agli unique value kahan jaayegi.
 *   'read' har element scan karta hai. Jab a[read] aakhri likhi value se alag ho,
 *   use a[write] mein copy karo aur write aage badhao.
 * Time O(n), Space O(1)
 */
#include <stdio.h>
#include <assert.h>

int remove_duplicates(int *a, int n)
{
    if (n == 0) return 0;
    int write = 1;                        /* a[0] hamesha rakha jaata hai */
    for (int read = 1; read < n; read++) {
        if (a[read] != a[write - 1])      /* nayi value mili */
            a[write++] = a[read];
    }
    return write;
}

int main(void)
{
    int a[] = {1, 1, 2, 2, 2, 3};
    int len = remove_duplicates(a, 6);
    assert(len == 3 && a[0] == 1 && a[1] == 2 && a[2] == 3);

    int b[] = {5, 5, 5};
    assert(remove_duplicates(b, 3) == 1);

    int c[] = {1, 2, 3};
    assert(remove_duplicates(c, 3) == 3);
    printf("p13 OK\n");
    return 0;
}
