/* সমস্যা 04: (a) void add_n(int *x, int n) কলারের ভেরিয়েবলে n যোগ করে।
 *             (b) int *max_ptr(int *a, int *b) বড়টির পয়েন্টার ফেরত দেয়।
 *                 তারপর ফেরত পয়েন্টার দিয়ে বড় মানটিকে 0 করো।
 */
#include <stdio.h>
#include <assert.h>

void add_n(int *x, int n)
{
    *x += n;                 /* কলারের int বদলাও */
}

int *max_ptr(int *a, int *b)
{
    return (*a >= *b) ? a : b;   /* ঠিকানা ফেরত দাও, মান নয় */
}

int main(void)
{
    int v = 10;
    add_n(&v, 5);
    assert(v == 15);

    int p = 4, q = 9;
    int *big = max_ptr(&p, &q);  /* big q-কে নির্দেশ করে */
    assert(big == &q);
    *big = 0;                    /* q-কেই বদলায় */
    assert(q == 0 && p == 4);
    printf("v=%d p=%d q=%d\np04 OK\n", v, p, q);
    return 0;
}
