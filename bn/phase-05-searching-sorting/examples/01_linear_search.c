/*
 * 01_linear_search.c
 * ------------------
 * বিষয় : Linear search - প্রতিটি উপাদান দেখো। O(n)। যেকোনো অ্যারেতে কাজ করে
 *         (sorted হোক বা না হোক)। Unsorted ডেটা বা linked list-এর একমাত্র বিকল্প।
 *
 * Sentinel কৌশল: key-কে শেষে রাখো যাতে লুপে প্রতি ধাপে শুধু একটি তুলনা লাগে
 * ("i < n" যাচাই নেই)। Tight লুপে কাজ বাঁচায়।
 */

#include <stdio.h>
#include <assert.h>

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

/* a-তে index n-এ একটি বাড়তি উপাদানের জায়গা থাকতে হবে */
int sentinel_search(int *a, int n, int key)
{
    int last = a[n];             /* বাড়তি ঘরে যা আছে তা রেখে দাও */
    a[n] = key;                  /* sentinel নিশ্চিত করে লুপ থামবে */
    int i = 0;
    while (a[i] != key) i++;     /* bounds যাচাই লাগে না */
    a[n] = last;                 /* ফিরিয়ে দাও */
    return i < n ? i : -1;
}

/* দুই প্রান্ত থেকে একসাথে খোঁজ: তবুও O(n), প্রায় অর্ধেক iteration */
int two_ended_search(const int *a, int n, int key)
{
    for (int l = 0, r = n - 1; l <= r; l++, r--) {
        if (a[l] == key) return l;
        if (a[r] == key) return r;
    }
    return -1;
}

int main(void)
{
    int a[11] = {7, 3, 9, 1, 4, 8, 2, 6, 5, 0};      /* 10টি মান + 1টি বাড়তি ঘর */
    for (int k = -1; k <= 10; k++) {
        int x = linear_search(a, 10, k);
        assert(sentinel_search(a, 10, k) == x);
        int y = two_ended_search(a, 10, k);
        assert((x == -1 && y == -1) || (y >= 0 && a[y] == k));
    }
    printf("index of 4 = %d, index of 42 = %d\n", linear_search(a, 10, 4), linear_search(a, 10, 42));
    return 0;
}
