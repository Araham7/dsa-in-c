/*
 * 07_arrays_and_pointers.c
 * ------------------------
 * বিষয় : অ্যারে বনাম পয়েন্টার। "Array decay"। ফাংশনে অ্যারে পাঠানো।
 *
 * মূল নিয়ম:
 *   1. বেশিরভাগ এক্সপ্রেশনে অ্যারের নাম তার প্রথম এলিমেন্টের পয়েন্টারে "decay" হয়।
 *   2. sizeof(array) পুরো অ্যারের আকার দেয় - কিন্তু শুধু যেখানে অ্যারে ঘোষিত।
 *   3. ফাংশনের ভেতরে অ্যারে প্যারামিটার আসলে পয়েন্টার, তাই sizeof
 *      পয়েন্টারের আকার (8) দেয়। এজন্যই আমরা দৈর্ঘ্য 'n' সবসময় আলাদা পাঠাই।
 *   4. অ্যারের নামে অ্যাসাইন করা যায় না (arr = other; ত্রুটি), কিন্তু
 *      পয়েন্টারকে অন্য কোথাও নির্দেশ করানো যায়।
 */

#include <stdio.h>

/* প্যারামিটার হিসেবে 'int arr[]' আর 'int *arr' একই অর্থ */
void print_array(const int arr[], int n)
{
    /* gcc এখানে সতর্কও করে (-Wsizeof-array-argument): এটাই সেই ফাঁদ */
    printf("  inside function sizeof(arr) = %zu  (just a pointer!)\n", sizeof(arr));
    printf("  elements: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* অ্যারে পয়েন্টার দিয়ে যায়, তাই ফাংশন কলারের অ্যারে বদলাতে পারে */
void double_all(int *arr, int n)
{
    for (int i = 0; i < n; i++)
        arr[i] *= 2;
}

int sum_with_pointer(const int *start, const int *end)
{
    int s = 0;
    for (const int *p = start; p < end; p++)   /* পয়েন্টার-ধাঁচের লুপ */
        s += *p;
    return s;
}

int main(void)
{
    int arr[5] = {1, 2, 3, 4, 5};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));   /* এলিমেন্ট গোনার কৌশল */

    printf("sizeof(arr) in main = %zu bytes, n = %d\n", sizeof(arr), n);
    print_array(arr, n);

    double_all(arr, n);
    printf("after double_all:\n");
    print_array(arr, n);

    /* arr[i]-এর সংজ্ঞা *(arr + i)। তাই এগুলো একই: */
    printf("arr[2] = %d, *(arr+2) = %d, 2[arr] = %d (legal but don't do it!)\n",
           arr[2], *(arr + 2), 2[arr]);

    printf("sum = %d\n", sum_with_pointer(arr, arr + n));

    /* আংশিক ইনিশিয়ালাইজ অ্যারে: বাকি এলিমেন্ট 0 হয় */
    int zeros[6] = {9};
    printf("zeros: ");
    for (int i = 0; i < 6; i++) printf("%d ", zeros[i]);
    printf("\n");

    /* সাব-অ্যারে পাঠানো: শুধু মাঝের একটা পয়েন্টার পাঠাও */
    printf("sub-array from index 2:\n");
    print_array(arr + 2, 3);
    return 0;
}
