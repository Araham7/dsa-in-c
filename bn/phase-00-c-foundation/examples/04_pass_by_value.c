/*
 * 04_pass_by_value.c
 * ------------------
 * বিষয় : C আর্গুমেন্ট BY VALUE (একটি কপি) পাঠায়। কলারের ভেরিয়েবল বদলাতে
 *         তার ঠিকানা (একটি পয়েন্টার) পাঠাতে হবে।
 */

#include <stdio.h>

/* x আর y-এর কপি পায়। কপি অদলবদল করলে আসলগুলোর কিছু হয় না। */
void swap_wrong(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("  inside swap_wrong : a=%d b=%d (only the copies swapped)\n", a, b);
}

/* ঠিকানা পায়। *a মানে "ঠিকানা a-তে রাখা int"। */
void swap_right(int *a, int *b)
{
    int temp = *a;   /* ঠিকানা a-র মান পড়ো          */
    *a = *b;         /* *b-এর মান ঠিকানা a-তে লেখো */
    *b = temp;       /* রাখা মানটি ঠিকানা b-তে লেখো */
}

/* একাধিক ফল ফেরত দেওয়া: পয়েন্টার "আউটপুট প্যারামিটার" ব্যবহার করো। */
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

    swap_right(&x, &y);          /* & x আর y-এর ঠিকানা দেয় */
    printf("after swap_right : x=%d y=%d  <- swapped\n", x, y);

    int data[] = {7, 2, 9, 4, 1, 8};
    int lo, hi;
    min_max(data, 6, &lo, &hi);  /* ফাংশন আমাদের জন্য lo আর hi ভরে */
    printf("min=%d max=%d\n", lo, hi);
    return 0;
}
