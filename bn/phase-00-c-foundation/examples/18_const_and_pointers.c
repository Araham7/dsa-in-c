/*
 * 18_const_and_pointers.c
 * -----------------------
 * বিষয় : পয়েন্টারের সাথে const। ডিক্লারেশন ডান থেকে বাঁয়ে পড়ো।
 *
 *   const int *p;        p একটি const int-এর পয়েন্টার  -> *p বদলানো যায় না, p সরানো যায়
 *   int *const p;        p int-এর const পয়েন্টার    -> *p বদলানো যায়, p সরানো যায় না
 *   const int *const p;  দুটোই স্থির
 *
 * যে প্যারামিটার ফাংশন শুধু পড়ে তাতে 'const' দাও: এতে উদ্দেশ্য বোঝা যায় আর
 * কম্পাইলার ভুল করে লেখা ধরে ফেলে।
 */

#include <stdio.h>

int sum(const int *arr, int n)     /* প্রতিশ্রুতি: আমরা arr বদলাব না */
{
    int s = 0;
    for (int i = 0; i < n; i++)
        s += arr[i];
    /* arr[0] = 5;   <- const-এর কারণে কম্পাইল ত্রুটি */
    return s;
}

int main(void)
{
    int a = 1, b = 2;

    const int *p1 = &a;   /* const-এর পয়েন্টার */
    /* *p1 = 10;          ত্রুটি: p1-এর মাধ্যমে মান শুধু পড়া যায় */
    p1 = &b;              /* ঠিক: পয়েন্টার নিজে সরতে পারে */
    printf("*p1 = %d\n", *p1);

    int *const p2 = &a;   /* const পয়েন্টার */
    *p2 = 10;             /* ঠিক: মান বদলাতে পারে */
    /* p2 = &b;           ত্রুটি: পয়েন্টার সরানো যায় না */
    printf("a = %d\n", a);

    const int *const p3 = &b;
    printf("*p3 = %d (neither value nor pointer can change)\n", *p3);

    int arr[] = {1, 2, 3, 4};
    printf("sum = %d\n", sum(arr, 4));

    /* ধ্রুবকের জন্য #define বনাম const */
    #define MAX_SIZE 100          /* প্রিপ্রসেসরের টেক্সট প্রতিস্থাপন, কোনো টাইপ নেই */
    const int max_users = 50;     /* একটি আসল টাইপযুক্ত, শুধু-পড়া-যায় ভেরিয়েবল           */
    printf("MAX_SIZE=%d max_users=%d\n", MAX_SIZE, max_users);
    return 0;
}
