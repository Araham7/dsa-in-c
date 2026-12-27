/*
 * 04_pass_by_value.c
 * ------------------
 * Topic : C passes arguments BY VALUE (a copy). To change the caller's variable,
 *         you must pass its ADDRESS (a pointer).
 */

#include <stdio.h>

/* Receives COPIES of x and y. Swapping copies does nothing to the originals. */
void swap_wrong(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("  inside swap_wrong : a=%d b=%d (only the copies swapped)\n", a, b);
}

/* Receives ADDRESSES. *a means "the int stored at address a". */
void swap_right(int *a, int *b)
{
    int temp = *a;   /* read value at address a          */
    *a = *b;         /* write value of *b into address a */
    *b = temp;       /* write saved value into address b */
}

/* Returning more than one result: use pointer "output parameters". */
void min_max(const int arr[], int n, int *min_out, int *max_out)
{
    *min_out = arr[0];
    *max_out = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < *min_out) *min_out = arr[i];
        if (arr[i] > *max_out) *max_out = arr[i];
    }
}

int main(void)
{
    int x = 10, y = 20;

    swap_wrong(x, y);
    printf("after swap_wrong : x=%d y=%d  <- unchanged!\n", x, y);

    swap_right(&x, &y);          /* & gives the address of x and y */
    printf("after swap_right : x=%d y=%d  <- swapped\n", x, y);

    int data[] = {7, 2, 9, 4, 1, 8};
    int lo, hi;
    min_max(data, 6, &lo, &hi);  /* function fills lo and hi for us */
    printf("min=%d max=%d\n", lo, hi);
    return 0;
}
