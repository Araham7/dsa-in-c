/*
 * 07_arrays_and_pointers.c
 * ------------------------
 * Topic : Arrays vs pointers. "Array decay". Passing arrays to functions.
 *
 * Key rules:
 *   1. In most expressions an array name "decays" to a pointer to its first element.
 *   2. sizeof(array) gives the WHOLE array size - but only where the array was declared.
 *   3. Inside a function, an array parameter is REALLY a pointer, so sizeof gives
 *      the pointer size (8). That's why we always pass the length 'n' separately.
 *   4. You cannot assign to an array name (arr = other; is an error), but you can
 *      re-point a pointer.
 */

#include <stdio.h>

/* 'int arr[]' and 'int *arr' mean exactly the same thing as a parameter */
void print_array(const int arr[], int n)
{
    /* gcc even WARNS here (-Wsizeof-array-argument): this is exactly the trap */
    printf("  inside function sizeof(arr) = %zu  (just a pointer!)\n", sizeof(arr));
    printf("  elements: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Arrays are passed by pointer, so a function CAN modify the caller's array */
void double_all(int *arr, int n)
{
    for (int i = 0; i < n; i++)
        arr[i] *= 2;
}

int sum_with_pointer(const int *start, const int *end)
{
    int s = 0;
    for (const int *p = start; p < end; p++)   /* pointer-style loop */
        s += *p;
    return s;
}

int main(void)
{
    int arr[5] = {1, 2, 3, 4, 5};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));   /* number of elements trick */

    printf("sizeof(arr) in main = %zu bytes, n = %d\n", sizeof(arr), n);
    print_array(arr, n);

    double_all(arr, n);
    printf("after double_all:\n");
    print_array(arr, n);

    /* arr[i] is defined as *(arr + i). So these are identical: */
    printf("arr[2] = %d, *(arr+2) = %d, 2[arr] = %d (legal but don't do it!)\n",
           arr[2], *(arr + 2), 2[arr]);

    printf("sum = %d\n", sum_with_pointer(arr, arr + n));

    /* Partially initialised array: remaining elements become 0 */
    int zeros[6] = {9};
    printf("zeros: ");
    for (int i = 0; i < 6; i++) printf("%d ", zeros[i]);
    printf("\n");

    /* Passing a sub-array: just pass a pointer into the middle */
    printf("sub-array from index 2:\n");
    print_array(arr + 2, 3);
    return 0;
}
