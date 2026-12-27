/*
 * 16_function_pointers.c
 * ----------------------
 * Topic : FUNCTIONS ke pointers. Callbacks, comparators (qsort),
 *         aur generic data structures ke andar "plug-in" behaviour ke liye.
 *
 * Syntax:  int (*op)(int, int);
 *          ^     ^      ^
 *          |     |      parameter types
 *          |     pointer ka naam (brackets ZARURI hain)
 *          return type
 */

#include <stdio.h>
#include <stdlib.h>   /* qsort */

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

/* typedef function pointer types ko padhne layak banata hai */
typedef int (*BinaryOp)(int, int);

/* Ek function jo function LETA hai: "higher-order" function / callback */
int apply(BinaryOp f, int x, int y)
{
    return f(x, y);
}

/* Array ke har element par 'transform' lagao */
void map_array(int *arr, int n, int (*transform)(int))
{
    for (int i = 0; i < n; i++)
        arr[i] = transform(arr[i]);
}
int square(int v)  { return v * v; }
int negate(int v)  { return -v; }

/* qsort comparator: do elements ke pointers const void* ke roop mein milte hain.
   a pehle aana chahiye to <0, b pehle to >0, barabar ho to 0 return karo. */
int cmp_ascending(const void *a, const void *b)
{
    int x = *(const int *)a;       /* void* ko wapas int* mein badlo phir padho */
    int y = *(const int *)b;
    return (x > y) - (x < y);      /* safe: x - y ke overflow se bachata hai */
}
int cmp_descending(const void *a, const void *b)
{
    return cmp_ascending(b, a);    /* bas arguments swap kar do */
}

void print(const char *msg, const int *a, int n)
{
    printf("%s", msg);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int (*op)(int, int) = add;     /* function ka naam apne address mein decay hota hai */
    printf("op = add : op(6,3) = %d\n", op(6, 3));
    op = mul;
    printf("op = mul : op(6,3) = %d\n", op(6, 3));

    /* Function pointers ka array = ek chhota "menu" / dispatch table */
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
