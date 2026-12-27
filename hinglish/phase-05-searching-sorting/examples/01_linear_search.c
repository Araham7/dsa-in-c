/*
 * 01_linear_search.c
 * ------------------
 * Topic : Linear search - har element check karo. O(n). KISI BHI array par kaam karta hai
 *         (sorted ho ya nahi). Unsorted data ya linked lists ke liye ekmaatra vikalp.
 *
 * Sentinel trick: key ko aakhir mein rakho taaki loop ko har step par sirf EK comparison chahiye
 * (koi "i < n" check nahi). Tight loops mein kaam bachata hai.
 */

#include <stdio.h>
#include <assert.h>

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

/* a mein index n par ek extra element ki jagah honi chahiye */
int sentinel_search(int *a, int n, int key)
{
    int last = a[n];             /* spare jagah mein jo bhi hai use bachao */
    a[n] = key;                  /* sentinel pakka karta hai ki loop rukega */
    int i = 0;
    while (a[i] != key) i++;     /* koi bounds check nahi chahiye */
    a[n] = last;                 /* wapas karo */
    return i < n ? i : -1;
}

/* dono siron se ek saath search: phir bhi O(n), lagbhag aadhi iterations */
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
    int a[11] = {7, 3, 9, 1, 4, 8, 2, 6, 5, 0};      /* 10 values + 1 spare jagah */
    for (int k = -1; k <= 10; k++) {
        int x = linear_search(a, 10, k);
        assert(sentinel_search(a, 10, k) == x);
        int y = two_ended_search(a, 10, k);
        assert((x == -1 && y == -1) || (y >= 0 && a[y] == k));
    }
    printf("index of 4 = %d, index of 42 = %d\n", linear_search(a, 10, 4), linear_search(a, 10, 42));
    return 0;
}
