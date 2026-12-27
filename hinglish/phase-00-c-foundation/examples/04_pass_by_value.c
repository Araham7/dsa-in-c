/*
 * 04_pass_by_value.c
 * ------------------
 * Topic : C arguments BY VALUE (ek copy) bhejta hai. Caller ka variable badalne ke liye
 *         uska ADDRESS (ek pointer) bhejna padega.
 */

#include <stdio.h>

/* x aur y ki COPIES milti hain. Copies swap karne se originals par kuch asar nahi. */
void swap_wrong(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("  inside swap_wrong : a=%d b=%d (only the copies swapped)\n", a, b);
}

/* ADDRESSES milte hain. *a ka matlab "address a par rakha int". */
void swap_right(int *a, int *b)
{
    int temp = *a;   /* address a par value padho          */
    *a = *b;         /* *b ki value address a mein likho */
    *b = temp;       /* save ki gayi value address b mein likho */
}

/* Ek se zyada result return karna: pointer "output parameters" use karo. */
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

    swap_right(&x, &y);          /* & x aur y ka address deta hai */
    printf("after swap_right : x=%d y=%d  <- swapped\n", x, y);

    int data[] = {7, 2, 9, 4, 1, 8};
    int lo, hi;
    min_max(data, 6, &lo, &hi);  /* function hamare liye lo aur hi bharta hai */
    printf("min=%d max=%d\n", lo, hi);
    return 0;
}
