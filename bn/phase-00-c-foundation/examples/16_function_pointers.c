/*
 * 16_function_pointers.c
 * ----------------------
 * বিষয় : ফাংশনের পয়েন্টার। কলব্যাক, কম্পারেটর (qsort),
 *         আর জেনেরিক ডেটা স্ট্রাকচারের ভেতরে "plug-in" আচরণের জন্য।
 *
 * Syntax:  int (*op)(int, int);
 *          ^     ^      ^
 *          |     |      প্যারামিটার টাইপ
 *          |     পয়েন্টারের নাম (বন্ধনী আবশ্যক)
 *          রিটার্ন টাইপ
 */

#include <stdio.h>
#include <stdlib.h>   /* qsort */

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

/* typedef ফাংশন পয়েন্টার টাইপকে পাঠযোগ্য করে */
typedef int (*BinaryOp)(int, int);

/* এমন ফাংশন যা ফাংশন নেয়: "higher-order" ফাংশন / কলব্যাক */
int apply(BinaryOp f, int x, int y)
{
    return f(x, y);
}

/* অ্যারের প্রতিটি এলিমেন্টে 'transform' প্রয়োগ করো */
void map_array(int *arr, int n, int (*transform)(int))
{
    for (int i = 0; i < n; i++)
        arr[i] = transform(arr[i]);
}
int square(int v)  { return v * v; }
int negate(int v)  { return -v; }

/* qsort কম্পারেটর: দুটি এলিমেন্টের পয়েন্টার const void* হিসেবে পায়।
   a আগে আসা উচিত হলে <0, b আগে হলে >0, সমান হলে 0 ফেরত দাও। */
int cmp_ascending(const void *a, const void *b)
{
    int x = *(const int *)a;       /* void*-কে আবার int*-এ রূপান্তর করে পড়ো */
    int y = *(const int *)b;
    return (x > y) - (x < y);      /* নিরাপদ: x - y-এর ওভারফ্লো এড়ায় */
}
int cmp_descending(const void *a, const void *b)
{
    return cmp_ascending(b, a);    /* শুধু আর্গুমেন্ট অদলবদল করো */
}

void print(const char *msg, const int *a, int n)
{
    printf("%s", msg);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int (*op)(int, int) = add;     /* ফাংশনের নাম তার ঠিকানায় decay হয় */
    printf("op = add : op(6,3) = %d\n", op(6, 3));
    op = mul;
    printf("op = mul : op(6,3) = %d\n", op(6, 3));

    /* ফাংশন পয়েন্টারের অ্যারে = একটি ছোট "মেনু" / ডিসপ্যাচ টেবিল */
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
