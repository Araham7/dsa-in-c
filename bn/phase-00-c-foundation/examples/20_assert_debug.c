/*
 * 20_assert_debug.c
 * -----------------
 * বিষয় : বাগ তাড়াতাড়ি ধরতে assert(), আর একটি DEBUG প্রিন্ট ম্যাক্রো।
 *
 * assert(condition): শর্ত মিথ্যা হলে প্রোগ্রাম থামে আর প্রিন্ট করে
 * ফাইল + লাইন। -DNDEBUG দিয়ে কম্পাইল করলে বন্ধ (রিলিজ বিল্ড)।
 *
 * ডিবাগ প্রিন্ট চালু করে কম্পাইল:  gcc -Wall -DDEBUG 20_assert_debug.c
 */

#include <stdio.h>
#include <assert.h>

#ifdef DEBUG
  /* ##__VA_ARGS__ ম্যাক্রোকে যতগুলো খুশি printf আর্গুমেন্ট নিতে দেয় */
  #define DBG(fmt, ...) fprintf(stderr, "[DEBUG %s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
  #define DBG(fmt, ...) ((void)0)     /* কিছুই কম্পাইল হয় না */
#endif

int get(const int *arr, int n, int i)
{
    assert(arr != NULL);              /* পূর্বশর্ত (precondition) যাচাই */
    assert(i >= 0 && i < n);
    DBG("get index %d", i);
    return arr[i];
}

int factorial(int n)
{
    assert(n >= 0);
    int r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

int main(void)
{
    int a[] = {3, 1, 4, 1, 5};
    printf("a[2] = %d\n", get(a, 5, 2));

    /* ছোট সেলফ-টেস্ট: প্রত্যাশিত ফল assert করো (আমরা DSA কোড এভাবেই পরীক্ষা করি) */
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
    printf("all asserts passed\n");

    /* get(a, 5, 7);   <- মন্তব্য সরাও: প্রোগ্রাম "Assertion failed" দেখিয়ে থামে */
    return 0;
}
