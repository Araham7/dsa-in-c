/*
 * 07_arrays_and_pointers.c
 * ------------------------
 * Topic : Arrays vs pointers. "Array decay". Functions ko arrays bhejna.
 *
 * Mukhya niyam:
 *   1. Zyadatar expressions mein array ka naam apne pehle element ke pointer mein "decay" hota hai.
 *   2. sizeof(array) POORE array ka size deta hai - par sirf wahan jahan array declare hua.
 *   3. Function ke andar array parameter ASAL mein pointer hai, isliye sizeof
 *      pointer ka size (8) deta hai. Isi liye hum length 'n' hamesha alag se bhejte hain.
 *   4. Array ke naam mein assign nahi kar sakte (arr = other; error hai), par
 *      pointer ko dobara kahin aur point kara sakte ho.
 */

#include <stdio.h>

/* parameter ke roop mein 'int arr[]' aur 'int *arr' ka matlab bilkul ek hai */
void print_array(const int arr[], int n)
{
    /* gcc yahan WARNING bhi deta hai (-Wsizeof-array-argument): yahi to jaal hai */
    printf("  inside function sizeof(arr) = %zu  (just a pointer!)\n", sizeof(arr));
    printf("  elements: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Arrays pointer se jaate hain, isliye function caller ka array BADAL SAKTA hai */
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
    int n = (int)(sizeof(arr) / sizeof(arr[0]));   /* elements ginne ki trick */

    printf("sizeof(arr) in main = %zu bytes, n = %d\n", sizeof(arr), n);
    print_array(arr, n);

    double_all(arr, n);
    printf("after double_all:\n");
    print_array(arr, n);

    /* arr[i] ki paribhasha *(arr + i) hai. Isliye ye ek jaise hain: */
    printf("arr[2] = %d, *(arr+2) = %d, 2[arr] = %d (legal but don't do it!)\n",
           arr[2], *(arr + 2), 2[arr]);

    printf("sum = %d\n", sum_with_pointer(arr, arr + n));

    /* Aadha initialise array: baaki elements 0 ho jaate hain */
    int zeros[6] = {9};
    printf("zeros: ");
    for (int i = 0; i < 6; i++) printf("%d ", zeros[i]);
    printf("\n");

    /* Sub-array bhejna: bas beech ka pointer bhej do */
    printf("sub-array from index 2:\n");
    print_array(arr + 2, 3);
    return 0;
}
