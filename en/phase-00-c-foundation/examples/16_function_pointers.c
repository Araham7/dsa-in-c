/*
 * 16_function_pointers.c
 * ----------------------
 * Topic : Pointers to FUNCTIONS. Used for callbacks, comparators (qsort),
 *         and "plug-in" behaviour inside generic data structures.
 *
 * Syntax:  int (*op)(int, int);
 *          ^     ^      ^
 *          |     |      parameter types
 *          |     name of the pointer (parentheses are REQUIRED)
 *          return type
 */

#include <stdio.h>
#include <stdlib.h>   /* qsort */

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

/* typedef makes function pointer types readable */
typedef int (*BinaryOp)(int, int);

/* A function that TAKES a function: a "higher-order" function / callback */
int apply(BinaryOp f, int x, int y)
{
    return f(x, y);
}

/* Apply 'transform' to every element of an array */
void map_array(int *arr, int n, int (*transform)(int))
{
    for (int i = 0; i < n; i++)
        arr[i] = transform(arr[i]);
}
int square(int v)  { return v * v; }
int negate(int v)  { return -v; }

/* qsort comparator: receives pointers to two elements as const void*.
   Return <0 if a should come first, >0 if b first, 0 if equal. */
int cmp_ascending(const void *a, const void *b)
{
    int x = *(const int *)a;       /* convert void* back to int* then read */
    int y = *(const int *)b;
    return (x > y) - (x < y);      /* safe: avoids overflow of x - y */
}
int cmp_descending(const void *a, const void *b)
{
    return cmp_ascending(b, a);    /* just swap the arguments */
}

void print(const char *msg, const int *a, int n)
{
    printf("%s", msg);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int (*op)(int, int) = add;     /* function name decays to its address */
    printf("op = add : op(6,3) = %d\n", op(6, 3));
    op = mul;
    printf("op = mul : op(6,3) = %d\n", op(6, 3));

    /* Array of function pointers = a tiny "menu" / dispatch table */
    BinaryOp table[] = { add, sub, mul };
    const char *names[] = { "add", "sub", "mul" };
    for (int i = 0; i < 3; i++)
        printf("%s(10, 4) = %d\n", names[i], apply(table[i], 10, 4));

    int arr[] = {5, -2, 9, 1, -7, 3};
    int n = sizeof arr / sizeof arr[0];

    qsort(arr, n, sizeof arr[0], cmp_ascending);
    print("qsort ascending : ", arr, n);
    qsort(arr, n, sizeof arr[0], cmp_descending);
    print("qsort descending: ", arr, n);

    map_array(arr, n, square);
    print("after square    : ", arr, n);
    map_array(arr, n, negate);
    print("after negate    : ", arr, n);
    return 0;
}
