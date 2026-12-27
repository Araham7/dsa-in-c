/*
 * 18_const_and_pointers.c
 * -----------------------
 * Topic : const with pointers. Read declarations RIGHT TO LEFT.
 *
 *   const int *p;        p is a pointer to a const int  -> can't change *p, CAN move p
 *   int *const p;        p is a const pointer to int    -> CAN change *p, can't move p
 *   const int *const p;  both fixed
 *
 * Use 'const' on parameters a function only READS: it documents intent and the
 * compiler catches accidental writes.
 */

#include <stdio.h>

int sum(const int *arr, int n)     /* promise: we won't modify arr */
{
    int s = 0;
    for (int i = 0; i < n; i++)
        s += arr[i];
    /* arr[0] = 5;   <- compile ERROR because of const */
    return s;
}

int main(void)
{
    int a = 1, b = 2;

    const int *p1 = &a;   /* pointer to const */
    /* *p1 = 10;          error: value is read-only through p1 */
    p1 = &b;              /* OK: the pointer itself can move */
    printf("*p1 = %d\n", *p1);

    int *const p2 = &a;   /* const pointer */
    *p2 = 10;             /* OK: value can change */
    /* p2 = &b;           error: pointer can't move */
    printf("a = %d\n", a);

    const int *const p3 = &b;
    printf("*p3 = %d (neither value nor pointer can change)\n", *p3);

    int arr[] = {1, 2, 3, 4};
    printf("sum = %d\n", sum(arr, 4));

    /* #define vs const for constants */
    #define MAX_SIZE 100          /* text replacement by the preprocessor, no type */
    const int max_users = 50;     /* a real typed, read-only variable           */
    printf("MAX_SIZE=%d max_users=%d\n", MAX_SIZE, max_users);
    return 0;
}
